#include "f4_common.h"
#include "MemoryManager.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::StatsEventList, <lambda_a46d6316c232e61a5baa923f7276f6a7> >, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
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
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel; the nested functor of the traits)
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

    // src: PC_PDB_2019 0x141476c20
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
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTTuple: First, Second)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct TESTrackedStatsEvent: members; the size, 0x10)
struct TESTrackedStatsEvent
{
    BSFixedString sStat;  // 00
    int iValue;           // 08
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base; the array's element is BSTTuple)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x141476880 (ConditionalRemove over the map's lambda type)
    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);

    // src: PC_PDB_2019 0x141478f00 (BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>,
    // BSTArrayHeapAllocator>::Clear)
    void Clear(bool abFreeMemory);

    ~BSTArray() { Clear(true); }
};

// The closure of GameScript::Internal::StatsEventList::DispatchEvents's lambda, named as the shared map names the game's lambda
// type for the ConditionalRemove instance this unit calls (the PDB's lambda is local to DispatchEvents); its call operator is
// declared only: it runs only inside that called instance.
// src: PDB 1.10.155 (captures of DispatchEvents::__l6::<lambda_1c5c8b85905ee524e7d7e4692efa3706>)
class lambda_1c5c8b85905ee524e7d7e4692efa3706
{
public:
    BSContainer::ForEachResult operator()(const BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>& arEntry, bool& arbRemove) const;

    lambda_1c5c8b85905ee524e7d7e4692efa3706(const BSFixedString& aStat, const int& aValue, BSScript::IVirtualMachine& arVM)
        : aStat(aStat), aValue(aValue), arVM(arVM) {}

    const BSFixedString& aStat;
    const int aValue;
    BSScript::IVirtualMachine& arVM;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (DispatchEvents; the shared map has no name at this address; base, Objects, QEmpty; the size, 0x20)
        class StatsEventList : public BSIntrusiveRefCounted
        {
        public:
            bool QEmpty() const { return Objects.size == 0; }

            void DispatchEvents(const BSFixedString& aStat, const int aValue, BSScript::IVirtualMachine& arVM)
            {
                Objects.ConditionalRemove(lambda_1c5c8b85905ee524e7d7e4692efa3706(aStat, aValue, arVM), true);
            }

            BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, int>, BSTArrayHeapAllocator> Objects;  // 08
        };
    }

    // src: PDB 1.10.155 (class TrackedStatsEventHandler: bases, members; the size, 0x50); the PDB's empty BSTSingletonSDM
    // base (public, at +0x8) is the gap named by offset: the stand-ins give an empty base no storage of its own
    class TrackedStatsEventHandler : private BSTEventSink<TESTrackedStatsEvent>
    {
    public:
        uint8_t unknown008[0x8];                                                                                                                          // 08
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;                                                                // 10
        BSSpinLock TrackedStatsLock;                                                                                                                      // 18
        BSTHashMap<BSFixedString, BSTSmartPointer<Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> RegisteredObjects;  // 20
    };
}

// The lambda of GameScript::TrackedStatsEventHandler::ProcessEvent, written out as the closure the compiler generates (its
// captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_a46d6316c232e61a5baa923f7276f6a7>)
struct ProcessEventVisit
{
    void operator()(const BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>& aspList) const
    {
        aspList->DispatchEvents(aEvt.sStat, aEvt.iValue, *__this->spVM);
    }

    const TESTrackedStatsEvent& aEvt;
    GameScript::TrackedStatsEventHandler* __this;
};

// src: PDB 1.10.155 (GameScript::GetFromMapCallAndClear<BSFixedString, GameScript::Internal::StatsEventList, <lambda_a46d6316c232e61a5baa923f7276f6a7> >)
void GameScript_GetFromMapCallAndClear_lambda_a46d6316(BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                   const BSFixedString& arKeyToFind,
                   const ProcessEventVisit& aFunctor)
{
    BSTSmartPointer<GameScript::Internal::StatsEventList, BSTSmartPointerIntrusiveRefCount> pvalue;
    if (arMap.GetAt(arKeyToFind, pvalue))
    {
        // Q14: whether the stats event list is null or empty, kept for the bytes (the PDB lists no such local)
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
