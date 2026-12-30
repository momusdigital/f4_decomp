#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>

// src: PDB 1.10.155 0x1420bad50 (function name, the local v)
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

// src: PDB 1.10.155 (Alloc, AllocInHeap, Free)
class Memory
{
public:
    static void* Alloc(size_t size, size_t alignment) { return Scaleform_Memory_pGlobalHeap->Alloc(size, alignment, 0); }
    static void* AllocInHeap(MemoryHeap* heap, size_t size, size_t alignment) { return heap->Alloc(size, alignment, 0); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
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

// the default instruction set (the PDB has no typedef records: our own word)
typedef SSE::InstructionSet ActiveSet;
}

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

// src: PDB 1.10.155 (class template; the members are one gap here)
template <class T, int Count, class Policy>
class ArrayLH
{
    unsigned char unknown000[0x18];
};

class String;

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

// src: PDB 1.10.155 (class, base)
class RefCountNTSImpl : public RefCountNTSImplCore
{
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

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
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
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}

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
        return (const ASString&)GetBuiltinNodeHolder(type);
    }

    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
    ASString CreateString(const char* pstr, size_t length) const { return pStringManager->CreateString(pstr, length); }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

// the manager's creators, once the string class is complete
// src: PC_PDB_2019 0x14208a080 (function name)
inline ASString ASStringManager::CreateConstString(const char* pstr)
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}

// src: PDB 1.10.155 (function name)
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

class ASRefCountCollector;
class STPtr;
class Value;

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
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class T>
    friend class SPtr;
    template <class T>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

protected:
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
    T* operator->() const { return pObject; }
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

    mutable T* pObject;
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

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}
    operator bool() const { return Result; }
    bool operator!() const { return !Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, the Hint enumeration, GetKind, IsString, IsObject, IsPrimitive, GetObjectA, AsString, operator=, Assign,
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

    enum Hint
    {
        hintNone = 0,
        hintNumber = 1,
        hintString = 2
    };

    static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
    bool IsPrimitive() const { return IsPrimitive(GetKind()); }

    // exchanges every field of two values; no reference is taken or let go
    void Swap(Value& other)
    {
        const unsigned long savedFlags = other.Flags;
        const Extra savedBonus = other.Bonus;
        const VU savedValue = other.value;

        other.Flags = Flags;
        other.Bonus = Bonus;
        other.value = value;

        Flags = savedFlags;
        Bonus = savedBonus;
        value = savedValue;
    }

    Value& operator=(const ASString& v)
    {
        Assign(v);
        return *this;
    }

    void Assign(const ASString& v);
    static const Value& GetNull();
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

    // defined inline in the class, as in the library
    inline void Release()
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

// src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 10, GetTraits, GetVM,
// GetStringManager, GetDefaultValueUnsafe); the members after pTraits are one gap
class Object : public GASRefCountBase
{
public:
    virtual CheckResult SetProperty(const Multiname&, const Value&);
    virtual CheckResult GetProperty(const Multiname&, Value&);
    virtual void GetDynamicProperty(AbsoluteIndex, Value&);
    virtual bool HasProperty(const Multiname&, bool);
    virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
    virtual CheckResult DeleteProperty(const Multiname&);
    virtual void Call(const Value&, Value&, unsigned int, const Value* const);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);

    const Traits& GetTraits() const { return *pTraits; }
    BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }
    VM& GetVM() const { return GetTraits().GetVM(); }
    StringManager& GetStringManager() const;

    CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);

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

// A value holding an object, with a reference taken (the library defines it in its .cpp)
Value::Value(Object* v) : Flags(kObject), value(v)
{
    if (v)
        v->AddRef();
}

// src: PC_PDB_2019 0x142081560 (function name, parameter name)
// @f4-second-body 0x142081560
// An object over a value that holds no reference, the object's reference taken
void Value::AssignUnsafe(Object* v)
{
    SetKind(kObject);
    value = v;

    if (v)
        v->AddRef();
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

// src: PC_PDB_2019 0x1420b5180 (function name, parameter name)
// @f4-second-body 0x1420b5180
// A qualified-name instance (not its class) held as an object value
bool IsQNameObject(const Value& v)
{
    bool isQName = false;

    if (v.IsObject() && v.GetObjectA())
    {
        const Traits& traits = v.GetObjectA()->GetTraits();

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

// src: PDB 1.10.155 (enumeration and the enumerators of the event names this text uses)
enum BuiltinType
{
    AS3Builtin_added = 29,
    AS3Builtin_addedToStage = 30,
    AS3Builtin_removed = 31,
    AS3Builtin_removedFromStage = 32,
    AS3Builtin_enterFrame = 34,
    AS3Builtin_frameConstructed = 35,
    AS3Builtin_exitFrame = 36
};

// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, members StringManagerRef, HandleException, GlobalObjects, SystemDomain, CurrentDomain,
// PublicNamespace and TraitsClassClass, GetStringManager, IsException, GetPublicNamespace, OutputAndIgnoreException);
// the members between are gaps
class VM
{
public:
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }
    Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

    void OutputAndIgnoreException();

    unsigned char unknown000[0x10];
    StringManager& StringManagerRef;
    unsigned char unknown018[0x90];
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
    unsigned char unknown1d8[0xf8];
};

// src: PDB 1.10.155 (function name)
// The string manager of the object's VM
inline StringManager& Object::GetStringManager() const
{
    return GetVM().GetStringManager();
}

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

}

class MovieImpl;
class InteractiveObject;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

// src: PDB 1.10.155 (class, member Id, the event codes this text uses); the members after Id are one gap
class EventId
{
public:
    enum IdCode
    {
        Event_Load = 1,
        Event_EnterFrame = 2,
        Event_Initialize = 0x200,
        Event_Construct = 0x40000,
        Event_Added = 0x100000f,
        Event_Removed = 0x1000010,
        Event_Activate = 0x1000011,
        Event_Deactivate = 0x1000012,
        Event_Render = 0x1000013,
        Event_Resize = 0x1000014,
        Event_FrameConstructed = 0x1000015,
        Event_ExitFrame = 0x1000016
    };

    unsigned long Id;
    unsigned char unknown004[0x10];
};

// src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, CheckAvm); the members after it are
// one gap
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*);
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
    virtual bool CheckAvm() = 0;

protected:
    MovieImpl* pMovieImpl;
    unsigned char unknown018[0x10];
};

// src: PDB 1.10.155 (class template, slot 0)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (class, bases, members pASRoot, Depth and pParent, the slots OnEventLoad and OnEventUnload,
// SetDepth, GetParent, GetASMovieRoot); the other members are gaps
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknownVirtual040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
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
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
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

    void SetDepth(int d) { Depth = d; }
    InteractiveObject* GetParent() const { return pParent; }
    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[4];
    int Depth;
    unsigned char unknown030[8];
    InteractiveObject* pParent;
    unsigned char unknown040[0x2a];
    unsigned short Flags;
    unsigned char unknown06c;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];

public:
    bool IsUnloadQueuedUp() const { return Depth < -1; }
    bool IsUnloaded() const { return (Flags & 0x10) != 0; }
    void SetUnloading(bool v = true)
    {
        (v) ? (Flags |= 0x1000) : (Flags &= ~0x1000);
    }
    void SetUnloaded(bool v = true)
    {
        if (!v) SetUnloading(false);
        (v) ? (Flags |= 0x10) : (Flags &= ~0x10);
    }
    void SetParent(InteractiveObject* parent) { pParent = parent; }
};

// src: PDB 1.10.155 (class, base, the flag masks, member Flags, the slots OnEventLoad and OnEventUnload,
// IsInstanceBasedNameFlagSet, SetExecutionAborted, GetName, IsTimelineObjectFlagSet); the members before Flags are
// one gap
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
    bool IsInstanceBasedNameFlagSet() const { return (Flags & Mask_InstanceBasedName) != 0; }
    void SetExecutionAborted() { Flags |= Mask_ExecutionAborted; }

    virtual void OnEventLoad();
    virtual void OnEventUnload();

    ASString GetName() const;

    bool IsTimelineObjectFlagSet() const { return (Flags & Mask_TimelineObject) != 0; }
};

// src: PDB 1.10.155 (class, base)
class InteractiveObject : public DisplayObject
{
};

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
    virtual const char* GetAbsolutePath(String*) const = 0;
    virtual bool HasEventHandler(const EventId&) const = 0;
    virtual bool OnEvent(const EventId&) = 0;
    virtual void OnEventLoad() = 0;
    virtual void OnEventUnload() = 0;
    virtual bool OnUnloading(bool) = 0;
};

namespace AS3
{
class ASVM;
class MovieRoot;

// src: PDB 1.10.155 (class, base)
class Class : public Object
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public AS3::Object
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
class Event : public fl::Object
{
public:
    ASString Type;
    SPtr<fl::Object> CurrentTarget;
    SPtr<fl::Object> Target;
    unsigned int Phase;
};

// src: PDB 1.10.155 (class, base, CreateEventObject, the two Dispatch overloads, DispatchToTarget,
// MayHaveEnterFrameHandler, HasEventHandler, MayHaveActivateHandler, MayHaveRenderHandler); the members are one gap
class EventDispatcher : public fl::Object
{
public:
    SPtr<Event> CreateEventObject(const ASString&, bool, bool);

    bool Dispatch(const EventId&, GFx::DisplayObject*);
    bool Dispatch(Event*, GFx::DisplayObject*);
    bool DispatchToTarget(const ASString&, fl::Object*, bool, GFx::DisplayObject*);

    bool MayHaveEnterFrameHandler() const;
    bool HasEventHandler(const ASString&, bool) const;
    bool MayHaveActivateHandler() const;
    bool MayHaveRenderHandler() const;

    unsigned char unknown040[0x18];
};

// Three of the dispatcher's handler tests are called through their addresses: the shared map names none of them
// rightly.
// src: PC_PDB_2019 Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveFrameConstructedHandler (no map name; PDB 1.10.155: EventDispatcher::MayHaveFrameConstructedHandler() const)
bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveFrameConstructedHandler(const EventDispatcher* self);

// src: PC_PDB_2019 Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveExitFrameHandler (no map name; PDB 1.10.155: EventDispatcher::MayHaveExitFrameHandler() const)
bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveExitFrameHandler(const EventDispatcher* self);

// src: PC_PDB_2019 Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveDeactivateHandler (PDB 1.10.155: EventDispatcher::MayHaveDeactivateHandler() const; the shared map
// gives this address only its sibling's name)
bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveDeactivateHandler(const EventDispatcher* self);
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

namespace Classes
{
namespace fl_events
{
// src: PDB 1.10.155 (class, base, CreateEventObject)
class EventDispatcher : public Class
{
public:
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString&, bool, bool);
};
}
}

// src: PDB 1.10.155 (class, base, member EventDispatcherClass); the members around it are gaps
class ASVM : public VM
{
public:
    unsigned char unknown2d0[0xd8];
    SPtr<Class> EventDispatcherClass;
    unsigned char unknown3b0[0x18];
};

// src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr, GetAVM, CreateEventObject); the
// members between are gaps
class MovieRoot : public ASMovieRootBase
{
public:
    const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);

private:
    unsigned char unknown028[0x20];
    AutoPtr<ASVM> pAVM;
    unsigned char unknown058[0x108];
    StringManager BuiltinsMgr;
};

// src: PC_PDB_2019 0x14208a340 (function name, parameter names)
// @f4-second-body 0x14208a340
// The machine is checked first; the event class of the movie's virtual machine then makes the event
SPtr<Instances::fl_events::Event> MovieRoot::CreateEventObject(const ASString& type, bool bubbles, bool cancelable)
{
    CheckAvm();
    Classes::fl_events::EventDispatcher& dispatcherClass =
        static_cast<Classes::fl_events::EventDispatcher&>(*GetAVM()->EventDispatcherClass.GetPtr());
    return dispatcherClass.CreateEventObject(type, bubbles, cancelable);
}

// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, the slot PropagateEvent, GetDispObj, GetAS3Root, GetParent, GetAS3Parent, GetName, CreateASInstanceNoCtor,
// CallCtor, GetAS3Obj, GetAVM, IsStageAccessible, FireEvent); the slots before PropagateEvent are unnamed
class AvmInteractiveObj;

// src: PDB 1.10.155 (class, bases, members and slots listed in the comment above its forward declaration)
class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void PropagateEvent(const Instances::fl_events::Event&, bool = true);

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }
    MovieRoot* GetAS3Root() const;

    InteractiveObject* GetParent() const
    {
        return pDispObj->GetParent();
    }

    Instances::fl_display::DisplayObject* GetAS3Parent() const;
    AvmInteractiveObj* GetAvmParent() const;
    void OnDetachFromTimeline();
    virtual void OnEventUnload();
    ASString GetName() const { return pDispObj->GetName(); }

    bool CreateASInstanceNoCtor();
    unsigned int CallCtor(bool);

    // the script object of the display object; a pointer with its low bit set is read without it
    Instances::fl_display::DisplayObject* GetAS3ObjSafe() const { return GetAS3Obj(); }
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;

    ASVM* GetAVM();
    bool IsStageAccessible() const;

    void FireEvent(const EventId& id);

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
};

// src: PC_PDB_2019 0x1420a0940 (function name)
// @f4-second-body 0x1420a0940
MovieRoot* AvmDisplayObj::GetAS3Root() const
{
    return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
}

// src: PC_PDB_2019 0x1420a1790 (function name)
// @f4-second-body 0x1420a1790
// The movie root checks its virtual machine first; the machine is then read from the root again
ASVM* AvmDisplayObj::GetAVM()
{
    GetAS3Root()->CheckAvm();
    return GetAS3Root()->GetAVM();
}

// src: PDB 1.10.155 (GetAS3Obj); the library declares it inline and defines it after the class
inline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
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


// src: PDB 1.10.155 0x1420bad50 (function name, the local v)
// written after the Scaleform GFx 4.3 source, in our own words
void AvmDisplayObj::OnEventUnload()
{
    if (!pDispObj->IsUnloadQueuedUp())
    {
        if (!pDispObj->IsInstanceBasedNameFlagSet() && pDispObj->IsTimelineObjectFlagSet())
        {
            if (GetAS3Parent())
            {
                AvmInteractiveObj* parent = GetAvmParent();
                Instances::fl_display::DisplayObject* parentObj = parent->GetAS3ObjSafe();
                if (reinterpret_cast<unsigned __int64>(parentObj) & 1)
                    parentObj = reinterpret_cast<Instances::fl_display::DisplayObject*>(
                        reinterpret_cast<unsigned __int64>(parentObj) - 1);

                const ASString& name = GetName();
                Value v;
                parentObj->GetProperty(
                    Multiname(GetAS3Root()->GetAVM()->GetPublicNamespace(), name), v).DoNotCheck();
                if (GetAS3Root()->GetAVM()->IsException())
                {
                    GetAS3Root()->GetAVM()->OutputAndIgnoreException();
                    parent->GetDispObj()->SetExecutionAborted();
                }
                else if (v.IsObject() && v.GetObjectA() == GetAS3Obj())
                {
                    parentObj->SetProperty(
                        Multiname(GetAS3Root()->GetAVM()->GetPublicNamespace(), name),
                        Value::GetNull()).DoNotCheck();
                    if (GetAS3Root()->GetAVM()->IsException())
                    {
                        GetAS3Root()->GetAVM()->OutputAndIgnoreException();
                        parent->GetDispObj()->SetExecutionAborted();
                    }
                }
            }
        }
        OnDetachFromTimeline();
    }
    else
    {
        if (pDispObj->IsUnloaded())
            pDispObj->SetParent(0);
        pDispObj->SetUnloaded(false);
    }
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

