#include "f4_common.h"
#include <new>
#include <string.h>

extern bool Scaleform_GFx_AS3_VMAppDomain_Enabled;

namespace Scaleform {

typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef int SInt32;
typedef int64_t SInt64;
typedef size_t UPInt;

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr); // +0x60
};

class Memory {
public:
    static MemoryHeap* pGlobalHeap;
};

template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    Pickable(T* p, int) : pV(p) { if (pV) pV->AddRef(); }
    T* GetPtr() const { return pV; }
    T* pV;
};

template <class T, int SID>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayData()
    {
        this->Data = 0;
        this->Size = 0;
        this->Policy.Capacity = 0;
    }

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH {
public:
    void PushBack(const T& val) { Data.PushBack(val); }

    ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
};

namespace GFx {

struct ASStringNode {
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    UInt32 RefCount;
    UInt32 HashFlags;
    UInt32 Size;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* pstr);
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
};

class ASConstString {
public:
    explicit ASConstString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }
    UInt32 GetSize() const { return pNode->Size; }
    const char* ToCStr() const { return pNode->pData; }
    ASStringNode* SubstringNode(int start, int end) const;

    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) {}
};

namespace AS3 {

namespace Abc {
enum NamespaceKind {
    NS_Public = 0
};
enum MultinameKind {
    MN_QName = 0,
    MN_Attr = 8
};
} // namespace Abc

class VM;
class VMAppDomain;
class VMAbcFile;
struct TypeInfo;
struct ClassInfo;
struct MemberInfo;
struct ThunkInfo;

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();

    void AddRef() const
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }

    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* pRCC;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;
};

typedef RefCountBaseGC<328> GASRefCountBase;

template <class T>
class SPtr {
public:
    SPtr(T* v = 0) : pObject(v)
    {
        if (pObject)
            pObject->AddRef();
    }
    SPtr(Pickable<T> v) : pObject(v.GetPtr()) {}
    SPtr(const SPtr<T>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject && !(reinterpret_cast<uintptr_t>(pObject) & 1))
            pObject->Release();
    }

    void Pick(Pickable<T> v)
    {
        T* p = v.GetPtr();
        if (p != pObject)
        {
            if (pObject)
            {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
            pObject = p;
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kThunkFunction = 9,
        kString = 10,
        kObject = 11,
        kClass = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    struct WeakRef {
        UInt32 RefCount;
    };

    struct Extra {
        Extra() : pWeakProxy(0) {}
        WeakRef* pWeakProxy;
    };

    struct VU {
        union {
            ASStringNode* VStr;
            GASRefCountBase* VObj;
            void* first;
        };
        union {
            GASRefCountBase* VObj2;
            void* second;
        };
    };

    Value() : Flags(0) {}
    Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & 0x1f; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return static_cast<bool>((Flags >> 9) & 1); }

    void AddRef() const
    {
        if (IsWeakRef())
        {
            ++Bonus.pWeakProxy->RefCount;
        }
        else
        {
            switch (GetKind())
            {
            case kString:
                value.VStr->AddRef();
                break;
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                if (value.VObj)
                    value.VObj->AddRef();
                break;
            case 16:
            case 17:
                if (value.VObj2)
                    value.VObj2->AddRef();
                break;
            default:
                break;
            }
        }
    }

    void Release()
    {
        if (IsWeakRef())
        {
            if (--Bonus.pWeakProxy->RefCount == 0)
                Memory::pGlobalHeap->Free(Bonus.pWeakProxy);
        }
        else
        {
            ReleaseInternal();
        }
    }

    void Assign(const ASString& v);

    static const Value& GetUndefined();

private:
    void ReleaseInternal();

public:
    UInt32 Flags;
    Extra Bonus;
    VU value;
};

const Value& Value::GetUndefined()
{
    static Value v;
    return v;
}

void Value::Assign(const ASString& v)
{
    if (IsRefCounted())
    {
        if (IsWeakRef())
        {
            if (--Bonus.pWeakProxy->RefCount == 0)
                Memory::pGlobalHeap->Free(Bonus.pWeakProxy);
            Flags &= ~0x21fu;
            Bonus.pWeakProxy = 0;
            value.first = 0;
            value.second = 0;
        }
        else
        {
            ReleaseInternal();
        }
    }
    ASStringNode* pNode = v.pNode;
    if (pNode == reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(pNode->pManager) + 0x68))
    {
        Flags = (Flags & ~0x1fu) | 12;
        value.first = 0;
    }
    else
    {
        Flags = (Flags & ~0x1fu) | 10;
        value.VStr = pNode;
        value.VStr->AddRef();
    }
}

void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VStr->Release();
        break;
    case 11:
        if (reinterpret_cast<uintptr_t>(value.VObj) & 1)
            value.VObj = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<uintptr_t>(value.VObj) - 1);
        else if (value.VObj)
            value.VObj->Release();
        break;
    case 12:
        if (reinterpret_cast<uintptr_t>(value.VObj) & 1)
            value.VObj = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<uintptr_t>(value.VObj) - 1);
        else if (value.VObj)
            value.VObj->Release();
        break;
    case 13:
        if (reinterpret_cast<uintptr_t>(value.VObj) & 1)
            value.VObj = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<uintptr_t>(value.VObj) - 1);
        else if (value.VObj)
            value.VObj->Release();
        break;
    case 14:
        if (reinterpret_cast<uintptr_t>(value.VObj) & 1)
            value.VObj = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<uintptr_t>(value.VObj) - 1);
        else if (value.VObj)
            value.VObj->Release();
        break;
    case 15:
        if (reinterpret_cast<uintptr_t>(value.VObj) & 1)
            value.VObj = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<uintptr_t>(value.VObj) - 1);
        else if (value.VObj)
            value.VObj->Release();
        break;
    case 16:
        if (reinterpret_cast<uintptr_t>(value.VObj2) & 1)
            value.VObj2 = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<uintptr_t>(value.VObj2) - 1);
        else if (value.VObj2)
            value.VObj2->Release();
        break;
    case 17:
        if (reinterpret_cast<uintptr_t>(value.VObj2) & 1)
            value.VObj2 = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<uintptr_t>(value.VObj2) - 1);
        else if (value.VObj2)
            value.VObj2->Release();
        break;
    default:
        break;
    }
}

class Multiname {
public:
    Multiname(const VM& vm, const TypeInfo& ti);
    Multiname(const Multiname& other)
        : Kind(other.Kind)
        , Obj(other.Obj)
        , Name(other.Name)
    {
    }
    ~Multiname() {}

    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

struct TypeInfo {
    UInt32 Flags;
    UInt16 InstanceSize;
    UInt16 ClassMethodNum;
    UInt16 ClassMemberNum;
    UInt16 InstanceMethodNum;
    UInt16 InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;

    bool IsDynamicObject() const { return static_cast<bool>((Flags >> 1) & 1); }
    bool IsFinal() const { return static_cast<bool>((Flags >> 3) & 1); }
    bool IsInterface() const { return static_cast<bool>((Flags >> 4) & 1); }
};

struct ClassInfo {
    const TypeInfo* Type;
    void* Factory;
    const ThunkInfo* ClassMethod;
    const MemberInfo* ClassMember;
    const ThunkInfo* InstanceMethod;
    const MemberInfo* InstanceMember;
};

struct MemberInfo {
    const char* Name;
    const char* NamespaceName;
    UInt32 Bits;
};

struct ThunkInfo {
    void* Method;
    const TypeInfo** ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Bits;
    const void* DefArgValue;
};

namespace Instances {
namespace fl {
class Namespace : public GASRefCountBase {};
} // namespace fl
} // namespace Instances

class Traits;

namespace ClassTraits {
class Traits;
} // namespace ClassTraits

namespace InstanceTraits {
class Traits;
namespace fl {
class Namespace;
} // namespace fl
} // namespace InstanceTraits

class StringManager {
public:
    ASString CreateString(const char* pstr)
    {
        ASStringManager* mgr = pStringManager;
        return ASString(mgr->CreateStringNode(pstr));
    }
    ASString CreateConstString(const char* pstr)
    {
        return ASString(pStringManager->CreateConstStringNode(pstr, strlen(pstr), 0));
    }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

struct VMFile {
    uint8_t pad[0x30];
    VMAppDomain* AppDomain;
};

struct CallFrame {
    uint8_t pad00[0x28];
    VMFile* pFile;
    uint8_t pad30[0x58];
};

struct CallStackArray {
    UPInt GetSize() const { return Size; }
    const CallFrame& Back() const { UPInt idx = Size - 1; return Pages[idx >> 6][idx & 0x3f]; }
    uint8_t pad00[0x8];
    UPInt Size;
    uint8_t pad10[0x10];
    CallFrame** Pages;
};

class Traits : public GASRefCountBase {
public:
    Traits(VM& _vm, const Traits* pt, bool isDynamic, bool isFinal);

    void AddSlot(const MemberInfo& mi);

protected:
    static const ClassTraits::Traits* RetrieveParentClassTraits(VM& vm, const ClassInfo& ci, VMAppDomain& appDomain);
    void Add2VT(const ClassInfo& ci, const ThunkInfo& ti);

public:
    void SetIsInterface() { Flags |= 4; }
    VM& GetVM() const { return *pVM; }

    uint8_t SlotsPad[0x40];
    UInt32 MemSize;      // +0x68
    uint32_t pad6c;
    SInt64 Flags;        // +0x70
    UInt32 TraitsType;   // +0x78
    uint32_t pad7c;
    VM* pVM;             // +0x80
    uint8_t rest[0x40];  // +0x88..+0xc8
};

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    InstanceTraits::Traits* ITraits; // +0xc8
};
} // namespace ClassTraits

namespace InstanceTraits {

namespace fl {
class Namespace : public GASRefCountBase {
public:
    Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
};
} // namespace fl

class Traits : public AS3::Traits {
public:
    Traits(Pickable<Instances::fl::Namespace> ns, VM& vm, const Traits* pt, bool isDynamic, bool isFinal)
        : AS3::Traits(vm, pt, isDynamic, isFinal)
        , Ns(ns)
    {
    }

    SPtr<Instances::fl::Namespace> Ns; // +0xc8
};

class CTraits : public Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
    virtual ~CTraits();

protected:
    virtual void AddInterfaceSlots2This(VMAbcFile* file_ptr, Traits& This);

    static __forceinline const Traits* GetParentInstanceTraits(VM& vm, const ClassInfo& ci, VMAppDomain& appDomain);
    static __forceinline Pickable<Instances::fl::Namespace> MakeNamespace(VM& vm, const ClassInfo& ci);

    const ClassInfo& CI;                                // +0xd0
    ArrayLH<Multiname, 2, ArrayDefaultPolicy> ImplementsInterfaces; // +0xd8
};

} // namespace InstanceTraits

class VM {
public:
    VMAppDomain& GetCurrentAppDomain() const
    {
        // Q14: Bind the fallback by reference so only the selected domain is read.
        VMAppDomain* const& current = CurrentDomain;
        if (CallStack.GetSize() != 0 && Scaleform_GFx_AS3_VMAppDomain_Enabled)
            return *CallStack.Back().pFile->AppDomain;
        return *current;
    }

    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
    InstanceTraits::fl::Namespace& GetITraitsNamespace() const { return *reinterpret_cast<InstanceTraits::fl::Namespace*>(TraitsNamespace->ITraits); }

    Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
    {
        if (uri.GetSize() == 0)
            return Pickable<Instances::fl::Namespace>(PublicNamespace, 0);
        InstanceTraits::fl::Namespace& nsTraits = GetITraitsNamespace();
        return nsTraits.MakeInternedInstance(kind, uri, Value::GetUndefined());
    }

    uint8_t pad00[0x10];
    StringManager& StringManagerRef;           // +0x10
    uint8_t pad18[0xd0];
    CallStackArray CallStack;                  // +0xe8 (Size at +0xf0, Pages at +0x108)
    uint8_t pad110[0x90];
    VMAppDomain* CurrentDomain;                // +0x1a0
    Instances::fl::Namespace* PublicNamespace; // +0x1a8
    uint8_t pad1b0[0x30];
    ClassTraits::Traits* TraitsNamespace;      // +0x1e0
};

Multiname::Multiname(const VM& vm, const TypeInfo& ti)
    : Kind(Abc::MN_QName)
    , Obj(0)
    , Name()
{
    StringManager& sm = vm.GetStringManager();
    {
        ASString uri = sm.CreateConstString(ti.PkgName);
        Pickable<Instances::fl::Namespace> ns = vm.MakeInternedNamespace(Abc::NS_Public, uri);
        Obj.Pick(Pickable<GASRefCountBase>(ns.GetPtr()));
    }
    {
        ASString nm = sm.CreateConstString(ti.Name);
        Name.Assign(nm);
    }
    if (Name.GetKind() == Value::kString)
    {
        ASString nm(Name.value.VStr);
        if (nm.GetSize() != 0 && nm.ToCStr()[0] == '@')
        {
            Kind = static_cast<Abc::MultinameKind>(Kind | Abc::MN_Attr);
            ASString sub(nm.SubstringNode(1, nm.GetSize()));
            Name.Assign(sub);
        }
    }
}

namespace InstanceTraits {

__forceinline Pickable<Instances::fl::Namespace> CTraits::MakeNamespace(VM& vm, const ClassInfo& ci)
{
    const char* pkg = ci.Type->PkgName ? ci.Type->PkgName : "";
    ASString uri = vm.GetStringManager().CreateString(pkg);
    return vm.MakeInternedNamespace(Abc::NS_Public, uri);
}

__forceinline const Traits* CTraits::GetParentInstanceTraits(VM& vm, const ClassInfo& ci, VMAppDomain& appDomain)
{
    const ClassTraits::Traits* ct = AS3::Traits::RetrieveParentClassTraits(vm, ci, appDomain);
    // Q14: Keep the null parent separate from the instance-traits lookup.
    const Traits* noParent = nullptr;
    if (!ct)
        return noParent;
    return ct->ITraits;
}

// src: PC_PDB_2019 0x14205ef80
CTraits::CTraits(VM& vm, const ClassInfo& ci)
    : Traits(MakeNamespace(vm, ci), vm, GetParentInstanceTraits(vm, ci, vm.GetCurrentAppDomain()), ci.Type->IsDynamicObject(), ci.Type->IsFinal())
    , CI(ci)
{
    MemSize = ci.Type->InstanceSize;

    const int memberNum = ci.Type->InstanceMemberNum;
    for (UInt8 i = 0; i < memberNum; ++i)
        AddSlot(ci.InstanceMember[i]);

    const int methodNum = ci.Type->InstanceMethodNum;
    for (UInt8 i = 0; i < methodNum; ++i)
        Add2VT(ci, ci.InstanceMethod[i]);

    const TypeInfo* ti = ci.Type;
    if (ti->IsInterface())
        SetIsInterface();

    if (ti->Implements)
    {
        UPInt i = 0;
        for (; ti->Implements[i] != 0; ++i)
        {
            Multiname mn(GetVM(), *ti->Implements[i]);
            ImplementsInterfaces.PushBack(mn);
        }
        if (i > 0)
            CTraits::AddInterfaceSlots2This(0, *this);
    }
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
