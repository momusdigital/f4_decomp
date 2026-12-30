#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>
#include <intrin.h>
// src: PC_PDB_2019 0x14207b4a0 (function name, parameter names, the locals markedForRemove, ccinfo, resBindData and newPos)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct)
struct AllocInfo;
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
// src: PDB 1.10.155 (Free)
class Memory
{
public:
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
    static void Prefetch(const void* address, int distance)
    {
        _mm_prefetch(static_cast<const char*>(address) + distance, _MM_HINT_T1);
    }
    // Every 32-byte line of the object, the last one first (objects up to eight lines)
    template <class Item>
    static void PrefetchObj(const Item* item)
    {
        switch ((sizeof(Item) - 1) / 32)
        {
        default:
        case 7:
            Prefetch(item, 7 * 32);
        case 6:
            Prefetch(item, 6 * 32);
        case 5:
            Prefetch(item, 5 * 32);
        case 4:
            Prefetch(item, 4 * 32);
        case 3:
            Prefetch(item, 3 * 32);
        case 2:
            Prefetch(item, 2 * 32);
        case 1:
            Prefetch(item, 1 * 32);
        case 0:
            Prefetch(item, 0);
        }
    }
};
}
// the default instruction set (the PDB has no typedef records: our own word)
typedef SSE::InstructionSet ActiveSet;
}
// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }
private:
    Elem* pObject;
};
// src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
template <class Owned>
class AutoPtr
{
public:
    Owned* GetPtr() const { return pObject; }
private:
    Owned* pObject;
    bool Owner;
};
// src: PDB 1.10.155 (class template and its policy)
struct ArrayDefaultPolicy
{
};
template <class Elem, int Count, class Policy>
class ArrayLH
{
    unsigned char unknown000[0x18];
};
template <class Picked>
class Pickable;
// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    virtual ~RefCountNTSImplCore();
};
// src: PDB 1.10.155 (class, base, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void Release() const;
};
class WeakPtrProxy;
// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;
public:
    virtual ~RefCountWeakSupportImpl();
};
// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
protected:
    volatile int RefCount;
};
// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};
// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};
// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};
// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};
// src: PDB 1.10.155 (class template, the atomic value)
template <class Num>
class AtomicValueBase
{
public:
    volatile Num Value;
};
// src: PDB 1.10.155 (class template, base)
template <class Num>
class AtomicInt : public AtomicValueBase<Num>
{
};
// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};
// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};
// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};
// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;
// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class Num>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Num)> RawOps;
    union Overlay
    {
        Num typed;
        long raw;
    };
public:
    static Num ExchangeAdd_NoSync(volatile Num* target, Num amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};
// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data descriptor and its release, the
// constructor from a C string, the destructor)
class String
{
public:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };
    String(const char*);
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }
private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};
namespace Render
{
// src: PDB 1.10.155 (enumeration, the first value)
enum BlendMode
{
    Blend_None = 0
};
// src: PDB 1.10.155 (class template, member)
template <class Coord>
class Matrix2x4Data
{
public:
    Coord M[2][4];
};
// src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
template <>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};
// src: PDB 1.10.155 (class template, base, the copy constructor, SetMatrix)
template <class Coord>
class Matrix2x4 : public Matrix2x4Data<Coord>
{
public:
    inline Matrix2x4(const Matrix2x4& source);
    inline void SetMatrix(const Matrix2x4& source);
};
// src: PDB 1.10.155 (the copy constructor and SetMatrix)
// the library defines these after the class template: the copy is element by element
template <class Coord>
inline Matrix2x4<Coord>::Matrix2x4(const Matrix2x4<Coord>& source)
{
    SetMatrix(source);
}
template <class Coord>
inline void Matrix2x4<Coord>::SetMatrix(const Matrix2x4<Coord>& source)
{
    this->M[0][0] = source.M[0][0];
    this->M[0][1] = source.M[0][1];
    this->M[0][2] = source.M[0][2];
    this->M[0][3] = source.M[0][3];
    this->M[1][0] = source.M[1][0];
    this->M[1][1] = source.M[1][1];
    this->M[1][2] = source.M[1][2];
    this->M[1][3] = source.M[1][3];
}
// src: PDB 1.10.155 (class, member; 16-byte alignment as the library declares it; SetIdentity, IsIdentity)
class Cxform
{
public:
    void SetIdentity();
    bool IsIdentity() const;
    __declspec(align(16)) float M[2][4];
};
// src: PDB 1.10.155 (class, base)
class FilterSet : public RefCountBase<FilterSet, 2>
{
};
// src: PDB 1.10.155 (class template, members)
template <class Coord>
class RectData
{
public:
    Coord x1, y1, x2, y2;
};
// src: PDB 1.10.155 (members; 16-byte alignment on the first member as the library declares it)
template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
// src: PDB 1.10.155 (class template, base, the copy constructor, SetRect, IsEmpty)
template <class Coord>
class Rect : public RectData<Coord>
{
public:
    using RectData<Coord>::x1;
    using RectData<Coord>::y1;
    using RectData<Coord>::x2;
    using RectData<Coord>::y2;
    Rect(const Rect<Coord>& other) { SetRect(other); }
    void SetRect(Coord left, Coord top, Coord right, Coord bottom) { x1 = left; y1 = top; x2 = right; y2 = bottom; }
    void SetRect(const Rect<Coord>& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }
    bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
};
}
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
// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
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
    bool IsEmpty() const { return pNode->Size == 0; }
    char operator[](unsigned int index) const { return pNode->pData[index]; }
    ASStringNode* SubstringNode(int start, int end) const;
};
// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
// assignment, operator==, AssignNode, Substring)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void operator=(const ASString& other) { AssignNode(other.pNode); }
    bool operator==(const ASString& other) const { return pNode == other.pNode; }
    // the library forces AssignNode inline
    __forceinline void AssignNode(ASStringNode* node)
    {
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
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
        return (const ASString&)GetBuiltinNodeHolder(type);
    }
    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};
class Value;
class DisplayObject;
namespace AS3
{
class Object;
class Traits;
class VM;
class StringManager;
class Multiname;
class VMAppDomain;
class ASRefCountCollector;
class STPtr;
class Value;
template <int Id>
class RefCountCollector;
// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;
public:
    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
private:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }
    void Release() const;
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};
// src: PC_PDB_2019 0x1420c5aa0 (function name)
// the library defines Release after the class (a private member, as in the library)
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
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
// the assignment from a pointer, GetPtr, operator*, operator->, the conversion to a pointer, AddRef, Release); a pointer
// with its low bit set holds no reference
template <class Pointee>
class SPtr
{
public:
    SPtr(Pointee* v = 0) : pObject(v) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr& SetPtr(Pointee* object);
    SPtr& operator=(Pointee* object) { return SetPtr(object); }
    Pointee* GetPtr() const { return pObject; }
    Pointee& operator*() const { return *pObject; }
    Pointee* operator->() const { return pObject; }
    operator Pointee*() const { return pObject; }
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
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    mutable Pointee* pObject;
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
// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    void DoNotCheck() const {}
private:
    bool Result;
};
// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind enumerators,
// GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the weak-reference and kind
// helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal, AddRefWeakRef, Release, ReleaseInternal,
// ReleaseWeakRef, SetKind, SetWeakRef)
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
    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value); }
    Value& operator=(const ASString& v)
    {
        Assign(v);
        return *this;
    }
    void Assign(const ASString& v);
    // a copy of another value over one that holds no reference, with the copy's reference taken
    void AssignUnsafe(const Value& other)
    {
        if (&other != this)
        {
            SIMD::ActiveSet::PrefetchObj(&other);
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
    // the library forces Release inline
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
    unsigned char unknown028[0x48];
    mutable __int64 Flags;
    BuiltinTraitsType TraitsType;
    unsigned char unknown07c[4];
    VM* pVM;
    unsigned char unknown088[0x40];
};
// src: PDB 1.10.155 (class, base, member pTraits, the virtual slot 3, GetTraits); the members after pTraits are one
// gap
class Object : public GASRefCountBase
{
public:
    virtual CheckResult SetProperty(const Multiname&, const Value&);
    Traits& GetTraits() const { return *pTraits; }
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};
namespace Instances
{
namespace fl
{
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
// src: PC_PDB_2019 0x14207db20 (function name)
// The object a value holds, with a reference taken
inline void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}
// src: PC_PDB_2019 0x14207dac0 (function name)
// The object of a closure value, with a reference taken
inline void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}
// a qualified-name instance held as an object value (the library defines it in the value's source file)
bool IsQNameObject(const Value& v);
namespace Abc
{
// src: PDB 1.10.155 (enumerations and the enumerators this text uses)
enum MultinameKindBits
{
    MN_NS_Multi = 2,
    MN_NameLate = 4,
    MN_Attr = 8
};
enum MultinameKind
{
    MN_QName = 0
};
}
// src: PDB 1.10.155 (enumeration and the enumerators of the names this text uses)
enum BuiltinType
{
    AS3Builtin_empty_ = 0,
    AS3Builtin_hitArea = 13
};
// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};
// src: PDB 1.10.155 (class, members HandleException and PublicNamespace, IsException, GetPublicNamespace,
// OutputAndIgnoreException); the other members are gaps
class VM
{
public:
    bool IsException() const { return HandleException; }
    Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
    void OutputAndIgnoreException();
    unsigned char unknown000[0xa8];
    bool HandleException;
    unsigned char unknown0a9[0xff];
    SPtr<Instances::fl::Namespace> PublicNamespace;
    unsigned char unknown1b0[0x120];
};
// src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name,
// GetKind, setKind, SetAttr, SetRTNameUnsafe, SetFromQName, PostProcessName)
class Multiname
{
public:
    // a qualified name in the given namespace
    Multiname(Instances::fl::Namespace& ns, const Value& name);
    Abc::MultinameKind GetKind() const { return Kind; }
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }
protected:
    // The run-time name: a qualified-name object's name and namespace, any other value as the name
    void SetRTNameUnsafe(const Value& nameVal);
private:
    // The name and the namespace of a qualified-name object; the kind becomes a qualified name
    void SetFromQName(const Value& nameVal);
    // A name starting with '@' (unless it came from a qualified-name object) is an attribute name without the '@'
    void PostProcessName(const bool fromQName);
    void setKind(Abc::MultinameKind kind) { Kind = kind; }
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};
}
class MovieImpl;
class MovieDefImpl;
class InteractiveObject;
class DisplayObjectBase;
class DisplayObject;
class Sprite;
class SwfEvent;
class AvmDisplayObjBase;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;
// src: PDB 1.10.155 (class, member, the identifier masks, the constructors, the assignment, operator==, GetIdIndex)
class ResourceId
{
    unsigned long Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask = 0xffff
    };
    inline explicit ResourceId(unsigned long value) { Id = value; }
    inline ResourceId(const ResourceId& other) { Id = other.Id; }
    inline ResourceId operator=(const ResourceId& other)
    {
        Id = other.Id;
        return *this;
    }
    bool operator==(const ResourceId& id) const { return Id == id.Id; }
    inline unsigned int GetIdIndex() const { return Id & IdType_Bit_IndexMask; }
};
class ResourceLibBase;
// src: PDB 1.10.155 (class, base, members RefCount and pLib, its first virtual slots, Release, the type of a resource)
class Resource : public NewOverrideBase<2>
{
public:
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x80,
        RT_Image = 1,
        RT_TypeCode_Mask = 0xff00,
        RT_TypeCode_Shift = 8
    };
    virtual ~Resource();
    virtual void unknown008();
    virtual unsigned int GetResourceTypeCode() const;
    void Release();
    ResourceType GetResourceType() const { return static_cast<ResourceType>((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift); }
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};
// src: PDB 1.10.155 (class, member pHeap, the owner's union, GetOwnerDefImpl); the members between are one gap
class ResourceBinding
{
public:
    MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }
    MemoryHeap* pHeap;
    unsigned char unknown008[0x40];
    union
    {
        Resource* pOwnerDefRes;
        MovieDefImpl* pOwnerDefImpl;
    };
};
// src: PDB 1.10.155 (struct, members, the default constructor)
struct ResourceBindData
{
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;
    ResourceBindData()
    {
        pBinding = 0;
    }
};
// src: PDB 1.10.155 (class, base, the character types this text uses)
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown = 0,
        Bitmap = 8
    };
};
// src: PDB 1.10.155 (struct, members)
struct CharacterCreateInfo
{
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};
// src: PDB 1.10.155 (class, GetCharacterCreateInfo)
class MovieDefImpl
{
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId);
};
// src: PDB 1.10.155 (class, FindExportedResource)
class MovieImpl
{
public:
    bool FindExportedResource(MovieDefImpl*, ResourceBindData*, const String&);
};
// src: PDB 1.10.155 (struct, member Flags, the constructors, the flag setters and tests this text uses); the flag
// values are literals, the PDB lacks their enumerators: color transform 0x08, blend mode 0x80, class name 0x100
struct CharPosInfoFlags
{
    unsigned short Flags;
    CharPosInfoFlags() : Flags(0) {}
    CharPosInfoFlags(unsigned short value) : Flags(value) {}
    // the library forces these flag members inline
    __forceinline void SetCxFormFlag() { Flags |= 0x08; }
    __forceinline void SetBlendModeFlag() { Flags |= 0x80; }
    __forceinline bool HasCxform() const { return (Flags & 0x08) != 0; }
    __forceinline bool HasBlendMode() const { return (Flags & 0x80) != 0; }
    __forceinline bool HasClassName() const { return (Flags & 0x100) != 0; }
};
// src: PDB 1.10.155 (class, members, the flag setters and tests this text uses; the copy constructor is the compiler's)
class CharPosInfo
{
public:
    Render::Cxform ColorTransform;
    Render::Matrix2x4<float> Matrix_1;
    Ptr<Render::FilterSet> pFilters;
    float Ratio;
    int Depth;
    ResourceId CharacterId;
    const char* ClassName;
    unsigned short ClipDepth;
    CharPosInfoFlags Flags;
    unsigned char BlendMode;
    unsigned char Visible;
    // the library forces these flag members inline
    __forceinline void SetCxFormFlag() { Flags.SetCxFormFlag(); }
    __forceinline void SetBlendModeFlag() { Flags.SetBlendModeFlag(); }
    __forceinline bool HasCxform() const { return Flags.HasCxform(); }
    __forceinline bool HasBlendMode() const { return Flags.HasBlendMode(); }
    __forceinline bool HasClassName() const { return Flags.HasClassName(); }
};
// src: PDB 1.10.155 (class, base, the add flags, GetDisplayObjectAtDepth, AddDisplayObject); the members are one gap
class DisplayList : public NewOverrideBase<322>
{
public:
    enum AddFlags
    {
        Flags_ReplaceIfDepthIsOccupied = 1,
        Flags_PlaceObject = 4
    };
    DisplayObjectBase* GetDisplayObjectAtDepth(int, bool*) const;
    void AddDisplayObject(DisplayObjectBase*, const CharPosInfo&, DisplayObjectBase*, unsigned long);
    unsigned char unknown000[0x30];
};
// src: PDB 1.10.155 (class, base)
class State : public RefCountBase<State, 2>
{
};
// src: PDB 1.10.155 (class, base, the creation of a character instance)
class ASSupport : public State
{
public:
    virtual ~ASSupport();
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*, ResourceId, CharacterDef::CharacterDefType) = 0;
};
// src: PDB 1.10.155 (class, base, the members pMovieImpl and pASSupport, the slots up to ResolveStickyVariables)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void DoActions() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void ResolveStickyVariables(InteractiveObject*) = 0;
    // the library forces these accessors inline
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    __forceinline ASSupport* GetASSupport() const { return pASSupport; }
    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};
// src: PDB 1.10.155 (class template, slot 0, LogError)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char*, ...) const;
};
// src: PDB 1.10.155 (class, bases, the flag masks this text uses, members pASRoot, Id, Depth, CreateFrame, pParent,
// Flags and AvmObjOffset, the slots GetBlendMode, PropagateScale9GridExists, GetAcceptAnimMoves,
// GetContinueAnimationFlag, SetAcceptAnimMoves, OnEventLoad and OnEventUnload, the accessors and conversions this text
// uses); the other members are gaps
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    enum FlagMasks
    {
        Mask_Scale9GridExists = 1,
        Mask_InteractiveObject = 0x80,
        Mask_ScriptableObject = 0x100,
        Mask_Sprite = 0x400
    };
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknownVirtual040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void PropagateScale9GridExists();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void OnEventLoad() = 0;
    virtual void unknown250();
    virtual void OnEventUnload() = 0;
    ResourceId GetId() const { return Id; }
    InteractiveObject* GetParent() const { return pParent; }
    unsigned GetCreateFrame() const { return CreateFrame; }
    void SetCreateFrame(unsigned value) { CreateFrame = value; }
    const Render::Cxform& GetCxform() const;
    void SetScale9GridExists(bool exists)
    {
        (exists) ? Flags |= Mask_Scale9GridExists : Flags &= (~Mask_Scale9GridExists);
    }
    Render::Rect<float> GetScale9Grid() const;
    bool HasScale9Grid() const { return !GetScale9Grid().IsEmpty(); }
    bool IsUnloadQueuedUp() const { return (Depth < -1); }
    bool IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }
    InteractiveObject* CharToInteractiveObject();
    InteractiveObject* CharToInteractiveObject_Unsafe();
    bool IsScriptableObject() const
    {
        return (Flags & Mask_ScriptableObject) != 0;
    }
    DisplayObject* CharToScriptableObject_Unsafe();
    bool IsSprite() const
    {
        return (Flags & Mask_Sprite) != 0;
    }
    Sprite* CharToSprite_Unsafe();
    AvmDisplayObjBase* GetAvmObjImpl();
protected:
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    unsigned char unknown040[0x2a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};
// src: PDB 1.10.155 (class, base, the flag masks this text uses, member Flags, GetASMovieRoot, SetExecutionAborted,
// IsInstanceBasedNameFlagSet, GetName, GetOriginalName, SetOriginalName, HasInstanceBasedName,
// SetTimelineObjectFlag); the members before Flags are one gap
class DisplayObject : public DisplayObjectBase
{
protected:
    enum FlagMasks
    {
        Mask_TimelineObject = 0x01,
        Mask_InstanceBasedName = 0x02,
        Mask_ExecutionAborted = 0x20
    };
    unsigned char unknown070[0x18];
    unsigned short Flags;
public:
    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
    bool IsInstanceBasedNameFlagSet() const { return (Flags & Mask_InstanceBasedName) != 0; }
    void SetExecutionAborted() { Flags |= Mask_ExecutionAborted; }
    void SetOriginalName(const ASString&);
    ASString GetName() const;
    ASString GetOriginalName() const;
    bool HasInstanceBasedName() const { return IsInstanceBasedNameFlagSet(); }
    void SetTimelineObjectFlag(bool on)
    {
        (on) ? Flags |= Mask_TimelineObject : Flags &= (~Mask_TimelineObject);
    }
};
// src: PDB 1.10.155 (class, base, member pDefImpl, the slots CloneInternalData and GetCurrentFrame, GetDefImpl,
// GetMovieImpl); the other members are gaps
class InteractiveObject : public DisplayObject
{
public:
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void CloneInternalData(const InteractiveObject*);
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual unsigned GetCurrentFrame() const;
    MovieDefImpl* GetDefImpl() const { return pDefImpl; }
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
protected:
    unsigned char unknown090[0x20];
    Ptr<MovieDefImpl> pDefImpl;
    unsigned char unknown0b8[0x20];
};
// src: PDB 1.10.155 (class, base, member mDisplayList, GetCharacterAtDepth, MoveDisplayObject, GetDisplayList)
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList mDisplayList;
public:
    DisplayObjectBase* GetCharacterAtDepth(int atDepth, bool* removed);
    void MoveDisplayObject(const CharPosInfo&);
    DisplayList& GetDisplayList() { return mDisplayList; }
};
// src: PC_PDB_2019 0x1422090b0 (function name)
// the library defines it after the class, forced inline
__forceinline DisplayObjectBase* DisplayObjContainer::GetCharacterAtDepth(int atDepth, bool* removed)
{
    return mDisplayList.GetDisplayObjectAtDepth(atDepth, removed);
}
// src: PDB 1.10.155 (class, base, SetDirtyFlag, SetHitArea)
class Sprite : public DisplayObjContainer
{
public:
    void SetDirtyFlag();
    void SetHitArea(Sprite*);
};
// src: PDB 1.10.155 (function names)
// the library defines these conversions after the classes, forced inline
__forceinline InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}
__forceinline InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
{
    return static_cast<InteractiveObject*>(this);
}
__forceinline DisplayObject* DisplayObjectBase::CharToScriptableObject_Unsafe()
{
    return static_cast<DisplayObject*>(this);
}
__forceinline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
{
    return static_cast<Sprite*>(this);
}
__forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}
// src: PDB 1.10.155 (class, the first twelve slots)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
    virtual AvmButtonBase* ToAvmButttonBase() = 0;
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void OnEventLoad() = 0;
    virtual void OnEventUnload() = 0;
    virtual bool OnUnloading(bool) = 0;
};
// src: PDB 1.10.155 (class, base, its slots)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
};
// src: PDB 1.10.155 (class, base, its slot)
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
public:
    virtual void unknown0b0() = 0;
};
// src: PDB 1.10.155 (class, base, the slot AddDisplayObject)
class AvmSpriteBase : public AvmDisplayObjContainerBase
{
public:
    virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo&, const ASString&, const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>*, const void*, unsigned int, unsigned long, CharacterCreateInfo*, InteractiveObject*) = 0;
};
namespace AS3
{
class ASVM;
class MovieRoot;
// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};
namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};
}
namespace fl_events
{
// src: PDB 1.10.155 (class, base); the members are one gap
class EventDispatcher : public fl::Object
{
public:
    unsigned char unknown040[0x18];
};
}
namespace fl_display
{
// src: PDB 1.10.155 (class, base); the members are one gap
class DisplayObject : public fl_events::EventDispatcher
{
public:
    unsigned char unknown058[0x18];
};
}
}
// src: PDB 1.10.155 (class, base)
class ASVM : public VM
{
};
// src: PDB 1.10.155 (class, base, the enable switch of the application domains)
class VMAppDomain : public GASRefCountBase
{
public:
    static bool IsEnabled() { return Scaleform_GFx_AS3_VMAppDomain_Enabled; }
    static bool Scaleform_GFx_AS3_VMAppDomain_Enabled;   // VMAppDomain::Enabled (src: PDB 1.10.155; no map name)
};
// src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr, GetAVM); the members between are gaps
class MovieRoot : public ASMovieRootBase
{
public:
    const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }
private:
    unsigned char unknown028[0x20];
    AutoPtr<ASVM> pAVM;
    unsigned char unknown058[0x108];
    StringManager BuiltinsMgr;
};
// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, the slots up to OnAdded, GetAS3Root, GetAS3Parent, CreateASInstanceNoCtor, CallCtor, GetAS3Obj,
// InitClassName, SetAppDomain); the slots before OnAdded are unnamed
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void OnAdded(bool);
    GFx::DisplayObject* GetDispObj() const { return pDispObj; }
    MovieRoot* GetAS3Root() const;
    Instances::fl_display::DisplayObject* GetAS3Parent() const;
    bool CreateASInstanceNoCtor();
    unsigned CallCtor(bool);
    // the script object of the display object; a pointer with its low bit set is read without it
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
    void InitClassName(const char*);
    void SetAppDomain(VMAppDomain& appDomain);
private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};
// src: PC_PDB_2019 0x1420a0940 (function name)
// @f4-second-body 0x1420a0940
MovieRoot* AvmDisplayObj::GetAS3Root() const
{
    return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
}
// src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 bits;
        Instances::fl_display::DisplayObject* ptr;
    } holder;
    holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (holder.bits & 1)
        holder.bits -= 1;
    return holder.ptr;
}
// src: PC_PDB_2019 0x1420ce570 (function name, parameter name)
// @f4-second-body 0x1420ce570
// written after the Scaleform GFx 4.3 source (the library defines it in the display object's source file)
void AvmDisplayObj::SetAppDomain(VMAppDomain& appDomain)
{
    if (VMAppDomain::IsEnabled())
        AppDomain = &appDomain;
}
// src: PDB 1.10.155 (class, bases, members MouseOverCnt and Flags, GetIntObj, GetMovieImpl)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
    MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }
    unsigned char MouseOverCnt;
    unsigned char Flags;
};
// src: PDB 1.10.155 (class, bases)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
};
// src: PDB 1.10.155 (class, bases, AddDisplayObject, GetSprite, GetDefImpl, CreateChildren)
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
public:
    virtual DisplayObjectBase* AddDisplayObject(const CharPosInfo& pos, const ASString& name, const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>*, const void*, unsigned int createFrame, unsigned long addFlags, CharacterCreateInfo* pcharCreateOverride, InteractiveObject* origChar);
    // the library forces GetSprite inline
    __forceinline Sprite* GetSprite() const { return static_cast<Sprite*>(pDispObj); }
    MovieDefImpl* GetDefImpl() const { return GetSprite()->GetDefImpl(); }
    void CreateChildren();
};
// the library's conversions from a display object to its script interface; the library declares them forced inline
// src: PC_PDB_2019 0x1420d89e0 (function name; kept copy)
__forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl());
}
// src: PC_PDB_2019 0x1420d8a30 (function name; kept copy)
__forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmInteractiveObj*>(obj->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}
// src: PC_PDB_2019 0x1420d8b60 (function name; kept copy)
__forceinline AvmSprite* ToAvmSprite(InteractiveObject* obj)
{
    return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl()));
}
// src: PC_PDB_2019 0x14207b4a0 (function name, parameter names, the locals markedForRemove, ccinfo, resBindData and newPos)
// written after the Scaleform GFx 4.3 source
DisplayObjectBase* AvmSprite::AddDisplayObject(const CharPosInfo& pos, const ASString& name, const ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy>*, const void*, unsigned int createFrame, unsigned long addFlags, CharacterCreateInfo* pcharCreateOverride, InteractiveObject* origChar)
{
    MovieDefImpl* movieDef = GetDefImpl();
    Sprite* sprite = GetSprite();
    bool isPlacement = (addFlags & DisplayList::Flags_PlaceObject) != 0;
    bool replaceAtDepth = (addFlags & DisplayList::Flags_ReplaceIfDepthIsOccupied) != 0;
    // the character is looked up in this movie's table, not in the table of the movie that defines it
    CharacterDef::CharacterDefType defType = CharacterDef::Unknown;
    CharacterCreateInfo ccinfo = pcharCreateOverride ? *pcharCreateOverride :
        movieDef->GetCharacterCreateInfo(pos.CharacterId);
    if (!ccinfo.pCharDef)
    {
        // a class name is tried as an export name
        if (pos.HasClassName())
        {
            ResourceBindData resBindData;
            if (GetMovieImpl()->FindExportedResource(movieDef, &resBindData, pos.ClassName))
            {
                if (resBindData.pResource->GetResourceType() & Resource::RT_CharacterDef_Bit)
                    ccinfo.pCharDef = (CharacterDef*)resBindData.pResource.GetPtr();
                else
                    ccinfo.pResource = resBindData.pResource;
                ccinfo.pBindDefImpl = resBindData.pBinding->GetOwnerDefImpl();
            }
        }
        if (!ccinfo.pCharDef)
        {
            // an image resource may be placed on the stage as a bitmap
            if (ccinfo.pResource && ccinfo.pResource->GetResourceType() == Resource::RT_Image)
            {
                defType = CharacterDef::Bitmap;
                if (!ccinfo.pBindDefImpl)
                    ccinfo.pBindDefImpl = movieDef;
            }
            else
            {
                GetDispObj()->LogError("Sprite::AddDisplayObject(): unknown cid = %d\n", pos.CharacterId.GetIdIndex());
                return 0;
            }
        }
    }
    // an object already at this depth is moved instead of replaced (a wrap to the first frame, or a seek back)
    bool markedForRemove = false;
    DisplayObjectBase* existing = sprite->GetCharacterAtDepth(pos.Depth, &markedForRemove);
    // the largest unsigned value asks for the current frame
    unsigned createAt = ((createFrame == 0xffffffffu) ? sprite->GetCurrentFrame() : createFrame);
    if (isPlacement)
    {
        // an object moved by script stays where the script put it, unless its animation is to continue
        if (existing)
        {
            bool followsTimeline = existing->GetAcceptAnimMoves();
            if (!followsTimeline && existing->GetContinueAnimationFlag())
            {
                existing->SetAcceptAnimMoves(true);
            }
        }
        if (!markedForRemove && existing && !existing->GetAcceptAnimMoves())
            return 0;
        if (existing && !existing->IsUnloadQueuedUp() &&
            (existing->GetId() == pos.CharacterId))
        {
            // the original name decides whether it is the same character (a script may have renamed it)
            ASString oldName(GetAS3Root()->GetBuiltinsMgr().GetBuiltin(AS3Builtin_empty_));
            if (existing->IsInteractiveObject())
                oldName = existing->CharToInteractiveObject_Unsafe()->GetOriginalName();
            if (!existing->IsInteractiveObject() ||
                (name.IsEmpty() && oldName.IsEmpty()) ||
                (name.IsEmpty() && existing->CharToInteractiveObject_Unsafe()->HasInstanceBasedName()) ||
                (!name.IsEmpty() && oldName == name))
            {
                // only an object created in the same frame is the same object
                if (existing->GetCreateFrame() == createAt)
                {
                    CharPosInfo newPos = pos;
                    if (!pos.HasBlendMode() && existing->GetBlendMode() != Render::Blend_None)
                    {
                        newPos.SetBlendModeFlag();
                        newPos.BlendMode = Render::Blend_None;
                    }
                    if (!pos.HasCxform() && !existing->GetCxform().IsIdentity())
                    {
                        // a color transform the object took earlier is reset when the place has none
                        newPos.SetCxFormFlag();
                        newPos.ColorTransform.SetIdentity();
                    }
                    sprite->MoveDisplayObject(newPos);
                    // the reused object's script property may have been cleared meanwhile: set it again
                    if (existing->IsScriptableObject())
                    {
                        DisplayObject* scriptable = existing->CharToScriptableObject_Unsafe();
                        AvmDisplayObj* existingAvm = ToAvmDisplayObj(scriptable);
                        AS3::Object* parentObj = existingAvm->GetAS3Parent();
                        if (!scriptable->IsInstanceBasedNameFlagSet() && parentObj)
                        {
                            const ASString& currentName = scriptable->GetName();
                            parentObj->SetProperty(Multiname(GetAS3Root()->GetAVM()->GetPublicNamespace(), currentName),
                                Value(existingAvm->GetAS3Obj())).DoNotCheck();
                        }
                    }
                    return 0;
                }
                // otherwise a fresh instance replaces the object
                replaceAtDepth = 1;
            }
        }
    }
    else
    {
        replaceAtDepth = 1;
    }
    sprite->SetDirtyFlag();
    Ptr<DisplayObjectBase> created = *GetAS3Root()->GetASSupport()->CreateCharacterInstance
        (GetMovieImpl(), ccinfo, sprite, pos.CharacterId, defType);
    InteractiveObject* interactive = created->CharToInteractiveObject();
    bool named = 0;
    created->SetScale9GridExists(false);
    const InteractiveObject* ancestor = created->GetParent();
    while (ancestor)
    {
        if (ancestor->HasScale9Grid())
        {
            created->SetScale9GridExists(true);
            created->PropagateScale9GridExists();
            break;
        }
        ancestor = ancestor->GetParent();
    }
    if (interactive)
    {
        if (!name.IsEmpty())
        {
            interactive->SetOriginalName(name);
            named = 1;
        }
        if (origChar)
        {
            // a duplicated character takes the original's internal data
            interactive->CloneInternalData(origChar);
        }
    }
    // an object not placed by the timeline does not follow it
    if (!(addFlags & DisplayList::Flags_PlaceObject))
        created->CharToScriptableObject_Unsafe()->SetAcceptAnimMoves(false);
    else
        created->CharToScriptableObject_Unsafe()->SetTimelineObjectFlag(true);
    created->SetCreateFrame(createAt);
    addFlags &= ~DisplayList::Flags_ReplaceIfDepthIsOccupied;
    if (replaceAtDepth)
        addFlags |= DisplayList::Flags_ReplaceIfDepthIsOccupied;
    if (pos.HasClassName())
    {
        ToAvmDisplayObj(created->CharToScriptableObject_Unsafe())->InitClassName(pos.ClassName);
    }
    sprite->GetDisplayList().AddDisplayObject(GetSprite(), pos, created.GetPtr(), addFlags);
    AvmDisplayObj* avm = ToAvmDisplayObj(created->CharToScriptableObject_Unsafe());
    avm->SetAppDomain(*AppDomain);
    if (avm->CreateASInstanceNoCtor())
    {
        if (!created->CharToScriptableObject_Unsafe()->IsInstanceBasedNameFlagSet() && avm->GetAS3Parent())
        {
            // the name property is set before the constructor runs
            GetAS3Obj()->SetProperty(Multiname(GetAS3Root()->GetAVM()->GetPublicNamespace(), name), Value(avm->GetAS3Obj())).DoNotCheck();
            if (GetAS3Root()->GetAVM()->IsException())
            {
                GetAS3Root()->GetAVM()->OutputAndIgnoreException();
                pDispObj->SetExecutionAborted();
            }
        }
        avm->CallCtor(true);
        // the constructor should have made the children
        if (created->IsSprite())
        {
            ToAvmSprite(created->CharToSprite_Unsafe())->CreateChildren();
        }
    }
    // sticky variables need a name
    if (named)
        GetAS3Root()->ResolveStickyVariables(interactive);
    if (interactive && named)
    {
        // a child named "hitArea" becomes the hit area
        if (name == GetAS3Root()->GetBuiltinsMgr().GetBuiltin(AS3Builtin_hitArea))
            sprite->SetHitArea(static_cast<Sprite*>(interactive));
    }
    if (interactive)
    {
        // the added-to-stage event of an interactive object
        ToAvmInteractiveObj(interactive)->OnAdded(true);
    }
    return created.GetPtr();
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
// src: PC_PDB_2019 0x142061100 (function name, parameter names)
// @f4-second-body 0x142061100
Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name) : Kind(Abc::MN_QName), Obj(&ns)
{
    SetRTNameUnsafe(name);
}
// src: PC_PDB_2019 0x1420cfcc0 (function name, parameter name)
// @f4-second-body 0x1420cfcc0
void Multiname::SetFromQName(const Value& nameVal)
{
    Instances::fl::QName* qname = static_cast<Instances::fl::QName*>(nameVal.GetObjectA());
    Name = qname->GetLocalName();
    PostProcessName(true);
    Obj = qname->Ns;
    setKind(static_cast<Abc::MultinameKind>(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
}
// src: PC_PDB_2019 0x1420d1dc0 (function name, parameter name)
// @f4-second-body 0x1420d1dc0
void Multiname::SetRTNameUnsafe(const Value& nameVal)
{
    if (IsQNameObject(nameVal))
        SetFromQName(nameVal);
    else
    {
        Name.AssignUnsafe(nameVal);
        PostProcessName(false);
    }
}
// src: PC_PDB_2019 0x1420bee50 (function name, parameter name, the local name)
// @f4-second-body 0x1420bee50
void Multiname::PostProcessName(const bool fromQName)
{
    if (Name.IsString() && !fromQName)
    {
        const ASString name = Name.AsString();
        if (!name.IsEmpty() && name[0] == '@')
        {
            SetAttr();
            Name = name.Substring(1, name.GetSize());
        }
    }
}
// A value holding an object, with a reference taken (the library defines it in its .cpp)
Value::Value(Object* v) : Flags(kObject), value(v)
{
    if (v)
        v->AddRef();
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
// src: PC_PDB_2019 0x1420b5180 (function name, parameter name)
// @f4-second-body 0x1420b5180
// A qualified-name instance (not its class) held as an object value
bool IsQNameObject(const Value& v)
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
}
}
}
