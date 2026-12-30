#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1427953f0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// deadbeef (src: PDB 1.10.155), the function-local static of the events map kernel's QTerminatorAddr: its terminator entry; the shared map does not name it.
extern unsigned int BSTScatterTableKernel_deadbeef_TargetList;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60, 0x141b41fe0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(const char* apString);
    const char* QString() const;


    BSStringPool::Entry* pData;
};

// not in the PDB: an always-inlined free operator leaves no record; the game compares the entry pointers (measured; operator const char* DIFFERs at its game copy)
inline bool operator==(const BSFixedString& a, const BSFixedString& b) { return a.pData == b.pData; }

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


// src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
namespace BSCRC32
{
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

// src: PDB 1.10.155 (member, the default constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the dereference and the conversions)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apRhs) : pPtr(apRhs) { RefCountPolicy<T>::Acquire(apRhs); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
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
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct templates: the entry storages, the entry, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the stored value)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    const TStored& QKey() const { return Value; }
    const TStored& QValue() const { return Value; }

    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the key and value access and pNext)
template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : protected TKVStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TKVStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TKVStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits: the type names)
template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor, HashToIndex, GetAt and NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    // src: PDB 1.10.155 (static member NoOpFunctor with its parameters)
    static void NoOpFunctor(const KeyType& aKey, const ValueType& aValue);
    // NoOpFunctor of the registered-targets set (src: PDB 1.10.155): the shared map has no name at this address.
    static void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(const KeyType& aKey, const ValueType& aValue);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_TargetList))
    {
    }

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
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

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, GetAtImpl, SetAtImpl, ClearImpl, Rehash, KillTable and the destructor)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor functor;
        return SetAtImpl(aKey, aValue, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(KernelType::NoOpFunctor, abFreeMemory); }

    ~BSTScatterTableBase() { ClearImpl(true); }

private:
    void Rehash();

    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable over the scatter table)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                                       BSTScatterTableHeapAllocator, 8>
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return GetAtImpl(aKey, aValue); }
    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return SetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class Variable;
    class IVirtualMachine;
    class Object;
    class ObjectTypeInfo;
    class IStackCallbackFunctor;

    // src: PDB 1.10.155 (class TypeInfo and its nested enumeration RawType)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };
    };

    // src: PDB 1.10.155 (class IComplexType: base, virtual slot 1)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo: base, virtual slot 1, the name member at +0x10; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        BSFixedString sName;
        uint8_t unknown018[0x40];
    };

    // src: PDB 1.10.155 (class Variable: members; the size, 0x10)
    class Variable
    {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (class IStackCallbackFunctor: base, virtual slots 1 to 6; the size, 0x10)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        virtual void StartMultiDispatch() = 0;
        virtual void EndMultiDispatch() = 0;
        virtual void operator()(Variable) = 0;
        virtual bool CanSave() const;
    };

    // src: PDB 1.10.155 (class Object: members at their offsets, IncRef, DecRef and the destructor; the size, 0x30)
    class Object
    {
    public:
        ~Object();

        void IncRef();
        unsigned int DecRef();

        unsigned int bConstructed : 1;
        unsigned int bInitialized : 1;
        unsigned int bValid : 1;
        unsigned int uiRemainingPropsToInit : 29;
        uint8_t unknown004[0x4];
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        unsigned __int64 hHandle;
        unsigned int uiRefCountAndHandleLock;
        uint8_t unknown02c[0x4];
    };
}

template <class T>
class BSScrapArray;

template <class T>
class BSTThreadScrapFunction;

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSScript::Internal::EventRelay::RelayEvent.
// src: PDB 1.10.155 (the captured locals' and parameters' names)
class lambda_abf463d387a6ff67dfaaf71451f5c192
{
public:
    const BSTThreadScrapFunction<bool(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>& apFilter;
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& sprootType;
    BSScript::IVirtualMachine& arVM;
    unsigned __int64& aEventSource;
    const BSFixedString& aEventName;
    BSFixedString& fullEventName;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& spsourceObject;
    const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments;
    const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspTargetObj) const;
};

// The registered-targets set's NoOpFunctor has no shared-map name, so this instance's ClearImpl names its placeholder
// BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy (src: PDB 1.10.155).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSetKeyValuePolicy> >, 8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, abFreeMemory);
}

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef names are ours)
template <class T, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef T KeyType;
    typedef T ValueType;
    typedef BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> EntryType;
    typedef THashPolicy<T> HashPolicyType;
    typedef TAllocator<EntryType> AllocatorType;
    typedef BSTScatterTable<T, T, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases, the member template ForEach with its parameter)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::TableType TableType;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const;

    // BSTSetBase::ForEach over the closure above (src: PDB 1.10.155): the one instance this unit calls; the shared map has no name for it.
    void BSTSetBase_ForEach_lambda_abf463d3(const lambda_abf463d387a6ff67dfaaf71451f5c192& arFunctor) const;
};

// src: PDB 1.10.155 (class template BSTSet over its base)
template <class T, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<T, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

namespace BSScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (base, the nested target list, the constructor and the member; the size, 0x38)
        class EventRelay : public BSIntrusiveRefCounted
        {
        public:
            class TargetList : public BSIntrusiveRefCounted
            {
            public:
                BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> kTargets;
            };

            EventRelay() {}

            void RelayEvent(unsigned __int64 aEventSource, const BSFixedString& aEventName,
                            const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments, IVirtualMachine& arVM,
                            const BSTThreadScrapFunction<bool(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>& apFilter,
                            const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) const;

            BSTHashMap<BSFixedString, BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEvents;
        };
    }
}

// src: PC_PDB_2019 0x1427953f0
void BSScript::Internal::EventRelay::RelayEvent(unsigned __int64 aEventSource, const BSFixedString& aEventName,
                                                const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                                                IVirtualMachine& arVM,
                                                const BSTThreadScrapFunction<bool(BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>& apFilter,
                                                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) const
{
    if (aspCallback.GetPtr())
        aspCallback->StartMultiDispatch();

    BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> spTargetList;
    if (kEvents.GetAt(aEventName, spTargetList) && spTargetList.GetPtr())
    {
        BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> sprootType;
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spsourceObject;
        BSFixedString fullEventName;

        const lambda_abf463d387a6ff67dfaaf71451f5c192 visit = { apFilter, sprootType, arVM, aEventSource, aEventName, fullEventName, spsourceObject, aArguments, aspCallback };
        spTargetList->kTargets.BSTSetBase_ForEach_lambda_abf463d3(visit);
    }

    if (aspCallback.GetPtr())
        aspCallback->EndMultiDispatch();
}
