#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/ScrapHeap.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x14279e3c0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41d70, 0x141b41e60, 0x141b41ed0, 0x141b41fe0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, the constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            RefCountPolicy<T>::Release(pPtr);
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        return operator=(aRhs.pPtr);
    }

    // Only used on a newly created, empty output pointer.
    void Initialize(T* ptr) { RefCountPolicy<T>::Acquire(ptr); pPtr = ptr; }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 0x141b10830, 0x141b107a0
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its size)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const;
};

template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<BSFixedString>::Hash(const BSFixedString& arKey) const
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

// src: PDB 1.10.155 (struct templates: the entry storage with QKey and QValue, the entry and its pNext, the
// heap and scrap allocators, the traits; the typedef names are ours)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage() {}
    BSTScatterTableDefaultKVStorage(const TLookupKey& aKey, const TMappedValue& aValue) : Key(aKey), Value(aValue) {}

    const TLookupKey& QKey() const { return Key; }
    TLookupKey& QKey() { return Key; }
    const TMappedValue& QValue() const { return Value; }
    TMappedValue& QValue() { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TStorage<TLookup, TStored>(aKey, aValue), pNext(apNext) {}

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    TLookup& QKey() { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    TStored& QValue() { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};



template <class TEntry>
struct BSTScatterTableScrapAllocator
{
    void* Allocate(unsigned int auiSize) const;

    ScrapHeap* pThreadScrapHeap;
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

extern unsigned char BSTScatterTableKernel_deadbeef_BSFixedString_uint[];

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor,
// QTerminatorAddr, HashToIndex and GetAt; SetAt is declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) {}

    static EntryType* QTerminatorAddr()
    {
        return reinterpret_cast<EntryType*>(BSTScatterTableKernel_deadbeef_BSFixedString_uint);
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

    template <class TResult>
    bool GetAtEmpty(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        bool found = pEntry != 0;
        if (found && pEntry->QValue())
            aValue = pEntry->QValue();
        return found;
    }

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, const ValueType& arValue, TFunctor& arFunctor);

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the constructor, the table, GetAtImpl and
// SetAtImpl; Rehash is declared only, where the game's copy is)

template <class TTraits>
template <class TFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, const ValueType& arValue, TFunctor& arFunctor)
{
    if (!apTable || !uiSize)
        return false;
    EntryType* pIdeal = &apTable[HashToIndex(auiHashValue)];
    if (!pIdeal->pNext)
    {
        new (pIdeal) EntryType(arKey, arValue, pTerminator);
        --uiFree;
        return true;
    }

    EntryType* pCur = pIdeal;
    while (pCur && pCur != pTerminator)
    {
        if (pCur->QKey() == arKey)
        {
            arFunctor(pCur->QValue());
            pCur->QValue() = arValue;
            return true;
        }
        pCur = pCur->pNext;
    }

    if (!uiFree)
        return false;

    EntryType* pFree = 0;
    unsigned int uiScan = uiLastFree;
    const unsigned int uiMask = uiSize - 1;
    for (unsigned int i = 0; i < uiSize; ++i)
    {
        if (!apTable[uiScan].pNext)
        {
            pFree = &apTable[uiScan];
            uiLastFree = uiScan;
            break;
        }
        uiScan = (uiScan + 1) & uiMask;
    }
    if (!pFree)
        return false;

    const unsigned int uiIdealHash = this->Hash(pIdeal->QKey());
    EntryType* pIdealHome = &apTable[HashToIndex(uiIdealHash)];
    if (pIdealHome == pIdeal)
    {
        new (pFree) EntryType(arKey, arValue, pIdeal->pNext);
        pIdeal->pNext = pFree;
        --uiFree;
        return true;
    }

    EntryType* pPrev = pIdealHome;
    while (pPrev && pPrev != pTerminator && pPrev->pNext != pIdeal)
        pPrev = pPrev->pNext;
    if (!pPrev || pPrev == pTerminator)
        return false;

    KeyType displacedKey(pIdeal->QKey());
    ValueType displacedVal(pIdeal->QValue());
    pPrev->pNext = pIdeal->pNext;
    pIdeal->QKey().~KeyType();
    pIdeal->QValue().~ValueType();
    pIdeal->pNext = 0;
    ++uiFree;
    new (pIdeal) EntryType(arKey, arValue, pTerminator);
    --uiFree;
    return SetAt(apTable, uiIdealHash, displacedKey, displacedVal, arFunctor);
}

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

    bool GetAtEmptyImpl(const KeyType& arKey, ValueType& arOut) const
    {
        return KernelType::GetAtEmpty(pTable, this->Hash(arKey), arKey, arOut);
    }

    unsigned int HashKey(const KeyType& arKey) const { return this->Hash(arKey); }
    bool TrySetAt(unsigned int uiHash, const KeyType& arKey, const ValueType& arValue, typename KernelType::NoOpPreviousValueFunctor& f)
    {
        return KernelType::SetAt(pTable, uiHash, arKey, arValue, f);
    }
    void DoRehash() { Rehash(); }
    void SetAtLoop(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = this->Hash(arKey);
        typename KernelType::NoOpPreviousValueFunctor functor;
        while (!TrySetAt(uiHash, arKey, arValue, functor))
            DoRehash();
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

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                      BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored>
struct BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                      BSTScatterTableScrapAllocator, 8>
{
};

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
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

    // Inferred helper for a fresh, empty result pointer.
    bool GetAtEmpty(const KeyType& arKey, ValueType& arOut) const
    {
        return this->GetAtEmptyImpl(arKey, arOut);
    }

    void SetAt(const KeyType& arKey, const ValueType& arValue)
    {
        TableType::SetAtLoop(arKey, arValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};

// src: PDB 1.10.155 (class template BSTScrapHashMap over its base)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
};


// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult: the enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct lambda_d6df150ae2b77fe58f029c42beac9fc2;

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class StructTypeInfo;

    // src: PDB 1.10.155 (class TypeInfo: the enumeration and its enumerators, the member union)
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
            ARRAY_TYPE_MAX = 0x12
        };

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (base, the virtual slots)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    class ObjectTypeInfo : public IComplexType
    {
    };

    // src: PDB 1.10.155 (class Variable: members)
    class Variable
    {
    public:
        Variable();
        ~Variable();
        Variable& operator=(const Variable& arOther);
        void Assign(const Variable& arOther);
        void Cleanup();

        TypeInfo VarType;          // 00
        unsigned __int64 uiValue;  // 08
    };

    // src: PDB 1.10.155 (base, the virtual slots, the enumeration, the constructor and Clear, members at their offsets)
    class StructTypeInfo : public IComplexType
    {
    public:
        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        // src: PDB 1.10.155 (struct StructVar: members)
        struct StructVar
        {
            Variable InitialValue;     // 00
            TypeInfo VarType;          // 10
            BSFixedString sDocString;  // 18
            unsigned int uiUserFlags;  // 20
            bool bIsConst;             // 24
        };

        StructTypeInfo(const BSFixedString& asName, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apContainingObjType)
            : sName(asName), pContainingObjTypeInfo(apContainingObjType), VariablesA(), VarNameIndexMap(), eLinkedValid(NOT_LINKED)
        {
        }
        virtual ~StructTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        friend struct ::lambda_d6df150ae2b77fe58f029c42beac9fc2;

    private:
        void Clear();
    public:

        BSFixedString sName;                                                                                              // 10
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;                       // 18
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;                                                          // 20
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int> > VarNameIndexMap;  // 38
        LinkValidState eLinkedValid;                                                                                    // 68
    };

    namespace ByteCode
    {
        // src: PDB 1.10.155 (class Argument: the enumeration and its enumerators, members)
        class Argument
        {
        public:
            enum Type
            {
                None = 0,
                Var = 1,
                StringLit = 2,
                IntLit = 3,
                FloatLit = 4,
                BoolLit = 5,
                LocalVar = 6,
                MemberVar = 7,
                TypeName = 8,
                TYPE_MAX = 9,
                TYPE_BITS = 4
            };

            Argument();
            ~Argument();
            Argument& operator=(const Argument& arOther);

            Type kType;              // 00
            char cValBuffer[8];      // 04
        };
    }

    namespace UnlinkedTypes
    {
        // src: PDB 1.10.155 (struct ObjVariable: members)
        struct ObjVariable
        {
            BSFixedString sType;     // 00
            unsigned int uiUserFlags;  // 08
            bool bIsConst;           // 0c
        };

        // src: PDB 1.10.155 (struct ObjStruct: members)
        struct ObjStruct
        {
            BSTScrapHashMap<BSFixedString, ObjVariable> Variables;                  // 00
            BSTScrapHashMap<BSFixedString, ByteCode::Argument> InitialValues;       // 30
            BSTScrapHashMap<BSFixedString, BSFixedString> DocStrings;               // 60
        };

        // src: PDB 1.10.155 (struct Object: the member at 0xc0, the gaps, the size, 0x240)
        struct Object
        {
            uint8_t unknown000[0xc0];
            BSFixedString sName;     // c0
            uint8_t unknown0c8[0x240 - 0xc8];
        };
    }

    // src: PC_PDB_2019 0x142710ba0
    BSFixedString MakeFullyQualifiedStructName(const char* asParentObjType, const char* asStructName);

    // src: PDB 1.10.155 (class LinkerProcessor: the member at 0x98, the size, 0xa0)
    class LinkerProcessor
    {
    public:
        uint8_t unknown000[0x90];
        BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>,
                   BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > >& rClassMap;   // 90
        BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>,
                   BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > >& rStructMap;  // 98
    };
}

// src: PDB 1.10.155 (captures of <lambda_d6df150ae2b77fe58f029c42beac9fc2>)
struct lambda_d6df150ae2b77fe58f029c42beac9fc2
{
    const BSScript::UnlinkedTypes::Object& aUnlinkedClass;                                                   // 00
    BSScript::LinkerProcessor* __this;                                                                       // 08
    const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apParentType;         // 10
    bool& abForceReload;                                                                                     // 18

    // src: PDB 1.10.155 (<lambda_d6df150ae2b77fe58f029c42beac9fc2>::operator())
    BSContainer::ForEachResult operator()(const BSFixedString& asName, const BSScript::UnlinkedTypes::ObjStruct* apStruct) const;
};

static_assert(sizeof(lambda_d6df150ae2b77fe58f029c42beac9fc2)==32, "capture block");
static_assert(sizeof(BSScript::LinkerProcessor)==0xa0, "struct registry");
static_assert(offsetof(BSScript::UnlinkedTypes::Object,sName)==0xc0, "class name");
static_assert(sizeof(BSScript::UnlinkedTypes::Object)==0x240, "unlinked object");
static_assert(offsetof(BSScript::StructTypeInfo,eLinkedValid)==0x68, "link state");
static_assert(sizeof(BSScript::StructTypeInfo)==0x70, "struct type");
// src: PC_PDB_2019 0x14279e3c0
BSContainer::ForEachResult lambda_d6df150ae2b77fe58f029c42beac9fc2::operator()(const BSFixedString& asName, const BSScript::UnlinkedTypes::ObjStruct* apStruct) const
{
    if (apStruct)
    {
        BSFixedString sfullName = BSScript::MakeFullyQualifiedStructName(aUnlinkedClass.sName.QString(), asName.QString());
        BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> pstructTypeInfo;
        if (!__this->rStructMap.GetAtEmpty(sfullName, pstructTypeInfo) || !pstructTypeInfo)
        {
            pstructTypeInfo = new BSScript::StructTypeInfo(sfullName, apParentType);
            __this->rStructMap.SetAt(sfullName, pstructTypeInfo);
        }
        if (pstructTypeInfo->eLinkedValid == BSScript::StructTypeInfo::NOT_LINKED ||
            (abForceReload && pstructTypeInfo->eLinkedValid != BSScript::StructTypeInfo::CURRENTLY_LINKING))
        {
            pstructTypeInfo->Clear();
            pstructTypeInfo->eLinkedValid = BSScript::StructTypeInfo::CURRENTLY_LINKING;
        }
    }
    return BSContainer::Continue;
}
