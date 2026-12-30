#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "TESForm.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::HitRegistrationList, <lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >, parameters and local pvalue)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and layout of the stand-in types)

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

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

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

    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for HitFilterSet map; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return &apTable[HashToIndex(auiHashValue)]; }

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

    // src: PC_PDB_2019 0x1412f5070
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

    unsigned int QSize() const { return uiSize - uiFree; }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase)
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
    // src: PC_PDB_2019 0x1412f9b80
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

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class Object;
}


namespace GameScript
{
    namespace
    {
        class HitFilterSet;
    }

    // src: PDB 1.10.155 (class CombatEventHandler and enumeration BoolFilter)
    class CombatEventHandler
    {
    public:
        enum BoolFilter
        {
            FILTER_DO_NOT_CARE = 0,
            FILTER_TRUE_ONLY = 1,
            FILTER_FALSE_ONLY = 2,
            FILTER_COUNT = 3
        };
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (base, RegistrationMap, RemoveRegistration, QEmpty; size 0x38)
        class HitRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                    unsigned __int64 ahCauseFilter,
                                    const TESForm* apSourceFilter,
                                    const TESForm* apProjectileFilter,
                                    CombatEventHandler::BoolFilter aePowerHitFilter,
                                    CombatEventHandler::BoolFilter aeSneakHitFilter,
                                    CombatEventHandler::BoolFilter aeBashHitFilter,
                                    CombatEventHandler::BoolFilter aeBlockHitFilter,
                                    bool abMatchFilter);
            bool QEmpty() const { return RegistrationMap.QSize() == 0; }

            BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;  // 08
        };
    }
}

// The hit filter map's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_HitFilterSet (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_HitFilterSet,
              abFreeMemory);
}

// The lambda of GameScript::Internal::HitRegistrationList::RemoveRegistration, written out as the closure the compiler generates,
// because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_cdd873e430e4582d344b27e94d45440f>)
struct HitRegistrationListRemoveVisit
{
    unsigned __int64& ahCauseFilter;
    const TESForm*& apSourceFilter;
    const TESForm*& apProjectileFilter;
    GameScript::CombatEventHandler::BoolFilter& aePowerHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeSneakHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBashHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBlockHitFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, GameScript::HitFilterSet, <lambda_cdd873e430e4582d344b27e94d45440f> >)
void GameScript_GetFromMapCallAndClear_HitFilterSet(BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arKeyToFind,
                   const HitRegistrationListRemoveVisit& aFunctor);

// src: PDB 1.10.155 (GameScript::Internal::HitRegistrationList::RemoveRegistration; no shared-map name)
inline void GameScript::Internal::HitRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                                                          unsigned __int64 ahCauseFilter,
                                                                          const TESForm* apSourceFilter,
                                                                          const TESForm* apProjectileFilter,
                                                                          CombatEventHandler::BoolFilter aePowerHitFilter,
                                                                          CombatEventHandler::BoolFilter aeSneakHitFilter,
                                                                          CombatEventHandler::BoolFilter aeBashHitFilter,
                                                                          CombatEventHandler::BoolFilter aeBlockHitFilter,
                                                                          bool abMatchFilter)
{
    const HitRegistrationListRemoveVisit visit = {
        ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter, aeBlockHitFilter, abMatchFilter
    };
    GameScript_GetFromMapCallAndClear_HitFilterSet(RegistrationMap, apObjToUnregister, visit);
}

// The lambda of GameScript::CombatEventHandler::UnregisterForHitEvent, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_4bdb1f7dcab3694cd5af1006044ddcb0>)
struct UnregisterForHitEventVisit
{
    // src: PDB 1.10.155 (<lambda_4bdb1f7dcab3694cd5af1006044ddcb0>::operator(); no shared-map name)
    void BGSGameScriptCombatEventHandler_lambda_4bdb1f7d_operator_call(const BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>& apHitList) const
    {
        apHitList->RemoveRegistration(apObject, ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter, aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
    unsigned __int64& ahCauseFilter;
    const TESForm*& apSourceFilter;
    const TESForm*& apProjectileFilter;
    GameScript::CombatEventHandler::BoolFilter& aePowerHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeSneakHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBashHitFilter;
    GameScript::CombatEventHandler::BoolFilter& aeBlockHitFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::HitRegistrationList, <lambda_4bdb1f7dcab3694cd5af1006044ddcb0> >)
void GameScript_GetFromMapCallAndClear_lambda_4bdb1f7d(BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const unsigned __int64& arKeyToFind,
                   const UnregisterForHitEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor.BGSGameScriptCombatEventHandler_lambda_4bdb1f7d_operator_call(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
