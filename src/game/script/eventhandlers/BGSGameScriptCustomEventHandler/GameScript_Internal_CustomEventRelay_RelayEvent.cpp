#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PC_PDB_2019 0x141313f40 (GameScript::Internal::CustomEventRelay::RelayEvent; the name, the parameters and the
// locals)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// BSFixedString stands in as a private copy of the shared header's class: this row needs its constructor and
// destructor, which the shared header does not declare yet (Q5 debt).
// src: PDB 1.10.155 (class BSFixedString: the member, the constructor and the destructor)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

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
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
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
    BSTSmartPointer(const BSTSmartPointer& aRhs)
    {
        pPtr = aRhs.pPtr;
        if (aRhs.pPtr)
            aRhs.pPtr->IncRef();
    }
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
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace BSScript
{
    class ObjectTypeInfo;

    // src: PDB 1.10.155 (class Object: the members and operator delete, with the body of the game's own copy; IncRef, DecRef and
    // the destructor are declared only, where the game's copies are)
    class Object
    {
    public:
        static void operator delete(void* apMem)
        {
            if (apMem)
                MemoryManager::Instance().Deallocate(apMem, false);
        }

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

    // src: PDB 1.10.155 (class IComplexType: the base, the virtual destructor and the reference count; the other
    // virtuals are declared only, where the game's copies are)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual unsigned int GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo: the base; its members are untouched by this function)
    class ObjectTypeInfo : public IComplexType
    {
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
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

namespace
{
    class CustomEventTargets;
}

// The traits of the set of registered event targets (CustomEventTargets::TargetsSet).
typedef BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,
        BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
        BSTSetKeyValuePolicy> >, 8> TargetSetTraits;

// The traits of the event name map (CustomEventRelay::EventsMap).
typedef BSTScatterTableTraits<BSFixedString, BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<CustomEventTargets,
    BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> EventMapTraits;

namespace BSScript
{
    class IVirtualMachine;
    struct Variable;
}

template <class T>
class BSScrapArray;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// The lambda of GameScript::Internal::CustomEventRelay::RelayEvent, written out as the closure the compiler generates
// (its captures and its call operator), because the checker binds only placeholders. Its call operator is declared
// only: it runs inside the ForEach instance the set walk calls.
// src: PDB 1.10.155 (the captures of RelayEvent::__l24::<lambda_b16fa4520795ed57f0ded420c2daaa9d>)
struct RelayEventVisit
{
    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventTarget) const;

    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& prootType;
    const BSFixedString& asEventName;
    BSFixedString& sfullEventName;
    BSScript::IVirtualMachine& arVM;
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventSource;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& pcastedEventSource;
    const BSScrapArray<BSScript::Variable>& aArgsA;
};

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

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the registered-targets set; no map name)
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

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, GetAtImpl, ClearImpl and the table; Rehash,
// SetAtImpl and KillTable are declared only, where the game's copies are)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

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

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue);

private:
    template <class TFunctor>
    void KillTable(TFunctor& aKillFunctor, bool abFree);

protected:
    EntryType* pTable;
};

// The registered-targets set's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder
// BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount> >, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,
    BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSetKeyValuePolicy> >, 8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, abFreeMemory);
}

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
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef names are ours)
template <class T, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef T ValueType;
    typedef THashPolicy<T> HashPolicyType;
    typedef BSTScatterTable<T, T, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and QSize; ForEach is a member template whose instance over
// the relay event lambda has no map name, so it is reached through the non-template overload BSTSetBase_ForEach_lambda_b16fa452, the PDB
// name in the tagged comment)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    // src: PDB 1.10.155 0x141316a40 (BSTSetBase<...>::ForEach<<lambda_b16fa4520795ed57f0ded420c2daaa9d>>; the instance
    // has no shared-map name, so it is reached through the non-template overload BSTSetBase_ForEach_lambda_b16fa452)
    void BSTSetBase_ForEach_lambda_b16fa452(const RelayEventVisit& aFunctor);

    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class T, template <class> class THashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<T, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace
{
    // src: PDB 1.10.155 (class CustomEventTargets: the base and the member set; the constructors are compiler-generated)
    class CustomEventTargets : public BSIntrusiveRefCounted
    {
    public:
        // 8
        BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy>
            TargetsSet;
    };
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x141313f40 (the class of the target); src: PDB 1.10.155 (the base and the member; size 0x38)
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

// src: PC_PDB_2019 0x141313f40 (GameScript::Internal::CustomEventRelay::RelayEvent)
void GameScript::Internal::CustomEventRelay::RelayEvent(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apEventSource,
    const BSFixedString& asEventName, const BSScrapArray<BSScript::Variable>& aArgsA,
    BSScript::IVirtualMachine& arVM) const
{
    BSTSmartPointer<CustomEventTargets, BSTSmartPointerIntrusiveRefCount> spTargets;
    if (EventsMap.GetAt(asEventName, spTargets) && spTargets.pPtr)
    {
        BSFixedString sfullEventName;
        BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> prootType;
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pcastedEventSource(apEventSource);
        const RelayEventVisit visit = { prootType, asEventName, sfullEventName, arVM, apEventSource,
            pcastedEventSource, aArgsA };
        spTargets->TargetsSet.BSTSetBase_ForEach_lambda_b16fa452(visit);
    }
}
