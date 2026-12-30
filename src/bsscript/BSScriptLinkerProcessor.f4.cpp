// Functions of bsscript/BSScriptLinkerProcessor in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x1427993c0  bsscript/BSScriptLinkerProcessor.cpp:737
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_LinkerProcessor_ConvertVariableType {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1427993c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, enumeration, enumerator and layout of the stand-in types; untouched
// ranges are gaps named by their offset; the typedef names in the scatter traits and the parameter names of
// BSTArray::Add and of the free operator== are ours)

namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy; the
// parameter names are ours
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern BSFixedString sNoneTypeC_BSScriptLinkerProcessor;   // sNoneTypeC
extern BSFixedString sStringTypeC_BSScriptLinkerProcessor;   // sStringTypeC
extern BSFixedString sIntTypeC_BSScriptLinkerProcessor;   // sIntTypeC
extern BSFixedString sFloatTypeC_BSScriptLinkerProcessor;   // sFloatTypeC
extern BSFixedString sBoolTypeC_BSScriptLinkerProcessor;   // sBoolTypeC
extern BSFixedString sVarTypeC_BSScriptLinkerProcessor;   // sVarTypeC

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, its member, the default constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameters)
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

// src: PDB 1.10.155 (class template BSTSmartPointer, its member, the constructors, the destructor, both assignments
// and the conversion to bool)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { RefCountPolicy<T>::Acquire(arPtr.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        if (arPtr.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            T* pNewPtr = arPtr.pPtr;
            RefCountPolicy<T>::Acquire(pNewPtr);
            pPtr = pNewPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor, HashToIndex,
// GetAt and QTerminatorAddr; the nested functor is the one the kernel's SetAt template is instantiated over)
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

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) {}

    static EntryType* QTerminatorAddr()
    {
        extern EntryType BSTScatterTableKernel_deadbeef_BSFixedString_uint;
        return &BSTScatterTableKernel_deadbeef_BSFixedString_uint;
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[HashToIndex(auiHashValue)];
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

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TPreviousValueFunctor& aPreviousValueFunctor);

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PC_PDB_2019 0x142768e00, 0x1427aaa10 (Rehash); src: PDB 1.10.155 (class template BSTScatterTableBase: the
// bases, the constructor, GetAtImpl, SetAtImpl and the table member)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        typename KernelType::NoOpPreviousValueFunctor noOp;
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, noOp))
            Rehash();
        return true;
    }

private:
    void Rehash();

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
                                       THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: the base)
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

    bool GetAt(const KeyType& aKey, ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor and Add; the
// parameter name of Add is ours)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}

    unsigned int Add(const T& arItem);
};

// src: PDB 1.10.155 (class template BSScrapArray: the base and the constructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

namespace BSScript
{
    class ErrorLogger;
    class ILoader;
    class ITypeLinkedCallback;
    class IVirtualMachine;
    class ObjectTypeInfo;
    class PropertyGroupInfo;

    // src: PDB 1.10.155 (class TypeInfo, the union and the enumerators)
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

        TypeInfo(RawType aeRawType)
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = aeRawType;
        }
        TypeInfo(ObjectTypeInfo* apObjTypeInfo, bool abIsArray);
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjTypeInfo, bool abIsArray);
        TypeInfo(class StructTypeInfo* apStructTypeInfo, bool abIsArray);
        TypeInfo(const BSTSmartPointer<class StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arStructTypeInfo, bool abIsArray);

        union
        {
            RawType eRawType;
            class IComplexType* pComplexTypeInfo;
        } uData;

        static const unsigned __int64 uiComplexTypeIsArrayFlagC;
    };

    // src: PDB 1.10.155 (class IComplexType, its base and virtual functions; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class IObjectProcessor and its virtual functions; the size, 0x8)
    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
        virtual IObjectProcessor* Clone() const = 0;
        virtual void SetLoader(ILoader* apLoader) = 0;
        virtual bool Process(const BSFixedString& arName) = 0;
    };

    class LinkerProcessor;

    // src: PDB 1.10.155 (class ObjectTypeInfo, its base, members and the nested enumeration; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
        friend class LinkerProcessor;

    public:
        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        bool QValid() const { return eLinkedValid != LINKED_INVALID; }

    private:
        ObjectTypeInfo(const BSFixedString& arName);

    public:
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };

    // src: PDB 1.10.155 (class StructTypeInfo, its base, members and the nested enumeration; the size, 0x70)
    class StructTypeInfo : public IComplexType
    {
        friend class LinkerProcessor;

    public:
        struct StructVar;

        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        virtual ~StructTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        bool QValid() const { return eLinkedValid != LINKED_INVALID; }

    private:
        StructTypeInfo(const BSFixedString& asName,
                       const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apContainingObjType);

    public:
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };

    // src: PC_PDB_2019 0x142710a60, 0x142710b20 (parameter names in the free functions' declarations)
    bool StringIsArrayType(const char* asType, BSFixedString& asElementType);
    bool StringIsStructType(const char* asType, BSFixedString& arsClassName);

    // src: PDB 1.10.155 (class LinkerProcessor, its base, members and virtual functions; the size, 0xa0)
    class LinkerProcessor : public IObjectProcessor
    {
    public:
        virtual ~LinkerProcessor();
        virtual IObjectProcessor* Clone() const;
        virtual void SetLoader(ILoader* apLoader);
        virtual bool Process(const BSFixedString& arName);

        bool ConvertVariableType(const BSFixedString& asType, TypeInfo& arType);

    private:
        IVirtualMachine* pVM;
        ErrorLogger& rErrorHandler;
        ILoader* pLoader;
        ITypeLinkedCallback* pTypeLinkedCallback;
        bool bForceReload;
        BSScrapArray<BSFixedString> LoadedParentsA;
        BSScrapArray<BSFixedString> ObjectsToTypecheckA;
        BSScrapArray<BSFixedString> ProcessQueueA;
        BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& rClassMap;
        BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& rStructMap;
    };
}

// src: PC_PDB_2019 0x1427a6660 (the constructor and its parameters)
BSScript::StructTypeInfo::StructTypeInfo(const BSFixedString& asName,
                                         const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apContainingObjType)
    : sName(asName), pContainingObjTypeInfo(apContainingObjType), eLinkedValid(NOT_LINKED)
{
}

// src: PC_PDB_2019 0x1427993c0
bool BSScript::LinkerProcessor::ConvertVariableType(const BSFixedString& asType, TypeInfo& arType)
{
    bool bResult = true;

    BSFixedString selementTypeName(asType);
    bool bIsArrayType = StringIsArrayType(asType.QString(), selementTypeName);

    if (selementTypeName == sNoneTypeC_BSScriptLinkerProcessor)
        arType = TypeInfo(TypeInfo::NONE);
    else if (selementTypeName == sStringTypeC_BSScriptLinkerProcessor)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_STRING : TypeInfo::STRING);
    else if (selementTypeName == sIntTypeC_BSScriptLinkerProcessor)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_INT : TypeInfo::INT);
    else if (selementTypeName == sFloatTypeC_BSScriptLinkerProcessor)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_FLOAT : TypeInfo::FLOAT);
    else if (selementTypeName == sBoolTypeC_BSScriptLinkerProcessor)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_BOOL : TypeInfo::BOOL);
    else if (selementTypeName == sVarTypeC_BSScriptLinkerProcessor)
        arType = TypeInfo(bIsArrayType ? TypeInfo::ARRAY_VAR : TypeInfo::VAR);
    else
    {
        BSFixedString sobjTypeName(selementTypeName);
        bool bIsStructType = StringIsStructType(asType.QString(), sobjTypeName);

        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
        BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> pstructType;

        rClassMap.GetAt(sobjTypeName, pobjType);
        if (!pobjType)
        {
            pobjType = new ObjectTypeInfo(sobjTypeName);
            rClassMap.SetAt(sobjTypeName, pobjType);
            ProcessQueueA.Add(sobjTypeName);

            if (bIsStructType)
            {
                pstructType = new StructTypeInfo(selementTypeName, pobjType);
                rStructMap.SetAt(selementTypeName, pstructType);
            }
        }
        else if (bIsStructType)
        {
            rStructMap.GetAt(selementTypeName, pstructType);
            if (!pstructType)
            {
                if (pobjType->eLinkedValid == ObjectTypeInfo::LINKED_INVALID || pobjType->eLinkedValid == ObjectTypeInfo::LINKED_VALID)
                    bResult = false;
                else
                {
                    pstructType = new StructTypeInfo(selementTypeName, pobjType);
                    rStructMap.SetAt(selementTypeName, pstructType);
                }
            }
            else if (!pstructType->QValid())
                bResult = false;
        }
        else if (!pobjType->QValid())
            bResult = false;

        if (bResult)
        {
            if (bIsStructType)
                arType = TypeInfo(pstructType, bIsArrayType);
            else
                arType = TypeInfo(pobjType, bIsArrayType);
        }
        else
            arType = TypeInfo(TypeInfo::NONE);
    }

    return bResult;
}
}   // namespace ns_BSScript_LinkerProcessor_ConvertVariableType
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14279a8d0  bsscript/BSScriptLinkerProcessor.cpp:352
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_LinkerProcessor_ConvertObjectVariables {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}


namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    explicit BSTArray(uint32_t aInitialSize) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor, aInitialSize, sizeof(T));
    }

    ~BSTArray() {
        T* buffer = static_cast<T*>(Allocator::QBuffer());
        if (buffer) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                buffer[i].~T();
            }
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t aIndex) {
        return static_cast<T*>(Allocator::QBuffer())[aIndex];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t aInitialSize) : BSTArray<T, BSScrapArrayAllocator>(aInitialSize) {}
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static uint32_t Hash(const Key& arKey);
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static uint32_t Hash(const BSFixedString& arKey) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return crc;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t InitialSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef Storage storage_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {};

    template <class PrevFunctor>
    bool SetAt(typename Traits::entry_type* apEntries, uint32_t aHash, const typename Traits::key_type& arKey,
               const typename Traits::value_type& arValue, PrevFunctor& arPrevFunctor);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;

    struct const_iterator {
        const entry_type* cur;
        const entry_type* end;

        const_iterator(const entry_type* apCur, const entry_type* apEnd) : cur(apCur), end(apEnd) {}

        const_iterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return cur != arOther.cur;
        }
    };

    const_iterator begin() const {
        const_iterator it(0, 0);
        if (pEntries) {
            it.cur = pEntries;
            it.end = pEntries + uiSize;
            while (pEntries && it.cur < it.end && !it.cur->next) {
                ++it.cur;
            }
        }
        return it;
    }

    const_iterator end() const {
        const entry_type* endPtr = pEntries ? pEntries + uiSize : 0;
        return const_iterator(endPtr, endPtr);
    }

    uint32_t size() const {
        return uiSize - uiFreeCount;
    }

    void Reserve(uint32_t aCount) {
        ReserveImpl(aCount);
    }

    bool SetAt(const key_type& arKey, const value_type& arValue) {
        return SetAtImpl(arKey, arValue);
    }

    template <class Functor>
    void ForEach(const Functor& arFunctor) const {
        const_iterator it = begin();
        const_iterator endIt = end();
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != endIt && result == BSContainer::Continue) {
            result = arFunctor(it.cur->key, it.cur->value);
            ++it;
        }
    }

protected:
    void ReserveImpl(uint32_t aCount);

    bool SetAtImpl(const key_type& arKey, const value_type& arValue) {
        uint32_t hash = hash_policy::Hash(arKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor prev;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, hash, arKey, arValue, prev)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

    uint32_t uiPadding00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
    allocator_type m_allocator;
    entry_type* pEntries;
};

template <class Key, class Value>
class BSTScrapHashMap {
public:
    typedef BSTScatterTableTraits<
        Key,
        Value,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
        8> traits_type;

    uint32_t size() const {
        return m_table.size();
    }

    void Reserve(uint32_t aCount) {
        m_table.Reserve(aCount);
    }

    bool SetAt(const Key& arKey, const Value& arValue) {
        return m_table.SetAt(arKey, arValue);
    }

    template <class Functor>
    void ForEach(const Functor& arFunctor) const {
        m_table.ForEach(arFunctor);
    }

private:
    uint64_t uiReserved00;
    BSTScatterTableBase<traits_type> m_table;
};

struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap;

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

namespace BSScript {
    class IVirtualMachine;
    class ErrorLogger;
    class ILoader;
    class ITypeLinkedCallback;
    class IFunction;
    class PropertyGroupInfo;
    class StructTypeInfo;

    class TypeInfo {
    public:
        uint64_t data;
    };

    class Variable {
    public:
        uint64_t raw[2];
    };

    class PropertyTypeInfo;

    class ObjectTypeInfo {
    public:
        uint32_t GetVariableCount() const;
        void GetVariableHash(BSTScrapHashMap<BSFixedString, uint32_t>& arHash, bool abIncludeParents) const;
    };

    namespace ByteCode {
        struct Argument {
            uint64_t raw[2];
        };
    }

    namespace UnlinkedTypes {
        struct Property;
        struct Function;
        struct ObjStruct;

        struct DebugInfo {
            uint64_t raw[13];
        };

        struct ObjVariable {
            uint64_t raw[2];
        };

        struct Object {
            BSFixedString sSourceFilename;
            __int64 CompilationTime;
            BSFixedString sUsername;
            BSFixedString sComputerName;
            bool bHasDebugInfo;
            DebugInfo ObjDebugInfo;
            BSTScrapHashMap<BSFixedString, unsigned char> UserFlagInfo;
            BSFixedString sName;
            BSFixedString sParentClass;
            BSFixedString sDocString;
            bool bConst;
            unsigned int uiUserFlags;
            BSTScrapHashMap<BSFixedString, ObjVariable> Variables;
            BSTScrapHashMap<BSFixedString, Property*> Properties;
            BSTScrapHashMap<BSFixedString, Function*> StaticFunctions;
            BSTScrapHashMap<BSFixedString, ObjStruct*> ChildStructs;
            BSTScrapHashMap<BSFixedString, Function*> EmptyState;
            BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, Function*>*> States;
            unsigned int uiTotalStateFunctions;
            BSTScrapHashMap<BSFixedString, ByteCode::Argument> InitialValues;
            BSFixedString sAutoState;
        };
    }

    namespace Internal {
        struct LinkedType {
            BSFixedString sName;
            BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
            BSTScrapHashMap<BSFixedString, unsigned char> UserFlagCrossRef;
            BSFixedString sDocString;
            BSTScrapHashMap<BSFixedString, TypeInfo> VariablesTypes;
            BSTScrapHashMap<BSFixedString, unsigned int> VariablesFlags;
            BSTScrapHashMap<BSFixedString, bool> VariableConst;
            BSTScrapHashMap<BSFixedString, unsigned int> VariableOrder;
            BSTScrapHashMap<BSFixedString, PropertyTypeInfo> Properties;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> > StaticFunctions;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> > EmptyState;
            BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> >*> States;
            BSScrapArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount> > PropertyGroupsA;
            BSFixedString sInitialState;
            BSTScrapHashMap<BSFixedString, Variable> InitialValues;
            unsigned int uiUserFlags;
            bool bValid;
            bool bConst;
        };
    }

    class IObjectProcessor {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor : public IObjectProcessor {
    public:
        IVirtualMachine* pVM;
        ErrorLogger& rErrorHandler;
        ILoader* pLoader;
        ITypeLinkedCallback* pTypeLinkedCallback;
        bool bForceReload;
        BSScrapArray<BSFixedString> LoadedParentsA;
        BSScrapArray<BSFixedString> ObjectsToTypecheckA;
        BSScrapArray<BSFixedString> ProcessQueueA;
        BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& rClassMap;
        BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& rStructMap;

    protected:
        bool ConvertObjectVariables(UnlinkedTypes::Object const& aUnlinkedClass, Internal::LinkedType& arLinkerOutput);
    };
}

uint32_t ArrayPartitionRecursive_lambda_02c80cdd(BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const void* apCompare, uint32_t auiLow, uint32_t auiHigh);
void ArrayQuickSortRecursive_lambda_02c80cdd(BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const void* apCompare, uint32_t auiLow, uint32_t auiHigh);

template <class T, class Functor, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Functor& arCompare) {
    if (arArray.size > 1) {
        uint32_t uiLow = 0;
        uint32_t uiHigh = arArray.size - 1;
        if (uiLow < uiHigh) {
            uint32_t uiPivot = ArrayPartitionRecursive_lambda_02c80cdd(arArray, &arCompare, uiLow, uiHigh);
            if (uiPivot > 0) {
                ArrayQuickSortRecursive_lambda_02c80cdd(arArray, &arCompare, uiLow, uiPivot - 1);
            }
            if (uiPivot < arArray.size - 1) {
                ArrayQuickSortRecursive_lambda_02c80cdd(arArray, &arCompare, uiPivot + 1, uiHigh);
            }
        }
    }
}

struct ConvertObjectVarFunctor {
    const BSScript::UnlinkedTypes::Object* unlinkedClass;
    bool* varsValid;
    BSScript::LinkerProcessor* processor;
    BSScript::Internal::LinkedType* linkerOutput;
    BSScrapArray<BSFixedString>* variableOrder;

    BSContainer::ForEachResult operator()(const BSFixedString& arName, const BSScript::UnlinkedTypes::ObjVariable& arVar) const {
        return BSScriptLinkerProcessor_lambda_ee10085e_operator_call(arName, arVar);
    }

    BSContainer::ForEachResult BSScriptLinkerProcessor_lambda_ee10085e_operator_call(const BSFixedString& arName, const BSScript::UnlinkedTypes::ObjVariable& arVar) const;
};

// src: PC_PDB_2019 0x14279a8d0
bool BSScript::LinkerProcessor::ConvertObjectVariables(BSScript::UnlinkedTypes::Object const& aUnlinkedClass, BSScript::Internal::LinkedType& arLinkerOutput) {
    arLinkerOutput.VariablesTypes.Reserve(aUnlinkedClass.Variables.size());
    arLinkerOutput.VariablesFlags.Reserve(aUnlinkedClass.Variables.size());
    arLinkerOutput.InitialValues.Reserve(aUnlinkedClass.InitialValues.size());

    BSScrapArray<BSFixedString> variableOrderA(aUnlinkedClass.Variables.size());

    bool bvarsValid = true;
    ConvertObjectVarFunctor varFunctor;
    varFunctor.unlinkedClass = &aUnlinkedClass;
    varFunctor.varsValid = &bvarsValid;
    varFunctor.processor = this;
    varFunctor.linkerOutput = &arLinkerOutput;
    varFunctor.variableOrder = &variableOrderA;
    aUnlinkedClass.Variables.ForEach(varFunctor);

    ObjectTypeInfo* pParentTypeInfo = arLinkerOutput.pParentTypeInfo;
    uint32_t uiParentVarCount = pParentTypeInfo ? pParentTypeInfo->GetVariableCount() : 0;
    arLinkerOutput.VariableOrder.Reserve(uiParentVarCount + aUnlinkedClass.Variables.size());
    if (pParentTypeInfo) {
        pParentTypeInfo->GetVariableHash(arLinkerOutput.VariableOrder, true);
    }

    ArrayQuickSort(variableOrderA, [](const BSFixedString&, const BSFixedString&) -> bool { return false; });

    for (uint32_t i = 0; i < variableOrderA.size; ++i) {
        arLinkerOutput.VariableOrder.SetAt(variableOrderA[i], i + uiParentVarCount);
    }

    return bvarsValid;
}
}   // namespace ns_BSScript_LinkerProcessor_ConvertObjectVariables
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14279bcd0  bsscript/BSScriptLinkerProcessor.cpp:1171
namespace ns_BSScript_LinkerProcessor_TypeCheckParents {
extern const BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor; // sEmptyStateNameC

namespace BSScript {
class ObjectTypeInfo;
class LinkerProcessor;
struct ParentFunctionCheck;

class ParentTypeRef {
public:
    ParentTypeRef(const ParentTypeRef& other);
    ~ParentTypeRef();
    ObjectTypeInfo* get() const { return ptr; }

private:
    ObjectTypeInfo* ptr;
};

class ObjectTypeInfo {
public:
    enum ParentTraversalOrder { ThisTypeOnly = 2 };
    virtual ~ObjectTypeInfo();
    // ForEachStateFunction specialized for the parent-check visitor.
    int ForEachStateFunction(const BSFixedString&, ParentFunctionCheck&, ParentTraversalOrder) const;

    long refCount;
    BSFixedString sName;
    ParentTypeRef pParentTypeInfo;
};

inline ParentTypeRef::ParentTypeRef(const ParentTypeRef& other) : ptr(0)
{
    if (ObjectTypeInfo* parent = other.get()) {
        _InterlockedIncrement(&parent->refCount);
        ptr = parent;
    }
}

inline ParentTypeRef::~ParentTypeRef()
{
    ObjectTypeInfo* parent = ptr;
    if (parent && !_InterlockedDecrement(&parent->refCount))
        delete parent;
}

class LinkerProcessor {
protected:
    bool TypeCheckParents(const ObjectTypeInfo& aObjectType);
};

struct ParentFunctionCheck {
    LinkerProcessor* processor;
    ParentTypeRef& parent;
    const ObjectTypeInfo& child;
    bool& success;
};
}

// src: PC_PDB_2019 0x14279bcd0
bool BSScript::LinkerProcessor::TypeCheckParents(const ObjectTypeInfo& aObjectType)
{
    bool bsuccess = true;
    ParentTypeRef pparent(aObjectType.pParentTypeInfo);
    if (pparent.get()) {
        ParentFunctionCheck check = { this, pparent, aObjectType, bsuccess };
        aObjectType.ForEachStateFunction(sEmptyStateNameC_BSScriptLinkerProcessor, check, ObjectTypeInfo::ThisTypeOnly);
    }
    return bsuccess;
}
}   // namespace ns_BSScript_LinkerProcessor_TypeCheckParents

// @f4 0x14279bdb0  bsscript/BSScriptLinkerProcessor.cpp:1240
namespace ns_BSScript_LinkerProcessor_InheritedFunctionMatch {
extern "C" const BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor;

struct BSIntrusiveRefCounted
{
    volatile long m_uiRefCount;

    void IncRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    long DecRef()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <typename T>
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRef();
        }
    }

    template <typename T>
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
        {
            delete apObject;
        }
    }
};

template <typename T, typename RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject;

    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(T* apObject) : m_pObject(apObject)
    {
        RefCount::Acquire(m_pObject);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        RefCount::Acquire(m_pObject);
    }
    ~BSTSmartPointer()
    {
        RefCount::Release(m_pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = arOther.m_pObject;
            RefCount::Acquire(m_pObject);
            RefCount::Release(pOld);
        }
        return *this;
    }

    T& operator*() const { return *m_pObject; }
    operator bool() const { return m_pObject != 0; }
};

namespace BSScript
{
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
    };

    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        bool GetStateFunction(
            const BSFixedString& arStateName,
            const BSFixedString& arFuncName,
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& arOutFunc,
            bool abCheckEmptyState) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
    };

    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor : public IObjectProcessor
    {
    protected:
        bool InheritedFunctionMatch(
            const IFunction& aFunc,
            const ObjectTypeInfo& aObjectTypeInfo,
            bool abMustExist);

        bool FunctionSignaturesMatch(
            const IFunction& aFunc1,
            const IFunction& aFunc2);
    };
}

// src: PC_PDB_2019 0x14279bdb0
bool BSScript::LinkerProcessor::InheritedFunctionMatch(
    const IFunction& aFunc,
    const ObjectTypeInfo& aObjectTypeInfo,
    bool abMustExist)
{
    bool bFound = false;
    bool bMatch = false;

    BSTSmartPointer<IFunction> potherFunc;
    BSTSmartPointer<ObjectTypeInfo> pParent;
    if (aObjectTypeInfo.GetStateFunction(sEmptyStateNameC_BSScriptLinkerProcessor, aFunc.GetName(), potherFunc, true))
    {
        bFound = true;
        bMatch = potherFunc && FunctionSignaturesMatch(aFunc, *potherFunc);
    }

    pParent = aObjectTypeInfo.pParentTypeInfo;
    if (!bFound && pParent)
    {
        bFound = bMatch = InheritedFunctionMatch(aFunc, *pParent, abMustExist);
    }

    if (abMustExist)
    {
        return bFound && bMatch;
    }

    return bFound ? bMatch : true;
}
}   // namespace ns_BSScript_LinkerProcessor_InheritedFunctionMatch

// @f4 0x14279bee0  bsscript/BSScriptLinkerProcessor.cpp:1269
namespace ns_BSScript_LinkerProcessor_FunctionSignaturesMatch {
struct String;

class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct Ident
{
    uint64_t value;
};

union Slot
{
    uint64_t all;
    uint32_t low;
};

struct IFunction
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Ident* unk20(void* out) = 0;
    virtual uint32_t unk28() = 0;
    virtual void unk30(uint32_t index, BSFixedString* key, uint32_t* out) = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual bool unk48() = 0;
};

extern "C" void BSFixedString_ctor(String*);

bool BSScript_LinkerProcessor_FunctionSignaturesMatch(void* unused, IFunction* first, IFunction* second)
{
    Slot slotFirst;
    Slot slotSecond;
    Ident* identSecond = second->unk20(&slotFirst);
    Ident* identFirst = first->unk20(&slotSecond);

    bool same = (identSecond->value == identFirst->value)
             && (first->unk48() == second->unk48())
             && (first->unk28() == second->unk28());

    for (uint32_t index = 0; same && index < first->unk28(); ++index)
    {
        BSFixedString sname;
        BSFixedString_ctor(reinterpret_cast<String*>(&sname));

        slotFirst.all = 0;
        slotSecond.all = 0;
        slotFirst.low = 0;
        slotSecond.low = 0;

        first->unk30(index, &sname, &slotFirst.low);
        second->unk30(index, &sname, &slotSecond.low);

        same = (slotSecond.all == slotFirst.all);
    }

    return same;
}
}   // namespace ns_BSScript_LinkerProcessor_FunctionSignaturesMatch

// @f4 0x14279d610  bsscript/BSScriptLinkerProcessor.cpp:520
namespace ns_BSScriptLinkerProcessor_lambda_61338f74_operator_call {
// <lambda_61338f74f586bda617c214665a009445>::operator() in BSScript::LinkerProcessor (BSScriptLinkerProcessor.cpp):
// the per-function callback while linking an object's functions. Converts the unlinked function (empty state); on
// failure posts an error naming the function and object (kError) and clears the shared result flag; when the
// result is still good and a function was built, inserts it into the type's function map (hash, SetAt, rehash and
// retry until it fits). Always continues the walk.
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable as the vptr (user OK 2026-12-03).
// The lambda itself is written as a closure struct with a FUN_ placeholder member for the same reason.

namespace BSStringPool {
class Entry;
}


namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    operator bool() const { return ptr != 0; }
private:
    T* ptr;
};

template <class Key, class T>
class BSTScrapHashMap;

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity);

private:
    void PostCachedError(const class ICachedErrorMessage& arError, Severity aeSeverity);
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

template <class T>
inline void ErrorLogger::PostError(const T& arFunctor, Severity aeSeverity) {
    PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
}

class IFunction {
public:
    virtual ~IFunction();
    volatile long uiRefCount;   // 08
};

namespace UnlinkedTypes {
struct Object;
class Function;
}

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct ConvertFunctionClosure;
protected:
    bool ConvertFunction(const UnlinkedTypes::Object& arObject, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName,
                         const BSFixedString& arStateName, const BSTScrapHashMap<BSFixedString, unsigned int>* apPropertyMap,
                         BSTSmartPointer<IFunction>& arConvertedFunction);

    void* pVM;                     // 08
    ErrorLogger& rErrorHandler;    // 10
};

// BSTScatterTableKernel<...BSFixedString -> BSTSmartPointer<IFunction>...> stand-in: the SetAt/Rehash instantiations
// bind as placeholders.
struct FunctionMapEntry;
struct NoOpPreviousValueFunctor {};
class LocalFunctionMap {
public:
    bool BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2(FunctionMapEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey,
                       const BSTSmartPointer<IFunction>& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAt
    void BSTScatterTableBase_Rehash_BSScript_IFunction();   // Rehash

    static unsigned int CalculateHash(const BSFixedString& arKey) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }

    void Insert(const BSFixedString& arKey, const BSTSmartPointer<IFunction>& arValue) {
        const unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSScriptLinkerProcessor_2(pEntries, uiHash, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash_BSScript_IFunction();
    }

    char pad00[0x20];
    FunctionMapEntry* pEntries;   // 20
};

class ObjectTypeInfo {
public:
    char pad00[0x140];
    LocalFunctionMap FunctionMap;   // 140
};
}

extern BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor;   // sEmptyStateNameC
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable[];   // vtable of CachedErrorMessageImpl<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>

namespace BSScript {
// the error lambda's closure: [&arFunctionName, &arObject]
struct ConvertFunctionErrorClosure {
    ConvertFunctionErrorClosure(const BSFixedString& arName, const UnlinkedTypes::Object& arObj) : arFunctionName(arName), arObject(arObj) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_1b434c7e_vftable; }

    const BSFixedString& arFunctionName;
    const UnlinkedTypes::Object& arObject;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

// the per-function lambda's closure: [this, &arObject, &bResult, &arTypeInfo]
struct ConvertFunctionClosure {
    LinkerProcessor* pThis;
    const UnlinkedTypes::Object& arObject;
    bool& bResult;
    ObjectTypeInfo& arTypeInfo;

    ForEachResult BSScriptLinkerProcessor_lambda_61338f74_operator_call(const BSFixedString& arFunctionName, UnlinkedTypes::Function& arFunction) const;
};
}

// src: PC_PDB_2019 0x14279d610
BSScript::ForEachResult BSScript::ConvertFunctionClosure::BSScriptLinkerProcessor_lambda_61338f74_operator_call(const BSFixedString& asName, UnlinkedTypes::Function& apUnlinkedFunc) const {
    BSTSmartPointer<IFunction> pfunc;
    if (!pThis->ConvertFunction(arObject, apUnlinkedFunc, asName, sEmptyStateNameC_BSScriptLinkerProcessor, 0, pfunc)) {
        pThis->rErrorHandler.PostError(ConvertFunctionErrorClosure(asName, arObject), ErrorLogger::kError);
        bResult = false;
    }
    if (bResult && pfunc)
        arTypeInfo.FunctionMap.Insert(asName, pfunc);
    return kContinue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_61338f74_operator_call

// @f4 0x14279dc20  bsscript/BSScriptLinkerProcessor.cpp:651
namespace ns_BSScriptLinkerProcessor_lambda_d986a7f5_operator_call {
// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

public:
    static MemoryManager& Get();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* allocation, bool aligned);
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Get() // src: reasoned from lazy initialization
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager&>(MemoryManager_Instance_cbuffer);
}

bool BSTArrayBase_SetAllocSize(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

namespace BSScript {

// src: reasoned from allocation and insertion
template <class T, class Allocator>
struct PropertyArray {
    Allocator allocator;
    BSTArrayBase header;

    const T* end() const
    {
        return header.size ? static_cast<const T*>(allocator.data) + header.size : nullptr;
    }

    template <class Function>
    void ForEach(Function& function) const
    {
        const T* current = nullptr;
        if (header.size)
            current = static_cast<const T*>(allocator.data);
        const T* end = this->end();

        for (; current != end; ++current) {
            if (function.BSScriptLinkerProcessor_lambda_ce12eb3e_operator_call(*current) != 1)
                break;
        }
    }

    void Reserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&header, functor, allocator.capacity, count, sizeof(T));
    }

    void Add(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        const uint32_t index = header.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != UINT32_MAX) {
            T* entry = static_cast<T*>(allocator.data) + index;
            if (entry)
                new (entry) T(value);
        }
    }
};

// src: PC_PDB_2019
class PropertyGroupInfo {
    friend struct ConvertPropertyGroup;
    PropertyGroupInfo(const BSFixedString& name, const BSFixedString& documentation, unsigned int flags);

public:
    ~PropertyGroupInfo();

    static void* operator new(size_t size)
    {
        return MemoryManager::Get().Allocate(size, 0, false);
    }

    static void operator delete(void* allocation)
    {
        MemoryManager::Get().Deallocate(allocation, false);
    }

    void AddRef() { _InterlockedIncrement(&refCount); }

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~PropertyGroupInfo();
            operator delete(this);
        }
    }

    long refCount;
    BSFixedString name;
    BSFixedString documentation;
    unsigned int flags;
    PropertyArray<void*, BSTArrayHeapAllocator> properties;
};

// src: reasoned from intrusive ownership of property groups
struct PropertyGroupPtr {
    PropertyGroupInfo* info;

    explicit PropertyGroupPtr(PropertyGroupInfo* value) : info(value)
    {
        if (info)
            info->AddRef();
    }

    PropertyGroupPtr(const PropertyGroupPtr& other) : info(other.info)
    {
        if (other.info)
            other.info->AddRef();
    }

    ~PropertyGroupPtr()
    {
        PropertyGroupInfo* retained = info;
        if (retained)
            retained->Release();
    }

    PropertyGroupPtr& operator=(const PropertyGroupPtr& other)
    {
        PropertyGroupInfo* incoming = other.info;
        PropertyGroupInfo* previous = info;
        if (incoming != previous) {
            if (incoming)
                incoming->AddRef();
            info = incoming;
            if (previous)
                previous->Release();
        }
        return *this;
    }
};

namespace UnlinkedTypes {

// src: PC_PDB_2019
struct PropertyGroupInfo {
    uint64_t unknown00;
    BSFixedString name;
    BSFixedString documentation;
    unsigned int flags;
    PropertyArray<void*, BSScrapArrayAllocator> properties;
};

} // namespace UnlinkedTypes

namespace Internal {

// src: PC_PDB_2019
struct LinkedType {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    PropertyArray<PropertyGroupPtr, BSScrapArrayAllocator> propertyGroups;
};

} // namespace Internal

// src: PC_PDB_2019
class ICachedErrorMessage;
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage*);

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* dispatchTable;
};

// src: PC_PDB_2019
class ErrorLogger {
    enum class Severity : int { Warning = 1 };

    void PostCachedError(const ICachedErrorMessage& message, Severity severity);

public:
    void PostWarning(const ICachedErrorMessage& message)
    {
        PostCachedError(message, Severity::Warning);
    }
};

// src: PC_PDB_2019
class LinkerProcessor {
public:
    uint64_t unknown00;
    uint64_t unknown08;
    ErrorLogger* errorLogger;
};

// src: reasoned from property group error captures
struct EmptyPropertyGroupMessage {
    UnlinkedTypes::PropertyGroupInfo*& group;
    const BSFixedString& objectName;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_vftable;

// src: reasoned from cached error dispatch and string storage
struct CachedPropertyGroupMessage {
    ICachedErrorMessage base;
    const EmptyPropertyGroupMessage* formatter;
    BSFixedString text;

    CachedPropertyGroupMessage(const EmptyPropertyGroupMessage& message)
        : formatter(SetFormatter(message))
    {
    }

    const EmptyPropertyGroupMessage* SetFormatter(const EmptyPropertyGroupMessage& message)
    {
        base.dispatchTable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4d412be8_vftable;
        return &message;
    }
};

// src: reasoned from property conversion captures
struct ConvertProperty {
    Internal::LinkedType& linkedType;
    PropertyGroupPtr& newGroupInfo;
    const void* properties;
    LinkerProcessor* const& processor;
    UnlinkedTypes::PropertyGroupInfo*& group;
    const BSFixedString& objectName;

    int BSScriptLinkerProcessor_lambda_ce12eb3e_operator_call(void* const& entry) const;
};

// src: reasoned from property group conversion captures
struct ConvertPropertyGroup {
    PropertyGroupPtr& ungrouped;
    Internal::LinkedType& linkedType;
    const void* properties;
    LinkerProcessor* processor;
    const BSFixedString& objectName;

    int BSScriptLinkerProcessor_lambda_d986a7f5_operator_call(UnlinkedTypes::PropertyGroupInfo* apCurInfo) const;
};

} // namespace BSScript

extern const BSFixedString sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor;

// src: PC_PDB_2019 0x14279dc20
int BSScript::ConvertPropertyGroup::BSScriptLinkerProcessor_lambda_d986a7f5_operator_call(UnlinkedTypes::PropertyGroupInfo* apCurInfo) const
{
    if (apCurInfo) {
        if (apCurInfo->properties.header.size > 0) {
            PropertyGroupPtr pnewGroupInfo(new PropertyGroupInfo(apCurInfo->name, apCurInfo->documentation,
                                                                   apCurInfo->flags));
            pnewGroupInfo.info->properties.Reserve(apCurInfo->properties.header.size);
            if (apCurInfo->name.data == sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor.data)
                ungrouped = pnewGroupInfo;

            ConvertProperty convert = {linkedType, pnewGroupInfo, properties, processor,
                                       apCurInfo, objectName};
            apCurInfo->properties.ForEach(convert);
            linkedType.propertyGroups.Add(pnewGroupInfo);
        } else {
            EmptyPropertyGroupMessage format = {apCurInfo, objectName};
            ErrorLogger* logger = processor->errorLogger;
            CachedPropertyGroupMessage message(format);
            logger->PostWarning(message.base);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptLinkerProcessor_lambda_d986a7f5_operator_call

// @f4 0x14279e660  bsscript/BSScriptLinkerProcessor.cpp:895
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSScriptLinkerProcessor_lambda_686b088d_operator_call {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// Private types of the script linker's struct-name table (not in shared headers; Q5 advisory).

// Q5: private stand-in; src: reasoned

// src: PDB 1.10.155
struct IComplexType : BSIntrusiveRefCounted
{
    virtual ~IComplexType();
    virtual unsigned int GetRawType() const = 0;
};
struct StructTypeInfo : IComplexType
{
    virtual ~StructTypeInfo();
    virtual unsigned int GetRawType() const;
    char pad10[0x58];
    int iFlags;
};
// Q5: private stand-in; src: reasoned
template <class T>
class SmartPtr
{
public:
    T* p;

    SmartPtr() : p(nullptr) {}

    operator bool() const { return p != nullptr; }
    T* operator->() const { return p; }
    operator T*() const { return p; }

    static T* Acquire(T* ptr)
    {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
        return ptr;
    }
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0)
            delete ptr;
    }

    SmartPtr& operator=(const SmartPtr& owner)
    {
        if (owner.p != p)
        {
            T* pOld = p;
            T* ap = owner.p;
            Acquire(owner.p);
            p = ap;
            Release(pOld);
        }
        return *this;
    }

    ~SmartPtr()
    {
        Release(p);
    }
};

// Q5: private stand-in; src: reasoned
struct ScatterEntry
{
    BSStringPool::Entry* pKey;   // +0
    SmartPtr<StructTypeInfo> pValue;      // +8
    ScatterEntry* pNext;         // +0x10
};

// Q5: private stand-in; src: reasoned
struct ScatterTable
{
    char pad0[0xc];
    unsigned int uiCapacity;      // +0xc
    char pad10[8];
    ScatterEntry* pTerminator;    // +0x18
    char pad20[8];
    ScatterEntry* pEntries;       // +0x28
};

// Q5: private stand-in; src: reasoned
struct LinkerProcessor
{
    char pad0[0x98];
    ScatterTable* pStructTypes;   // +0x98
};

// Q5: private stand-in; src: reasoned
struct Object
{
    char pad0[0xc0];
    BSFixedString sName;          // +0xc0
};

// Q5: private stand-in; src: reasoned
struct VarTableSub
{
    unsigned int uiVarType;       // +0 (+8 of ObjStruct)
    unsigned int uiSize;          // +4 (+0xc of ObjStruct)
    unsigned int uiFree;          // +8 (+0x10 of ObjStruct)
};

// Q5: private stand-in; src: reasoned
struct ObjStruct
{
    char pad0[8];
    VarTableSub varTable;         // +8
};

// Q5: private stand-in; src: reasoned
struct ObjVariable
{
    void* pName;                  // +0
};

// Q5: private stand-in; src: reasoned
struct VarNameArray
{
    const ObjVariable* pBuffer;   // +0
    char pad8[8];
    unsigned int iSize;           // +0x10

    bool empty() const { return iSize == 0; }
    const ObjVariable* begin() const { return empty() ? nullptr : pBuffer; }
    const ObjVariable* end() const { return empty() ? nullptr : pBuffer + iSize; }
};

// Q5: private stand-in; src: reasoned
struct StructOrderInfo
{
    char pad0[0x18];
    VarNameArray VarNamesA;       // +0x18
};

// Q5: private stand-in; src: reasoned
struct ScrapNode
{
    char pad0[0x30];
    void* pFirstNode;             // +0x30
    char pad38[0x30];
    unsigned int uiUsedEntries;   // +0x68
};

// Q5: private stand-in; src: reasoned
void BSTBTreePolicy_dtor_BSFixedString_BSTScrapSet(void* pPolicy);
struct ScrapSet
{
    ~ScrapSet() { BSTBTreePolicy_dtor_BSFixedString_BSTScrapSet(this); }
    char allocBase[8];            // +0
    unsigned int uiCount;         // +8
    unsigned int uiFlags;         // +0xc
    ScrapNode* pAvailNodes;       // +0x10
    ScrapNode* pRoot;             // +0x18
};

// Q5: private stand-in; src: reasoned
struct AddVarFunctor
{
    ObjStruct** ppStruct;         // +0
    bool* pValid;                 // +8
    BSFixedString* pQualified;    // +0x10
    LinkerProcessor** ppLinker;   // +0x18
    StructTypeInfo** ppTypeInfo;  // +0x20
};

// Q5: private stand-in; src: reasoned
struct ForEachFunctor
{
    ScrapSet* pSet;               // +0
    AddVarFunctor* pAddVar;       // +8
};

// Q5: private stand-in; src: reasoned
struct VarFunctor
{
    ObjStruct** ppStruct;         // +0
    AddVarFunctor* pAddVar;       // +8
    ScrapSet* pSet;               // +0x10
    LinkerProcessor** ppLinker;   // +0x18
    BSFixedString* pQualified;    // +0x20
};

// Q5: private stand-in; src: reasoned
struct lambda_686b088df364aa8385e73fa855effd8f
{
    int operator()(BSFixedString* asName, ObjStruct* apStruct);
    Object* pObject;      // +0
    LinkerProcessor* pLinker;     // +8
};

inline bool LookupStructType(ScatterTable* pTable, unsigned int hash, const BSFixedString& key, SmartPtr<StructTypeInfo>& sOut)
{
    ScatterEntry* pFound = nullptr;
    if (pTable->pEntries != nullptr)
    {
        ScatterEntry* pEntry = &pTable->pEntries[hash & (pTable->uiCapacity - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
            do
            {
                if (pEntry->pKey == key.pData)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry != nullptr && pEntry != pTable->pTerminator);
        }
    }
    bool bFound = (pFound != nullptr);
    if (bFound)
    {
        sOut = pFound->pValue;
    }
    return bFound;
}

void BSCRC32_GenerateCRC_uint64(unsigned int* pOut, unsigned __int64 uiKey, unsigned int uiSeed);
void BSTObjectArenaScrapAllocBase_ctor(void* pAllocator);
void* BSTObjectArenaScrapAlloc_Allocate(void* pAllocator, unsigned int uiSize);
void BSTBTreePolicy_dtor_BSFixedString_BSTScrapSet(void* pPolicy);
BSFixedString BSScript_MakeFullyQualifiedStructName(const char* pName1, const char* pName2);
void BSScript_StructTypeInfo_ReserveVarSize(StructTypeInfo* pTypeInfo, unsigned int uiSize);
const StructOrderInfo* BSScript_GetStructOrderInfo(const Object* pObject, const BSFixedString* pName);
int BSScriptLinkerProcessor_lambda_1ce07dc8_operator_call(VarFunctor* pFunctor, const ObjVariable* pVariable);
void BSTScatterTableBase_ForEachImpl_lambda_0683644a(void* pTable, ForEachFunctor* pFunctor);

// <lambda_686b088df364aa8385e73fa855effd8f>::operator()  // src: PC_PDB_2019 0x14279e660
int lambda_686b088df364aa8385e73fa855effd8f::operator()(BSFixedString* asName, ObjStruct* apStruct)
{
    if (apStruct)
    {
        const char* pStructName = asName->QString();
        const char* pObjectName = this->pObject->sName.QString();
        BSFixedString sfullName = BSScript_MakeFullyQualifiedStructName(pObjectName, pStructName);

        SmartPtr<StructTypeInfo> pstructTypeInfo;
        unsigned int hash;
        ScatterTable* pTable = this->pLinker->pStructTypes;
        BSCRC32_GenerateCRC_uint64(&hash, (unsigned __int64)sfullName.pData, 0);

        if (LookupStructType(pTable, hash, sfullName, pstructTypeInfo) && pstructTypeInfo)
        {
            bool bstructValid = true;

            AddVarFunctor addVarFunctor;
            addVarFunctor.ppStruct = &apStruct;
            addVarFunctor.pValid = &bstructValid;
            addVarFunctor.pQualified = &sfullName;
            addVarFunctor.ppLinker = &this->pLinker;
            addVarFunctor.ppTypeInfo = &pstructTypeInfo.p;

            BSScript_StructTypeInfo_ReserveVarSize(pstructTypeInfo, apStruct->varTable.uiSize - apStruct->varTable.uiFree);

            const StructOrderInfo* pOrderInfo = BSScript_GetStructOrderInfo(this->pObject, asName);
            ScrapSet alreadyHandledVars;
            BSTObjectArenaScrapAllocBase_ctor(&alreadyHandledVars);
            alreadyHandledVars.uiCount = 0;
            alreadyHandledVars.uiFlags = 6;
            alreadyHandledVars.pAvailNodes = nullptr;
            alreadyHandledVars.pRoot = nullptr;
            ScrapNode* pNode = (ScrapNode*)BSTObjectArenaScrapAlloc_Allocate(&alreadyHandledVars, 0x80);
            pNode->uiUsedEntries = 0;
            pNode->pFirstNode = nullptr;
            alreadyHandledVars.pAvailNodes = pNode;

            if (pOrderInfo != nullptr)
            {
                VarFunctor varFunctor;
                varFunctor.ppStruct = &apStruct;
                varFunctor.pAddVar = &addVarFunctor;
                varFunctor.pSet = &alreadyHandledVars;
                varFunctor.ppLinker = &this->pLinker;
                varFunctor.pQualified = &sfullName;

                const ObjVariable* pVar = pOrderInfo->VarNamesA.begin();
                const ObjVariable* pEnd = pOrderInfo->VarNamesA.end();
                for (; pVar != pEnd; ++pVar)
                {
                    if (BSScriptLinkerProcessor_lambda_1ce07dc8_operator_call(&varFunctor, pVar) != 1)
                        break;
                }
            }

            VarTableSub* pVarTable = &apStruct->varTable;
            if (alreadyHandledVars.uiCount < pVarTable->uiSize - pVarTable->uiFree)
            {
                ForEachFunctor foreachFunctor;
                foreachFunctor.pSet = &alreadyHandledVars;
                foreachFunctor.pAddVar = &addVarFunctor;
                BSTScatterTableBase_ForEachImpl_lambda_0683644a(pVarTable, &foreachFunctor);
            }

            pstructTypeInfo->iFlags = (bstructValid != false) + 2;

        }

    }
    return 1;
}

}   // namespace ns_BSScriptLinkerProcessor_lambda_686b088d_operator_call
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1427a2120  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_0ab67797 {
// BSTScatterTableBase<BSFixedString -> UnlinkedTypes::Function*, scrap allocator>::KillTable<lambda> as used by
// BSScript::LinkerProcessor while linking a state's functions: for every used entry the lambda converts the unlinked
// function (posting an error naming function, state and object and clearing the shared result on failure), adds the
// converted function to the linked type while the result is still good, and frees the unlinked function; then the
// entry is emptied. With abFreeMemory the entry block goes back to the scrap heap. The free counts are reset.
// No exception frame in the game: builds without /EHsc.
// Q14: KillTable's own name and CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>'s vtable carry VC2012
// lambda hashes (they depend on the source path), so the table is a stand-in with a FUN_ placeholder member and a
// novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable as the vptr (user OK 2026-12-03). The lambda body is __forceinline
// (the game inlines it into KillTable).

namespace BSStringPool {
class Entry;
}



struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
private:
    T* ptr;
};

template <class Key, class T>
class BSTScrapHashMap;

// objects built with the thread scrap heap keep the heap pointer in the 8 bytes before them
template <class T>
inline void ScrapHeapDelete(T* apObject) {
    apObject->~T();
    ScrapHeap** ppBlock = reinterpret_cast<ScrapHeap**>(apObject) - 1;
    (*ppBlock)->Deallocate(ppBlock);
}

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};

struct LinkedType {
    char pad00[0xd8];
    char kPropertyMap[0x30];   // d8: BSTScrapHashMap<BSFixedString, unsigned int>
    const BSTScrapHashMap<BSFixedString, unsigned int>* GetPropertyMap() const {
        return reinterpret_cast<const BSTScrapHashMap<BSFixedString, unsigned int>*>(kPropertyMap);
    }
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IFunction {
public:
    virtual ~IFunction();
    volatile long uiRefCount;   // 08
};

namespace UnlinkedTypes {
struct Object;
class Function {
public:
    ~Function();
};
}

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct LinkStateFunctionsClosure;
protected:
    bool ConvertFunction(const UnlinkedTypes::Object& arObject, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName,
                         const BSFixedString& arStateName, const BSTScrapHashMap<BSFixedString, unsigned int>* apPropertyMap,
                         BSTSmartPointer<IFunction>& arConvertedFunction);
    bool AddFunction(const BSTSmartPointer<IFunction>& aspFunction, Internal::LinkedType& arType);

    void* pVM;                     // 08
    ErrorLogger& rErrorHandler;    // 10
};
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable[];   // vtable of CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>

namespace BSScript {
// the conversion-error lambda's closure: [&arFunctionName, &arStateName, &arObject]
struct ConvertStateFunctionErrorClosure {
    ConvertStateFunctionErrorClosure(const BSFixedString& arName, const BSFixedString& arState, const UnlinkedTypes::Object& arObj)
        : arFunctionName(arName), arStateName(arState), arObject(arObj) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_86f5c463_vftable; }

    const BSFixedString& arFunctionName;
    const BSFixedString& arStateName;
    const UnlinkedTypes::Object& arObject;
};

// the per-function lambda's closure: [this, &arObject, &arStateName, &arLinkedType, &bResult]
struct LinkStateFunctionsClosure {
    LinkerProcessor* pThis;
    const UnlinkedTypes::Object& arObject;
    const BSFixedString& arStateName;
    Internal::LinkedType& arLinkedType;
    bool& bResult;

    __forceinline void operator()(const BSFixedString& arFunctionName, UnlinkedTypes::Function* apFunction) const {
        if (apFunction) {
            BSTSmartPointer<IFunction> spFunction;
            if (!pThis->ConvertFunction(arObject, *apFunction, arFunctionName, arStateName, arLinkedType.GetPropertyMap(), spFunction)) {
                pThis->rErrorHandler.PostError(ConvertStateFunctionErrorClosure(arFunctionName, arStateName, arObject), ErrorLogger::kError);
                bResult = false;
            }
            if (bResult)
                pThis->AddFunction(spFunction, arLinkedType);
            ScrapHeapDelete(apFunction);
        }
    }
};
}

// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UnlinkedTypes::Function*, ..., BSTScatterTableScrapAllocator<...>, 8>>
struct FunctionTableEntry {
    BSFixedString kKey;                          // 00
    BSScript::UnlinkedTypes::Function* pValue;   // 08
    FunctionTableEntry* pNext;         // 10
};

class FunctionTable {
public:
    template <class F>
    void BSTScatterTableBase_KillTable_lambda_0ab67797(F& aFunctor, bool abFreeMemory);

    unsigned int uiPad00;                     // 00
    unsigned int uiCapacity;                  // 04
    unsigned int uiFree;                      // 08
    unsigned int uiLastFree;                  // 0c
    FunctionTableEntry* pSentinel;  // 10
    ScrapHeap* pHeap;                         // 18
    FunctionTableEntry* pEntries;   // 20
};

// src: PC_PDB_2019 0x1427a2120 (KillTable<lambda>)
template <>
void FunctionTable::BSTScatterTableBase_KillTable_lambda_0ab67797<BSScript::LinkStateFunctionsClosure>(BSScript::LinkStateFunctionsClosure& aFunctor, bool abFreeMemory) {
    if (pEntries) {
        FunctionTableEntry* pEntry = pEntries;
        for (unsigned int uiCount = uiCapacity; uiCount != 0; ++pEntry) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->kKey, pEntry->pValue);
                pEntry->pNext = 0;
                pEntry->kKey.~BSFixedString();
            }
        }
        if (abFreeMemory) {
            pHeap->Deallocate(pEntries);
            uiCapacity = 0;
            pEntries = 0;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiLastFree = uiCapacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_0ab67797

// @f4 0x1427a6a00
namespace ns_BSTScatterTableDefaultKVStorage_dtor_PropertyTypeInfo {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)


namespace BSScript {

class IFunction {
public:
    virtual ~IFunction();
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    T* pPtr;
};

struct PropertyTypeInfo {
    BSFixedString parentObjName;
    BSFixedString propertyName;
    uint64_t type;
    uint64_t pad18;
    BSTSmartPointer<IFunction> getFunction;
    BSTSmartPointer<IFunction> setFunction;
    uint64_t autoVarIndex;
    BSFixedString docString;
};

class ObjectTypeInfo {
public:
    struct PropertyInfo {
        ~PropertyInfo();

        BSFixedString name;
        PropertyTypeInfo info;
    };
};

// src: PC_PDB_2019 0x1427a6a00
ObjectTypeInfo::PropertyInfo::~PropertyInfo() {
}

} // namespace BSScript
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_PropertyTypeInfo
