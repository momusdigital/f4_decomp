#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "TESForm.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::MagicEffectApplyRegistrationList, <lambda_72d6bda3dacde3747d0abf0b647580ac> >, parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types)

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

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apRhs);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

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

    struct AlwaysMatchFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for MagicEffectApplyFilterSet map; the shared map names a COMDAT sibling at 0x1413033c0)
    static void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(const KeyType&, const ValueType&);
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

    // src: PC_PDB_2019 0x1412f5160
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
    // src: PC_PDB_2019 0x1412f9d00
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
        class MagicEffectApplyFilterSet;
    }

    namespace Internal
    {
        // src: PDB 1.10.155 (base, RegistrationMap, RemoveRegistration, QEmpty; size 0x38)
        class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                    unsigned __int64 ahCasterFilter,
                                    const TESForm* apEffectFilter,
                                    bool abMatchFilter);
            bool QEmpty() const { return RegistrationMap.QSize() == 0; }

            BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegistrationMap;  // 08
        };
    }
}

// The magic-effect-apply filter map's NoOpFunctor shares 0x1413033c0 with a COMDAT sibling, so this instance's ClearImpl names its placeholder BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                      BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>,
                                                          BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet,
              abFreeMemory);
}

// The lambda of GameScript::Internal::MagicEffectApplyRegistrationList::RemoveRegistration, written out as the closure the compiler generates,
// because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_f35a2c1823659d70a5bfee075af85a75>)
struct MagicEffectApplyListRemoveVisit
{
    unsigned __int64& ahCasterFilter;
    const TESForm*& apEffectFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, GameScript::MagicEffectApplyFilterSet, <lambda_f35a2c1823659d70a5bfee075af85a75> >)
void GameScript_GetFromMapCallAndClear_MagicEffectApplyFilterSet(BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arKeyToFind,
                   const MagicEffectApplyListRemoveVisit& aFunctor);

// src: PDB 1.10.155 (GameScript::Internal::MagicEffectApplyRegistrationList::RemoveRegistration; no shared-map name)
inline void GameScript::Internal::MagicEffectApplyRegistrationList::RemoveRegistration(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToUnregister,
                                                                                       unsigned __int64 ahCasterFilter,
                                                                                       const TESForm* apEffectFilter,
                                                                                       bool abMatchFilter)
{
    const MagicEffectApplyListRemoveVisit visit = { ahCasterFilter, apEffectFilter, abMatchFilter };
    GameScript_GetFromMapCallAndClear_MagicEffectApplyFilterSet(RegistrationMap, apObjToUnregister, visit);
}

// The lambda of GameScript::CombatEventHandler::UnregisterForMagicEffectApplyEvent, written out as the closure the compiler generates (its captures and
// its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_72d6bda3dacde3747d0abf0b647580ac>)
struct UnregisterForMagicEffectApplyVisit
{
    // src: PDB 1.10.155 (<lambda_72d6bda3dacde3747d0abf0b647580ac>::operator(); no shared-map name)
    void BGSGameScriptCombatEventHandler_lambda_72d6bda3_operator_call(const BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>& apEffectList) const
    {
        apEffectList->RemoveRegistration(apObject, ahCasterFilter, apEffectFilter, abMatchFilter);
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
    unsigned __int64& ahCasterFilter;
    const TESForm*& apEffectFilter;
    bool& abMatchFilter;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<unsigned __int64, GameScript::Internal::MagicEffectApplyRegistrationList, <lambda_72d6bda3dacde3747d0abf0b647580ac> >)
void GameScript_GetFromMapCallAndClear_lambda_72d6bda3(BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const unsigned __int64& arKeyToFind,
                   const UnregisterForMagicEffectApplyVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the registration list is null or has no registered object left, kept for the bytes (the PDB lists no such local)
        bool bEmpty = !pvalue;
        if (!bEmpty)
        {
            aFunctor.BGSGameScriptCombatEventHandler_lambda_72d6bda3_operator_call(pvalue);
            bEmpty = pvalue->QEmpty();
        }
        if (bEmpty)
            arMap.Remove(arKeyToFind);
    }
}
