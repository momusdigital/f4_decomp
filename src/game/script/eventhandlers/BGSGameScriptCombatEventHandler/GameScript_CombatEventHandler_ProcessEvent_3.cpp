#include "f4_common.h"
#include "BSScript_IVirtualMachine.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include <new>
#include <type_traits>
#include "types/ScrapHeap.h"
#include "types/BGSRefAlias.h"
#include "types/TESHitEvent.h"


// The allocator the engine gives to std::function: it takes the storage from the calling thread's scrap heap.
template<class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    template<class Other> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) {}
    ~BSTThreadScrapSTLAllocator() {}
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object) { _InterlockedIncrement(&object->iRefCount); }
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->iRefCount) == 0)
            delete object;
    }
};

template<class T, template<class> class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr)
            RefCount<T>::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* previous = pPtr;
            pPtr = other.pPtr;
            if (pPtr)
                RefCount<T>::Acquire(pPtr);
            if (previous)
                RefCount<T>::Release(previous);
        }
        return *this;
    }

    bool operator!() const { return pPtr == 0; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

private:
    void Acquire()
    {
        if (pPtr)
            RefCount<T>::Acquire(pPtr);
    }
    void Release()
    {
        if (pPtr)
            RefCount<T>::Release(pPtr);
    }

    T* pPtr;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

template<class Key, class Value>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultHashPolicy
{
    template<class Key>
    unsigned int Hash(const Key& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template<class Key, class Value>
struct BSTScatterTableEntry
{
    const Value& QValue() const { return value; }

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// A chained scatter table: an entry without a next link is empty, the last one of a chain links to the sentinel.
template<class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;
    struct AlwaysMatchFunctor
    {
        bool operator()(const Entry&) const { return true; }
    };

    ~BSTScatterTable() { KillTable(&ClearEntry, true); }

    bool IsEmpty() const { return capacity == freeCount; }

    bool GetAtImpl(const Key& key, Value& value) const
    {
        return GetAt(entries, BSTScatterTableDefaultHashPolicy().Hash(key), key, value);
    }

    bool RemoveAtImpl(const Key& key)
    {
        AlwaysMatchFunctor match;
        return ConditionalRemoveAt(entries, BSTScatterTableDefaultHashPolicy().Hash(key), key, match);
    }

private:
    const Entry* HashToEntry(const Entry* table, unsigned int hash) const { return table ? &table[hash & (capacity - 1)] : 0; }

    const Entry* Find(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* entry = HashToEntry(table, hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                    return entry;
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return 0;
    }

    bool GetAt(const Entry* table, unsigned int hash, const Key& key, Value& value) const
    {
        const Entry* entry = Find(table, hash, key);
        if (entry)
            value = entry->QValue();
        return entry != 0;
    }

    static void ClearEntry(const Key&, const Value&) {}
    void KillTable(void (*callback)(const Key&, const Value&), bool freeTable);

    template<class Match>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, Match& match);

    unsigned int unk00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

template<class Key, class Value, template<class, class> class Table>
class BSTHashMap
{
public:
    bool GetAt(const Key& key, Value& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const Key& key) { return table.RemoveAtImpl(key); }

private:
    uint64_t unk00;
    BSTScatterTable<Key, Value> table;
};

template<class Key, class HashPolicy>
class BSTSet
{
public:
    bool IsEmpty() const { return table.IsEmpty(); }

private:
    uint64_t unk00;
    BSTScatterTable<Key, Key> table;
};

struct BGSRadiationDamageEvent
{
    NiPointer<TESObjectREFR> hRef;
    bool bIngested;
};

struct TESMagicEffectApplyEvent;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue,
    BSEventNotifyControl_Stop
};

template<>
class BSTEventSink<BGSRadiationDamageEvent>
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const BGSRadiationDamageEvent&, BSTEventSource<BGSRadiationDamageEvent>*) = 0;
};

namespace BSScript
{
    class Object;

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int, uint64_t) const;
        virtual bool GetHandleType(uint64_t, unsigned int&) const;
        virtual bool IsHandleLoaded(uint64_t) const;
        virtual bool IsHandleObjectAvailable(uint64_t) const;
        virtual bool ShouldAttemptToCleanHandle(uint64_t) const;
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(unsigned int, const void*) const;
    };
}


class IAliasFunctor
{
public:
    virtual ~IAliasFunctor() {}
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias&) = 0;
};

bool TESObjectREFR_HasAlias(const TESObjectREFR*);            // TESObjectREFR::HasAlias
void TESObjectREFR_ForEachAlias(TESObjectREFR*, IAliasFunctor*);  // TESObjectREFR::ForEachAlias

enum { MC_VM_SYSTEM = 18 };

extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the memory context until the end of the scope.
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

namespace GameScript
{
    namespace Internal
    {
        class HitRegistrationList;
        class MagicEffectApplyRegistrationList;

        // The scripts that registered for one target's radiation damage.
        class RadiationDamageRegistrationList
        {
        public:
            static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

            void HandleEvent(BSScript::IVirtualMachine&, const TESObjectREFR&, bool);
            bool IsEmpty() const { return registeredScripts.IsEmpty(); }

            long IncRef() { return _InterlockedIncrement(&iRefCount); }
            long DecRef() { return _InterlockedDecrement(&iRefCount); }

            volatile long iRefCount;
            uint32_t unk04;

        private:
            BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> registeredScripts;
        };
    }

    typedef BSTSmartPointer<Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> RadiationRegistration;

    class CombatEventHandler :
        public BSTEventSink<TESHitEvent>,
        public BSTEventSink<TESMagicEffectApplyEvent>,
        public BSTEventSink<BGSRadiationDamageEvent>,
        public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BGSRadiationDamageEvent& arEvt, BSTEventSource<BGSRadiationDamageEvent>*) override;

        BSScript::IVirtualMachine* pVM;
        BSSpinLock HitLock;
        BSTHashMap<uint64_t, Internal::HitRegistrationList*, BSTDefaultScatterTable> HitEvents;
        BSSpinLock MagicEffectApplyLock;
        BSTHashMap<uint64_t, Internal::MagicEffectApplyRegistrationList*, BSTDefaultScatterTable> MagicEffectApplyEvents;
        BSSpinLock RadiationDamageLock;
        BSTHashMap<uint64_t, RadiationRegistration, BSTDefaultScatterTable> RadiationDamageEvents;
    };

}

// The lambda ProcessEvent passes to both helpers: it tells one list of registrations about the radiation damage.
struct lambda_898abd2961a84fe7b4220d0b27c32717
{
    lambda_898abd2961a84fe7b4220d0b27c32717(GameScript::CombatEventHandler* handler, TESObjectREFR& target, const BGSRadiationDamageEvent& event)
        : handler(handler), target(target), event(event)
    {
    }

    void operator()(const GameScript::RadiationRegistration& registrations) const
    {
        registrations->HandleEvent(*handler->pVM, target, event.bIngested);
    }

    GameScript::CombatEventHandler* handler;
    TESObjectREFR& target;
    const BGSRadiationDamageEvent& event;
};

namespace GameScript
{
    // What std::function calls through its table.
    template<class Registration>
    struct CallbackTarget
    {
        virtual CallbackTarget* Copy(void* storage) const;
        virtual CallbackTarget* Move(void* storage);
        virtual void Call(const Registration&);
        virtual const void* TargetType() const;
        virtual void DeleteThis(bool deallocate);
    };

    extern const void* const std_Func_impl_vftable_RadiationDamageRegistrationList[];   // the table of std::function's target for the lambda above

    // The wrapper std::function puts around a functor it stores.
    struct CallableObject
    {
        CallableObject(const lambda_898abd2961a84fe7b4220d0b27c32717& functor) : functor(functor) {}

        lambda_898abd2961a84fe7b4220d0b27c32717 functor;
    };

    // std::function's target object: the table, the functor and the allocator.
    struct RadiationCallbackTarget
    {
        RadiationCallbackTarget(const lambda_898abd2961a84fe7b4220d0b27c32717& functor, const BSTThreadScrapSTLAllocator<int>&)
            : table(std_Func_impl_vftable_RadiationDamageRegistrationList), functor(functor)
        {
        }

        const void* const* table;
        CallableObject functor;
        BSTThreadScrapSTLAllocator<void> allocator;
    };

    // Runs the functor on the registrations of every alias that holds the reference.
    template<class RegistrationList>
    class DispatchAndClean : public IAliasFunctor
    {
        typedef BSTSmartPointer<RegistrationList, BSTSmartPointerIntrusiveRefCount> Registration;
        typedef BSTHashMap<uint64_t, Registration, BSTDefaultScatterTable> Map;

    public:
        DispatchAndClean(const BSScript::IObjectHandlePolicy& policy, Map& map, const lambda_898abd2961a84fe7b4220d0b27c32717& functor)
            : handlePolicy(policy), registrations(map)
        {
            SetCallback(functor, BSTThreadScrapSTLAllocator<void>());
        }
        ~DispatchAndClean()
        {
            if (callback)
                callback->DeleteThis(callback != reinterpret_cast<CallbackTarget<Registration>*>(&callbackStorage));
        }

        BSContainer::ForEachResult operator()(const BGSRefAlias&);

    private:
        // std::function's constructor: a target that fits goes into the object itself, any other onto the scrap heap.
        void SetCallback(const lambda_898abd2961a84fe7b4220d0b27c32717& functor, BSTThreadScrapSTLAllocator<void> allocator)
        {
            RadiationCallbackTarget* newTarget = 0;
            if (sizeof(RadiationCallbackTarget) <= sizeof(callbackStorage))
            {
                void* storage = &callbackStorage;
                newTarget = ::new (storage) RadiationCallbackTarget(functor, BSTThreadScrapSTLAllocator<int>(allocator));
            }
            else
            {
                void* storage = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(RadiationCallbackTarget), 8);
                newTarget = ::new (storage) RadiationCallbackTarget(functor, BSTThreadScrapSTLAllocator<int>(allocator));
            }
            callback = reinterpret_cast<CallbackTarget<Registration>*>(newTarget);
        }

        const BSScript::IObjectHandlePolicy& handlePolicy;
        Map& registrations;
        std::aligned_storage<24, 8>::type callbackStorage;
        CallbackTarget<Registration>* callback;
    };

    // Runs the functor on the list stored under the key and drops the list once it is empty.
    // src: PC_PDB_2019 0x1412f9220
    template<class Key, class Value, class Functor>
    void GetFromMapCallAndClear(BSTHashMap<Key, Value, BSTDefaultScatterTable>& map, const Key& key, const Functor& functor)
    {
        Value registrations;
        map.GetAt(key, registrations);
        if (!!registrations)
        {
            functor(registrations);
            if (registrations->IsEmpty())
                map.RemoveAt(key);
        }
    }
}

static inline unsigned int FormTypeOf(const TESForm& form)
{
    return form.cFormType;
}

// src: PC_PDB_2019 0x1412ebcd0
BSEventNotifyControl GameScript::CombatEventHandler::ProcessEvent(
    const BGSRadiationDamageEvent& arEvt, BSTEventSource<BGSRadiationDamageEvent>*)
{
    AutoMemContext context(MC_VM_SYSTEM);
    TESObjectREFR& target = *arEvt.hRef;
    const BSScript::IObjectHandlePolicy& handlePolicy = pVM->GetObjectHandlePolicy();
    const uint64_t htargetHandle = handlePolicy.GetHandleForObject(FormTypeOf(target), &target);
    const lambda_898abd2961a84fe7b4220d0b27c32717 dispatchFunctor(this, target, arEvt);

    BSAutoLock<BSSpinLock> lock(RadiationDamageLock);
    GetFromMapCallAndClear(RadiationDamageEvents, htargetHandle, dispatchFunctor);
    if (TESObjectREFR_HasAlias(&target))
    {
        DispatchAndClean<Internal::RadiationDamageRegistrationList> aliasFunctor(handlePolicy, RadiationDamageEvents, dispatchFunctor);
        TESObjectREFR_ForEachAlias(&target, &aliasFunctor);
    }
    return BSEventNotifyControl_Continue;
}
