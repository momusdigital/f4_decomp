#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>
namespace Scaleform
{
template <size_t Cap, size_t Align, class Policy>
class StackMemPool;
}
// src: PDB 1.10.155 (the placement allocation in a pool and its matching delete)
template <size_t Cap, size_t Align, class Policy>
inline void* operator new(size_t nbytes, Scaleform::StackMemPool<Cap, Align, Policy>& pool)
{
    return pool.Alloc(nbytes);
}
template <size_t Cap, size_t Align, class Policy>
inline void operator delete(void* ptr, Scaleform::StackMemPool<Cap, Align, Policy>& pool)
{
    pool.Free(ptr);
}
// src: PC_PDB_2019 0x1420a4460 (function name, parameter names, the locals value and v)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}
    unsigned int StatId;
};
// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo*) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)
// src: PDB 1.10.155 (Alloc, AllocInHeap, Free)
class Memory
{
public:
    static void* Alloc(size_t size, size_t alignment) { return Scaleform_Memory_pGlobalHeap->Alloc(size, alignment, 0); }
    static void* AllocInHeap(MemoryHeap* heap, size_t size, size_t alignment) { return heap->Alloc(size, alignment, 0); }
    static void* AllocInHeap(MemoryHeap* heap, size_t size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
};
// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};
namespace SIMD
{
namespace SSE
{
// src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
class InstructionSet
{
public:
    // One cache line at the address plus the offset, brought into the second-level cache
    static void Prefetch(const void* p, int offset)
    {
        _mm_prefetch(static_cast<const char*>(p) + offset, _MM_HINT_T1);
    }
    // Every 32-byte line of the object, the last one first (objects up to eight lines)
    template <class T>
    static void PrefetchObj(const T* obj)
    {
        switch ((sizeof(T) - 1) / 32)
        {
        default:
        case 7:
            Prefetch(obj, 7 * 32);
        case 6:
            Prefetch(obj, 6 * 32);
        case 5:
            Prefetch(obj, 5 * 32);
        case 4:
            Prefetch(obj, 4 * 32);
        case 3:
            Prefetch(obj, 3 * 32);
        case 2:
            Prefetch(obj, 2 * 32);
        case 1:
            Prefetch(obj, 1 * 32);
        case 0:
            Prefetch(obj, 0);
        }
    }
};
}
// src: PDB 1.10.155 (the default instruction set)
typedef SSE::InstructionSet IS;
}
// src: PDB 1.10.155 (class template, member pObject, the destructor, the conversion to a pointer, operator->); the
// library declares every member SF_INLINE (forced inline), written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }
private:
    Elem* pObject;
};
// src: PDB 1.10.155 (class template, member pObject, GetPtr, operator*, operator->)
template <class Elem>
class AutoPtr
{
public:
    Elem* GetPtr() const { return pObject; }
    Elem& operator*() const { return *pObject; }
    Elem* operator->() const { return pObject; }
private:
    Elem* pObject;
};
// src: PDB 1.10.155 (class template and its policy)
struct ArrayDefaultPolicy
{
};
template <class T, int Count, class Policy>
class ArrayLH
{
    unsigned char unknown000[0x18];
};
// src: PDB 1.10.155 (class, Release)
class RefCountImpl
{
public:
    virtual ~RefCountImpl();
    void Release();
private:
    long RefCount;
};
// src: PDB 1.10.155 (class template, base)
template <class Self, int Id>
class RefCountBase : public RefCountImpl
{
};
// src: PDB 1.10.155 (class template, member pV)
template <class Elem>
class Pickable
{
public:
    explicit Pickable(Elem* v) : pV(v) {}
    Elem* GetPtr() const { return pV; }
    Elem* operator->() const { return pV; }
private:
    Elem* pV;
};
// src: PDB 1.10.155 (class, base, LogError)
class Log : public RefCountImpl
{
public:
    void LogError(const char* fmt, ...);
};
// src: PDB 1.10.155 (class, members pData, Size, BufferSize, GrowSize, LengthIsSize and pHeap, the constructor,
// the destructor, ToCStr, the conversion to a C string)
class StringBuffer
{
public:
    explicit StringBuffer(MemoryHeap* heap = Scaleform_Memory_pGlobalHeap);
    ~StringBuffer();
    const char* ToCStr() const { return pData ? pData : ""; }
    operator const char*() const { return ToCStr(); }
private:
    char* pData;
    size_t Size;
    size_t BufferSize;
    size_t GrowSize;
    bool LengthIsSize;
    MemoryHeap* pHeap;
};
// src: PDB 1.10.155 (class, members pStr and Size, the constructors, ToCStr, GetSize, TrimLeft, GetNextToken)
class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}
    const char* ToCStr() const { return pStr; }
    size_t GetSize() const { return Size; }
    // the part before the next separator
    StringDataPtr GetNextToken(char separator) const;
    // drops bytes from the left, never more than the string holds
    StringDataPtr& TrimLeft(size_t size)
    {
        size = (Size < size) ? Size : size;
        pStr += size;
        Size -= size;
        return *this;
    }
    const char* pStr;
    size_t Size;
};
class LocaleProvider;
// src: PDB 1.10.155 (struct, member pHeap, Alloc, Free)
struct MemPoolImmediateFree
{
    // in the pool's heap, or in the global heap when it has none
    void* Alloc(size_t size, size_t alignment)
    {
        return pHeap ? Memory::AllocInHeap(pHeap, size, alignment) : Memory::Alloc(size, alignment);
    }
    void Free(void* ptr) { Memory::Free(ptr); }
private:
    MemoryHeap* pHeap;
};
// src: PDB 1.10.155 (class template, base, members Buff, BuffPtr and BuffSize, Alloc, Free, AlignMem)
template <size_t Cap, size_t Align, class Policy>
class StackMemPool : private Policy
{
public:
    // the next bytes of the buffer while they last, else the base's allocation
    void* Alloc(size_t nbytes)
    {
        void* result = 0;
        if (nbytes <= BuffSize)
        {
            result = BuffPtr;
            BuffPtr = AlignMem(BuffPtr + nbytes);
            const size_t used = BuffPtr - Buff;
            BuffSize = Cap > used ? Cap - used : 0;
        }
        else
            result = Policy::Alloc(nbytes, Align);
        return result;
    }
    void Free(void* ptr);
private:
    // the address rounded up to the alignment (a power of two)
    static char* AlignMem(char* ptr)
    {
        return reinterpret_cast<char*>(Align + ((reinterpret_cast<size_t>(ptr) - 1) & ~(Align - 1)));
    }
    char Buff[Cap];
    char* BuffPtr;
    size_t BuffSize;
};
// src: PDB 1.10.155 (class, the nested attributes, the virtual destructor and Reflect)
class FmtResource
{
public:
    struct TAttrs
    {
        unsigned int Num;
        unsigned __int64* Attrs;
    };
    virtual ~FmtResource();
    virtual unsigned int Reflect(const TAttrs*& attrs) const;
};
class MsgFormat;
// src: PDB 1.10.155 (class, base, members pParentFmt and IsConverted, the constructor from a message format)
class Formatter : public FmtResource
{
public:
    Formatter(MsgFormat& f);
private:
    MsgFormat* pParentFmt;
    bool IsConverted;
};
// src: PDB 1.10.155 (class, base, member Value, the constructors from a message format and a C string or string data)
class StrFormatter : public Formatter
{
public:
    StrFormatter(MsgFormat& f, const char* v);
    StrFormatter(MsgFormat& f, const StringDataPtr& v);
private:
    const StringDataPtr Value;
};
// src: PDB 1.10.155 (struct template and its specializations for a C string and string data)
template <class T>
struct FmtInfo;
template <>
struct FmtInfo<const char*>
{
    typedef StrFormatter formatter;
};
template <>
struct FmtInfo<StringDataPtr>
{
    typedef StrFormatter formatter;
};
// src: PDB 1.10.155 (class, the nested initializer base of String, its two virtual slots)
class String
{
public:
    struct InitStruct
    {
        virtual ~InitStruct();
        virtual void InitString(char* dest, size_t size) const = 0;
    };
};
// src: PDB 1.10.155 (class, base, members to Result and MemPool, the nested sink, constructor, destructor, Parse,
// FormatD1, FinishFormatD, GetStrSize, GetMemoryPool, NextFormatter, Bind); the format records between are one gap
class MsgFormat : private String::InitStruct
{
public:
    // where the formatted text goes
    class Sink
    {
    public:
        Sink(StringBuffer& buffer) : Type(tStrBuffer), SinkData(buffer) {}
    private:
        enum DataType
        {
            tStr = 0,
            tStrBuffer = 1,
            tDataPtr = 2
        };
        struct StrDataType
        {
            const char* pStr;
            size_t Size;
        };
        union SinkDataType
        {
        public:
            SinkDataType(StringBuffer& buffer) : pStrBuffer(&buffer) {}
            String* pStr;
            StringBuffer* pStrBuffer;
            StrDataType DataPtr;
        };
        DataType Type;
        SinkDataType SinkData;
    };
    typedef StackMemPool<512, 8, MemPoolImmediateFree> MemoryPoolType;
    MsgFormat(const Sink& r);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    // a binding for each place the format string mentions the argument
    template <class T>
    void FormatD1(const T& v)
    {
        while (NextFormatter())
        {
            Bind(new (GetMemoryPool()) typename FmtInfo<T>::formatter(*this, v), true);
        }
        ++FirstArgNum;
    }
    void FinishFormatD();
    size_t GetStrSize() const { return StrSize; }
    virtual void InitString(char* dest, size_t size) const;
private:
    MemoryPoolType& GetMemoryPool() { return MemPool; }
    bool NextFormatter();
    void Bind(Formatter* formatter, const bool allocated);
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned short NonPosParamNum;
    unsigned short UnboundFmtrInd;
    size_t StrSize;
    __int64 DataInd;
    const LocaleProvider* pLocaleProvider;
    const Sink Result;
    unsigned char unknown040[0x1a0];
    MemoryPoolType MemPool;
};
// src: PDB 1.10.155 (function template with two arguments)
template <class First, class Second>
inline size_t Format(const MsgFormat::Sink& result, const char* fmt, const First& v1, const Second& v2)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}
// the "Token ... in path ..." message of the path resolver
extern const char str_Token_0_in_path_1_was_not_resolved_to_a[];
extern const char str_oot[];
namespace GFx
{
class ASStringManager;
// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};
class ASString;
// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);
    ASStringNode* CreateStringNode(const char* pstr, size_t length);
    inline ASString CreateConstString(const char* pstr);
    inline ASString CreateString(const char* pstr, size_t length);
    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};
// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}
    ASStringNode* pNode;
};
// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
    unsigned int GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    char operator[](unsigned int index) const { return pNode->pData[index]; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
    ASStringNode* SubstringNode(int start, int end) const;
};
// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};
// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
// GetBuiltin)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }
    // a built-in node holder read as the string it holds
    const ASString& GetBuiltin(Builtin type) const
    {
        return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
    }
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
    ASString CreateString(const char* pstr, size_t length) const { return pStringManager->CreateString(pstr, length); }
    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};
// the manager's creators, once the string class is complete
inline ASString ASStringManager::CreateConstString(const char* pstr)
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}
inline ASString ASStringManager::CreateString(const char* pstr, size_t length)
{
    return ASString(CreateStringNode(pstr, length));
}
class Value;
class DisplayObject;
namespace AS3
{
class Object;
class Traits;
class VM;
class StringManager;
class Multiname;
class AbsoluteIndex;
class VMAppDomain;
namespace ClassTraits
{
class ClassClass;
}
namespace Instances
{
namespace fl
{
class GlobalObject;
}
}
template <int Id>
class RefCountCollector;
namespace Instances
{
namespace fl
{
class XMLList;
}
}
// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };
    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }
    // the reference let go of a value that holds one for certain
    void Release_Unsafe() const
    {
        if (!IsRefCntZero())
        {
            Decrement();
            ReleaseInternal();
        }
    }
private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};
// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};
namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}
// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
// with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* v = 0) : pObject(v) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr& SetPtr(T* object);
    SPtr& operator=(T* object) { return SetPtr(object); }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }
private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
public:
    T* pObject;
};
// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
    mutable int RefCount;
    GASRefCountBase* pObject;
};
// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool)
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};
// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign,
// AssignUnsafe, Swap, the
// weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
// AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };
    Value() : Flags(0), Bonus() {}
    explicit Value(Object* v);
    template <class Pointee>
    Value(Pickable<Pointee> v) : Flags(0), Bonus() { PickUnsafe(v.GetPtr()); }
    // an object that holds no reference yet is taken over: no reference is added
    void PickUnsafe(Object* v)
    {
        SetKind(kObject);
        value = v;
    }
    Value(const ASString& v) : Flags(kString), value(v.GetNode())
    {
        if (v.IsNull())
        {
            value = static_cast<ASStringNode*>(0);
            SetKind(kObject);
        }
        else
            AddRefString();
    }
    ~Value() { Release(); }
    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    void SetUndefined();
    void SetNull();
    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value); }
    // exchanges every field of two values; no reference is taken or let go
    void Swap(Value& other)
    {
        const unsigned long tmpFlags = other.Flags;
        const Extra tmpBonus = other.Bonus;
        const VU tmpValue = other.value;
        other.Flags = Flags;
        other.Bonus = Bonus;
        other.value = value;
        Flags = tmpFlags;
        Bonus = tmpBonus;
        value = tmpValue;
    }
    Value& operator=(const ASString& v)
    {
        Assign(v);
        return *this;
    }
    void Assign(const ASString& v);
    void Assign(const Value& other);
    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }
    void AssignUnsafe(Object* v);
    // a copy of another value over one that holds no reference, with the copy's reference taken
    void AssignUnsafe(const Value& other)
    {
        if (&other != this)
        {
            SIMD::IS::PrefetchObj(&other);
            memcpy(this, &other, sizeof(Value));
            AddRef();
        }
    }
private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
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
        VU() {}
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        operator ASStringNode*() const { return VS._1.VStr; }
        double VNumber;
        VStruct VS;
    };
    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }
    void ReleaseInternal();
    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;
        SetWeakRef(false);
        SetKind(kUndefined);
    }
    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    // the library declares Release force-inlined (SF_INLINE)
    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    unsigned long Flags;
    Extra Bonus;
    VU value;
};
// src: PDB 1.10.155 (enumeration and the enumerators of the date, qualified-name, XML and XML list types)
enum BuiltinTraitsType
{
    Traits_Array = 7,
    Traits_Date = 8,
    Traits_QName = 12,
    Traits_XML = 13,
    Traits_XMLList = 14
};
// src: PDB 1.10.155 (class, base, members Flags, TraitsType and pVM, GetTraitsType, IsInstanceTraits, GetVM);
// the members between are gaps; the class-traits flag is bit 5 (a literal, the PDB lacks the enumerator)
class Traits : public GASRefCountBase
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
    VM& GetVM() const { return *pVM; }
    unsigned int GetMemSize() const { return MemSize; }
    // memory for an instance of the traits
    void* Alloc() const;
    unsigned char unknown028[0x40];
    unsigned int MemSize;
    unsigned char unknown06c[4];
    mutable __int64 Flags;
    BuiltinTraitsType TraitsType;
    unsigned char unknown07c[4];
    VM* pVM;
    unsigned char unknown088[0x40];
};
// src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 10, GetTraits, GetVM,
// GetStringManager); the members after pTraits are one gap
class Object : public GASRefCountBase
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;
    virtual CheckResult SetProperty(const Multiname&, const Value&);
    virtual CheckResult GetProperty(const Multiname&, Value&);
    virtual void GetDynamicProperty(AbsoluteIndex, Value&);
    virtual bool HasProperty(const Multiname&, bool);
    virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
    virtual CheckResult DeleteProperty(const Multiname&);
    virtual void Call(const Value&, Value&, unsigned int, const Value* const);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);
    Traits& GetTraits() const { return *pTraits; }
    BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }
    VM& GetVM() const { return GetTraits().GetVM(); }
    StringManager& GetStringManager() const;    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};
// src: PDB 1.10.155 (class, base, the placement new, its matching delete and the plain delete)
class Instance : public Object
{
public:
    static void* operator new(size_t, void* where) { return where; }
    static void operator delete(void*, void*) {}
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};
namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public AS3::Instance
{
};
// src: PDB 1.10.155 (class, base, members LocalName and Ns, GetLocalName)
class QName : public Object
{
public:
    const ASString& GetLocalName() const { return LocalName; }
    ASString LocalName;
    SPtr<Namespace> Ns;
};
}
}
// A value holding an object, with a reference taken
inline Value::Value(Object* v) : Flags(kObject), value(v)
{
    if (v)
        v->AddRef();
}
// An object over a value that holds no reference, the object's reference taken
inline void Value::AssignUnsafe(Object* v)
{
    SetKind(kObject);
    value = v;
    if (v)
        v->AddRef();
}
// The object a value holds, with a reference taken
inline void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}
// The object of a closure value, with a reference taken
inline void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}
// src: PC_PDB_2019 0x1420b5180 (function name, parameter name)
// A qualified-name instance (not its class) held as an object value
inline bool IsQNameObject(const Value& v)
{
    bool isQName = false;
    if (v.IsObject() && v.GetObjectA())
    {
        Traits& traits = v.GetObjectA()->GetTraits();
        if (traits.GetTraitsType() == Traits_QName && traits.IsInstanceTraits())
            isQName = true;
    }
    return isQName;
}
namespace Abc
{
// src: PDB 1.10.155 (enumerations and enumerators)
enum MultinameKindBits
{
    MN_NS_Mask = 3,
    MN_NS_Qualified = 0,
    MN_NS_Runtime = 1,
    MN_NS_Multi = 2,
    MN_NameLate = 4,
    MN_Attr = 8
};
enum MultinameKind
{
    MN_QName = 0,
    MN_QNameA = 8,
    MN_RTQName = 1,
    MN_RTQNameA = 9,
    MN_RTQNameL = 5,
    MN_RTQNameLA = 13,
    MN_Multiname = 2,
    MN_MultinameA = 10,
    MN_MultinameL = 6,
    MN_MultinameLA = 14,
    MN_Typename = 0x10,
    MN_Invalid = 0x20
};
}
// src: PDB 1.10.155 (enumeration and the enumerators of the built-in strings "toString" and "valueOf")
enum BuiltinType
{
    AS3Builtin_toString = 24,
    AS3Builtin_valueOf = 25
};
// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};
namespace InstanceTraits
{
namespace fl
{
class Array;
}
}
namespace Instances
{
namespace fl
{
class Array;
}
}
namespace ClassTraits
{
namespace fl
{
class Array;
}
}
// src: PDB 1.10.155 (class, members StringManagerRef, MHeap, PublicNamespace and TraitsArray, GetStringManager,
// GetPublicNamespace, GetMemoryHeap, GetClassTraitsArray, GetITraitsArray, MakeArray); the members between are gaps
class VM
{
public:
    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::fl::Array& GetClassTraitsArray() const { return *TraitsArray; }
    InstanceTraits::fl::Array& GetITraitsArray() const;
    Pickable<Instances::fl::Array> MakeArray() const;
    void OutputAndIgnoreException();
    unsigned char unknown000[0x10];
    StringManager& StringManagerRef;
    unsigned char unknown018[0x18];
    MemoryHeap* MHeap;
    unsigned char unknown038[0x70];
    bool HandleException;
    unsigned char unknown0a9[7];
    unsigned char unknown0b0[0x20];
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    unsigned char unknown0e8[0xb0];
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    unsigned char unknown1b0[0x20];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    unsigned char unknown1d8[0x40];
    SPtr<ClassTraits::fl::Array> TraitsArray;
    unsigned char unknown220[0xb0];
};
// The string manager of the object's VM
inline StringManager& Object::GetStringManager() const
{
    return GetVM().GetStringManager();
}
// src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name, the
// destructor, GetKind, setKind, SetAttr, SetRTNameUnsafe, SetFromQName, PostProcessName)
class Multiname
{
public:
    // a qualified name in the given namespace
    Multiname(Instances::fl::Namespace& ns, const Value& name) : Kind(Abc::MN_QName), Obj(&ns)
    {
        SetRTNameUnsafe(name);
    }
    // a qualified name written as text, with its namespace in front
    Multiname(const VM& vm, const StringDataPtr& qname);
    ~Multiname() {}
    // the name stands for any type: no name, an empty one, or the star
    bool IsAnyType() const
    {
        bool result = false;
        if (Name.IsNullOrUndefined())
            result = true;
        else if (Name.IsString())
        {
            const ASString str = Name.AsString();
            result = str.IsEmpty() || str == "*";
        }
        return result;
    }
    Abc::MultinameKind GetKind() const { return Kind; }
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }
protected:
    // The run-time name: a qualified-name object's name and namespace, any other value as the name
    void SetRTNameUnsafe(const Value& nameVal)
    {
        if (IsQNameObject(nameVal))
            SetFromQName(nameVal);
        else
        {
            Name.AssignUnsafe(nameVal);
            PostProcessName(false);
        }
    }
private:
    // The name and the namespace of a qualified-name object; the kind becomes a qualified name
    void SetFromQName(const Value& nameVal)
    {
        Instances::fl::QName* qname = static_cast<Instances::fl::QName*>(nameVal.GetObjectA());
        Name = qname->GetLocalName();
        PostProcessName(true);
        Obj = qname->Ns;
        setKind(static_cast<Abc::MultinameKind>(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
    }
    // A name starting with '@' (unless it came from a qualified-name object) is an attribute name without the '@'
    void PostProcessName(const bool fromQName)
    {
        if (Name.IsString() && !fromQName)
        {
            const ASString text = Name.AsString();
            if (!text.IsEmpty() && text[0] == '@')
            {
                SetAttr();
                Name = text.Substring(1, text.GetSize());
            }
        }
    }
    void setKind(Abc::MultinameKind kind) { Kind = kind; }
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};
class VMAppDomain;
class VTable;
class ASVM;
class MovieRoot;
class AvmDisplayObj;
class AvmDisplayObjContainer;
namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base)
class Traits : public AS3::Traits
{
};
}
namespace Impl
{
// src: PDB 1.10.155 (class, members Length and the rest of the sparse array, GetSize, Resize)
class SparseArray
{
public:
    void Resize(unsigned __int64 newLength);
    unsigned __int64 GetSize() const { return Length; }
    unsigned __int64 Length;
    unsigned char unknown008[0x60];
};
}
namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base, member SA, the constructor from traits, GetSize, Resize)
class Array : public Object
{
    friend class InstanceTraits::fl::Array;
public:
    unsigned __int64 GetSize() const { return SA.GetSize(); }
    void Resize(unsigned __int64 newSize) { SA.Resize(newSize); }
protected:
    Array(InstanceTraits::Traits& t);
private:
    Impl::SparseArray SA;
};
}
}
namespace InstanceTraits
{
namespace fl
{
// src: PDB 1.10.155 (class, base, MakeInstance)
class Array : public Traits
{
public:
    static Pickable<Instances::fl::Array> MakeInstance(Array& t)
    {
        return Pickable<Instances::fl::Array>(new(t.Alloc()) Instances::fl::Array(t));
    }
};
}
}
namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
    SPtr<InstanceTraits::Traits> ITraits;
};
namespace fl
{
class Array : public Traits
{
};
}
// src: PDB 1.10.155 (class, base)
class ClassClass : public Traits
{
};
}
// src: PDB 1.10.155 (the instance traits of the arrays and MakeArray)
inline InstanceTraits::fl::Array& VM::GetITraitsArray() const
{
    return static_cast<InstanceTraits::fl::Array&>(GetClassTraitsArray().GetInstanceTraits());
}
inline Pickable<Instances::fl::Array> VM::MakeArray() const
{
    InstanceTraits::fl::Array& itr = GetITraitsArray();
    return InstanceTraits::fl::Array::MakeInstance(itr);
}
// src: PDB 1.10.155 (Alloc: the statistics id 337 of an instance of the virtual machine)
inline void* Traits::Alloc() const
{
    unsigned int size = GetMemSize();
    const AllocInfo ainfo(337, 0, 0);
    return Memory::AllocInHeap(GetVM().GetMemoryHeap(), size, ainfo);
}
namespace Instances
{
namespace fl
{
class GlobalObject;
}
}
// src: PDB 1.10.155 (class template, Get)
template <class T, int Which>
class MultinameHash
{
public:
    T* Get(const Multiname& mn);
private:
    unsigned char unknown000[0x10];
};
// src: PDB 1.10.155 (class, base, members ParentDomain and ClassTraitsSet, GetClassTrait)
class VMAppDomain : public GASRefCountBase
{
public:
    // the class traits registered under a name, the parent domain asked first
    ClassTraits::Traits** GetClassTrait(const Multiname& mn)
    {
        ClassTraits::Traits** classTrait = 0;
        if (ParentDomain != 0)
            classTrait = ParentDomain->GetClassTrait(mn);
        if (classTrait == 0)
            classTrait = ClassTraitsSet.Get(mn);
        return classTrait;
    }
    VMAppDomain* ParentDomain;
    MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
    unsigned char unknown040[0x18];
};
// src: PDB 1.10.155 (enumeration, the display object container and end enumerators)
enum DisplayTraitsType
{
    Traits_DisplayObjectContainer = 24,
    Traits_DisplayObject_End = 29
};
// Whether an object is an instance of a display object container class
inline bool AreDisplayObjectContainerTraits(Object* obj)
{
    BuiltinTraitsType tt = obj->GetTraitsType();
    return (static_cast<unsigned>(tt - Traits_DisplayObjectContainer) < static_cast<unsigned>(Traits_DisplayObject_End - Traits_DisplayObjectContainer) &&
            obj->GetTraits().IsInstanceTraits());
}
// src: PDB 1.10.155 (class, base, member pDispObj)
namespace Instances
{
namespace fl_display
{
class DisplayObject : public Object
{
public:
    unsigned char unknown040[0x20];
    Ptr<GFx::DisplayObject> pDispObj;
    unsigned char unknown068[8];
};
class DisplayObjectContainer : public DisplayObject
{
};
}
}
// src: PDB 1.10.155 (class, members of the slot, GetSlotValueUnsafe, the ValTarget enumerators)
class SlotInfo
{
public:
    enum ValTarget
    {
        valGet = 0,
        valSet = 1
    };
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& thisValue, const VTable* vt = 0, ValTarget vtt = valGet) const;
    unsigned char unknown000[0x28];
};
// src: PDB 1.10.155 (class, members pSI / pValue / pObject, SlotIndex and This, the constructors, IsFound,
// IsAsValue, IsAsObject, GetAsValue, GetAsObject, GetSlotValueUnsafe); a pointer with the low bit set is a value,
// with the next bit set an object
class PropRef
{
public:
    PropRef() : pSI(0), SlotIndex(0) {}
    bool IsFound() const
    {
        return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
    }
    bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pValue) & ValueFlagMask) != 0; }
    bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pValue) & ObjectFlagMask) != 0; }
    Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~ValueFlagMask); }
    Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pValue) & ~ObjectFlagMask); }
    // the value of the property found: asks the slot, or copies the value or object the reference holds
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const
    {
        bool result = true;
        switch (reinterpret_cast<unsigned __int64>(pValue) & 3U)
        {
        case SlotInfoFlagMask:
            result = pSI->GetSlotValueUnsafe(vm, value, This, 0, vtt);
            break;
        case ValueFlagMask:
            value.AssignUnsafe(*GetAsValue());
            break;
        case ObjectFlagMask:
            value.AssignUnsafe(GetAsObject());
            break;
        default:
            break;
        }
        return result;
    }
private:
    enum
    {
        SlotInfoFlagMask = 0,
        ValueFlagMask = 1U,
        ObjectFlagMask = 2U
    };
    union
    {
        const SlotInfo* pSI;
        Value* pValue;
        Object* pObject;
    };
    unsigned __int64 SlotIndex;
    Value This;
};
// src: PDB 1.10.155 (function)
void FindGOProperty(PropRef& result, VM& vm, const ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy>& globals,
                    const Multiname& mn, const ClassTraits::Traits* ctr);
// src: PDB 1.10.155 (class, members Path and Token, the constructor, HasToken, NextToken)
class PathTokenizer
{
public:
    PathTokenizer(const char* ppath) : Path(ppath) {}
    bool HasToken() const { return Path.GetSize() > 0; }
    // the next dot-delimited part of the path
    const StringDataPtr& NextToken() const
    {
        Token = Path.GetNextToken('.');
        Path.TrimLeft(Token.GetSize());
        if (Path.ToCStr()[0] == '.')
            Path.TrimLeft(1);
        return Token;
    }
private:
    mutable StringDataPtr Path;
    mutable StringDataPtr Token;
};
}
// src: PDB 1.10.155 (class, base, Release is the reference count's)
class DisplayList;
class DisplayObjContainer;
class AvmDisplayObjBase;
// src: PDB 1.10.155 (class, base, members Flags, BlendMode and AvmObjOffset, IsDisplayObjContainer,
// CharToDisplayObjContainer, GetAvmObjImpl); the library declares CharToDisplayObjContainer and GetAvmObjImpl SF_INLINE
// (forced inline), written here as the plain keyword
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    bool IsDisplayObjContainer() const { return (Flags & 0x200) != 0; }
    __forceinline DisplayObjContainer* CharToDisplayObjContainer();
    // the object of the script engine, found by its offset (counted in words) from this object
    __forceinline AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
    }
    unsigned char unknown008[0x62];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};
// src: PDB 1.10.155 (class, base)
class DisplayObject : public DisplayObjectBase
{
};
// src: PDB 1.10.155 (class, base)
class InteractiveObject : public DisplayObject
{
public:
    unsigned char unknown070[0x68];
};
// src: PDB 1.10.155 (class, members of the list, GetDisplayObjectByName)
class DisplayList
{
public:
    DisplayObject* GetDisplayObjectByName(const ASString& name, bool caseSensitive = true) const;
    unsigned char unknown000[0x30];
};
// src: PDB 1.10.155 (class, base, member mDisplayList, GetDisplayList, GetChildByName)
class DisplayObjContainer : public InteractiveObject
{
public:
    DisplayList& GetDisplayList() { return mDisplayList; }
    DisplayObjectBase* GetChildByName(const ASString& name) const
    {
        return mDisplayList.GetDisplayObjectByName(name);
    }
    DisplayList mDisplayList;
    unsigned char unknown108[8];
};
__forceinline DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer()
{
    return IsDisplayObjContainer() ? static_cast<DisplayObjContainer*>(this) : 0;
}
// src: PDB 1.10.155 (class, vfptr, GetLog)
class StateBag
{
public:
    virtual ~StateBag();
    Ptr<Log> GetLog() const;
};
// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class MovieRefCount
{
public:
    virtual ~MovieRefCount();
    unsigned char unknown008[8];
};
// src: PDB 1.10.155 (struct, base, members pNode and pData, Release)
struct MovieImplWideStringStorage : public RefCountBase<MovieImplWideStringStorage, 327>
{
    void Release() { RefCountImpl::Release(); }
    ASStringNode* pNode;
    unsigned char pData[1];
};
// src: PDB 1.10.155 (class, bases)
class Movie : public MovieRefCount, public StateBag
{
public:
    enum SetVarType
    {
        SV_Normal,
        SV_Sticky,
        SV_Permanent
    };
    unsigned char unknown018[8];
};
// src: PDB 1.10.155 (class, base, member pMainMovie, GetMainContainer; GetLog is the state bag's)
class MovieImpl : public Movie
{
public:
    InteractiveObject* GetMainContainer() const { return pMainMovie; }
    unsigned char unknown020[0x30];
    InteractiveObject* pMainMovie;
};
// src: PDB 1.10.155 (class, vfptr, the slots up to ToAvmDispContainerBase)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void* ToAvmInteractiveObjBase() = 0;
    virtual void* ToAvmSpriteBase() = 0;
    virtual void* ToAvmButttonBase() = 0;
    virtual void* ToAvmTextFieldBase() = 0;
    virtual class AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
};
// src: PDB 1.10.155 (class, vfptr)
class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};
namespace AS3
{
// src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, GetAS3Obj, GetAppDomain, the slot CreateASInstance)
class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    virtual void* ToAvmInteractiveObjBase();
    virtual void* ToAvmSpriteBase();
    virtual void* ToAvmButttonBase();
    virtual void* ToAvmTextFieldBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual unsigned int CreateASInstance(bool execute);
    VMAppDomain& GetAppDomain() const { return *AppDomain; }
    // the script object of the display object; a pointer with its low bit set is read without it; the library
    // declares GetAS3Obj SF_INLINE (forced inline)
    __forceinline Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        union
        {
            unsigned __int64 v;
            Instances::fl_display::DisplayObject* p;
        } u;
        u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
        if (u.v & 1)
            u.v -= 1;
        return u.p;
    }
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};
// src: PDB 1.10.155 (class, base)
class AvmInteractiveObj : public AvmDisplayObj
{
public:
    unsigned char unknown038[0x10];
};
// src: PDB 1.10.155 (class, bases, GetDisplayList, GetAS3ChildByName)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(pDispObj); }
    DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }
    // the script object of the child with the name, made if need be
    SPtr<Instances::fl_display::DisplayObject> GetAS3ChildByName(const ASString& name)
    {
        DisplayObjectBase* pch = GetDisplayObjContainer()->GetChildByName(name);
        if (pch)
        {
            AvmDisplayObj* avobj = static_cast<AvmDisplayObj*>(static_cast<GFx::DisplayObject*>(pch)->GetAvmObjImpl());
            avobj->CreateASInstance(true);
            return avobj->GetAS3Obj();
        }
        return 0;
    }
};
// src: PDB 1.10.155 (function); the library declares it SF_INLINE (forced inline)
__forceinline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}
// src: PDB 1.10.155 (enumeration)
enum
{
    AS3Builtin_Count = 65
};
// src: PDB 1.10.155 (class, base, GetGlobalObjects, GetClassTraitsClassClass, GetRegisteredClassTraits)
class ASVM : public VM
{
public:
    bool IsException() const { return HandleException; }
    const ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy>& GetGlobalObjects() const { return GlobalObjects; }
    ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
    // the class traits a name stands for: any type stands for the class of classes, other names are looked up
    const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain)
    {
        const ClassTraits::Traits* result = 0;
        if (mn.IsAnyType())
            result = &GetClassTraitsClassClass();
        else
        {
            ClassTraits::Traits** pptraits = appDomain.GetClassTrait(mn);
            result = pptraits ? *pptraits : 0;
        }
        return result;
    }
};
}
// src: PDB 1.10.155 (class, members pObjectInterface, Type, mValue and DataAux, the destructor, the managed bit)
class Value
{
public:
    // src: PDB 1.10.155 (class, member pMovieRoot, the release of a managed value)
    class ObjectInterface
    {
    public:
        virtual ~ObjectInterface();
        void ObjectRelease(Value* val, void* pobj);
        void* pMovieRoot;
    };
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };
    union ValueUnion
    {
        void* pData;
    };
    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
// the release of a managed value: the reference its type holds is let go
// (the string nodes keep their characters at an offset: the node is found from the pointer)
inline void Value::ObjectInterface::ObjectRelease(Value* val, void* pobj)
{
    switch (val->GetType())
    {
    case Value::VT_String:
        {
            ASStringNode* ps = reinterpret_cast<ASStringNode*>(static_cast<unsigned char*>(pobj) - 0);
            ps->Release();
        }
        break;
    case Value::VT_StringW:
        {
            MovieImplWideStringStorage* pws = reinterpret_cast<MovieImplWideStringStorage*>(static_cast<unsigned char*>(pobj) - 0x18);
            pws->Release();
        }
        break;
    case Value::VT_DisplayObject:
    case Value::VT_Object:
    case Value::VT_Array:
        static_cast<AS3::Object*>(pobj)->Release_Unsafe();
        break;
    case Value::VT_Closure:
        static_cast<AS3::Object*>(reinterpret_cast<void*>(reinterpret_cast<unsigned __int64>(pobj) & ~static_cast<unsigned __int64>(2)))->Release_Unsafe();
        break;
    }
}
namespace AS3
{
// src: PDB 1.10.155 (class, the virtual slots up to CheckAvm, the members pMovieImpl, pAVM and BuiltinsMgr,
// GetASVariableAtPath, GetLog, GetBuiltinsMgr, GetMainContainer, GetAvmMainMovie); the slots and members
// between are gaps
class MovieRoot
{
public:
    virtual ~MovieRoot();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknownVirtual018();
    virtual bool CheckAvm();
    virtual void unknownSlot028();
    virtual void unknownSlot030();
    virtual void unknownSlot038();
    virtual void unknownSlot040();
    virtual void unknownSlot048();
    virtual void unknownSlot050();
    virtual void unknownSlot058();
    virtual void unknownSlot060();
    virtual void unknownSlot068();
    virtual void unknownSlot070();
    virtual void unknownSlot078();
    virtual void unknownSlot080();
    virtual void unknownSlot088();
    virtual void unknownSlot090();
    virtual void unknownSlot098();
    virtual void unknownSlot0a0();
    virtual void unknownSlot0a8();
    virtual void unknownSlot0b0();
    virtual void unknownSlot0b8();
    virtual void unknownSlot0c0();
    virtual void unknownSlot0c8();
    virtual void unknownSlot0d0();
    virtual void unknownSlot0d8();
    virtual void unknownSlot0e0();
    virtual void unknownSlot0e8();
    virtual void unknownSlot0f0();
    virtual void unknownSlot0f8();
    virtual void unknownSlot100();
    virtual void unknownSlot108();
    virtual void unknownSlot110();
    virtual void unknownSlot118();
    virtual void unknownSlot120();
    virtual void unknownSlot128();
    virtual void unknownSlot130();
    virtual void unknownSlot138();
    virtual void unknownSlot140();
    virtual void unknownSlot148();
    virtual void unknownSlot150();
    virtual void unknownSlot158();
    virtual void unknownSlot160();
    virtual void unknownSlot168();
    virtual void unknownSlot170();
    virtual void unknownSlot178();
    virtual void unknownSlot180();
    virtual bool SetVariable(const char* ppathToVar, const GFx::Value& value, Movie::SetVarType setType);
    virtual void unknown190();
    virtual void unknown198();
    virtual bool SetVariableArraySize(const char* ppathToVar, unsigned int count, Movie::SetVarType setType);
    void ASValue2GFxValue(const Value& value, GFx::Value* pdestVal) const;
protected:
    bool GetASVariableAtPath(Value* pval, const char* ppathToVar) const;
public:
    // the library declares GetLog SF_INLINE (forced inline)
    __forceinline Log* GetLog() const { return pMovieImpl->GetLog(); }
    const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }
    DisplayObjContainer* GetMainContainer() const
    {
        return static_cast<DisplayObjContainer*>(pMovieImpl->GetMainContainer());
    }
    AvmDisplayObjContainer* GetAvmMainMovie() const
    {
        return ToAvmDisplayObjContainer(GetMainContainer());
    }
    unsigned char unknown008[8];
    MovieImpl* pMovieImpl;
    unsigned char unknown018[0x30];
    AutoPtr<ASVM> pAVM;
    unsigned char unknown050[0x110];
    StringManager BuiltinsMgr;
};
// src: PC_PDB_2019 0x1420d4b00 (function name, parameter names, the locals retVal, val and gfxval)
// written after the Scaleform GFx 4.3 source
bool MovieRoot::SetVariableArraySize(const char* ppathToVar, unsigned int count, Movie::SetVarType setType)
{
    Value retVal;
    if (GetASVariableAtPath(&retVal, ppathToVar) && retVal.IsObject())
    {
        Object* pobj = retVal.GetObjectA();
        if (pobj && pobj->GetTraitsType() == Traits_Array && pobj->GetTraits().IsInstanceTraits())
        {
            // the array already exists: it only changes its size
            Instances::fl::Array* parray = static_cast<Instances::fl::Array*>(pobj);
            if (count != static_cast<unsigned int>(parray->GetSize()))
                parray->Resize(count);
            return true;
        }
    }
    // no array was found: a new one with the size is set
    Pickable<Instances::fl::Array> parray = pAVM->MakeArray();
    parray->Resize(count);
    Value val(parray);
    GFx::Value gfxval;
    ASValue2GFxValue(val, &gfxval);
    return SetVariable(ppathToVar, gfxval, setType);
}
// src: PC_PDB_2019 0x1420a0ad0 (function name, parameter names, the locals prop, resolvedVal, pt, globalProp,
// v, propName, subVal and s)
// @f4-second-body 0x1420a0ad0
// written after the Scaleform GFx 4.3 source
bool MovieRoot::GetASVariableAtPath(Value* pval, const char* ppathToVar) const
{
    if (!ppathToVar)
        return false;
    const_cast<MovieRoot*>(this)->CheckAvm();
    pval->SetUndefined();
    Value resolvedVal;
    // the stage is the current root
    AvmDisplayObjContainer* pstage = GetAvmMainMovie();
    resolvedVal = Value(pstage->GetAS3Obj());
    // global objects first
    Multiname prop(*pAVM, ppathToVar);
    PropRef globalProp;
    VMAppDomain& ad = pstage->GetAppDomain();
    const ClassTraits::Traits* ctr = pAVM->GetRegisteredClassTraits(prop, ad);
    FindGOProperty(globalProp, *pAVM, pAVM->GetGlobalObjects(), prop, ctr);
    if (globalProp.IsFound())
    {
        Value v;
        if (globalProp.GetSlotValueUnsafe(*pAVM, v))
        {
            pval->Swap(v);
            return true;
        }
        return false;
    }
    // known prefixes are dropped from the path; some of them make root1 the root
    bool isroot1 = false;
    const char* ppath = ppathToVar;
    unsigned offset = 0;
    bool r1allow = true;
    switch (ppath[0])
    {
    case '_':
        if (!strncmp(ppath + 1, "root", 4))
            offset += 5;
        else if (!strncmp(ppath + 1, "level0", 5))
            offset += 7;
        break;
    case 'r':
        if (!strncmp(ppath + 1, str_oot, 3))
            offset += 4;
        break;
    case 's':
        if (!strncmp(ppath + 1, "tage", 4))
        {
            offset += 5;
            r1allow = false;
        }
        break;
    }
    switch (ppath[offset])
    {
    case '.':
        offset++;
    case '\0':
        isroot1 = r1allow && true;
        ppath += offset;
    }
    if (isroot1)
    {
        DisplayObjectBase* proot1 = pstage->GetDisplayList().GetDisplayObjectByName(GetBuiltinsMgr().CreateConstString("root1"));
        if (!proot1 || !proot1->IsDisplayObjContainer())
            return false;
        resolvedVal = Value(ToAvmDisplayObjContainer(proot1->CharToDisplayObjContainer())->GetAS3Obj());
    }
    // walk the path from the root
    PathTokenizer pt(ppath);
    while (pt.HasToken())
    {
        const StringDataPtr& token = pt.NextToken();
        ASString propName = GetBuiltinsMgr().CreateString(token.ToCStr(), token.GetSize());
        Multiname prop(pAVM->GetPublicNamespace(), Value(propName));
        Value subVal;
        Object* presolvedObj = resolvedVal.GetObjectA();
        if (!presolvedObj)
        {
            pval->SetUndefined();
            if (pAVM->IsException())
                pAVM->OutputAndIgnoreException();
            return false;
        }
        if (!presolvedObj->GetProperty(prop, subVal))
        {
            // not a property: it may be a child in the display list
            if (AreDisplayObjectContainerTraits(presolvedObj))
            {
                AvmDisplayObjContainer* pcurr = ToAvmDisplayObjContainer(
                    static_cast<Instances::fl_display::DisplayObjectContainer*>(presolvedObj)->pDispObj->CharToDisplayObjContainer());
                Instances::fl_display::DisplayObject* pchild = pcurr->GetAS3ChildByName(propName);
                if (pchild)
                    subVal = Value(pchild);
                else
                {
                    if (pAVM->IsException())
                        pAVM->OutputAndIgnoreException();
                    return false;
                }
            }
        }
        resolvedVal = subVal;
        // a value that is no object before the end of the path cannot be walked on
        if (pt.HasToken() && !resolvedVal.IsObject())
        {
            Log* plog = GetLog();
            if (plog)
            {
                StringBuffer s;
                Format(s, str_Token_0_in_path_1_was_not_resolved_to_a, token, ppathToVar);
                plog->LogError(s);
            }
            resolvedVal.SetNull();
            break;
        }
    }
    *pval = resolvedVal;
    return true;
}
// src: PC_PDB_2019 0x1420d3b30 (function name)
// @f4-second-body 0x1420d3b30
// The value becomes undefined: what it held is let go
void Value::SetUndefined()
{
    Release();
    SetKind(kUndefined);
}
// src: PC_PDB_2019 0x1420d0df0 (function name)
// @f4-second-body 0x1420d0df0
// The value becomes the null object: what it held is let go
void Value::SetNull()
{
    Release();
    SetKind(kObject);
    value = static_cast<Object*>(0);
}
// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go: a string's node, or the object of an object or a closure value (an
// object pointer with its low bit set holds no reference: only the bit is cleared)
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* held = value.VS._1.VNs;
            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        {
            Object* held = value.VS._1.VObj;
            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* held = value.VS._2.VObj;
            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    default:
        break;
    }
}
// src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
// @f4-second-body 0x142080fd0
// A copy of another value over this one: what it held is let go, the copy's reference is taken
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}
// src: PC_PDB_2019 0x1420810c0 (function name, parameter name)
// @f4-second-body 0x1420810c0
void Value::Assign(const ASString& v)
{
    Release();
    if (v.IsNull())
    {
        value = static_cast<ASStringNode*>(0);
        SetKind(kObject);
    }
    else
    {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}
}
}
}
