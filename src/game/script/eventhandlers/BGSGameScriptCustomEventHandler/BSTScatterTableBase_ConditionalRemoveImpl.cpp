#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PC_PDB_2019 0x1413164b0 (BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,
// BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::CustomEventRelay,
// BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSTSmartPointer<
// BSScript::Object,BSTSmartPointerIntrusiveRefCount> >,BSTScatterTableHeapAllocator<BSTScatterTableEntry<
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::
// CustomEventRelay,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >,8> >::ConditionalRemoveImpl<
// <lambda_0fad5b1f487a3f6080fa9f9324ffcab6> >; the function-template instance over a lambda type stays under its
// placeholder)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (BSFixedString equality comparison; the PDB does not list this operator)
inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the member, the constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct BSTSmartPointerIntrusiveRefCount: Acquire and Release)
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

// src: PDB 1.10.155 (class template BSTSmartPointer: the constructors, the destructor, the assignments and the
// dereference; the count is the pointed-to object's own reference count)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther)
    {
        pPtr = arspOther.pPtr;
        if (arspOther.pPtr)
            arspOther.pPtr->IncRef();
    }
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

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace BSScript
{
    class ObjectTypeInfo;

    // src: PDB 1.10.155 (class Object: the members; IncRef, DecRef and the destructor are declared only, where the
    // game's copies are)
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();

        unsigned int bConstructed : 1;   // bit 0
        unsigned int bInitialized : 1;   // bit 1
        unsigned int bValid : 1;   // bit 2
        unsigned int uiRemainingPropsToInit : 29;   // bit 3
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;   // 8
        BSFixedString sCurrentState;   // 10
        void* pLockStructure;   // 18
        unsigned __int64 hHandle;   // 20
        unsigned int uiRefCountAndHandleLock;   // 28
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue; the game
// keeps the destructor out of line, so the text declares it where the PDB lists none)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

namespace BSScript
{
    class Object;
    struct Variable;
    class IVirtualMachine;
}

namespace
{
    class CustomEventTargets;
}

namespace GameScript
{
    namespace Internal
    {
        class CustomEventRelay;
    }
}

// The lambdas of GameScript::CustomEventHandler::UnregisterForAllCustomEvents, written out as the closures the compiler
// generates (their captures and their call operators), because the checker binds only placeholders.
// src: PDB 1.10.155 (the captures of <lambda_285bdf1b3f721fb729a71508c0eda8dd>)
class lambda_285bdf1b3f721fb729a71508c0eda8dd
{
public:
    void operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventTarget) const;
    lambda_285bdf1b3f721fb729a71508c0eda8dd(
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apCapture) : apEventTarget(apCapture) {}

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventTarget;
};

class lambda_0fad5b1f487a3f6080fa9f9324ffcab6;

// The traits of the event relay map of GameScript::CustomEventHandler.
typedef BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount> >, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::CustomEventRelay,
    BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> RelayMapTraits;

// The traits of the event name map (CustomEventRelay::EventsMap).
typedef BSTScatterTableTraits<BSFixedString, BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<CustomEventTargets,
    BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> EventMapTraits;

// The scatter tables' shared empty terminator entry, kept at this address (no map name; the PDB's QTerminatorAddr returns it).
extern unsigned int BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy;

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the nested functors, the constructor, HashToIndex,
// HashToEntry and GetAt; SetAt and ConditionalRemoveAt are declared only, where the game's copies are)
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

    struct NoOpPreviousValueFunctor
    {
    };

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(const KeyType&, const ValueType&);
    static void NoOpFunctor(const KeyType&, const ValueType&);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy)
    {
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }
    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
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

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    template <class TMatchFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey,
        TMatchFunctor& aMatchFunctor);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, GetAtImpl, ClearImpl, the table and the nested
// iterator; Rehash, SetAtImpl, KillTable and ConditionalRemoveImpl are declared only, where the game's copies are)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot()) ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            do { ++pCurr; } while (IsEmptySlot());
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    ~BSTScatterTableBase() { ClearImpl(true); }

    void Rehash();

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    void ClearImpl(bool abFreeMemory) { KillTable(NoOpFunctor, abFreeMemory); }

    unsigned int QSizeImpl() const { return uiSize - uiFree; }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue);

    // The game's conditional-remove member is protected (the map's decorated name carries IEAA); the lambda closures and
    // the placeholder target reach it as the game's own caller does.
    template <class TFunctor>
    void ConditionalRemoveImpl(const TFunctor& aFunctor);

private:
    template <class TFunctor>
    void KillTable(TFunctor& aKillFunctor, bool abFree);

protected:
    EntryType* pTable;

    // The game's caller of this protected member reaches it through its friendship; the placeholder target does the same.
    friend void BSTScatterTableBase_ConditionalRemoveImpl_CustomEventRelay(BSTScatterTableBase<TTraits>* apBase,
        const lambda_0fad5b1f487a3f6080fa9f9324ffcab6& aFunctor);
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt; Remove is declared only, where the
// game's copy is)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename TTraits::TableType::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(this->pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            this->Rehash();
        }
        return true;
    }

    bool Remove(const typename TTraits::KeyType& aKey);

    unsigned int QSize() const { return this->QSizeImpl(); }

    // The game's caller of the protected conditional-remove member reaches it through its friendship.
    friend class lambda_0fad5b1f487a3f6080fa9f9324ffcab6;
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

template <class T>
class BSScrapArray;

namespace GameScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (the base and the member; size 0x38)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName,
                const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apDestObj);
            void AddRelay(const BSFixedString& asEventName,
                const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apDestObj);
            void RelayEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventSource,
                const BSFixedString& asEventName, const BSScrapArray<BSScript::Variable>& aArgsA,
                BSScript::IVirtualMachine& arVM) const;

            // 8
            BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount>,
                BSTDefaultScatterTable> EventsMap;
        };
    }
}

// src: PDB 1.10.155 (the captures of <lambda_0fad5b1f487a3f6080fa9f9324ffcab6>)
class lambda_0fad5b1f487a3f6080fa9f9324ffcab6
{
public:
    void operator()(const BSTSmartPointer<GameScript::Internal::CustomEventRelay,
        BSTSmartPointerIntrusiveRefCount>& aspRelay) const
    {
        aspRelay->EventsMap.ConditionalRemoveImpl(lambda_285bdf1b3f721fb729a71508c0eda8dd(apEventTarget));
    }

    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventTarget;
};

// src: PC_PDB_2019 0x1413164b0 (the ConditionalRemoveImpl instance over the lambda; the PDB name is in the src tag above)
void BSTScatterTableBase_ConditionalRemoveImpl_CustomEventRelay(BSTScatterTableBase<RelayMapTraits>* apBase,
    const lambda_0fad5b1f487a3f6080fa9f9324ffcab6& aFunctor)
{
    typedef BSTScatterTableBase<RelayMapTraits> TableBase;
    TableBase::ConstIterator iter(apBase->pTable, apBase->uiSize);
    TableBase::ConstIterator iterEnd(apBase->pTable ? apBase->pTable + apBase->uiSize : 0,
        apBase->pTable ? apBase->pTable + apBase->uiSize : 0);
    while (iter != iterEnd)
    {
        TableBase::EntryType* pCurr = iter.pCurr;
        // The value is reached through one reference: with direct accesses the compiler drops the
        // null test on the entry below, which the game keeps.
        const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& rValue = pCurr->QValue();
        bool bRemove = rValue.pPtr == 0;
        if (!bRemove)
        {
            aFunctor(rValue);
            bRemove = rValue->EventsMap.QSize() == 0;
        }
        if (bRemove)
        {
            if (pCurr)
            {
                TableBase::EntryType* pNext = pCurr->pNext;
                // Inferred: the terminator is read through a reference taken here (register assignment depends on it).
                TableBase::EntryType*& rpTerminator = apBase->pTerminator;
                if (pCurr->pNext != 0)
                {
                    TableBase::EntryType* pFree;
                    if (pNext == rpTerminator)
                    {
                        const unsigned int auiHashValue = apBase->Hash(pCurr->QKey());
                        TableBase::EntryType* pEntry = apBase->HashToEntry(apBase->pTable, auiHashValue);
                        if (pEntry != pCurr)
                        {
                            while (pEntry->pNext != pCurr) pEntry = pEntry->pNext;
                            pEntry->pNext = rpTerminator;
                        }
                        pFree = pCurr;
                        ++iter.pCurr;
                    }
                    else
                    {
                        *pCurr = *pNext;
                        if (pNext < pCurr) ++iter.pCurr;
                        pFree = pNext;
                    }
                    pFree->pNext = 0;
                    pFree->~BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                        BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>,
                        BSTScatterTableDefaultKVStorage>();
                    ++apBase->uiFree;
                }
                while (iter.IsEmptySlot()) ++iter.pCurr;
            }
        }
        else
        {
            ++iter;
        }
    }
}
