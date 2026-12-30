// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Net/AS3_Obj_Net_SharedObject.cpp:513-559 (DataWriter::VisitMembers)
// src: PC_PDB_2019 0x1421c9220
#include "f4_common.h"
#include <intrin.h>

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef long             SInt32;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef unsigned char    UInt8;
typedef unsigned char    UByte;
typedef signed char      SInt8;
typedef __int64          SInt64;
typedef unsigned __int64 UInt64;
typedef double           Double;

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Atomic.h:166-171,699,713 (ExchangeAdd_NoSync, 4-byte form)
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef long T;
    typedef T* InterlockTPtr;
    inline static T ExchangeAdd_NoSync(T* p, T val) { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T         T;
    typedef typename Ops::T*        PT;
    union C2T_union { C c; T t; };
public:
    inline static C ExchangeAdd_NoSync(C* p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};

template<class T>
struct ListNode
{
};

class SysAllocPaged;
struct AllocInfo;

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MemoryHeap.h:84,389-414 (virtual order; Free is slot 12)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
    virtual ~MemoryHeap();
    virtual void        CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void        DestroyArena(UPInt arena) = 0;
    virtual bool        ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void        SetLimitHandler(LimitHandler* handler) = 0;
    virtual void        SetLimit(UPInt newLimit) = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h:107,124,137,151
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void* Alloc(UPInt size, UPInt align)                          { return pGlobalHeap->Alloc(size, align); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align)  { return heap->Alloc(size, align); }
    static void  Free(void* p)                                           { pGlobalHeap->Free(p); }
};

class StringBuffer;

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h:60,77-109,120-137,162-184,199 (String, DataDesc)
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32  RefCount;
        char    Data[1];

        void Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
        UPInt GetSize() const { return Size & ~(UPInt(1) << (sizeof(UPInt) * 8 - 1)); }
    };
    enum HeapType
    {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    struct InitStruct
    {
        virtual ~InitStruct();
        virtual void InitString(char* pbuffer, UPInt size) const = 0;
    };

    String();
    String(const char* data, UPInt buflen);
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt       GetSize() const { return GetData()->GetSize(); }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h:617-635 (StringDataPtr, reduced)
class StringDataPtr
{
public:
    StringDataPtr() : pStr(NULL), Size(0) {}
    StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}
    const char* ToCStr() const { return pStr; }
    UPInt       GetSize() const { return Size; }
protected:
    const char* pStr;
    UPInt       Size;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_StackMemPool.h:30-45,84-138 and SF_Array.h (ArrayDefaultPolicy/ArrayDataBase/ArrayBase/ArrayPOD, reduced to layout)
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void* p, const T& source)
    {
        *p = source;
    }
    static void DestructArray(T*, UPInt) {}
};
template<class T, int SID> struct AllocatorGH_POD : ConstructorPOD<T> {};
template<class T> class Array;
template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
};

struct MemPoolImmediateFree
{
    MemPoolImmediateFree(MemoryHeap* pheap = NULL) : pHeap(pheap) {}

    void* Alloc(UPInt nbytes, UPInt align)
    {
        return pHeap ? Memory::AllocInHeap(pHeap, nbytes, align) : Memory::Alloc(nbytes, align);
    }
    void Free(void* p)
    {
        Memory::Free(p);
    }

private:
    MemoryHeap*    pHeap;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_StackMemPool.h:84-138 (StackMemPool Alloc/Free/AlignMem)
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
public:
    StackMemPool(MemoryHeap* pheap = NULL)
    : AFP(pheap), BuffPtr(AlignMem(Buff)), BuffSize(buff_max_size - (BuffPtr - Buff))
    {
    }

public:
    void* Alloc(UPInt nbytes)
    {
        void* tmpBuffPtr = NULL;

        if (nbytes <= BuffSize)
        {
            tmpBuffPtr = BuffPtr;

            BuffPtr = AlignMem(BuffPtr + nbytes);
            const UPInt curSize = BuffPtr - Buff;
            BuffSize = buff_max_size > curSize ? buff_max_size - curSize : 0;
        }
        else
        {
            tmpBuffPtr = AFP::Alloc(nbytes, align);
        }

        return tmpBuffPtr;
    }
    void Free(void* p)
    {
        if (!(p >= Buff && p < Buff + buff_max_size))
        {
            AFP::Free(p);
        }
    }

private:
    static
    char* AlignMem(char* offset)
    {
        return reinterpret_cast<char*>(A + ((reinterpret_cast<UPInt>(offset) - 1) & ~(A - 1)));
    }

private:
    enum { buff_max_size = N, align = A };

    char  Buff[buff_max_size];
    char* BuffPtr;
    UPInt BuffSize;
};

} // namespace Scaleform

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_StackMemPool.h:144-156 (placement new/delete for StackMemPool)
template <Scaleform::UPInt N, Scaleform::UPInt A>
inline
void* operator new (Scaleform::UPInt nbytes, Scaleform::StackMemPool<N, A>& pool)
{
    return pool.Alloc(nbytes);
}

template <Scaleform::UPInt N, Scaleform::UPInt A>
inline
void operator delete (void* p, Scaleform::StackMemPool<N, A>& pool)
{
    pool.Free(p);
}

namespace Scaleform {

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h:49-68,75-177 (FmtResource, Formatter, reduced to layout and used virtuals)
class MsgFormat;

class FmtResource
{
public:
    struct TAttrs
    {
        TAttrs() : Num(0), Attrs(NULL) {}
        unsigned Num;
        UPInt*   Attrs;
    };
    virtual ~FmtResource();
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};

class Formatter : public FmtResource
{
public:
    Formatter();
    Formatter(MsgFormat& f);
    virtual ~Formatter();
    virtual void           Parse(const StringDataPtr& str);
    virtual void           Convert() = 0;
    virtual StringDataPtr  GetResult() const = 0;
    virtual UPInt          GetSize() const = 0;

private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h:378-444 (NumericBase fields)
class NumericBase
{
public:
    NumericBase();

protected:
    unsigned Precision:5;
    unsigned Width:5;
    char     PrefixChar:7;
    char     SeparatorChar:7;
    bool     ShowSign:1;
    bool     BigLetters:1;
    bool     BlankPrefix:1;
    bool     AlignLeft:1;
    bool     SharpSign:1;

    char*    ValueStr;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h:464-558 (LongFormatter fields; (MsgFormat&, unsigned int) constructor)
class LongFormatter : public Formatter, public NumericBase, public String::InitStruct
{
public:
    LongFormatter(MsgFormat& f, unsigned int v);

public:
    virtual void          Parse(const StringDataPtr& str);
    virtual void          Convert();
    virtual StringDataPtr GetResult() const;
    virtual UPInt         GetSize() const;
    virtual void          InitString(char* pbuffer, UPInt size) const;

private:
    unsigned        Base:5;
    const bool      SignedValue:1;
    bool            IsLongLong:1;

    const SInt64    Value;
    char            Buff[29];
};

class FormatterFactory
{
};
class LocaleProvider : public FormatterFactory
{
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h:36,597-600 (FmtInfo primary and unsigned int specialization)
template <typename T> struct FmtInfo;
template <>
struct FmtInfo<unsigned int>
{
    typedef LongFormatter formatter;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h:909-1169 (MsgFormat, Sink, FormatD1; StackArray layout)
class MsgFormat : String::InitStruct
{
public:
    class Sink
    {
        friend class MsgFormat;

    public:
        Sink(String& str)
            : Type(tStr), SinkData(str) {}
        Sink(StringBuffer& buffer)
            : Type(tStrBuffer), SinkData(buffer) {}
        Sink(const StringDataPtr& strData)
            : Type(tDataPtr), SinkData(strData) {}

    private:
        enum DataType {tStr, tStrBuffer, tDataPtr};

        struct StrDataType
        {
            const char*     pStr;
            UPInt           Size;
        };

        union SinkDataType
        {
        public:
            SinkDataType(String& str)
                : pStr(&str)
            {
            }
            SinkDataType(StringBuffer& buffer)
                : pStrBuffer(&buffer)
            {
            }
            SinkDataType(const StringDataPtr& strData)
            {
                DataPtr.pStr = strData.ToCStr();
                DataPtr.Size = strData.GetSize();
            }

        public:
            String*         pStr;
            StringBuffer*   pStrBuffer;
            StrDataType     DataPtr;
        };

        DataType            Type;
        SinkDataType        SinkData;
    };

public:
    MsgFormat(const Sink& r);
    ~MsgFormat();

public:
    typedef StackMemPool<> MemoryPoolType;

    void Parse(const char* fmt);

    template <typename T>
    void FormatD1(const T& v)
    {
        while (NextFormatter())
        {
            Bind(new (GetMemoryPool()) typename FmtInfo<T>::formatter(*this, v), true);
        }

        ++FirstArgNum;
    }

    void FinishFormatD();

    UPInt GetStrSize() const
    {
        return StrSize;
    }

    MemoryPoolType& GetMemoryPool()
    {
        return MemPool;
    }

    virtual void InitString(char* pbuffer, UPInt size) const;

private:
    bool NextFormatter();
    void Bind(Formatter* formatter, const bool allocated);

private:
    enum ERecType {eStrType, eParamStrType, eFmtType};

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };

    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };

    class fmt_record
    {
    public:
        fmt_record(ERecType type, const fmt_value& value)
        : RecType(type)
        , RecValue(value)
        {
        }

        ERecType GetType() const
        {
            return RecType;
        }
        const fmt_value& GetValue() const
        {
            return RecValue;
        }

    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };

private:
    template <typename T, UPInt SS = 8, class DA = Array<T> >
    class StackArray
    {
    public:
        typedef T       ValueType;

    public:
        StackArray()
            : Size(0)
        {
        }

        UPInt GetSize() const { return Size; }

        void PushBack(const ValueType& val)
        {
            if (Size < SS)
                * (StaticArray + Size * sizeof(T)) = val;
            else
                DynamicArray.PushBack(val);

            ++Size;
        }

    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };

private:
    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;

    UInt8                   EscapeChar;
    UInt8                   FirstArgNum;
    UInt16                  NonPosParamNum;
    UInt16                  UnboundFmtrInd;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;

    DataType                Data;
    MemoryPoolType          MemPool;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h:1220-1234 (Format with one argument)
template <typename T1>
inline
UPInt Format(
    const MsgFormat::Sink& result,
    const char* fmt,
    const T1& v1
    )
{
    MsgFormat parsed_format(result);

    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template<class C, class U>
class HashIdentity
{
    void* pTable;
};

namespace GFx {

class ASStringManager;
class SharedObjectVisitor;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51-119,130-193,366-394 (ASStringNode, ASConstString, ASString; reduced to used members)
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    void AddRef() { RefCount++; }
    void Release();
    ASStringManager* GetManager() const { return pManager; }
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = NULL): pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other): pNode(other.pNode) {}

    ASStringNode*  pNode;
};

class ASString;

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);

public:
    const char* ToCStr() const          { return pNode->pData; }
    const char* GetBuffer() const       { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
    bool        IsEmpty() const         { return pNode->Size == 0; }
    unsigned    GetHashFlags() const    { return pNode->HashFlags; }
    unsigned    GetHash() const         { return GetHashFlags() & 0x00FFFFFF; }
    ASStringNode*       GetNode() const    { return pNode; }
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
    unsigned    GetLength() const;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};

inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}

namespace AS3 {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:406-417 (BuiltinTraitsType, Traits_Array)
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array
};

class Traits;
class Object;
class Class;
class VM;
class WeakProxy;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1587-1755 (Value fields; Flags, Bonus, value;
// spelled struct, as in the retail Visit symbol AEBUValue@AS3@GFx@Scaleform)
struct Value
{
private:
    union Extra
    {
        Extra() : pWeakProxy(NULL) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}

        WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        GFx::ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
    public:
        VU() {}
        double  VNumber;
        VStruct VS;
    };

private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:132-157 (RefCountBaseGC fields in GASRefCountBase)
class GASRefCountBase
{
public:
    virtual ~GASRefCountBase();

private:
    union
    {
        void*               _pRCC;
        UPInt               pRCCRaw;
    };
    union
    {
        const GASRefCountBase* pNext;
        const GASRefCountBase* pNextRoot;
    };
    union
    {
        const GASRefCountBase* pPrev;
        const GASRefCountBase* pPrevRoot;
    };
    mutable UInt32                    RefCount;
};

template<class T>
class SPtr
{
public:
    T*  GetPtr() const { return pObject; }
    T&  operator*() const { return *pObject; }
    T*  operator->() const { return pObject; }
private:
    T*   pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Index.h:36-47 (AbsoluteIndex)
class AbsoluteIndex
{
public:
    AbsoluteIndex() : Ind(0) {}
    explicit AbsoluteIndex(SPInt ind) : Ind(ind) {}
    SPInt Get() const { return Ind; }
private:
    SPInt Ind;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:38,146-150,266-271 (Slots fields; Array/Hash members reduced to layout)
class Slots
{
public:
    Slots()
        : FirstOwnSlotNum(0)
        , Parent(NULL)
    {
    }
private:
    struct VArrayType
    {
        void*   Data;
        UPInt   Size;
        UPInt   Capacity;
    };
    struct SetType
    {
        void*   pTable;
    };
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:333,401,418,745-781 (Traits fields and IsInstanceTraits/GetTraitsType)
class Traits : public GASRefCountBase, public Slots
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }

private:
    enum {
        IsClassMask = 1 << 5,
    };
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;

    unsigned            MemSize;
    mutable SPInt       Flags;

    BuiltinTraitsType   TraitsType;

    VM*                 pVM;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:535,545-578,827-852,904-907,964-969 (Object, DynAttrsKey, GetTraits, GetTraitsType, GetDynamicAttrs)
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        enum {
            DoNotEnumMask = 0x1,
        };

        DynAttrsKey(const ASString& name, UInt32 flags = 0)
            : Flags(flags)
            , Name(name)
        {}

        struct HashFunctor
        {
            UPInt operator()(const DynAttrsKey& key) const
            { return key.Name.GetHash(); }
        };

        const ASString& GetName() const { return Name; }

    private:
        mutable UInt32  Flags;
        ASString        Name;
    };

    // src: Scaleform GFx 4.3.28, Src/Kernel/SF_Hash.h:454-647,806-893,1116-1246 (HashLH iterator/entry layout used by DynAttrsType)
    class DynAttrsType
    {
    public:
        typedef DynAttrsType SelfType;

        struct HashNode
        {
            DynAttrsKey First;
            Value       Second;
        };

        struct Entry
        {
            SPInt       NextInChain;
            UPInt       HashValue;
            HashNode    Value;

            bool    IsEmpty() const { return NextInChain == -2; }
        };

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        struct ConstIterator
        {
            const HashNode& operator * () const
            {
                return pHash->E(Index).Value;
            }

            const HashNode* operator -> () const
            {
                return &pHash->E(Index).Value;
            }

            void operator ++ ()
            {
                if (Index <= (SPInt)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((UPInt)Index <= pHash->pTable->SizeMask &&
                        pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return (pHash == NULL) ||
                    (pHash->pTable == NULL) ||
                    (Index > (SPInt)pHash->pTable->SizeMask);
            }

            ConstIterator()
                : pHash(NULL), Index(0)
            { }

            ConstIterator(const SelfType* h, SPInt index)
                : pHash(h), Index(index)
            { }

        protected:
            const SelfType* pHash;
            SPInt           Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator() : ConstIterator(NULL, 0) { }
            Iterator(const SelfType* h, SPInt index) : ConstIterator(h, index) { }
        };

        Iterator Begin()
        {
            if (pTable == 0)
                return Iterator(NULL, 0);

            UPInt  i0 = 0;
            while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            {
                i0++;
            }
            return Iterator(this, i0);
        }
        ConstIterator Begin() const   { return const_cast<SelfType*>(this)->Begin(); }
        ConstIterator End() const     { return ConstIterator(NULL, 0); }

        Entry& E(UPInt index)
        {
            return *(((Entry*) (pTable + 1)) + index);
        }
        const Entry& E(UPInt index) const
        {
            return *(((Entry*) (pTable + 1)) + index);
        }

    private:
        TableType*  pTable;
    };

public:
    virtual ~Object();

    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    Traits& GetTraits()
    {
        return *pTraits;
    }
    BuiltinTraitsType GetTraitsType() const
    {
        return GetTraits().GetTraitsType();
    }
    const DynAttrsType* GetDynamicAttrs() const
    {
        return &DynAttrs;
    }

private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    void*           pUserDataHolder;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Instance.h:294-308 (Instance adds no fields)
class Instance : public Object
{
public:
    virtual ~Instance();
};

namespace Impl {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_Array.h:245-346 (SparseArray first fields, At, GetSize)
class SparseArray
{
public:
    // Bound by address: the retail At symbol spells this return AEBVValue (class),
    // while Visit spells the same type AEBUValue (struct); one TU cannot spell both
    // without a class/struct mismatch warning, so At is named by its address.
    const Value& At(UPInt ind) const;
    UPInt GetSize() const { return Length; }

private:
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;

    const Value     DefaultValue;
};
} // namespace Impl

namespace Instances { namespace fl {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_Object.h:63-84 (fl::Object adds no fields)
class Object : public AS3::Instance
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_Array.h:415,488-499,676-677 (Array At/GetSize, SA member)
class Array : public Object
{
public:
    const Value& At(UPInt ind) const { return SA.At(ind); }
    UPInt GetSize() const { return SA.GetSize(); }

private:
    Impl::SparseArray SA;
};

}} // namespace Instances::fl

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Net/AS3_Obj_Net_SharedObject.cpp:513-524,561 (DataWriter fields and Visit signature;
// the retail Visit symbol is DataWriter@AS3@GFx@Scaleform, so the local struct is written in the AS3 namespace)
class DataWriter
{
public:
    void VisitMembers(Instances::fl::Object *pdataObj);
    void Visit(const Scaleform::String& name, const Value& val);

private:
    HashIdentity<Instances::fl::Object*, Instances::fl::Object*>  VisitedObjects;
    VM                      *pVM;
    SharedObjectVisitor     *pWriter;
};

void DataWriter::VisitMembers(Instances::fl::Object *pdataObj)
{
    bool isArray = (pdataObj->GetTraitsType() == Traits_Array &&
        pdataObj->GetTraits().IsInstanceTraits());

    if (!isArray)
    {
        const AS3::Object::DynAttrsType* dynAttrs = pdataObj->GetDynamicAttrs();
        if (dynAttrs)
        {
            AS3::Object::DynAttrsType::ConstIterator it = dynAttrs->Begin();
            for (; !it.IsEnd(); ++it)
            {
                const ASString& name = it->First.GetName();
                const AS3::Value& asval = it->Second;

                Visit(String(name.ToCStr(), name.GetLength()), asval);
            }
        }
    }
    else
    {
        Instances::fl::Array* arr  = static_cast<Instances::fl::Array*>(pdataObj);
        unsigned sz = (unsigned)arr->GetSize();
        for (unsigned i=0; i < sz; i++)
        {
            const AS3::Value& asval = arr->At(i);
            String name;
            Format(name, "{0}", i);

            Visit(name, asval);
        }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
