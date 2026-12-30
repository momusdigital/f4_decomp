#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "TESObjectREFR.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the game's delete (kept copy 0x140003110): the block goes back to the memory manager
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}


namespace BSCRC32
{
    // the CRC of one value
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// objects that count the references held to them
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// the reference count policy of BSTSmartPointer: the object carries the count itself
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// a smart pointer to an object that carries its own reference count
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

// the hash is the CRC of the key's raw value
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // matches every entry
    struct AlwaysMatchFunctor
    {
    };

    // the set's NoOpFunctor, which the shared symbol map knows only by its address
    static void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    // the entry that holds the key, or null
    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // src: PC_PDB_2019 0x1412f5250
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHash, const KeyType& aKey, TFunctor& aFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return this->QSize(); }

private:
    // src: PC_PDB_2019 0x1412f9a60
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    unsigned int QSize() const { return this->QSizeImpl(); }
};

template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;

namespace GameScript
{
    namespace Internal
    {
        // the scripts registered for radiation damage on a target (HandleEvent: src: PC_PDB_2019 0x1412efd70)
        class RadiationDamageRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return RegistrationSet.QSize() == 0; }
            void HandleEvent(BSScript::IVirtualMachine& arVM, const TESObjectREFR& arTarget, bool abFlag);

            BSTSet<ScriptObjectPtr, BSTScatterTableDefaultHashPolicy> RegistrationSet;   // 08
        };
    }

    // the script handler that owns the registrations; its virtual machine sits at +0x20, as MenuEventHandler's does
    class CombatEventHandler
    {
    public:
        unsigned char unused000[0x20];
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;   // 20
    };
}

// the registration set's NoOpFunctor is only in the map at its address, so this instance's ClearImpl names it
// BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<ScriptObjectPtr, ScriptObjectPtr, BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<ScriptObjectPtr>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<ScriptObjectPtr, ScriptObjectPtr, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<ScriptObjectPtr, ScriptObjectPtr, BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<ScriptObjectPtr>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<ScriptObjectPtr, ScriptObjectPtr, BSTSetKeyValuePolicy> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy,
              abFreeMemory);
}

// the record the flag of the event is read from
struct RadiationDamageRecord
{
    unsigned char unused000[0x8];
    bool bFlag;   // 0x08
};

typedef BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> RadiationDamageRegistrationListPtr;

// the lambda the handler hands on, written as the closure the compiler makes of it: its three captures and its call
// operator, which lets each registered script know of the radiation damage on the target
struct lambda_898abd2961a84fe7b4220d0b27c32717
{
    void operator()(const RadiationDamageRegistrationListPtr& aspList) const
    {
        aspList->HandleEvent(*__this->pVM, *pTarget, __damage->bFlag);
    }

    GameScript::CombatEventHandler* __this;   // 0x00
    const TESObjectREFR* pTarget;             // 0x08
    const RadiationDamageRecord* __damage;    // 0x10
};

namespace GameScript
{
    // looks one value up, lets the functor work on it, and erases the entry when that leaves it empty
    // src: PC_PDB_2019 0x1412f9220
    template <class Key, class Value, class Functor>
    void GetFromMapCallAndClear(BSTHashMap<Key, Value, BSTDefaultScatterTable>& arMap, const Key& arKeyToFind, const Functor& aFunctor)
    {
        Value spObject;
        if (arMap.GetAt(arKeyToFind, spObject))
        {
            // Q14: whether the registration list is null or has no script left, one flag kept for the bytes
            bool bEmpty = !spObject;
            if (!bEmpty)
            {
                aFunctor(spObject);
                bEmpty = spObject->QEmpty();
            }
            if (bEmpty)
                arMap.Remove(arKeyToFind);
        }
    }
}

typedef BSTHashMap<unsigned __int64, RadiationDamageRegistrationListPtr, BSTDefaultScatterTable> RadiationDamageRegistrationMap;

template void GameScript::GetFromMapCallAndClear<unsigned __int64, RadiationDamageRegistrationListPtr, lambda_898abd2961a84fe7b4220d0b27c32717>(RadiationDamageRegistrationMap&,
                                                                                                                                              const unsigned __int64&,
                                                                                                                                              const lambda_898abd2961a84fe7b4220d0b27c32717&);
