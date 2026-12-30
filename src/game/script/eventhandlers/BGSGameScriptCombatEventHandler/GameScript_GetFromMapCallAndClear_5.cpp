#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "TESObjectREFR.h"
#include "shared/EffectSetting.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_6ceeec5bb504410218d413efc75d68ec> >, parameters)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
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

// src: PDB 1.10.155 (enum MEM_CONTEXT: MC_VM_SYSTEM)
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12
};

// Thread-local memory context has no shared-map name (etMemContextS, src: PDB 1.10.155).
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (class AutoMemContext: member, constructor, destructor, Enter, Leave)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }

    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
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

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key, Value, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (struct BSTScatterTableKernel::AlwaysMatchFunctor)
    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the MagicEffectApplyFilterSet map; the shared map names a COMDAT sibling at 0x1413033c0)
    static void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey) const
    {
        const EntryType* pEntry = 0;
        if (apTable)
        {
            const EntryType* pCurr = HashToEntry(apTable, auiHashValue);
            if (pCurr && pCurr->pNext)
            {
                do
                {
                    if (pCurr->QKey() == arKey)
                    {
                        pEntry = pCurr;
                        break;
                    }
                    pCurr = pCurr->pNext;
                } while (pCurr && pCurr != pTerminator);
            }
        }
        return pEntry;
    }

    template <class TCondFunc>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TCondFunc& arFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

namespace GameScript
{
    struct MagicEffectApplyHandleEventVisit;
}

// src: PDB 1.10.155 (class template BSTScatterTableBase)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;
    typedef typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor AlwaysMatchFunctor;

    ~BSTScatterTableBase() { ClearImpl(true); }

    bool GetAtImpl(const KeyType& arKey, ValueType& arValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(arKey), arKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            arValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveImpl(const KeyType& arKey)
    {
        AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(pTable, this->Hash(arKey), arKey, functor);
    }

    unsigned int QSizeImpl() const { return BSTScatterTableKernel<TTraits>::QSize(); }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

protected:
    // src: PDB 1.10.155 (BSTScatterTableBase<...>::ConditionalRemoveImpl<<lambda_33523c03edf561d6d4bf9c0200219a32> >; no map name)
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03(const GameScript::MagicEffectApplyHandleEventVisit& aFunctor);

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt, Remove, ConditionalRemove, QSize)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& arKey, typename TTraits::ValueType& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool Remove(const typename TTraits::KeyType& arKey) { return this->RemoveImpl(arKey); }
    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor) { this->BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03(aFunctor); }
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};


namespace BSScript
{
    class IVirtualMachine;
    class Object;
}

namespace GameScript
{
    namespace
    {
        class MagicEffectApplyFilterSet;
    }

    // The lambda of GameScript::Internal::MagicEffectApplyRegistrationList::HandleEvent, written out as the closure the compiler generates (its captures),
    // because the checker binds only placeholders.
    // src: PDB 1.10.155 (captures and constructor of <lambda_33523c03edf561d6d4bf9c0200219a32>)
    struct MagicEffectApplyHandleEventVisit
    {
        MagicEffectApplyHandleEventVisit(const TESObjectREFR& _ACaster, const EffectSetting*& _ApEffect, BSScript::IVirtualMachine& _AVM, const TESObjectREFR& _ATarget)
            : aCaster(_ACaster), apEffect(_ApEffect), aVM(_AVM), aTarget(_ATarget)
        {
        }

        const TESObjectREFR& aCaster;
        const EffectSetting*& apEffect;
        BSScript::IVirtualMachine& aVM;
        const TESObjectREFR& aTarget;
    };

    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
            BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
            BSTScatterTableHeapAllocator<
                BSTScatterTableEntry<
                    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                    BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>,
                    BSTScatterTableDefaultKVStorage> >,
            8> > MagicEffectApplyFilterMapBase;

    // src: PDB 1.10.155 (GameScript::CombatEventHandler: pVM at +0x20; the untouched range before it is a gap named by its offset)
    class CombatEventHandler
    {
    public:
        uint8_t unknown000[0x20];
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 20
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (base, RegistrationMap, HandleEvent, QEmpty; size 0x38)
        class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return RegistrationMap.QSize() == 0; }

            void HandleEvent(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget, const TESObjectREFR& aCaster, const EffectSetting* apEffect)
            {
                AutoMemContext memContext(MC_VM_SYSTEM, false, __FILE__, __LINE__);
                RegistrationMap.ConditionalRemove(MagicEffectApplyHandleEventVisit(aCaster, apEffect, aVM, aTarget));
            }

            BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;
        };
    }

    // The lambda of GameScript::CombatEventHandler::ProcessEvent, written out as the closure the compiler generates (its captures and
    // its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (captures of <lambda_6ceeec5bb504410218d413efc75d68ec>)
    struct MagicEffectApplyProcessEventVisit
    {
        void operator()(const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>& apEffectList) const
        {
            apEffectList->HandleEvent(*__this->pVM, rtarget, rcaster, peffect);
        }

        CombatEventHandler* __this;
        const TESObjectREFR& rtarget;
        const TESObjectREFR& rcaster;
        const EffectSetting*& peffect;
    };
}

// The magic-effect-apply filter map's NoOpFunctor shares 0x1413033c0 with a COMDAT sibling, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet (src: PDB 1.10.155).
template <>
inline void GameScript::MagicEffectApplyFilterMapBase::ClearImpl(bool abFreeMemory)
{
    KillTable(GameScript::MagicEffectApplyFilterMapBase::BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, abFreeMemory);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MagicEffectApplyMap;

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64,GameScript::Internal::MagicEffectApplyRegistrationList,<lambda_6ceeec5bb504410218d413efc75d68ec> >, parameters)
void GameScript_GetFromMapCallAndClear_lambda_6ceeec5b(MagicEffectApplyMap& arMap, const unsigned __int64& arKeyToFind, const GameScript::MagicEffectApplyProcessEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
