// Functions of Scaleform/gfx/as3/obj/net/as3_obj_net_socket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <cstring>
#include "shared/CheckResult.h"
#include "shared/ThunkInfo.h"

// @f4 0x1421ba750  Scaleform/gfx/as3/obj/net/as3_obj_net_urlstream.cpp:102
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_MakeClassTraits {
// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void* PointerInHeap(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct LocalClassTraits;
struct LocalInstanceTraits;
struct ClassCopy;

struct ClassTraits;
struct InstanceTraits;

extern const char Scaleform_GFx_AS3_fl_net_URLStreamCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits* self, VM* machine, const void* classInfo);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(InstanceTraits* self, VM* machine, const void* classInfo);
void Scaleform_GFx_AS3_Class_ctor(ClassCopy*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraits(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, machine, &Scaleform_GFx_AS3_fl_net_URLStreamCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct LocalClass
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    LocalClass(ClassTraits* classTraits) { Scaleform_GFx_AS3_Class_ctor((ClassCopy*)this, (LocalClassTraits*)classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraits* pointer;

    explicit TraitsPointer(ClassTraits* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraits(vm));

    void* instanceMemory = heap->PointerInHeap(sizeof(InstanceTraits), 0);
    InstanceTraits* instanceTraits = instanceMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor((InstanceTraits*)instanceMemory, vm, &Scaleform_GFx_AS3_fl_net_URLStreamCI) : 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits((LocalClassTraits*)classTraits.pointer, (LocalInstanceTraits*)instanceTraits);

    new (heap) LocalClass(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_MakeClassTraits

// @f4 0x1421ba830  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_29 {
// src: PC_PDB_2019 0x1421ba830
// Scaleform AS3 thunk for Socket method 29 (a uint argument, returning a String): the result starts as the empty
// string and the argument as 0 (converted when given); unless the VM is handling an exception the method is called
// through the thunk's member-function pointer and, again unless it is, the string is assigned to the result value.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(const ASString& v);
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketMethod)(ASString& result, unsigned long a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_29;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

inline void BoxArgV(Value& arResult, const ASString& arValue)
{
    arResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 29, ASString, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
                                                                             const Value& obj, Value& result,
                                                                             unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<ASString, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_29)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_29

// @f4 0x1421ba8e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_14 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14)(void* self, void* out);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14_at_8;

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

struct ThunkInfo
{
    char data[0x30];
};

class Value
{
public:
    void AssignUnsafe(const ASString& s) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
    char pad[0xa8 - 0x18];
    bool HandleException;
};

namespace Instances { namespace fl_net { class URLRequest; } }

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV0_ASString
{
    UnboxArgV0_ASString(VM& v, Value& res) throw() : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node) {}
    VM* vm;
    Value* result;
    ASString r;
};

// src: PC_PDB_2019 0x1421ba8e0
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 14, ASString>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    char* self = (char*)obj.object;
    UnboxArgV0_ASString a(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14(self + Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14_at_8, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_14

// @f4 0x1421ba9b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_15 {
// src: PC_PDB_2019 0x1421ba9b0
// Scaleform AS3 thunk for URLRequest method 15 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod)(Value& result, const ASString& a0);
extern URLRequestMethod Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_15;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLRequest, 15, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_15)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_15

// @f4 0x1421baab0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_Array {
// src: PC_PDB_2019 0x1421baab0
// Scaleform AS3 thunk for URLRequest method 16 (a no-argument method returning a Array): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_net
{
struct URLRequestLink
{
};

class URLRequest : public Object, public URLRequestLink
{
};
}
}

namespace Instances
{
namespace fl
{
class Array : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod)(SPtr<Instances::fl::Array>& result);
extern URLRequestMethod Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_Array;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 16, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = reinterpret_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Array> > args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_Array)(args.r);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_Array

// @f4 0x1421babd0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:240
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_MakeClassTraits {
// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void* PointerInHeap(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

struct LocalClassTraits;
struct LocalInstanceTraits;
struct ClassCopy;

extern const char Scaleform_GFx_AS3_fl_net_URLVariablesCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_vftable;
extern const char Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(LocalClassTraits* self, VM* machine, const void* classInfo);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(LocalInstanceTraits* self, VM* machine, const void* classInfo);
void Scaleform_GFx_AS3_Class_ctor(ClassCopy* self, LocalClassTraits* classTraits);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits* self, LocalInstanceTraits* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct LocalClassTraits
{
    const void* vtable;
    uint8_t unk08[0xc8];

    LocalClassTraits(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, machine, &Scaleform_GFx_AS3_fl_net_URLVariablesCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits of this class.
struct LocalInstanceTraits
{
    const void* vtable;
    uint8_t unk08[0xe8];

    LocalInstanceTraits(VM* machine)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, machine, &Scaleform_GFx_AS3_fl_net_URLVariablesCI);
        vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// The class object itself, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint8_t unk08[0x48];

    ClassCopy(LocalClassTraits* classTraits) { Scaleform_GFx_AS3_Class_ctor(this, classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    LocalClassTraits* pointer;

    explicit TraitsPointer(LocalClassTraits* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) LocalClassTraits(vm));

    LocalInstanceTraits* instanceTraits = new (heap) LocalInstanceTraits(vm);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(classTraits.pointer, instanceTraits);

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_MakeClassTraits

// @f4 0x1421bad90  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLVariables {
// src: PC_PDB_2019 0x1421bad90
// Scaleform AS3 thunk for URLVariables method 0 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLVariables;
}
}

typedef void (Instances::fl_net::URLVariables::*URLVariablesMethod)(Value& result, const ASString& a0);
extern URLVariablesMethod Scaleform_GFx_AS3_ThunkFunc1_Method_URLVariables;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLVariables, 0, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLVariables* self = reinterpret_cast<Instances::fl_net::URLVariables*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_URLVariables)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLVariables

// @f4 0x1421bae90  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_17_Array {
// src: PC_PDB_2019 0x1421bae90
// Scaleform AS3 thunk for URLRequest method 17 (one Array argument, result written straight into the result value):
// coerces the argument to a Array (null when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class Value
{
public:
    enum
    {
        kKindMask = 0x1f,
        kWeakRef = 0x200
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kUndefined = 0
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseWeakRef();
    void ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}
namespace Instances
{
namespace fl
{
class Array;
}
}

extern const TypeInfo Scaleform_GFx_AS3_fl_ArrayTI;   // the Array class's type info

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod)(const Value& result,
                                                             Instances::fl::Array* a0);
extern URLRequestMethod Scaleform_GFx_AS3_ThunkFunc1_Method_17_Array;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, Scaleform_GFx_AS3_fl_ArrayTI, argv[0], a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLRequest, 17, const Value, Instances::fl::Array*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl::Array*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl::Array*>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_17_Array)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_17_Array

// @f4 0x1421bb070  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLVariables {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance URLVariables;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<URLVariables, 1, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLVariables::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLVariables)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 1 of URLVariables on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bb070
template <>
void ThunkFunc0<Instances::fl_net::URLVariables, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLVariables* obj = static_cast<Instances::fl_net::URLVariables*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLVariables)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLVariables

// @f4 0x1421bb0e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_18 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance URLRequest;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<URLRequest, 18, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLRequest::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_18)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 18 of URLRequest on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bb0e0
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 18, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = static_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_18)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_18

// @f4 0x1421bb1e0  Scaleform/gfx/as3/as3_marshalling.h:2710
namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_fl_net {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct LocalVM;
struct ASString;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);
extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* val);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);
extern const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
extern void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);

struct ASStringManager;
struct ASStringNode {
    uint64_t unk00;
    ASStringManager* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager {
    uint8_t unk00[0x40];
    ASStringNode emptyNode;
    uint8_t unk60[0x08];
    ASStringNode nullNode;
};

struct ASString {
    ASStringNode* pNode;

    __forceinline ASString(ASStringNode* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString(ASStringNode* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString() {
        ASStringNode* n = pNode;
        if (--n->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU() {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value(const Value& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&o);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder {
    uint8_t unk00[0x208];
    ASStringManager* stringMgr;
};
struct LocalVM {
    uint8_t unk00[0x10];
    StringMgrHolder* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs1 {
    ASString d1;
    __forceinline DefArgs1(const ASString& p1) : d1(p1) {}
};
struct DefArgs2 : DefArgs1 {
    Value d2;
    __forceinline DefArgs2(const ASString& p1, const Value& p2) : DefArgs1(p1), d2(p2) {}
};
struct DefArgs3 : DefArgs2 {
    bool d3;
    __forceinline DefArgs3(const ASString& p1, const Value& p2, bool p3) : DefArgs2(p1, p2), d3(p3) {}
};
struct DefArgs4 : DefArgs3 {
    int32_t d4;
    __forceinline DefArgs4(const ASString& p1, const Value& p2, bool p3, int32_t p4) : DefArgs3(p1, p2, p3), d4(p4) {}
};
struct DefArgs5 : DefArgs4 {
    bool d5;
    __forceinline DefArgs5(const ASString& p1, const Value& p2, bool p3, int32_t p4, bool p5) : DefArgs4(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5 DefArgs;

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct URLLoader : BaseA, BaseB {};

typedef void (URLLoader::*MethodPtr)(Value&, const ASString&, const Value&, bool, int32_t, bool);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc5_Method_fl_net;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    ASString a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxBase(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    const Value* a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV1(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    bool a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV2(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};
struct UnboxArgV4 : UnboxArgV3 {
    int32_t a4;

    __forceinline UnboxArgV4(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV3(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5 : UnboxArgV4 {
    bool a5;

    __forceinline UnboxArgV5(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV4(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};


struct ThunkInfo {
    static void Scaleform_GFx_AS3_ThunkFunc5_Func_fl_net(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421bb1e0
void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc5_Func_fl_net(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    URLLoader* obj = (URLLoader*)_this.value.vptr.p1;
    StringMgrHolder& sm = *vm.strHolder;
    DefArgs def_ags(ASString(&sm.stringMgr->emptyNode, 0), Value(Scaleform_GFx_AS3_Value_GetUndefined()), false, 0, false);
    UnboxArgV5 args(vm, result, argc, argv, def_ags);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc5_Method_fl_net)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_fl_net

// @f4 0x1421bb480  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_19 {
// src: PC_PDB_2019 0x1421bb480
// Scaleform AS3 thunk for URLRequest method 19 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod)(Value& result, const ASString& a0);
extern URLRequestMethod Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_19;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLRequest, 19, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_19)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_19

// @f4 0x1421bb630  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_20 {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct URLRequest : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (URLRequest::* const Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_20)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_20(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    URLRequest* target = (URLRequest*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_20)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_20

// @f4 0x1421bb710  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLLoader {
// src: PC_PDB_2019 0x1421bb710
// Scaleform AS3 thunk for URLLoader method 2 (one URLRequest argument, result written straight into the result value):
// coerces the argument to a URLRequest (null when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class Value
{
public:
    enum
    {
        kKindMask = 0x1f,
        kWeakRef = 0x200
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kUndefined = 0
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLLoader;
}
}
namespace Instances
{
namespace fl_net
{
class URLRequest;
}
}

extern const TypeInfo Scaleform_GFx_AS3_fl_net_URLRequestTI;   // the URLRequest class's type info

typedef void (Instances::fl_net::URLLoader::*URLLoaderMethod)(const Value& result,
                                                             Instances::fl_net::URLRequest* a0);
extern URLLoaderMethod Scaleform_GFx_AS3_ThunkFunc1_Method_URLLoader;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, Scaleform_GFx_AS3_fl_net_URLRequestTI, argv[0], a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLLoader, 2, const Value, Instances::fl_net::URLRequest*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_net::URLLoader* self = reinterpret_cast<Instances::fl_net::URLLoader*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl_net::URLRequest*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_net::URLRequest*>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_URLLoader)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLLoader

// @f4 0x1421bb940  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_22 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance URLRequest;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<URLRequest, 22, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLRequest::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_22)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 22 of URLRequest on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bb940
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 22, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = static_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_22)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_22

// @f4 0x1421bb9b0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_SharedObject_0_Object {
// src: PC_PDB_2019 0x1421bb9b0
// Scaleform AS3 thunk for SharedObject method 0 (a no-argument method returning a Object): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_net
{
struct SharedObjectLink
{
};

class SharedObject : public Object, public SharedObjectLink
{
};
}
}

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod)(SPtr<Instances::fl::Object>& result);
extern SharedObjectMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_0_Object;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::SharedObject, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl_net::SharedObject* obj = reinterpret_cast<Instances::fl_net::SharedObject*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_0_Object)(args.r);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_SharedObject_0_Object

// @f4 0x1421bba60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_37 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;
class Value;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Value() {}

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
        return *this;
    }

    ~Value()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    Object* GetObject() const { return value.VS.first.VObj; }

    static const Value& GetUndefined();

private:
    enum Kind { kKindMask = 0x1f, kLastPrimitive = 9 };

    void AddRef() const
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    union V1U
    {
        long VInt;
        Object* VObj;
    };
    struct VStruct
    {
        V1U first;
        uint64_t second;
    };
    union VU
    {
        VStruct VS;
        uint64_t words[2];
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class T, int N, class R, class A>
struct ThunkFunc1
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_37)(Value&, const Value&);

// src: PC_PDB_2019 0x1421bba60
template<>
void ThunkFunc1<Instances::fl_net::Socket, 37, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_37)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_37

// @f4 0x1421bbba0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_23 {
// src: PC_PDB_2019 0x1421bbba0
// Scaleform AS3 thunk for URLRequest method 23 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod)(Value& result, const ASString& a0);
extern URLRequestMethod Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_23;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLRequest, 23, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_23)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_23

// @f4 0x1421bbca0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_SharedObject_1 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;
class Value;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Value() {}

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
        return *this;
    }

    ~Value()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    Object* GetObject() const { return value.VS.first.VObj; }

    static const Value& GetUndefined();

private:
    enum Kind { kKindMask = 0x1f, kLastPrimitive = 9 };

    void AddRef() const
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    union V1U
    {
        long VInt;
        Object* VObj;
    };
    struct VStruct
    {
        V1U first;
        uint64_t second;
    };
    union VU
    {
        VStruct VS;
        uint64_t words[2];
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class T, int N, class R, class A>
struct ThunkFunc1
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::SharedObject::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_1)(Value&, const Value&);

// src: PC_PDB_2019 0x1421bbca0
template<>
void ThunkFunc1<Instances::fl_net::SharedObject, 1, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_net::SharedObject* instance = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_1)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_SharedObject_1

// @f4 0x1421bbe50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_SharedObject_2_Object {
// src: PC_PDB_2019 0x1421bbe50
// Scaleform AS3 thunk for SharedObject method 2 (a no-argument method returning a Object): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_net
{
struct SharedObjectLink
{
};

class SharedObject : public Object, public SharedObjectLink
{
};
}
}

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod)(SPtr<Instances::fl::Object>& result);
extern SharedObjectMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_2_Object;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::SharedObject, 2, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl_net::SharedObject* obj = reinterpret_cast<Instances::fl_net::SharedObject*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_2_Object)(args.r);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_SharedObject_2_Object

// @f4 0x1421bbfe0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_40 {
// src: PC_PDB_2019 0x1421bbfe0
// Scaleform AS3 thunk for Socket method 40 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, const ASString& a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_40;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 40, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_40)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_40

// @f4 0x1421bc0e0  Scaleform/gfx/as3/obj/net/as3_obj_net_xmlsocket.cpp:64
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_MakeClassTraits {
struct ClassTraits;
struct InstanceTraits;
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void* PointerInHeap(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct LocalClassTraits;
struct LocalInstanceTraits;
struct LocalClass;

struct ClassTraitsCopy;
struct InstanceTraitsCopy;

extern const char Scaleform_GFx_AS3_fl_net_XMLSocketCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits*, Machine*, const void*);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(InstanceTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraitsCopy(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_XMLSocketCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    ClassCopy(ClassTraitsCopy* classTraits) { Scaleform_GFx_AS3_Class_ctor((LocalClass*)this, (LocalClassTraits*)classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraitsCopy* pointer;

    explicit TraitsPointer(ClassTraitsCopy* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraitsCopy(vm));

    void* instanceMemory = heap->PointerInHeap(sizeof(InstanceTraitsCopy), 0);
    InstanceTraitsCopy* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraitsCopy*>(Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<InstanceTraits*>((InstanceTraitsCopy*)instanceMemory), reinterpret_cast<Machine*>(vm), &Scaleform_GFx_AS3_fl_net_XMLSocketCI)) : 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits((LocalClassTraits*)classTraits.pointer, (LocalInstanceTraits*)instanceTraits);

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_MakeClassTraits

// @f4 0x1421bc1c0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:273
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_MakeClassTraits {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x70];
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo Scaleform_GFx_AS3_fl_net_NetConnectionCI;
extern void* Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_vftable[];
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_net {
// The instance traits of NetConnection.
class NetConnection : public InstanceTraits::fl_events::EventDispatcher {
public:
    NetConnection(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_vftable;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_net
} // namespace InstanceTraits

namespace Classes {
namespace fl_net {
// The class object of NetConnection.
class NetConnection : public Class {
public:
    NetConnection(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_net
} // namespace Classes

namespace ClassTraits {
namespace fl_net {
// The class traits of NetConnection.
class NetConnection : public ClassTraits::fl_events::EventDispatcher {
public:
    NetConnection(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_vftable;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of NetConnection.  src: PC_PDB_2019 0x1421bc1c0
Pickable<Traits> NetConnection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) NetConnection(vm, Scaleform_GFx_AS3_fl_net_NetConnectionCI));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_net::NetConnection(vm, Scaleform_GFx_AS3_fl_net_NetConnectionCI));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_net::NetConnection(*ctr.pV);
    return ctr;
}
} // namespace fl_net
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_MakeClassTraits

// @f4 0x1421bc3a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_41 {
// src: PC_PDB_2019 0x1421bc3a0
// Scaleform AS3 thunk for Socket method 41 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, const ASString& a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_41;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 41, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_41)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_41

// @f4 0x1421bc580  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_Socket_2 {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Socket : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Socket::* const Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_2)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_2(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    Socket* target = (Socket*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_2)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_Socket_2

// @f4 0x1421bc660  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_3 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance Socket;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<Socket, 3, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_3)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 3 of Socket on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bc660
template <>
void ThunkFunc0<Instances::fl_net::Socket, 3, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = static_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_3)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_3

// @f4 0x1421bc740  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_Object {
// src: PC_PDB_2019 0x1421bc740
// Scaleform AS3 thunk for NetConnection method 0 (a no-argument method returning a Object): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_net
{
struct NetConnectionLink
{
};

class NetConnection : public Object, public NetConnectionLink
{
};
}
}

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod)(SPtr<Instances::fl::Object>& result);
extern NetConnectionMethod Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_Object;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::NetConnection, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl_net::NetConnection* obj = reinterpret_cast<Instances::fl_net::NetConnection*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_Object)(args.r);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_Object

// @f4 0x1421bc810  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_4 {
// src: PC_PDB_2019 0x1421bc810
// Scaleform AS3 thunk for Socket method 4 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, const ASString& a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_4;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 4, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_4)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_4

// @f4 0x1421bc930  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_5 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance Socket;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<Socket, 5, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_5)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 5 of Socket on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bc930
template <>
void ThunkFunc0<Instances::fl_net::Socket, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = static_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_5)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_5

// @f4 0x1421bc9a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_NetConnection {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;
class Value;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance NetConnection;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Value() {}

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
        return *this;
    }

    ~Value()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    Object* GetObject() const { return value.VS.first.VObj; }

    static const Value& GetUndefined();

private:
    enum Kind { kKindMask = 0x1f, kLastPrimitive = 9 };

    void AddRef() const
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    union V1U
    {
        long VInt;
        Object* VObj;
    };
    struct VStruct
    {
        V1U first;
        uint64_t second;
    };
    union VU
    {
        VStruct VS;
        uint64_t words[2];
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class T, int N, class R, class A>
struct ThunkFunc1
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::NetConnection::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_NetConnection)(Value&, const Value&);

// src: PC_PDB_2019 0x1421bc9a0
template<>
void ThunkFunc1<Instances::fl_net::NetConnection, 1, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_net::NetConnection* instance = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_NetConnection)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_NetConnection

// @f4 0x1421bcb50  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_SharedObject_NetConnection {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }
                ASString CreateConstString(const char* pstr) { return ASString(GetStringManager()->CreateConstStringNode(pstr, strlen(pstr), 0)); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_net
                {
                    class NetConnection;
                }
            }
        }
    }
}

// NetConnection's type description
extern "C" const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_net_NetConnectionTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            __forceinline void ReadArg(VM& vm, const Value& v, Instances::fl_net::NetConnection*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_net_NetConnectionTI, r, v);
                to = static_cast<Instances::fl_net::NetConnection*>(r.GetObject());
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            struct ThunkInfo;

            namespace Instances
            {
                namespace fl_events
                {
                    // stand-in for the dispatcher base
                    class EventDispatcher
                    {
                    public:
                        void* unk00;
                    };
                }

                namespace fl_net
                {
                    class NetConnection;

                    // stand-in for the second base
                    class SharedObjectBase2
                    {
                    public:
                        void* unk00;
                    };

                    class SharedObject : public fl_events::EventDispatcher, public SharedObjectBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1>
            struct ThunkFunc2
            {
                typedef void (T::*TMethod)(R&, A0, A1);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

        }
    }
}

// SharedObject's method 9 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject, 9, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_net::NetConnection*, const Scaleform::GFx::ASString&>::TMethod Scaleform_GFx_AS3_ThunkFunc2_Method_SharedObject_NetConnection;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::TMethod& ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::GetMethod()
            {
                return Scaleform_GFx_AS3_ThunkFunc2_Method_SharedObject_NetConnection;
            }

            // src: PC_PDB_2019 0x1421bcb50
            template <>
            void ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Instances::fl_net::SharedObject* obj = static_cast<Instances::fl_net::SharedObject*>(_this.GetObject());
                DefArgs2<Instances::fl_net::NetConnection*, const ASString&> def_ags(0, vm.GetStringManager().CreateConstString("null"));
                UnboxArgV2<const Value, Instances::fl_net::NetConnection*, const ASString&> args(vm, result, argc, argv, def_ags);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_SharedObject_NetConnection

// @f4 0x1421bcd50  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1234
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_MakeClassTraits {
struct ClassTraits;
struct LocalClassTraits;
struct LocalClass;
struct InstanceTraits;
struct LocalInstanceTraits;
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void* PointerInHeap(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

struct ClassTraitsCopy;
struct InstanceTraitsCopy;
struct ClassCopy;

extern const char Scaleform_GFx_AS3_fl_net_SocketCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_vftable;
extern const char Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits*, Machine*, const void*);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(InstanceTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraitsCopy
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraitsCopy(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_SocketCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits of this class.
struct InstanceTraitsCopy
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraitsCopy(VM* machine)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<InstanceTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_SocketCI);
        vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// The class object itself, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint8_t unk08[0x48];

    ClassCopy(ClassTraitsCopy* classTraits) { Scaleform_GFx_AS3_Class_ctor(reinterpret_cast<LocalClass*>(this), reinterpret_cast<LocalClassTraits*>(classTraits)); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->PointerInHeap(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraitsCopy* pointer;

    explicit TraitsPointer(ClassTraitsCopy* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraitsCopy(vm));

    InstanceTraitsCopy* instanceTraits = new (heap) InstanceTraitsCopy(vm);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(reinterpret_cast<LocalClassTraits*>(classTraits.pointer), reinterpret_cast<LocalInstanceTraits*>(instanceTraits));

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_MakeClassTraits

// @f4 0x1421bce30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_NetConnection {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct NetConnection : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (NetConnection::* const Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_NetConnection)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_2(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    NetConnection* target = (NetConnection*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_NetConnection)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_NetConnection

// @f4 0x1421bcf10  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SharedObject_11 {
// src: PC_PDB_2019 0x1421bcf10 (Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp)
// ThunkFunc1<fl_net::SharedObject, 11, ASString, long>::Func: unboxes the int argument (default 0) and calls the
// native method, which returns a string; the string goes into the result unless the VM is raising an exception.

namespace Scaleform { namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode() throw();

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

// src: Scaleform SDK (ASStringManager, reduced to the empty string node)
class ASStringManager
{
public:
    void* pHeap;                    // 00
    void* pStringNodePages;         // 08
    void* pFreeStringNodes;         // 10
    void* pFreeTextBuffers;         // 18
    void* pTextBufferPages;         // 20
    void* pFileOpener;              // 28
    const char* pEmptyString;       // 30
    void* pLog;                     // 38
    ASStringNode EmptyStringNode;   // 40
};

namespace AS3 {

// src: Scaleform SDK (StringManager, reduced)
class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    ASString Builtins[65];              // 000 (the builtin strings)
    ASStringManager* pStringManager;    // 208
};

// src: Scaleform SDK (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r = true) : Result(r) {}

    bool Result;
};

// src: Scaleform SDK (AS3::Value, reduced)
class Value
{
public:
    void* GetObject() const { return pObject; }
    CheckResult Convert2Int32(long& result) const throw();
    void AssignUnsafe(const ASString& v) throw();

    unsigned int Flags;     // 00
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return StringManagerRef; }

    void* pVTable;                      // 00
    bool Initialized;                   // 08
    bool InDestructor;                  // 09
    bool LoadingAbcFile;                // 0a
    StringManager& StringManagerRef;    // 10
    void* GC;                           // 18
    void* UI;                           // 20
    int InInitializer;                  // 28
    void* MHeap;                        // 30
    void* XMLSupport_;                  // 38
    char OpStackRegistersScope[0x68];   // 40
    bool HandleException;               // a8
};

struct ThunkInfo;

// src: Scaleform SDK (DefArgs1<T1>)
template <class T1>
struct DefArgs1
{
    DefArgs1(T1 a1) : _1(a1) {}

    T1 _1;
};

// src: Scaleform SDK (UnboxArgV0<R>: the result holder)
template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r(this->vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& vm;           // 00
    Value& Result;    // 08
    R r;              // 10
};

// src: Scaleform SDK (UnboxArgV1<R, T1>)
template <class R, class T1>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<T1>& da) :
        UnboxArgV0<R>(vm, result),
        _1(da._1)
    {
        if (argc > 0)
            argv[0].Convert2Int32(_1);
    }

    T1 _1;            // 18
};

namespace Instances { namespace fl_net { class __multiple_inheritance SharedObject; } }

// the native method this thunk calls (SharedObject method #11)
extern void (Instances::fl_net::SharedObject::*const Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_11)(ASString&, long);

// src: Scaleform SDK (ThunkFunc1<T, N, R, A0>)
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    typedef void (T::*TMethod)(R&, A0);

    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);

};

template <class T, size_t N, class R, class A0>
void ThunkFunc1<T, N, R, A0>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    T* _this = static_cast<T*>(obj.GetObject());
    UnboxArgV1<R, A0> args(vm, result, argc, argv, DefArgs1<A0>(0));
    if (!vm.IsException())
        (_this->*Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_11)(args.r, args._1);
}

template void ThunkFunc1<Instances::fl_net::SharedObject, 11, ASString, long>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned, const Value*);

} } }
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SharedObject_11

// @f4 0x1421bcfc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_3 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3)(void* self, void* out);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3_at_8;

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

struct ThunkInfo
{
    char data[0x30];
};

class Value
{
public:
    void AssignUnsafe(const ASString& s) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
    char pad[0xa8 - 0x18];
    bool HandleException;
};

namespace Instances { namespace fl_net { class NetConnection; } }

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV0_ASString
{
    UnboxArgV0_ASString(VM& v, Value& res) throw() : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node) {}
    VM* vm;
    Value* result;
    ASString r;
};

// src: PC_PDB_2019 0x1421bcfc0
template <>
void ThunkFunc0<Instances::fl_net::NetConnection, 3, ASString>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    UnboxArgV0_ASString a(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3((char*)self + Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3_at_8, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_3

// @f4 0x1421bd0c0  Scaleform/gfx/as3/obj/net/as3_obj_net_filereference.cpp:87
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_MakeClassTraits {
struct ClassTraits;
struct InstanceTraits;
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct LocalClassTraits;
struct LocalInstanceTraits;
struct LocalClass;

struct ClassTraitsCopy;
struct InstanceTraitsCopy;

extern const char Scaleform_GFx_AS3_fl_net_FileReferenceCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits*, Machine*, const void*);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(InstanceTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraitsCopy(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_FileReferenceCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    ClassCopy(ClassTraitsCopy* classTraits) { Scaleform_GFx_AS3_Class_ctor((LocalClass*)this, (LocalClassTraits*)classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraitsCopy* pointer;

    explicit TraitsPointer(ClassTraitsCopy* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraitsCopy(vm));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraitsCopy), 0);
    InstanceTraitsCopy* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraitsCopy*>(Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<InstanceTraits*>((InstanceTraitsCopy*)instanceMemory), reinterpret_cast<Machine*>(vm), &Scaleform_GFx_AS3_fl_net_FileReferenceCI)) : 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits((LocalClassTraits*)classTraits.pointer, (LocalInstanceTraits*)instanceTraits);

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_MakeClassTraits

// @f4 0x1421bd210  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_9 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance Socket;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<Socket, 9, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_9)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 9 of Socket on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bd210
template <>
void ThunkFunc0<Instances::fl_net::Socket, 9, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = static_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_9)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_9

// @f4 0x1421bd280  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SharedObject_13 {
// src: PC_PDB_2019 0x1421bd280
// Scaleform AS3 thunk for SharedObject method 13 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod)(Value& result, const ASString& a0);
extern SharedObjectMethod Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_13;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 13, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_13)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SharedObject_13

// @f4 0x1421bd560  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_SharedObject_14 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
}

struct ValueUnion {
    void* VObj;
    uint64_t Extra;
};

class Value {
private:
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    void AddRefInternal() const;
    static const Value& GetNull();
    CheckResult Convert2String(ASString& result) const;

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        uint32_t f = other.Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_net {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class SharedObject : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_net::SharedObject::*SSMethod)(Value&, const ASString&, const Value&);

extern "C" {
    extern SSMethod Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_14;
}

struct DefArgs2 {
    ASString a1;
    Value a2;

    DefArgs2(const ASString& s1, const Value& s2) : a1(s1), a2(s2) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const ASString& def1)
        : UnboxResult<R>(v, r), a1(def1) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                a1.AssignNode(&a1.pNode->pManager->NullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    const Value& a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2& def)
        : UnboxArgV1<R, A1>(v, r, argc, argv, def.a1), a2(argc > 1 ? argv[1] : def.a2) {}
};

template <class T, int N, class R, class A1, class A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421bd560
template <class T, int N, class R, class A1, class A2>
void ThunkFunc2<T, N, R, A1, A2>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    VM::StringMgrHolder* holder = vm.pHolder;
    DefArgs2 def_ags(ASString(&holder->pStringManager->EmptyNode), Value(Value::GetNull()));
    UnboxArgV2<R, A1, A2> args(vm, result, argc, argv, def_ags);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_14)(args.result, args.a1, args.a2);
    }
}

template void ThunkFunc2<Instances::fl_net::SharedObject, 14, const Value, const ASString&, const Value&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_SharedObject_14

// @f4 0x1421bd830  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_7 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance NetConnection;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<NetConnection, 7, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::NetConnection::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_7)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 7 of NetConnection on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bd830
template <>
void ThunkFunc0<Instances::fl_net::NetConnection, 7, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::NetConnection* obj = static_cast<Instances::fl_net::NetConnection*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_7)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_7

// @f4 0x1421bd910  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_NetConnection_8 {
// src: PC_PDB_2019 0x1421bd910
// Scaleform AS3 thunk for NetConnection method 8 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance NetConnection;
}
}

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod)(Value& result, const ASString& a0);
extern NetConnectionMethod Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_8;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::NetConnection, 8, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::NetConnection* self = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_8)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_NetConnection_8

// @f4 0x1421bdb20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_9 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance NetConnection;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<NetConnection, 9, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::NetConnection::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_9)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 9 of NetConnection on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bdb20
template <>
void ThunkFunc0<Instances::fl_net::NetConnection, 9, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::NetConnection* obj = static_cast<Instances::fl_net::NetConnection*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_9)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_9

// @f4 0x1421bdb90  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_Socket {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct ASString;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, uint32_t& out);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);

struct ASStringManager;
struct ASStringNode {
    uint64_t unk00;
    ASStringManager* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager {
    uint8_t unk00[0x40];
    ASStringNode emptyNode;
    uint8_t unk60[0x08];
    ASStringNode nullNode;
};

struct ASString {
    ASStringNode* pNode;

    __forceinline ASString(ASStringNode* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString() {
        ASStringNode* n = pNode;
        if (--n->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct LocalVU {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };

};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    LocalVU value;

};

struct StringMgrHolder {
    uint8_t unk00[0x208];
    ASStringManager* stringMgr;
};
struct LocalVM {
    uint8_t unk00[0x10];
    struct StringMgrHolder* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Socket : BaseA, BaseB {};

typedef void (Socket::*MethodPtr)(Value&, const ASString&, uint32_t);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_Socket;

struct UnboxBase {
    LocalVM* vm;
    Value* result;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    ASString a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const ASString& d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    uint32_t a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const ASString& d1, uint32_t d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};


struct ThunkInfo {
    static void Scaleform_GFx_AS3_ThunkFunc2_Func_Socket_long(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421bdb90
void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc2_Func_Socket_long(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Socket* obj = (Socket*)_this.value.vptr.p1;
    ASString def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2 args(vm, result, argc, argv, def1, 0u);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_Socket)(*args.result, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_Socket

// @f4 0x1421bdce0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_10 {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct NetConnection : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (NetConnection::* const Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_10)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_10(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    NetConnection* target = (NetConnection*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_10)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_10

// @f4 0x1421bdd50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_URLRequest_0 {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct URLRequest : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (URLRequest::* const Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_0)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_URLRequest(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    URLRequest* target = (URLRequest*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_0)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_URLRequest_0

// @f4 0x1421bdde0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_16 {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Socket : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Socket::* const Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_16)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_16(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    Socket* target = (Socket*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_16)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_16

// @f4 0x1421bdeb0  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_NetConnection {
namespace Scaleform {
namespace GFx {
class ASStringManager;
struct ASStringNode {
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned RefCount;
  void ReleaseNode();
  void Release() {
    if (!--RefCount)
      ReleaseNode();
  }
};
class ASStringManager {
public:
  char stringTable[0x40];
  ASStringNode empty;
  char builtinState[0x68 - 0x40 - sizeof(ASStringNode)];
  ASStringNode nullString;
};
class ASString {
public:
  ASStringNode *pNode;
  ASString(ASStringNode &node) : pNode(&node) { ++node.RefCount; }
  ASString(const ASString &s) : pNode(s.pNode) { ++pNode->RefCount; }
  ~ASString() { pNode->Release(); }
  void SetNull() {
    ASStringNode *next = &pNode->pManager->nullString;
    ++next->RefCount;
    pNode->Release();
    pNode = next;
  }
};
namespace AS3 {
class CheckResult {
  bool Result;

public:
  CheckResult(bool r) : Result(r) {}
};
struct ThunkInfo;
struct StringManager {
  char builtins[0x208];
  ASStringManager *manager;
};
class VM {
public:
  char operations[16];
  StringManager *strings;
  char runtime[0x90];
  bool exception;
};
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *);
class Value {
public:
  unsigned Flags;
  void *Bonus;
  void *V1;
  void *V2;
  static const Value &GetNull();

private:
  void AddRefWeakRef() const;
  void AddRefInternal() const;
  void ReleaseWeakRef();

public:
  CheckResult Convert2String(ASString &) const;
  bool Convert2Boolean() const;
  int kind() const { return Flags & 31; }
  void AddRef() const {
    if (kind() > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), V1(v.V1), V2(v.V2) {
    v.AddRef();
  }
  ~Value() {
    if (kind() > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
  }
  bool IsNull() const {
    int k = Flags & 31;
    return ((k >= 12 && k <= 15) || k == 10) && !V1;
  }
};
namespace Instances {
namespace fl_net {
class __multiple_inheritance NetConnection;
}
} // namespace Instances
using Instances::fl_net::NetConnection;
struct DefaultArgs {
  ASString name;
  bool mustConnect;
  Value command;
  DefaultArgs(const ASString &s, bool b, const Value &v)
      : name(s), mustConnect(b), command(v) {}
};
struct Args {
  VM &vm;
  Value &result;
  ASString name;
  bool mustConnect;
  const Value *command;
  Args(VM &vm, Value &result, const DefaultArgs &d, unsigned argc,
       const Value *argv)
      : vm(vm), result(result), name(d.name) {
    if (argc > 0) {
      if (argv[0].IsNull())
        name.SetNull();
      else
        argv[0].Convert2String(name);
    }
    mustConnect = d.mustConnect;
    if (!vm.exception && argc > 1)
      mustConnect = argv[1].Convert2Boolean();
    command = argc > 2 ? argv + 2 : &d.command;
  }
};
template <class C, int Id, class R, class A, class B, class D>
class ThunkFunc3 {
public:
  static void Func(const ThunkInfo &, VM &, const Value &, Value &, unsigned,
                   const Value *);
};
extern void (NetConnection::*Scaleform_GFx_AS3_ThunkFunc3_Method_NetConnection)(const Value &, const ASString &,
                                            bool, const Value &);
// src: PC_PDB_2019 0x1421bdeb0
template <>
void ThunkFunc3<NetConnection, 11, const Value, const ASString &, bool,
                const Value &>::Func(const ThunkInfo &, VM &vm,
                                     const Value &obj, Value &result,
                                     unsigned argc, const Value *argv) {
  NetConnection *self = static_cast<NetConnection *>(obj.V1);
  StringManager &strings = *vm.strings;
  DefaultArgs def_ags(ASString(strings.manager->empty), false,
                      Value(Value::GetNull()));
  Args args(vm, result, def_ags, argc, argv);
  if (!vm.exception)
    (self->*Scaleform_GFx_AS3_ThunkFunc3_Method_NetConnection)(args.result, args.name, args.mustConnect,
                           *args.command);
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_NetConnection

// @f4 0x1421be140  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_URLRequest_2 {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct URLRequest : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (URLRequest::* const Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_2)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_2(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    URLRequest* target = (URLRequest*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_2)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_URLRequest_2

// @f4 0x1421be380  Scaleform/gfx/as3/obj/net/as3_obj_net_filereferencelist.cpp:61
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_MakeClassTraits {
struct ClassTraits;
struct InstanceTraits;
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct LocalClassTraits;
struct LocalInstanceTraits;
struct LocalClass;

struct ClassTraitsCopy;
struct InstanceTraitsCopy;

extern const char Scaleform_GFx_AS3_fl_net_FileReferenceListCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits*, Machine*, const void*);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(InstanceTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraitsCopy(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_FileReferenceListCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    ClassCopy(ClassTraitsCopy* classTraits) { Scaleform_GFx_AS3_Class_ctor((LocalClass*)this, (LocalClassTraits*)classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraitsCopy* pointer;

    explicit TraitsPointer(ClassTraitsCopy* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraitsCopy(vm));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraitsCopy), 0);
    InstanceTraitsCopy* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraitsCopy*>(Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<InstanceTraits*>((InstanceTraitsCopy*)instanceMemory), reinterpret_cast<Machine*>(vm), &Scaleform_GFx_AS3_fl_net_FileReferenceListCI)) : 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits((LocalClassTraits*)classTraits.pointer, (LocalInstanceTraits*)instanceTraits);

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_MakeClassTraits

// @f4 0x1421be460  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.cpp:106
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_MakeClassTraits {
struct LocalClassTraits;
struct LocalClass;
struct LocalInstanceTraits;
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

struct ClassTraits;
struct InstanceTraits;
struct ClassCopy;

extern const char Scaleform_GFx_AS3_fl_net_URLRequestHeaderCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_vftable;
extern const char Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(LocalClassTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(LocalInstanceTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(reinterpret_cast<LocalClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_URLRequestHeaderCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits of this class.
struct InstanceTraits
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits(VM* machine)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(reinterpret_cast<LocalInstanceTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_URLRequestHeaderCI);
        vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// The class object itself, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint8_t unk08[0x48];

    ClassCopy(ClassTraits* classTraits) { Scaleform_GFx_AS3_Class_ctor(reinterpret_cast<LocalClass*>(this), reinterpret_cast<LocalClassTraits*>(classTraits)); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraits* pointer;

    explicit TraitsPointer(ClassTraits* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraits(vm));

    InstanceTraits* instanceTraits = new (heap) InstanceTraits(vm);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(reinterpret_cast<LocalClassTraits*>(classTraits.pointer), reinterpret_cast<LocalInstanceTraits*>(instanceTraits));

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_MakeClassTraits

// @f4 0x1421be540  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_4 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance URLRequest;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<URLRequest, 4, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLRequest::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_4)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 4 of URLRequest on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421be540
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = static_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_4)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_4

// @f4 0x1421be5d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_19 {
// src: PC_PDB_2019 0x1421be5d0
// Scaleform AS3 thunk for Socket method 19 (a no-argument method returning a Number): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result (+Infinity until set) and, unless the
// VM is handling an exception, boxes the number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketNumberMethod)(double& result);
extern SocketNumberMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_19;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::Socket, 19, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                      unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = reinterpret_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<double> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_19)(args.r);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_19

// @f4 0x1421be640  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_SharedObject {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                bool Convert2Boolean() const;
                void* GetObject() const { return value.VS.p1; }

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }
                ASString CreateConstString(const char* pstr) { return ASString(GetStringManager()->CreateConstStringNode(pstr, strlen(pstr), 0)); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                ASString _0;
                ASString _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                T2 _2;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }
                ~UnboxArgV1();

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T0, T1, T2>& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                T2 _2;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            struct ThunkInfo;

            namespace Instances
            {
                namespace fl_events
                {
                    // stand-in for the dispatcher base
                    class EventDispatcher
                    {
                    public:
                        void* unk00;
                    };
                }

            }

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };


            template <typename T, int N, typename R, typename A0, typename A1, typename A2>
            struct ThunkFunc3
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Classes
            {
                namespace fl_net
                {
                    // stand-in for the second base
                    class SharedObjectBase2
                    {
                    public:
                        void* unk00;
                    };

                    class SharedObject : public Class, public SharedObjectBase2
                    {
                    };
                }
            }
        }
    }
}

// SharedObject class method 0 (getLocal)
extern "C" const Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_net::SharedObject, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&, bool>::TMethod Scaleform_GFx_AS3_ThunkFunc3_Method_SharedObject;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::TMethod& ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::GetMethod()
            {
                return Scaleform_GFx_AS3_ThunkFunc3_Method_SharedObject;
            }

            // src: PC_PDB_2019 0x1421be640
            template <>
            void ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_net::SharedObject* obj = static_cast<Classes::fl_net::SharedObject*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs3<const ASString&, const ASString&, bool> def_ags(sm.CreateEmptyString(), sm.CreateConstString("null"), false);
                UnboxArgV3<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool> args(vm, result, argc, argv, def_ags);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_SharedObject

// @f4 0x1421be7a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_5 {
// src: PC_PDB_2019 0x1421be7a0
// Scaleform AS3 thunk for URLRequest method 5 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod)(Value& result, const ASString& a0);
extern URLRequestMethod Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_5;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLRequest, 5, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_5)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_5

// @f4 0x1421be8a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_20 {
// src: PC_PDB_2019 0x1421be8a0
// Scaleform AS3 thunk for Socket method 20 (a no-argument method returning a Number): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result (+Infinity until set) and, unless the
// VM is handling an exception, boxes the number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketNumberMethod)(double& result);
extern SocketNumberMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_20;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::Socket, 20, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                      unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = reinterpret_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<double> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_20)(args.r);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_20

// @f4 0x1421be9f0  Scaleform/gfx/as3/as3_marshalling.h:2690
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_fl_net {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* node) : pNode(node) {
        pNode->AddRef();
    }

    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }
};

class ASStringManager {
public:
    uint8_t pad00[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    ASString CreateEmptyString() {
        return ASString(&EmptyStringNode);
    }

    ASString CreateConstString(const char* pstr, size_t length, unsigned long strFlags = 0) {
        return ASString(CreateConstStringNode(pstr, length, strFlags));
    }
};

namespace AS3 {

struct ThunkInfo;

class StringManager {
public:
    uint8_t pad00[0x208];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() {
        return pStringManager->CreateEmptyString();
    }

    ASString CreateConstString(const char* pstr, size_t length, unsigned long strFlags = 0) {
        return pStringManager->CreateConstString(pstr, length, strFlags);
    }
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union {
        bool VBool;
        void* VObj;
        struct {
            uint64_t _1;
            uint64_t _2;
        } VS;
    } value;

    Value(bool v) : Flags(1), Bonus(0) {
        value.VBool = v;
    }

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus) {
        value.VS._1 = other.value.VS._1;
        value.VS._2 = other.value.VS._2;
        other.AddRef();
    }

    ~Value() {
        Release();
    }

    bool IsRefCounted() const {
        return static_cast<int>(Flags & 0x1F) > 9;
    }

    bool IsWeakRef() const {
        return ((Flags >> 9) & 1) != 0;
    }

    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    void* GetObject() const {
        return value.VObj;
    }

    bool Convert2Boolean() const;

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManager& StringManagerRef;
    uint8_t pad18[0x90];
    bool HandleException;

    StringManager& GetStringManager() const {
        return StringManagerRef;
    }

    bool IsException() const {
        return HandleException;
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
}

namespace Classes {
namespace fl_net {
class SharedObjectBase1 {
public:
    uint8_t pad[8];
};
class SharedObjectBase2 {
public:
    uint8_t pad[8];
};
class SharedObject : public SharedObjectBase1, public SharedObjectBase2 {
};
}
}

template <typename A1>
struct DefArgs1 {
    ASString Arg1;
    DefArgs1(const ASString& a1) : Arg1(a1) {}
};

template <typename A1, typename A2>
struct DefArgs2 : public DefArgs1<A1> {
    ASString Arg2;
    DefArgs2(const ASString& a1, const ASString& a2) : DefArgs1<A1>(a1), Arg2(a2) {}
};

template <typename A1, typename A2, typename A3>
struct DefArgs3 : public DefArgs2<A1, A2> {
    Value Arg3;
    DefArgs3(const ASString& a1, const ASString& a2, const Value& a3)
        : DefArgs2<A1, A2>(a1, a2), Arg3(a3) {}
};

template <typename A1, typename A2, typename A3, typename A4>
struct DefArgs4 : public DefArgs3<A1, A2, A3> {
    bool Arg4;
    DefArgs4(const ASString& a1, const ASString& a2, const Value& a3, bool a4)
        : DefArgs3<A1, A2, A3>(a1, a2, a3), Arg4(a4) {}
};

template <typename R, typename A1>
struct UnboxArgV1 {
    uint8_t pad00[0x10];
    R Result;
    ASString Arg1;

    ~UnboxArgV1();
};

template <typename R, typename A1, typename A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    ASString Arg2;

    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<A1, A2>& da);
};

template <typename R, typename A1, typename A2, typename A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    const Value* Arg3;

    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<A1, A2, A3>& da)
        : UnboxArgV2<R, A1, A2>(vm, result, argc, argv, da)
        , Arg3(argc > 2 ? &argv[2] : &da.Arg3) {}
};

template <typename R, typename A1, typename A2, typename A3, typename A4>
struct UnboxArgV4 : public UnboxArgV3<R, A1, A2, A3> {
    bool Arg4;

    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs4<A1, A2, A3, A4>& da)
        : UnboxArgV3<R, A1, A2, A3>(vm, result, argc, argv, da)
        , Arg4(da.Arg4) {
        if (!vm.IsException() && argc > 3) {
            Arg4 = argv[3].Convert2Boolean();
        }
    }
};

template <typename T, int N, typename R, typename A1, typename A2, typename A3, typename A4>
struct ThunkFunc4 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}
}
}

extern void (Scaleform::GFx::AS3::Classes::fl_net::SharedObject::*Scaleform_GFx_AS3_ThunkFunc4_Method_fl_net)(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::AS3::Value&,
    bool);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1421be9f0
template <>
void ThunkFunc4<
    Classes::fl_net::SharedObject,
    1,
    SPtr<Instances::fl_net::SharedObject>,
    const ASString&,
    const ASString&,
    const Value&,
    bool>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    Classes::fl_net::SharedObject* _this = static_cast<Classes::fl_net::SharedObject*>(obj.GetObject());
    StringManager& sm = vm.GetStringManager();
    DefArgs4<const ASString&, const ASString&, const Value&, bool> def_ags(
        sm.CreateEmptyString(),
        sm.CreateConstString("null", 4),
        Value(false),
        false);
    UnboxArgV4<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, const Value&, bool> args(
        vm, result, argc, argv, def_ags);
    if (!vm.IsException()) {
        (_this->*Scaleform_GFx_AS3_ThunkFunc4_Method_fl_net)(
            args.Result, args.Arg1, args.Arg2, *args.Arg3, args.Arg4);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_fl_net

// @f4 0x1421bec80  Scaleform/gfx/as3/obj/net/as3_obj_net_idynamicpropertyoutput.cpp:58
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_MakeClassTraits {
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct LocalClassTraits;
struct LocalInstanceTraits;
struct LocalClass;

struct ClassTraits;
struct InstanceTraits;

extern const char Scaleform_GFx_AS3_fl_net_IDynamicPropertyOutputCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(LocalClassTraits*, Machine*, const void*);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstanceTraits* self, VM* machine, const void* classInfo);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraits(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(reinterpret_cast<LocalClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_IDynamicPropertyOutputCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    ClassCopy(ClassTraits* classTraits) { Scaleform_GFx_AS3_Class_ctor((LocalClass*)this, (LocalClassTraits*)classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraits* pointer;

    explicit TraitsPointer(ClassTraits* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraits(vm));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits), 0);
    InstanceTraits* instanceTraits = instanceMemory ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor((InstanceTraits*)instanceMemory, vm, &Scaleform_GFx_AS3_fl_net_IDynamicPropertyOutputCI) : 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits((LocalClassTraits*)classTraits.pointer, (LocalInstanceTraits*)instanceTraits);

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_MakeClassTraits

// @f4 0x1421bed60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_7 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;
class Value;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Value() {}

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
        return *this;
    }

    ~Value()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    Object* GetObject() const { return value.VS.first.VObj; }

    static const Value& GetUndefined();

private:
    enum Kind { kKindMask = 0x1f, kLastPrimitive = 9 };

    void AddRef() const
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    union V1U
    {
        long VInt;
        Object* VObj;
    };
    struct VStruct
    {
        V1U first;
        uint64_t second;
    };
    union VU
    {
        VStruct VS;
        uint64_t words[2];
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class T, int N, class R, class A>
struct ThunkFunc1
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::URLRequest::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_7)(Value&, const Value&);

// src: PC_PDB_2019 0x1421bed60
template<>
void ThunkFunc1<Instances::fl_net::URLRequest, 7, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_net::URLRequest* instance = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_7)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_7

// @f4 0x1421beea0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Socket_22 {
struct ASStringNode;
struct ASString;
struct Value;

extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* val, CheckResult* cr, uint32_t& out);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(Value* val, const ASString& s);

struct ASStringManager;
struct ASStringNode {
    uint64_t unk00;
    ASStringManager* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager {
    uint8_t unk00[0x40];
    ASStringNode emptyNode;
    uint8_t unk60[0x08];
    ASStringNode nullNode;
};

struct ASString {
    ASStringNode* pNode;

    __forceinline ASString(ASStringNode* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString(ASStringNode* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString() {
        ASStringNode* n = pNode;
        if (--n->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU {
    union {
        void* p1;
        struct { void* a; void* b; } vptr;
    };
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU value;
};

struct StringMgrHolder {
    uint8_t unk00[0x208];
    ASStringManager* stringMgr;
};

struct LocalVM {
    uint8_t unk00[0x10];
    StringMgrHolder* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Socket : BaseA, BaseB {};

typedef void (Socket::*MethodPtr)(ASString&, uint32_t, const ASString&);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_22;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    ASString r;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) {
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(result, r);
        }
    }
};

struct UnboxArgV1 : UnboxBase {
    uint32_t a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, uint32_t d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2 : UnboxArgV1 {
    ASString a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, uint32_t d1, const ASString& d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            uint32_t kind = argv[1].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[1].value.p1 == 0) {
                a2.SetNull();
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[1], &cr, a2);
            }
        }
    }
};

struct ThunkInfo {
    static void Scaleform_GFx_AS3_ThunkFunc2_Func_Socket_22(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421beea0
void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc2_Func_Socket_22(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Socket* obj = (Socket*)_this.value.p1;
    ASString def2(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2 args(vm, result, argc, argv, 0u, def2);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_22)(args.r, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Socket_22

// @f4 0x1421bf030  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_8 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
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
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance URLRequest;
} // namespace fl_net
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<URLRequest, 8, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLRequest::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_8)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 8 of URLRequest on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bf030
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 8, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = static_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_8)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_8

// @f4 0x1421bf1f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_9 {
// src: PC_PDB_2019 0x1421bf1f0
// Scaleform AS3 thunk for URLRequest method 9 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod)(Value& result, const ASString& a0);
extern URLRequestMethod Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_9;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLRequest, 9, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_9)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_9

// @f4 0x1421bf360  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:276
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_MakeClassTraits {
struct ClassTraits;
struct LocalClassTraits;
struct LocalClass;
struct InstanceTraits;
struct LocalInstanceTraits;
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

struct ClassTraitsCopy;
struct InstanceTraitsCopy;
struct ClassCopy;

extern const char Scaleform_GFx_AS3_fl_net_URLLoaderCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_vftable;
extern const char Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits*, Machine*, const void*);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(InstanceTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraitsCopy
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraitsCopy(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_URLLoaderCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits of this class.
struct InstanceTraitsCopy
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraitsCopy(VM* machine)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<InstanceTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_URLLoaderCI);
        vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// The class object itself, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint8_t unk08[0x48];

    ClassCopy(ClassTraitsCopy* classTraits) { Scaleform_GFx_AS3_Class_ctor(reinterpret_cast<LocalClass*>(this), reinterpret_cast<LocalClassTraits*>(classTraits)); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraitsCopy* pointer;

    explicit TraitsPointer(ClassTraitsCopy* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraitsCopy(vm));

    InstanceTraitsCopy* instanceTraits = new (heap) InstanceTraitsCopy(vm);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(reinterpret_cast<LocalClassTraits*>(classTraits.pointer), reinterpret_cast<LocalInstanceTraits*>(instanceTraits));

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_MakeClassTraits

// @f4 0x1421bf440  Scaleform/gfx/as3/obj/net/as3_obj_net_idynamicpropertywriter.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_MakeClassTraits {
struct InstanceTraits;
struct Machine;
struct LocalMachine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct LocalClassTraits;
struct LocalInstanceTraits;
struct LocalClass;

struct ClassTraits;
struct InstanceTraitsCopy;

extern const char Scaleform_GFx_AS3_fl_net_IDynamicPropertyWriterCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(LocalClassTraits*, Machine*, const void*);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstanceTraits*, LocalMachine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraits(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(reinterpret_cast<LocalClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_IDynamicPropertyWriterCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    ClassCopy(ClassTraits* classTraits) { Scaleform_GFx_AS3_Class_ctor((LocalClass*)this, (LocalClassTraits*)classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraits* pointer;

    explicit TraitsPointer(ClassTraits* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraits(vm));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraitsCopy), 0);
    InstanceTraitsCopy* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraitsCopy*>(Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(reinterpret_cast<InstanceTraits*>((InstanceTraitsCopy*)instanceMemory), reinterpret_cast<LocalMachine*>(vm), &Scaleform_GFx_AS3_fl_net_IDynamicPropertyWriterCI)) : 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits((LocalClassTraits*)classTraits.pointer, (LocalInstanceTraits*)instanceTraits);

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_MakeClassTraits

// @f4 0x1421bf520  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_10 {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct URLRequest : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (URLRequest::* const Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_10)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_10(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    URLRequest* target = (URLRequest*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_10)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_10

// @f4 0x1421bf600  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:401
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_MakeClassTraits {
struct LocalClassTraits;
struct LocalClass;
struct LocalInstanceTraits;
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

struct ClassTraits;
struct InstanceTraits;
struct ClassCopy;

extern const char Scaleform_GFx_AS3_fl_net_URLRequestCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_vftable;
extern const char Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(LocalClassTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(LocalInstanceTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(reinterpret_cast<LocalClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_URLRequestCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits of this class.
struct InstanceTraits
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits(VM* machine)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(reinterpret_cast<LocalInstanceTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_URLRequestCI);
        vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// The class object itself, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint8_t unk08[0x48];

    ClassCopy(ClassTraits* classTraits) { Scaleform_GFx_AS3_Class_ctor(reinterpret_cast<LocalClass*>(this), reinterpret_cast<LocalClassTraits*>(classTraits)); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraits* pointer;

    explicit TraitsPointer(ClassTraits* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraits(vm));

    InstanceTraits* instanceTraits = new (heap) InstanceTraits(vm);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(reinterpret_cast<LocalClassTraits*>(classTraits.pointer), reinterpret_cast<LocalInstanceTraits*>(instanceTraits));

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_MakeClassTraits

// @f4 0x1421bf6e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_26 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance Socket;
} // namespace fl_net
} // namespace Instances

class StringManager;

// A script value; an object value holds the object in its first value word.
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber };
    enum { kKindMask = 0x1f };

    // The value words, viewed as one unsigned integer.
    struct ValueUnion {
        ValueUnion() {}
        explicit ValueUnion(uint32_t v) { VUInt = v; }

        union {
            void* first;
            uint32_t VUInt;
        };
        void* second;
    };

    void SetKindUnsafe(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetUInt32Unsafe(uint32_t v)
    {
        SetKindUnsafe(kUInt);
        value = ValueUnion(v);
    }
    void* GetObject() const { return value.first; }

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.SetUInt32Unsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<Socket, 26, unsigned long> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_26)(unsigned long& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 26 of Socket on the this-object and stores the number it returns.  src: PC_PDB_2019 0x1421bf6e0
template <>
void ThunkFunc0<Instances::fl_net::Socket, 26, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = static_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<unsigned long> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_26)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_26

// @f4 0x1421bf820  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_12 {
// The script machine; only its pending-exception flag is used here.
struct Machine
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload
    {
        Payload(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};


struct ObjectBase
{
    void* unk00;
};

struct ObjectInterface
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct URLRequest : ObjectBase, ObjectInterface
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult
{
    BoolResult(Machine& machine, Value& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine& machine;
    Value& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (URLRequest::* const Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_12)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_12(const ThunkInfo&, Machine& vm, const Value& obj,
                   Value& result, unsigned int, const Value*)
{
    URLRequest* target = (URLRequest*)obj.GetObject();
    BoolResult args(vm, result);
    (target->*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_12)(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_12

// @f4 0x1421bf980  Scaleform/gfx/as3/obj/net/as3_obj_net_localconnection.cpp:72
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_MakeClassTraits {
struct ClassTraits;
struct InstanceTraits;
struct Machine;

// Memory heap: allocation is the eleventh virtual function.
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct LocalClassTraits;
struct LocalInstanceTraits;
struct LocalClass;

struct ClassTraitsCopy;
struct InstanceTraitsCopy;

extern const char Scaleform_GFx_AS3_fl_net_LocalConnectionCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits*, Machine*, const void*);
InstanceTraits* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(InstanceTraits*, Machine*, const void*);
void Scaleform_GFx_AS3_Class_ctor(LocalClass*, LocalClassTraits*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(LocalClassTraits*, LocalInstanceTraits*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraitsCopy(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits*>(this), reinterpret_cast<Machine*>(machine), &Scaleform_GFx_AS3_fl_net_LocalConnectionCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraitsCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct ClassCopy
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    ClassCopy(ClassTraitsCopy* classTraits) { Scaleform_GFx_AS3_Class_ctor((LocalClass*)this, (LocalClassTraits*)classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraitsCopy* pointer;

    explicit TraitsPointer(ClassTraitsCopy* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraitsCopy(vm));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraitsCopy), 0);
    InstanceTraitsCopy* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraitsCopy*>(Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(reinterpret_cast<InstanceTraits*>((InstanceTraitsCopy*)instanceMemory), reinterpret_cast<Machine*>(vm), &Scaleform_GFx_AS3_fl_net_LocalConnectionCI)) : 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits((LocalClassTraits*)classTraits.pointer, (LocalInstanceTraits*)instanceTraits);

    new (heap) ClassCopy(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_MakeClassTraits

// @f4 0x1421bfa60  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_28 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28)(void* self, void* out);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28_at_8;

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

struct ThunkInfo
{
    char data[0x30];
};

class Value
{
public:
    void AssignUnsafe(const ASString& s) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
    char pad[0xa8 - 0x18];
    bool HandleException;
};

namespace Instances { namespace fl_net { class Socket; } }

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV0_ASString
{
    UnboxArgV0_ASString(VM& v, Value& res) throw() : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node) {}
    VM* vm;
    Value* result;
    ASString r;
};

// src: PC_PDB_2019 0x1421bfa60
template <>
void ThunkFunc0<Instances::fl_net::Socket, 28, ASString>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    UnboxArgV0_ASString a(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28((char*)self + Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28_at_8, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_28

// @f4 0x1421bfd90  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_Array {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl {
class Array;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseWeakRef();
    void ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_ArrayTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Array object, coercing it to that type first.  src: PC_PDB_2019 0x1421bfd90
template <>
void Convert<Instances::fl::Array*, Value>(VM& vm, Instances::fl::Array*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_ArrayTI, v, from);
    to = static_cast<Instances::fl::Array*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Convert_Array

// @f4 0x1421bfdf0  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_NetConnection {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_net {
class NetConnection;
} // namespace fl_net
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseWeakRef();
    void ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_net_NetConnectionTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a NetConnection object, coercing it to that type first.  src: PC_PDB_2019 0x1421bfdf0
template <>
void Convert<Instances::fl_net::NetConnection*, Value>(VM& vm, Instances::fl_net::NetConnection*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_net_NetConnectionTI, v, from);
    to = static_cast<Instances::fl_net::NetConnection*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Convert_NetConnection

// @f4 0x1421c12b0  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_Array {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_ArrayTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl {
class Array;
}}

// src: PC_PDB_2019 0x1421c12b0
template <>
Impl::Coerce<Value, Instances::fl::Array*>::Coerce(VM& vm, Instances::fl::Array*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_ArrayTI, v, from);
    to = static_cast<Instances::fl::Array*>(v.GetObject());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_Array

// @f4 0x1421c1330  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_NetConnection {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_net_NetConnectionTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_net {
class NetConnection;
}}

// src: PC_PDB_2019 0x1421c1330
template <>
Impl::Coerce<Value, Instances::fl_net::NetConnection*>::Coerce(VM& vm, Instances::fl_net::NetConnection*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_net_NetConnectionTI, v, from);
    to = static_cast<Instances::fl_net::NetConnection*>(v.GetObject());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_NetConnection

// @f4 0x1421c13e0  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_net {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_net {
class SharedObject : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1421c13e0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_net::SharedObject>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_net::SharedObject> from)
{
    to.Scaleform_GFx_AS3_Value_AssignUnsafe_Object(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_net

// @f4 0x1421c1dc0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SharedObject {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
}

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }

    void AssignUnsafe(long v) {
        Flags = (Flags & 0xffffffe2u) | 2u;
        ValueUnion vu;
        vu.VInt = v;
        value = vu;
    }
};

struct ObjectTraits {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual bool Coerce(const Value& src, Value& dst);
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;
    uint8_t bPad[7];
    uint64_t qMid[37];
    ObjectTraits* pObjectTraits;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Class { uint64_t qF; };

namespace Instances {
namespace fl {
    class Object { uint64_t qF; };
}
namespace fl_display {
    class DisplayObject { uint64_t qF; };
}
namespace fl_utils {
    class ByteArray { uint64_t qF; };
}
namespace fl_text {
    class TextField { uint64_t qF; };
}
namespace fl_external {
    class ExtensionContext { uint64_t qF; };
}
namespace fl_vec {
    class Vector_object { uint64_t qF; };
}
namespace fl_geom {
    class Matrix { uint64_t qF; };
    class ColorTransform { uint64_t qF; };
}
namespace fl_net {
    class URLRequest { uint64_t qF; };
    class SharedObject { uint64_t qF; };
}
}

template <class A1>
struct DefArgs1 {
    ASString a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    SPtr<Class> res; UnboxResult(VM& v, Value& r) : vm(v), result(r), res() {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x1421c1dc0
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        if (argv[0].IsNull()) {
            a1.AssignNode(&a1.pNode->pManager->NullNode);
        } else {
            argv[0].Convert2String(a1);
        }
    }
}

template UnboxArgV1<SPtr<Instances::fl_net::SharedObject>, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SharedObject

// @f4 0x1421c34c0
namespace ns_Scaleform_GFx_AS3_DefArgs2_dtor_ASString {
// src: PC_PDB_2019 0x1421c34c0

namespace Scaleform
{
    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode();

            unsigned char m_reserved[0x18];
            int m_refCount;
        };

        class ASString
        {
        public:
            ~ASString()
            {
                ASStringNode* pNode = m_pNode;
                if (--pNode->m_refCount == 0)
                    pNode->ReleaseNode();
            }

            ASStringNode* m_pNode;
        };

        namespace AS3
        {
            template <class T1, class T2>
            class DefArgs2
            {
            public:
                ~DefArgs2()
                {
                }

                ASString Arg1;
                ASString Arg2;
            };
        }
    }
}

template class Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const&, Scaleform::GFx::ASString const&>;
}   // namespace ns_Scaleform_GFx_AS3_DefArgs2_dtor_ASString

// @f4 0x1421c35e0
namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_bool {
// src: PC_PDB_2019 0x1421c35e0

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    ASStringNode* pPrev;    // 0x00
    ASStringNode* pNext;    // 0x08
    char*         pData;    // 0x10
    int           RefCount; // 0x18

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;    // 0x00

    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

template <class A1, class A2, class A3>
class DefArgs3
{
public:
    ASString Arg1;  // 0x00
    ASString Arg2;  // 0x08

    ~DefArgs3();
};

template <class A1, class A2, class A3>
DefArgs3<A1, A2, A3>::~DefArgs3()
{
}

template class DefArgs3<ASString const&, ASString const&, bool>;

} } }
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_bool

// @f4 0x1421c3660
namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_bool_Value {
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() {
        ASStringNode* pnode = pNode;
        if (--pnode->RefCount == 0)
            pnode->ReleaseNode();
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void ReleaseWeakRef();
    void ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
template <class T> struct ArgType { typedef T type; };
template <class T> struct ArgType<const T&> { typedef T type; };
template <class T1, class T2, class T3>
struct DefArgs3 {
    ~DefArgs3();
    typename ArgType<T1>::type _1;   // 00
    typename ArgType<T2>::type _2;   // 08
    typename ArgType<T3>::type _3;   // 10
};
}
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421c3660
template <>
AS3::DefArgs3<const ASString&, bool, const AS3::Value&>::~DefArgs3() {
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_bool_Value

// @f4 0x1421c39b0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_fl_net {
// src: PC_PDB_2019 0x1421c39b0
// Scaleform HashSetBase<HashNode<ASString, SPtr<SharedObject>>>::~HashSetBase: drops the shared objects and names
// of all used entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

namespace Instances
{
namespace fl_net
{
class SharedObject : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::ASString, 324> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_dtor_fl_net

// @f4 0x1421c3cd0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_net {
// src: PC_PDB_2019 0x1421c3cd0
// Scaleform AS3 UnboxArgV1<SPtr<SharedObject>, const ASString&>'s destructor: drops the unboxed string argument,
// then (unless the VM is handling an exception) boxes the returned display object into the result value, and
// finally drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_net
{
class SharedObject : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    void AssignUnsafe(Object* apObject);   // stores the object into the value
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    typename UnboxClean<A0>::type a0;
};

template <>
UnboxArgV1<SPtr<Instances::fl_net::SharedObject>, const ASString&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_net

// @f4 0x1421c3dd0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_Value_ASString {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;
};

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1() {}

private:
    unsigned char m_pad[0x10];
    ASString m_value;   // +0x10
};

template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2() {}

private:
    ASString m_value;   // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3dd0
template class Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::Value const*,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>;
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_Value_ASString

// @f4 0x1421c3e40
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_fl_net {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    // Drops one reference; the node frees itself when the last one goes.
    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

// A reference-counted AS3 string.
class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

// The first unpacked argument.
template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

// The second unpacked argument.
template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B>
UnboxArgV2<T, A, B>::~UnboxArgV2()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3e40
template class Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>;
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_fl_net

// @f4 0x1421c3ef0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_SPtr_fl_net_SharedObject_ASString_Value {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B, class C>
class UnboxArgV3 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV3();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B, class C>
UnboxArgV3<T, A, B, C>::~UnboxArgV3()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3ef0
template class Scaleform::GFx::AS3::UnboxArgV3<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    bool>;
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_SPtr_fl_net_SharedObject_ASString_Value

// @f4 0x1421c3f60
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_dtor_SPtr {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B, class C, class D>
class UnboxArgV4 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV4();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B, class C, class D>
UnboxArgV4<T, A, B, C, D>::~UnboxArgV4()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3f60
template class Scaleform::GFx::AS3::UnboxArgV4<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::AS3::Value&,
    bool>;
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_dtor_SPtr

// @f4 0x1421c5110
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_scalar_deleting_dtor {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* apMemory);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    unsigned RefCount;   // 20
private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr {
public:
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
class Class : public RefCountBaseGC<328> {
};
class Traits {
public:
    virtual ~Traits();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
};
namespace ClassTraits {
namespace fl_events {
class __declspec(novtable) EventDispatcher : public Traits {
};
}
namespace fl_net {
class __declspec(novtable) FileReference : public fl_events::EventDispatcher {
public:
    void* Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_scalar_deleting_dtor(unsigned int flags);   // FileReference::`scalar deleting destructor'
    SPtr<Class> spClass;   // c8
};
}
}
}}}

// FileReference's scalar deleting destructor.
void* Scaleform::GFx::AS3::ClassTraits::fl_net::FileReference::Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_scalar_deleting_dtor(unsigned int flags) {
    this->FileReference::~FileReference();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_scalar_deleting_dtor

// @f4 0x1421c5d00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_scalar_deleting_dtor {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Traits {
public:
    virtual ~Traits();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
};
namespace InstanceTraits { namespace fl_net { class URLStream : public Object {}; } }
namespace ClassTraits { namespace fl_net {
class __declspec(novtable) URLStream : public Traits {
public:
    void* Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_scalar_deleting_dtor(unsigned int flags);   // scalar deleting destructor (unnamed)
    SPtr<InstanceTraits::fl_net::URLStream> pInstanceTraits;   // c8
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// unnamed scalar deleting destructor of ClassTraits::fl_net::URLStream
void* ClassTraits::fl_net::URLStream::Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_scalar_deleting_dtor(unsigned int flags) {
    this->URLStream::~URLStream();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_scalar_deleting_dtor

// @f4 0x1421c5ed0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1019
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_AS3Constructor {
// src: PC_PDB_2019 0x1421c5ed0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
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
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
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
            bool IsEmpty() const { return GetSize() == 0; }
            char operator[](unsigned int index) const { return pNode->pData[index]; }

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

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class StringManager;
            class Multiname;
            class AbsoluteIndex;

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
                            pObject = (reinterpret_cast<unsigned __int64>(pObject) - 1);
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

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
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
                Value(const ASString& v);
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

                Value& operator=(const Value& v)
                {
                    Assign(v);
                    return *this;
                }

                static bool IsUndefined(const KindType k) { return k == kUndefined; }
                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }
                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    value = static_cast<Object*>(0);
                }

                static const Value& GetUndefined();
                CheckResult ToStringValue(StringManager& sm);

                void Assign(const ASString& v);
                void Assign(const Value& other);
                void AssignUnsafe(const Value& other);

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
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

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

                void Release()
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

            // src: PDB 1.10.155 (class)
            class StringManager
            {
            };

            // src: PDB 1.10.155 (class, member StringManagerRef, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2f8];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x58];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_net
                {
                    // src: PDB 1.10.155 (class, the base chain EventDispatcher, Object, Instance and Object as one base, the
                    // constructor-time AS3Constructor and the two connect overloads)
                    class Socket : public AS3::Object
                    {
                    public:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                        void connect(const Value& result, const ASString& host, int port) {}
                        void connect(const ASString& host, int port) { connect(Value::GetUndefined(), host, port); }

                    private:
                        unsigned char unknown030[0x30];
                    };

                    // written after the Scaleform GFx 4.3 source: the host and the port are read from the arguments and a
                    // connection is asked for when there is a host (this build's connect does nothing)
                    void Socket::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        VM& vm = GetVM();
                        Value hostIp;
                        if (argc > 0 && !argv[0].IsNullOrUndefined())
                        {
                            hostIp = argv[0];
                            hostIp.ToStringValue(vm.GetStringManager()).DoNotCheck();
                        }
                        else
                        {
                            hostIp.SetNull();
                        }
                        if (!hostIp.IsNullOrUndefined())
                        {
                            connect(hostIp.AsString(), 0);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_AS3Constructor

// @f4 0x1421c6200  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:177
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_AS3Constructor {
// src: PC_PDB_2019 0x1421c6200
// Scaleform::GFx::AS3::Instances::fl_net::URLVariables::AS3Constructor (Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp):
// new URLVariables(source) decodes the source string into the object.

namespace Scaleform { namespace GFx {

    // src: Scaleform GFx 4 (ASStringNode, reduced)
    class ASStringNode
    {
    public:
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode() throw();

        const char* pData;              // 00
        void* pManager;                 // 08
        ASStringNode* pNextAlloc;       // 10
        unsigned int RefCount;          // 18
    };

    // src: Scaleform GFx 4 (ASStringManager, reduced)
    class ASStringManager
    {
    public:
        ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

        char unk00[0x40];
        ASStringNode EmptyStringNode;   // 40
    };

    // src: Scaleform GFx 4 (ASString, reduced)
    class ASString
    {
    public:
        explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
        ~ASString() { pNode->Release(); }

        ASStringNode* pNode;    // 00
    };

namespace AS3 {

    // src: Scaleform GFx 4 (AS3::CheckResult)
    class CheckResult
    {
    public:
        operator bool() const { return Result; }

        bool Result;
    };

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kKindMask = 0x1f
        };

        Value() : Flags(kUndefined), Bonus(0) {}
        ~Value()
        {
            if (IsRefCounted())
                Release();
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

        void Release()
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal(this);
        }

        CheckResult Convert2String(ASString& result) const throw();

        static void ReleaseInternal(Value* v) throw();   // ReleaseInternal

    private:
        void ReleaseWeakRef() throw();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        void* value[2];       // 10
    };

    // src: Scaleform GFx 4 (AS3::StringManager, reduced)
    class StringManager
    {
    public:
        __forceinline ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

        char pad000[0x208];
        ASStringManager* pStringManager;    // 208
    };

    // src: Scaleform GFx 4 (AS3::VM, reduced)
    class VM
    {
    public:
        StringManager& GetStringManager() const { return *StringManagerRef; }

        char pad00[0x10];
        StringManager* StringManagerRef;    // 10
    };

    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;   // 80
    };

    // src: Scaleform GFx 4 (AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

    protected:
        virtual void AS3Constructor(unsigned int argc, const Value* argv);

        char pad08[0x20];
        Traits* pTraits;   // 28
    };

namespace Instances { namespace fl_net {

    class URLVariables : public Object
    {
    public:
        void decode(const Value& result, const ASString& source) throw();

    protected:
        virtual void AS3Constructor(unsigned int argc, const Value* argv);
    };

    void URLVariables::AS3Constructor(unsigned int argc, const Value* argv)
    {
        if (argc >= 1)
        {
            ASString data = GetVM().GetStringManager().CreateEmptyString();
            if (argv[0].Convert2String(data))
            {
                Value r;
                decode(r, data);
            }
        }
    }

}}
}
}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_AS3Constructor

// @f4 0x1421c6970  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_fl_net {
// src: PC_PDB_2019 0x1421c6970
// Scaleform HashSetBase<HashNode<ASString, SPtr<SharedObject>>>::Clear: drops the shared objects and names
// of all used entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

namespace Instances
{
namespace fl_net
{
class SharedObject : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::ASString, 324> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_fl_net

// @f4 0x1421c6f10  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:141
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteOpenEvent {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {

// A shared string in the engine's string table.
class ASStringNode
{
public:
	void AddRef() { ++RefCount; }
	void Release()
	{
		if (--RefCount == 0)
			ReleaseNode();
	}
	void ReleaseNode();

private:
	char pad00[0x18];

public:
	int32_t RefCount;  // 0x18
};

namespace AS3 {

template <unsigned N>
class RefCountBaseGC;

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const RefCountBaseGC<328>* self);

// The reference counter every garbage-collected engine object starts with.
template <unsigned N>
class RefCountBaseGC
{
public:
	RefCountBaseGC() : RefCount(1) {}

	void Release()
	{
		if (!(((uintptr_t)this) & 1) && (RefCount & 0x3FFFFF) != 0) {
			--RefCount;
			Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
		}
	}

private:
	char pad00[0x20];

public:
	uint32_t RefCount;  // 0x20

private:
	char pad24[4];
};

// A counted reference to a garbage-collected object.
template <class T>
class SPtr
{
public:
	SPtr() : pObject(0) {}

	~SPtr()
	{
		if (pObject)
			pObject->Release();
	}

	operator T*() const { return pObject; }
	T* operator->() const { return pObject; }

	SPtr& SetPtr(T* p);

	T* pObject;  // 0x00
};

// A string handed out by the string table; holds its node for as long as it lives.
class ASString
{
public:
	ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }

	~ASString() { pNode->Release(); }

	ASStringNode* pNode;  // 0x00
};

class GlobalContext;
class StringManager;

class VM
{
public:
private:
	char pad00[0x80];

public:
	GlobalContext* pGlobalCtxt;  // 0x80
};

class GlobalContext
{
public:
private:
	char pad00[0x2d0];

public:
	StringManager* pStringManager;  // 0x2d0
};

// Owns the shared strings; the entry for the event name is kept here.
class StringManager
{
public:
private:
	char pad00[0x2b0];

public:
	ASStringNode* pOpenEventName;  // 0x2b0
};

namespace Instances {

class VMAppDomain;

namespace fl {

class Object : public RefCountBaseGC<328>
{
};

}  // namespace fl

namespace fl_display {

class DisplayObject;
class Loader;

}  // namespace fl_display

namespace fl_events {

class Event;

class EventDispatcher : public Instances::fl::Object
{
public:
	SPtr<Event> CreateEventObject(const ASString& evtName, bool a, bool b);

protected:
	bool DispatchSingleEvent(Event* pEvent, bool b);
};

bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler(const EventDispatcher* self, const ASString& evtName, bool b);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const RefCountBaseGC<328>* self);

class Event : public Instances::fl::Object
{
public:
private:
	char pad00[0x28];

public:
	SPtr<Object> pTarget;  // 0x50
};

}  // namespace fl_events

namespace fl_display {

class LoaderInfo : public fl_events::EventDispatcher
{
public:
	void ExecuteOpenEvent();

private:
	VM* pVM;  // 0x28

	char pad30[0x28];

	uint32_t BytesLoaded;                                  // 0x58
	uint32_t BytesTotal;                                   // 0x5c
	SPtr<fl_display::DisplayObject> Content;               // 0x60
	SPtr<fl_display::Loader> pLoader;                      // 0x68
	SPtr<VMAppDomain> AppDomain;                           // 0x70
};

// Reports the open event of the loaded content to its listeners.
void LoaderInfo::ExecuteOpenEvent()  // src: PC_PDB_2019 0x1421c6f10
{
	ASString evtName(pVM->pGlobalCtxt->pStringManager->pOpenEventName);
	if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler(this, evtName, false)) {
		SPtr<fl_events::Event> efe = CreateEventObject(evtName, false, false);
		efe->pTarget.SetPtr(this);
		DispatchSingleEvent(efe, false);
	}
}

}  // namespace fl_display

}  // namespace Instances

}  // namespace AS3

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteOpenEvent

// @f4 0x1421c70a0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1085
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteSocketDataEvent {
// src: PC_PDB_2019 0x1421c70a0
// Socket::ExecuteSocketDataEvent: send a "socketData" progress event to the listeners.

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

enum BuiltinType
{
    AS3Builtin_socketData = 85
};

class StringManager
{
public:
    ASString GetBuiltin(BuiltinType t) const { return ASString(Builtins[t]); }

    ASStringNode* Builtins[AS3Builtin_socketData + 1];
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }

    void* pVTable;
    char unk08[0x2d0 - 0x08];
    StringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;
};

template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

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
    void* pNext;
    void* pPrev;
    mutable unsigned int RefCount;
};

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    Traits* pTraits;
};

}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) == 0)
                pObject->Release();
        }
    }

    SPtr& SetPtr(T* p);
    SPtr& operator=(T* p) { return SetPtr(p); }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event : public fl::Object
{
public:
    char unk30[0x50 - 0x30];
    SPtr<fl::Object> Target;
};

class ProgressEvent : public Event
{
public:
    char unk58[0x60 - 0x58];
    unsigned __int64 BytesLoaded;
    unsigned __int64 BytesTotal;
};

class EventDispatcher : public fl::Object
{
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    SPtr<ProgressEvent> CreateProgressEventObject(const ASString& type);

protected:
    bool DispatchSingleEvent(Event* evt, bool inCapture);

public:
    char unk30[0x58 - 0x30];
};

}

namespace fl_net {

class Socket : public fl_events::EventDispatcher
{
public:
    void ExecuteSocketDataEvent(unsigned long bytesLoaded, unsigned long totalBytes);
};

void Socket::ExecuteSocketDataEvent(unsigned long bytesLoaded, unsigned long totalBytes)
{
    ASString evtName(GetVM().GetStringManager().GetBuiltin(AS3Builtin_socketData));
    if (HasEventHandler(evtName, false))
    {
        SPtr<fl_events::ProgressEvent> efe = CreateProgressEventObject(evtName);
        efe->Target = this;
        efe->BytesLoaded = bytesLoaded;
        efe->BytesTotal = totalBytes;
        DispatchSingleEvent(efe.GetPtr(), false);
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteSocketDataEvent

// @f4 0x1421c7b20  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:720
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_MakeObject {
extern const void* Scaleform_GFx_AS3_Instances_fl_net_SharedObject_vftable[];

namespace Scaleform
{
    class String
    {
    public:
        String();

        void* pData;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            public:
                const void* const* vtable;
            };

            class Value
            {
            public:
                void Pick(Object* apObject);

                unsigned long Flags;
                void* Bonus;
                void* value[2];
            };

            class Traits
            {
            public:
                void* Alloc() const;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };

                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObjectBase;
                }

                namespace fl_events
                {
                    class EventDispatcher : public Object
                    {
                        friend class fl_net::SharedObjectBase;

                    protected:
                        EventDispatcher(InstanceTraits::Traits& t);

                    public:
                        void* unk08[10];
                    };
                }

                namespace fl_net
                {
                    // The dispatcher part of a SharedObject: its own vtable and the cleared data pointer.
                    class SharedObjectBase : public fl_events::EventDispatcher
                    {
                    public:
                        SharedObjectBase(InstanceTraits::Traits& t) : fl_events::EventDispatcher(t)
                        {
                            vtable = Scaleform_GFx_AS3_Instances_fl_net_SharedObject_vftable;
                            pData = 0;
                        }

                        void* pData;
                    };

                    class SharedObject : public SharedObjectBase
                    {
                    public:
                        SharedObject(InstanceTraits::Traits& t) : SharedObjectBase(t) {}

                        String Name;
                        String LocalPath;
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_events
                {
                    class EventDispatcher : public Traits
                    {
                    public:
                        virtual void MakeObject(Value& result, Traits& t);
                    };
                }

                namespace fl_net
                {
                    class SharedObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual void MakeObject(Value& result, Traits& t);
                    };
                }
            }
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421c7b20
void InstanceTraits::fl_net::SharedObject::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    result.Pick(new (t.Alloc()) Instances::fl_net::SharedObject(t));
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_MakeObject

// @f4 0x1421c7c10  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:254
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_MakeObject {
extern "C++" {
extern const void* Scaleform_GFx_AS3_Instances_fl_net_URLLoader_vftable[];
}

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t RefCount;
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* node) : pNode(node)
    {
        pNode->RefCount++;
    }

    void operator=(const char* str);
};

struct ASStringManagerBlock64 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class ASStringManager {
public:
    ASStringManagerBlock64 unk00;
    ASStringNode EmptyStringNode;

    ASStringNode* GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }
};

namespace AS3 {

class Object;

class StringManager {
public:
    ASStringManagerBlock64 unk000;
    ASStringManagerBlock64 unk040;
    ASStringManagerBlock64 unk080;
    ASStringManagerBlock64 unk0c0;
    ASStringManagerBlock64 unk100;
    ASStringManagerBlock64 unk140;
    ASStringManagerBlock64 unk180;
    ASStringManagerBlock64 unk1c0;
    uint64_t unk200;
    ASStringManager* pStrMgr;

    ASString CreateEmptyString()
    {
        return ASString(pStrMgr->GetEmptyStringNode());
    }
};

class VM {
public:
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;
};

class Value {
public:
    void Pick(Object* obj);
};

class Traits {
public:
    ASStringManagerBlock64 unk00;
    ASStringManagerBlock64 unk40;
    VM* pVM;

    void* Alloc() const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
};

namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
};
}

namespace fl_net {
class URLLoader : public fl_events::EventDispatcher {
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}

} // namespace InstanceTraits

class Object {
public:
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    InstanceTraits::Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;

    StringManager& GetStringManager() const
    {
        return *pTraits->pVM->pStringManager;
    }
};

namespace Instances {

namespace fl_events {
class EventDispatcher : public Object {
protected:
    EventDispatcher(InstanceTraits::Traits& t);
};
}

namespace fl_net {
class URLLoader : public fl_events::EventDispatcher {
public:
    uint64_t unk58;
    uint32_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    ASString DataFormat;

    URLLoader(InstanceTraits::Traits& t)
        : fl_events::EventDispatcher(t)
        , unk58((vtable = Scaleform_GFx_AS3_Instances_fl_net_URLLoader_vftable, 0))
        , unk60(0)
        , unk68(0)
        , DataFormat(GetStringManager().CreateEmptyString())
    {
        DataFormat = "text";
    }
};

template <class T>
class Pickable {
public:
    explicit Pickable(T* object) : pObject(object) {}

    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};
}

} // namespace Instances

namespace InstanceTraits {
namespace fl_net {

inline Instances::fl_net::Pickable<Instances::fl_net::URLLoader> MakeInstance(InstanceTraits::Traits& trait)
{
    typedef Instances::fl_net::URLLoader Loader;
    return Instances::fl_net::Pickable<Loader>(::new (trait.Alloc()) Loader(trait));
}

// src: PC_PDB_2019 0x1421c7c10
void URLLoader::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    result.Pick(MakeInstance(t).GetPtr());
}

} // namespace fl_net
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_MakeObject

// @f4 0x1421c7e70  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:105
namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_PushArray {
// src: PC_PDB_2019 0x1421c80f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* chars, unsigned __int64 length) : pStr(chars), Size(length) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (members, HeapType, GetData, ToCStr, GetLength)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };

        DataDesc* GetData() const
        {
            DataDescUnion bits;
            bits.pData = pData;
            bits.HeapTypeBits = bits.HeapTypeBits & ~(unsigned __int64)HT_Mask;
            return bits.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* where, const Elem& copyFrom) { ::new (where) Elem(copyFrom); }
    };

    // src: PDB 1.10.155 (base)
    template <class Elem, int StatId>
    struct AllocatorGH : ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* heapOwner, unsigned __int64 capacity);

        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 count)
        {
            unsigned __int64 currentSize = Size;
            if (count < currentSize)
            {
                if (count < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapOwner, count);
                }
            }
            else if (count > Policy.GetCapacity())
            {
                Reserve(heapOwner, count + (count >> 2));
            }
            Size = count;
        }

        Elem* Data;
        unsigned __int64 Size;
        CapacityPolicy Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayData : ArrayDataBase<Elem, ElemAllocator, CapacityPolicy>
    {
        void PushBack(const Elem& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            ElemAllocator::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack, Back)
    template <class Elem, int StatId, class CapacityPolicy>
    class Array
    {
    public:
        void PushBack(const Elem& item) { Data.PushBack(item); }
        Elem& Back() { return Data.Data[Data.Size - 1]; }

        ArrayData<Elem, AllocatorGH<Elem, StatId>, CapacityPolicy> Data;
    };

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class Elem>
    class Pickable
    {
    public:
        explicit Pickable(Elem* ptr) : pV(ptr) {}

        Elem* GetPtr() const { return pV; }

        Elem* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (layout)
        class SharedObjectVisitor
        {
        public:
            virtual ~SharedObjectVisitor();

            uint8_t unknown008[0x8];
        };

        namespace AS3
        {
            template <int StatId> class RefCountCollector;

            namespace Abc
            {
                // src: PDB 1.10.155 (enum)
                enum MultinameKind
                {
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            template <int StatId> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, Release, IsRefCntZero, Decrement)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructors, destructor, Release, GetPtr, conversion)
            template <class Elem>
            class SPtr
            {
            public:
                SPtr(Pickable<Elem> picked) : pObject(picked.GetPtr()) {}
                ~SPtr() { Release(); }

                Elem* GetPtr() const { return pObject; }
                operator Elem*() const { return pObject; }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Elem*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Elem* pObject;
            };

            class Multiname;
            class Value;
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (base, virtual slot 3, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& name, const Value& newValue);

                uint8_t unknown028[0x18];
            };

            // src: PDB 1.10.155 (members, constructor, destructor, AssignUnsafe, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                template <class Held>
                explicit Value(const SPtr<Held>& held) : Flags(kUndefined)
                {
                    AssignUnsafe(held.GetPtr());
                }
                ~Value() { Release(); }

                void AssignUnsafe(Object* obj);

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

                void ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& text);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (PushBack)
                class SparseArray
                {
                public:
                    void PushBack(const Value& item);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, PushBack)
                    class Array : public Object
                    {
                    public:
                        void PushBack(const Value& item) { SA.PushBack(item); }

                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (MakeArray)
            class VM
            {
            public:
                Pickable<Instances::fl::Array> MakeArray() const;
            };

            // src: PDB 1.10.155 (base, members, Begin, PushObject)
            class ASSharedObjectLoader : public GFx::SharedObjectVisitor
            {
            public:
                virtual void Begin();
                virtual void PushArray(const String& name);

                VM* pVM;
                Instances::fl::Object* pData;
                Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
                bool bArrayIsTop;
            };

            // src: PC_PDB_2019 0x1421c7e70
            // a new empty array goes into the array or under the given name of the object on top, then on the stack
            void ASSharedObjectLoader::PushArray(const String& name)
            {
                AS3::Object* top = ObjectStack.Back();
                SPtr<Instances::fl::Array> newObject = pVM->MakeArray();

                if (bArrayIsTop)
                {
                    Instances::fl::Array* topArray = static_cast<Instances::fl::Array*>(top);
                    topArray->PushBack(Value(newObject));
                }
                else
                {
                    top->SetProperty(Multiname(*pVM, StringDataPtr(name.ToCStr(), name.GetLength())), Value(newObject))
                        .DoNotCheck();
                }

                bArrayIsTop = true;
                ObjectStack.PushBack(newObject);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_PushArray

// @f4 0x1421c80f0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:78
namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_PushObject {
// src: PC_PDB_2019 0x1421c80f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* chars, unsigned __int64 length) : pStr(chars), Size(length) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (members, HeapType, GetData, ToCStr, GetLength)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };

        DataDesc* GetData() const
        {
            DataDescUnion bits;
            bits.pData = pData;
            bits.HeapTypeBits = bits.HeapTypeBits & ~(unsigned __int64)HT_Mask;
            return bits.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* where, const Elem& copyFrom) { ::new (where) Elem(copyFrom); }
    };

    // src: PDB 1.10.155 (base)
    template <class Elem, int StatId>
    struct AllocatorGH : ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* heapOwner, unsigned __int64 capacity);

        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 count)
        {
            unsigned __int64 currentSize = Size;
            if (count < currentSize)
            {
                if (count < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapOwner, count);
                }
            }
            else if (count > Policy.GetCapacity())
            {
                Reserve(heapOwner, count + (count >> 2));
            }
            Size = count;
        }

        Elem* Data;
        unsigned __int64 Size;
        CapacityPolicy Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayData : ArrayDataBase<Elem, ElemAllocator, CapacityPolicy>
    {
        void PushBack(const Elem& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            ElemAllocator::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack, Back)
    template <class Elem, int StatId, class CapacityPolicy>
    class Array
    {
    public:
        void PushBack(const Elem& item) { Data.PushBack(item); }
        Elem& Back() { return Data.Data[Data.Size - 1]; }

        ArrayData<Elem, AllocatorGH<Elem, StatId>, CapacityPolicy> Data;
    };

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class Elem>
    class Pickable
    {
    public:
        explicit Pickable(Elem* ptr) : pV(ptr) {}

        Elem* GetPtr() const { return pV; }

        Elem* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (layout)
        class SharedObjectVisitor
        {
        public:
            virtual ~SharedObjectVisitor();

            uint8_t unknown008[0x8];
        };

        namespace AS3
        {
            template <int StatId> class RefCountCollector;

            namespace Abc
            {
                // src: PDB 1.10.155 (enum)
                enum MultinameKind
                {
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            template <int StatId> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, Release, IsRefCntZero, Decrement)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructors, destructor, Release, GetPtr, conversion)
            template <class Elem>
            class SPtr
            {
            public:
                SPtr(Pickable<Elem> picked) : pObject(picked.GetPtr()) {}
                ~SPtr() { Release(); }

                Elem* GetPtr() const { return pObject; }
                operator Elem*() const { return pObject; }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Elem*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Elem* pObject;
            };

            class Multiname;
            class Value;
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (base, virtual slot 3, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& name, const Value& newValue);

                uint8_t unknown028[0x18];
            };

            // src: PDB 1.10.155 (members, constructor, destructor, AssignUnsafe, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                template <class Held>
                explicit Value(const SPtr<Held>& held) : Flags(kUndefined)
                {
                    AssignUnsafe(held.GetPtr());
                }
                ~Value() { Release(); }

                void AssignUnsafe(Object* obj);

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            Scaleform_GFx_AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void Scaleform_GFx_AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& text);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (PushBack)
                class SparseArray
                {
                public:
                    void PushBack(const Value& item);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, PushBack)
                    class Array : public Object
                    {
                    public:
                        void PushBack(const Value& item) { SA.PushBack(item); }

                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (MakeObject)
            class VM
            {
            public:
                Pickable<Instances::fl::Object> MakeObject() const;
            };

            // src: PDB 1.10.155 (base, members, Begin, PushObject)
            class ASSharedObjectLoader : public GFx::SharedObjectVisitor
            {
            public:
                virtual void Begin();
                virtual void PushObject(const String& name);

                VM* pVM;
                Instances::fl::Object* pData;
                Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
                bool bArrayIsTop;
            };

            // a new empty object goes into the array or under the given name of the object on top, then on the stack
            void ASSharedObjectLoader::PushObject(const String& name)
            {
                AS3::Object* top = ObjectStack.Back();
                SPtr<Instances::fl::Object> newObject = pVM->MakeObject();

                if (bArrayIsTop)
                {
                    Instances::fl::Array* topArray = static_cast<Instances::fl::Array*>(top);
                    topArray->PushBack(Value(newObject));
                }
                else
                {
                    top->SetProperty(Multiname(*pVM, StringDataPtr(name.ToCStr(), name.GetLength())), Value(newObject))
                        .DoNotCheck();
                }

                bArrayIsTop = false;
                ObjectStack.PushBack(newObject);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_PushObject

// @f4 0x1421c86f0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:199
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetBinaryData {
// src: PC_PDB_2019 0x1421c86f0

namespace Scaleform {

template <class T, int SID, class Policy>
class ArrayPOD
{
public:
    const T* GetDataPtr() const { return pData; }
    size_t GetSize() const { return Size; }

private:
    T* pData;       // 0x00
    size_t Size;    // 0x08
    Policy PolicyData;
};

struct ArrayDefaultPolicy
{
};

namespace GFx { namespace AS3 {

class ASVM;
class VMAppDomain;
class Object;
class Class;
class Value;
class RefCountBaseGC;

// A string that carries its own length, the form a class lookup takes.
struct StringDataPtr
{
    StringDataPtr(const char* str, size_t size) : pStr(str), Size(size) {}

    const char* pStr;   // 0x00
    size_t Size;        // 0x08
};

// Base of every reference-counted ActionScript object. The low 22 bits of RefCount hold
// the count, the upper bits the collector state.
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

    void* vfptr;        // 0x00
    void* unk08;        // 0x08
    void* unk10;        // 0x10
    void* unk18;        // 0x18
    unsigned RefCount;  // 0x20
    unsigned unk24;     // 0x24
};

// Common base of the trait objects; the VM pointer is the field this unit needs.
class Traits
{
public:
    void* vfptr;        // 0x00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    ASVM* pVM;          // 0x80
};

class Object : public RefCountBaseGC
{
public:
    Traits* pTraits;    // 0x28
};

class Class : public Object
{
};

// The virtual machine keeps the application domain it resolves classes in.
class ASVM
{
    unsigned char m_state[0x1a0];

public:
    VMAppDomain* pAppDomain;    // 0x1a0
};

class Value
{
public:
    unsigned Flags;     // 0x00
    uint64_t Data0;     // 0x08
    uint64_t Data1;     // 0x10
    uint64_t Data2;     // 0x18
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

// A counted reference to an ActionScript object. The pointer's low bit marks a static
// instance, so dropping such a reference only clears the bit.
template <class T>
class SPtr
{
public:
    SPtr() : pPtr(0) {}
    SPtr(T* p) : pPtr(p) { if (pPtr) pPtr->AddRef(); }
    ~SPtr() { Release(); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

private:
    void Release()
    {
        T* p = pPtr;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pPtr = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3fffff)
            {
                p->RefCount = p->RefCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }

    T* pPtr;
};

namespace Instances { namespace fl_events {

class EventDispatcher : public Object
{
public:
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

}}

namespace Instances { namespace fl_net {

class URLLoader : public fl_events::EventDispatcher
{
public:
    void SetBinaryData(const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>& binaryData);

    unsigned bytesLoaded;   // 0x58
    unsigned bytesTotal;    // 0x5C
    Value data;             // 0x60
};

}}

Class* Scaleform_GFx_AS3_VM_GetClass(ASVM* vm, const StringDataPtr& name, VMAppDomain& appDomain);
bool Scaleform_GFx_AS3_ASVM_constructInstance(ASVM* vm, SPtr<Object>& instance, Object* pClass, unsigned argc, const Value* argv);
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_uint64(Object* byteArray, const void* pData, size_t size);
void Scaleform_GFx_AS3_Value_Assign_Object(Value* value, Object* object);

namespace Instances { namespace fl_net {

void URLLoader::SetBinaryData(const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>& binaryData)
{
    ASVM* vm = pTraits->pVM;

    SPtr<Class> pClass = Scaleform_GFx_AS3_VM_GetClass(vm, StringDataPtr("flash.utils.ByteArray", 21), *vm->pAppDomain);

    SPtr<Object> arrObj;
    if (Scaleform_GFx_AS3_ASVM_constructInstance(vm, arrObj, pClass, 0, 0))
    {
        Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_uint64(arrObj.GetPtr(), binaryData.GetDataPtr(), binaryData.GetSize());
        Scaleform_GFx_AS3_Value_Assign_Object(&data, arrObj.GetPtr());
    }
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetBinaryData

// @f4 0x1421c8ab0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:172
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetVariablesDataString {
// src: PC_PDB_2019 0x1421c8ab0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* str);

            ASString CreateString(const char* str) { return ASString(CreateStringNode(str)); }
        };

        // src: PDB 1.10.155 (members, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* str) const { return pStringManager->CreateString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            class VM;
            class VMAppDomain;
            class WeakProxy;

            // src: PDB 1.10.155 (member, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) == 0)
                    {
                        return;
                    }
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            protected:
                uint8_t unknown000[0x20];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, constructor, destructor, AddRef, Release, GetPtr, operator->, conversion)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* p = 0) : pObject(p) { AddRef(); }
                ~SPtr() { Release(); }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;

            // src: PDB 1.10.155 (members, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const;

                uint8_t unknown024[0x4];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown024[0x5c];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits->GetVM(); }

            // src: PDB 1.10.155 (members, KindType, constructor, destructor, operator=, Assign, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                explicit Value(const ASString& v);
                ~Value() { Release(); }

                Value& operator=(Object* v)
                {
                    Assign(v);
                    return *this;
                }
                void Assign(Object* v);

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            Scaleform_GFx_AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void Scaleform_GFx_AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members, GetStringManager, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x188];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (size)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_net
                {
                    class URLVariables : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, SetVariablesDataString)
                    class URLLoader : public fl_events::EventDispatcher
                    {
                    public:
                        void SetVariablesDataString(const char* source);

                        unsigned long bytesLoaded;
                        unsigned long bytesTotal;
                        Value data;
                    };

                    // the variables class built from the text and kept as the loader's data
                    void URLLoader::SetVariablesDataString(const char* pdata)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());

                        SPtr<AS3::Object> varsClass = machine.GetClass("flash.net.URLVariables", machine.GetCurrentAppDomain());

                        ASString dataStr(GetVM().GetStringManager().CreateString(pdata));
                        Value dataParams(dataStr);
                        SPtr<URLVariables> varObj;
                        if (machine.ConstructInstance(varObj, varsClass, 1, &dataParams))
                        {
                            data = varObj.GetPtr();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetVariablesDataString

// @f4 0x1421c8d00  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1052
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ThrowIOError {
namespace Scaleform
{
	typedef unsigned long UInt32;

	namespace GFx
	{
		namespace AS3
		{
			class VMAppDomain;
			class Value;
			void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v); // Value::ReleaseInternal

			namespace Instances
			{
				namespace fl_net
				{
					class Socket;
				}
			}

			class Value
			{
			public:
				enum KindType
				{
					kUndefined = 0,
					kString = 10,
					kObject = 12,
					kThunkFunction = 15
				};

				Value() : Flags(kUndefined), Bonus(0) {}
				~Value()
				{
					if (IsRefCounted())
						Release();
				}

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				bool IsRefCounted() const { return GetKind() > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				bool IsUndefined() const { return GetKind() == kUndefined; }
				bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
				bool IsNull() const { return (IsObject() || GetKind() == kString) && value.VP == 0; }
				bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

				void Assign(const Value& other);

				void Release()
				{
					if (IsWeakRef())
						ReleaseWeakRef();
					else
						Scaleform_GFx_AS3_Value_ReleaseInternal(this);
				}

			private:
				void ReleaseWeakRef();

				UInt32 Flags;
				void* Bonus;
				union
				{
					UInt32 VU;
					void* VP;
				} value;
				void* pExtra;
			};

			class VM
			{
				friend class Instances::fl_net::Socket;

			public:
				bool IsException() const { return HandleException; }
				void Throw(const Value& e)
				{
					HandleException = true;
					ExceptionObj.Assign(e);
				}
				VMAppDomain& GetFrameAppDomain() const { return *FrameAppDomain; }

			private:
				bool Construct(const char* gname, VMAppDomain& appDomain, Value& result, unsigned argc = 0, const Value* argv = 0, bool extCall = false);

				char pad00[0xa8];
				bool HandleException;
				Value ExceptionObj;
				char padD0[0x1a0 - 0xd0];
				VMAppDomain* FrameAppDomain;
			};

			class Traits
			{
			public:
				VM& GetVM() const { return *pVM; }

				char pad00[0x80];
				VM* pVM;
			};

			namespace Instances
			{
				namespace fl_events
				{
					class EventDispatcher
					{
					public:
						const Traits& GetTraits() const { return *pTraits; }
						VM& GetVM() const { return GetTraits().GetVM(); }

						char pad00[0x28];
						Traits* pTraits;
						char pad30[0x58 - 0x30];
					};
				}

				namespace fl_net
				{
					class Socket : public fl_events::EventDispatcher
					{
					protected:
						void ThrowIOError();

						UInt32 Encoding;
					};

					// src: PC_PDB_2019 0x1421c8d00 (Scaleform 4 AS3_Obj_Net_Socket.cpp)
					void Socket::ThrowIOError()
					{
						Value v;
						VM& vm = GetVM();
						vm.Construct("flash.errors.IOError", vm.GetFrameAppDomain(), v, 0, 0, true);
						if (!vm.IsException() && !v.IsNullOrUndefined())
							GetVM().Throw(v);
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ThrowIOError

// @f4 0x1421c9a30  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:49
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_decode {
// src: PC_PDB_2019 0x1421c9a30 (function name, parameter names, local names name, pstr and value)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    };

    extern const unsigned short Scaleform_UnicodeXDigitBits[];   // UnicodeXDigitBits, the hexadecimal digits' bit table (src: PDB 1.10.155)

    // src: PDB 1.10.155 (function name)
    // a character's bit in a two-level Unicode bit table: the high byte picks a row (0 none, 1 all), the next four bits
    // a 16-bit word of that row, the low four bits the bit
    inline int UnicodeCharIs(const unsigned short* bits, wchar_t ch)
    {
        unsigned row = bits[ch >> 8];
        if (row == 0) return 0;
        if (row == 1) return 1;
        return (bits[row + ((ch >> 4) & 15)] & (1 << (ch & 15))) != 0;
    }

    // src: PDB 1.10.155 (function name)
    inline int SFiswxdigit(wchar_t ch) { return UnicodeCharIs(Scaleform_UnicodeXDigitBits, ch); }

    // src: PDB 1.10.155 (function name)
    // ASCII lower case
    inline int SFtolower(int letter)
    {
        return (letter >= 'A' && letter <= 'Z') ? letter - 'A' + 'a' : letter;
    }

    // src: PDB 1.10.155 (class, members pData, Size, BufferSize, GrowSize, LengthIsSize and pHeap, the constructor from a
    // heap, the destructor, GetSize, GetLength, ToCStr, Clear, Resize, AppendChar, operator[])
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* = Memory::GetGlobalHeap());
        ~StringBuffer();

        unsigned __int64 GetSize() const { return Size; }
        unsigned __int64 GetLength() const;
        const char* ToCStr() const { return (pData) ? pData : ""; }

        void Clear();
        void Resize(unsigned __int64);

        void AppendChar(unsigned long);

        char& operator[](unsigned __int64 position) { return pData[position]; }

    private:
        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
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

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, IsEmpty, GetFirstCharAt, GetNextChar)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            bool IsEmpty() const { return pNode->Size == 0; }

            unsigned long GetFirstCharAt(unsigned __int64, const char**) const;
            unsigned long GetNextChar(const char**) const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, CreateString, CreateStringNode)
        class ASStringManager
        {
        public:
            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }

            ASStringNode* CreateStringNode(const char*);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Traits;
            class VM;
            class Multiname;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, member RefCount, the first three virtual slots, IsRefCntZero, Decrement,
            // Release, ReleaseInternal); the reference count is the low 22 bits (a literal, the PDB lacks the enumerator);
            // the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC
            {
                friend class RefCountCollector<Id>;
                friend class Value;
                template <class Pointee>
                friend class SPtr;

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void Release() const;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines Release after the class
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

            // src: PDB 1.10.155 (class template, member pObject, the destructor, operator*, Release); a pointer with its
            // low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                Pointee& operator*() const { return *pObject; }

            private:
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

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, DoNotCheck,
            // operator!)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from a string, the destructor, the
            // kind enumerators, the union Extra with its constructor, the unions V1U, V2U and VU, the struct VStruct, GetKind,
            // IsRefCounted, IsWeakRef, Release, ReleaseWeakRef, ReleaseInternal)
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

                Value(const ASString&);
                ~Value() { Release(); }

                // the library declares GetKind force-inlined; the kind lives in the low five flag bits (a literal, the PDB
                // lacks the mask enumerator)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

            private:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                // the library declares Release force-inlined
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

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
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
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration, its first enumerator)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name)
            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace&, const Value&);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and PublicNamespace, GetStringManager, GetPublicNamespace);
            // the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, the virtual SetProperty in its slot after
            // the base's three); the members after it are left out
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);

                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines Object::GetVM after the traits class
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_net
                {
                    // src: PDB 1.10.155 (class, base, decode)
                    class URLVariables : public fl::Object
                    {
                    public:
                        void decode(const Value& result, const ASString& source);
                    };

                    // written after the Scaleform GFx 4.3 source: decodes "name=value&name=value" into dynamic
                    // properties; "%" with two hexadecimal digits is one byte (an invalid digit drops the escape),
                    // a carriage return becomes a line feed; a failed property set ends the decoding
                    void URLVariables::decode(const Value& result, const ASString& source)
                    {
                        bool readingName = true;

                        StringBuffer name, value;
                        const char* pstr;

                        if (source.IsEmpty())
                            return;

                        unsigned long ch = source.GetFirstCharAt(0, &pstr);
                        while (ch)
                        {
                            if ((unsigned long)'%' == ch)
                            {
                                ch = source.GetNextChar(&pstr);
                                unsigned long code = 0;
                                for (int digit = 0; ch && digit < 2; ++digit)
                                {
                                    if (!SFiswxdigit((wchar_t)ch))
                                    {
                                        code = 0;
                                        break;
                                    }
                                    ch = SFtolower(ch);
                                    code <<= digit * 4;
                                    code |= ((ch <= '9') ? ch - '0' : ch - 'a' + 0xa);

                                    ch = source.GetNextChar(&pstr);
                                }
                                if (code > 0)
                                {
                                    StringBuffer& target = (readingName) ? name : value;
                                    unsigned __int64 length = target.GetSize();
                                    target.Resize(length + 1);
                                    target[length] = (char)code;
                                }
                                else
                                    ch = source.GetNextChar(&pstr);
                                continue;
                            }

                            if ((unsigned long)'\r' == ch)
                            {
                                ch = '\n';
                            }
                            if ((unsigned long)'&' == ch)
                            {
                                StringManager& strings = GetVM().GetStringManager();

                                if (!SetProperty(Multiname(GetVM().GetPublicNamespace(), strings.CreateString(name.ToCStr())),
                                        Value(strings.CreateString(value.ToCStr()))))
                                    return;
                                name.Clear();
                                value.Clear();
                                readingName = true;
                            }
                            else if (readingName)
                            {
                                if ((unsigned long)'=' == ch)
                                    readingName = false;
                                else
                                    name.AppendChar(ch);
                            }
                            else
                                value.AppendChar(ch);

                            ch = source.GetNextChar(&pstr);
                        }

                        if (name.GetLength() > 0)
                        {
                            StringManager& strings = GetVM().GetStringManager();

                            SetProperty(Multiname(GetVM().GetPublicNamespace(), strings.CreateString(name.ToCStr())),
                                Value(strings.CreateString(value.ToCStr()))).DoNotCheck();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_decode

// @f4 0x1421ca0b0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:407
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_flush {
// src: PC_PDB_2019 0x1421ca0b0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, member RefCount after the virtual table, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();
        void Release();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class, member RefCount after the virtual table, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class template, member pObject, the constructor from a reference and from a pointer, the destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr(const T& src) : pObject(const_cast<T*>(&src)) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator bool() const { return pObject != 0; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class, member HeapTypeBits)
    class String
    {
    public:
        unsigned __int64 HeapTypeBits;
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

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, operator=)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

        private:
            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);

            ASString CreateConstString(const char* pstr)
            {
                return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
            }
        };

        // src: PDB 1.10.155 (class template, members Builtins and pStringManager, CreateConstString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };

        class FileOpenerBase;
        class SharedObjectManagerBase;

        // src: PDB 1.10.155 (class, base, member SType, the state types)
        class State : public RefCountImpl
        {
        public:
            enum StateType
            {
                State_FileOpener = 12,
                State_SharedObject = 0x23
            };

            StateType SType;
        };

        // src: PDB 1.10.155 (classes, base)
        class FileOpenerBase : public State
        {
        };

        // src: PDB 1.10.155 (class, base, the virtual slots up to CreateWriter)
        class SharedObjectVisitor : public RefCountNTSImpl
        {
        };

        class SharedObjectManagerBase : public State
        {
        public:
            virtual bool LoadSharedObject(const String& name, const String& localPath, SharedObjectVisitor* psobj, FileOpenerBase* pfo) = 0;
            virtual SharedObjectVisitor* CreateWriter(const String& name, const String& localPath, FileOpenerBase* pfileOpener) = 0;
        };

        // src: PDB 1.10.155 (class, the state access methods, GetFileOpener, GetSharedObjectManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<FileOpenerBase> GetFileOpener() const { return *(FileOpenerBase*)GetStateAddRef(State::State_FileOpener); }
            Ptr<SharedObjectManagerBase> GetSharedObjectManager() const;
        };

        // src: PC_PDB_2019 0x1421c75b0 (function name; kept copy)
        // the library defines it after the class
        inline Ptr<SharedObjectManagerBase> StateBag::GetSharedObjectManager() const
        {
            return *(SharedObjectManagerBase*)GetStateAddRef(State::State_SharedObject);
        }

        // src: PDB 1.10.155 (class template, member RefCount after the virtual table)
        template <class T, int Id>
        class RefCountBase
        {
        public:
            virtual ~RefCountBase();

        protected:
            mutable int RefCount;
        };

        // src: PDB 1.10.155 (class, bases StateBag after the reference count, the root pointer)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            void* pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class Object;
            class Class;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (enumeration, the first and the last built-in string: the count only)
            enum BuiltinType
            {
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, the error record, the error identifier, ThrowError (called as ThrowError, the map has no
            // name for it), the string manager reference); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the file write error)
                enum ErrorID
                {
                    eFileWriteError = 0x5dd
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowError(const Error& e);

                StringManager& GetStringManager() const { return StringManagerRef; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2b8];
            };

            // src: PDB 1.10.155 (class, base, members pMovieRoot, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieRoot* pMovieRoot;

                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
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
                    // src: PDB 1.10.155 (class, base, members VMRef and pImpl); the members are gaps
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_net
                {
                    // src: PDB 1.10.155 (class, base, members DataObj, Name and LocalPath, FlushImpl, flush)
                    class SharedObject : public fl_events::EventDispatcher
                    {
                    public:
                        void flush(ASString& result, long minDiskSpace);

                    protected:
                        bool FlushImpl(SharedObjectVisitor* writer);

                    private:
                        void* DataObj;
                        String Name;
                        String LocalPath;
                    };

                    // written after the Scaleform GFx 4.3 source's structure: the shared object's data is written out through the
                    // movie's shared object manager; the result is the text "flushed", or a file write error is raised
                    void SharedObject::flush(ASString& result, long minDiskSpace)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        MovieRoot* movieRoot = machine.GetMovieRoot();
                        MovieImpl* movie = movieRoot->GetMovieImpl();

                        bool written = false;
                        Ptr<SharedObjectManagerBase> manager = movie->GetSharedObjectManager();
                        if (manager)
                        {
                            Ptr<SharedObjectVisitor> writer = *manager->CreateWriter(Name, LocalPath, movie->GetFileOpener());
                            written = FlushImpl(writer);
                            if (!written)
                                machine.ThrowError(VM::Error(VM::eFileWriteError, machine));
                            else
                            {
                                result = machine.GetStringManager().CreateConstString("flushed");
                            }
                        }
                        else
                        {
                            machine.ThrowError(VM::Error(VM::eFileWriteError, machine));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_flush

// @f4 0x1421ca2b0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:738
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getLocal {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Net/AS3_Obj_Net_SharedObject.cpp:737 (Classes::fl_net::SharedObject::getLocal),
//      :43 (ASSharedObjectLoader), :321 (Instances::fl_net::SharedObject ctor); AS3_Obj_Net_SharedObject.h;
//      Src/Kernel/SF_Hash.h, SF_Array.h, SF_String.h, SF_RefCount.h; Src/GFx/GFx_ASString.h, GFx_SharedObject.h,
//      GFx_Loader.h (StateBag); Src/GFx/AS3/Abc/AS3_Abc_Type.h (SPtr); Src/GFx/AS3/AS3_GC.h (RefCountBaseGC)
// src: PC_PDB_2019 0x1421ca2b0

namespace Scaleform {
typedef unsigned int     UInt32;
typedef int              SInt32;
typedef __int64          SPInt;
typedef unsigned __int64 UPInt;

class SysAllocPaged;
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    class LimitHandler;
    virtual ~MemoryHeap() {}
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
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Atomic.h:147 (AtomicOpsRaw_4ByteImpl, MSVC branch), :621 (AtomicOpsRaw_DefImpl),
//      :674 (AtomicOpsRaw<4>), :695 (AtomicOps)
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;
    typedef volatile T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};

template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
};

template<int size>
struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef volatile typename Ops::T*     PT;
    union C2T_union { C c; T t; };

public:
    inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_String.h (String, DataDesc)
class String
{
public:
    struct DataDesc
    {
        UPInt   Size;
        volatile SInt32 RefCount;
        char    Data[1];
        void Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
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
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)3);
        return u.pData;
    }
    String();
    String(const char* data);
    ~String() { GetData()->Release(); }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h (Pickable)
template <typename T>
class Pickable
{
public:
    Pickable() : pV(NULL) {}
    explicit Pickable(T* p) : pV(p) {}
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}

public:
    Pickable& operator =(const Pickable& other)
    {
        pV = other.pV;
        return *this;
    }

public:
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h
class RefCountImplCore
{
protected:
    int RefCount;
public:
    RefCountImplCore() : RefCount(1) { }
    RefCountImplCore(const RefCountImplCore&) : RefCount(1) { }
    void operator=(const RefCountImplCore&) { }
    //x() : RefCount(1) { }
    virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
};

template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h:364
template<class C>
class Ptr
{
protected:
    C   *pObject;

public:
    Ptr() : pObject(0)
    { }
    Ptr(C &robj) : pObject(&robj)
    { }
    Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }

    C* GetPtr() const        { return pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const    { return pObject; }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Allocator.h
template<int SID = 2>
class AllocatorBaseGH
{
public:
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};
template<class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = 2>
struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T>
{
};
template<class T, int SID>
struct AllocatorLH
{
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Array.h
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T*          Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    ArrayData()
        : BaseType() { }
};

template<class ArrayData>
class ArrayBase
{
public:
    ArrayBase()
        : Data() {}

    ArrayData Data;
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > BaseType;

    Array() : BaseType() {}
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;

    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }

        inline UPInt GetHash() const { return HashF()(*pFirst); }
    };

    template<class K>
    bool operator == (const K& src) const   { return (First == src); }

    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    inline UPInt GetHash() const           { return HashF()(First); }

    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};

template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;

    bool    IsEmpty() const                      { return NextInChain == -2; }
    UPInt   GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

    template<class K>
    C* GetAlt(const K& key)
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == NULL)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};

template<class C, class U, class HashF, int SID>
class HashUncachedLH
{
public:
    typedef Scaleform::HashNode<C, U, HashF>                             NodeType;
    typedef HashsetNodeEntry<NodeType, typename NodeType::NodeHashF>    Entry;
    typedef HashSet<NodeType, typename NodeType::NodeHashF,
                    typename NodeType::NodeAltHashF, AllocatorLH<C, SID>, Entry> Container;

    Container   mHash;

    inline void    Add(const C& key, const U& value)
    {
        typename NodeType::NodeRef e(key, value);
        mHash.Add(e);
    }

    inline U*  Get(const C& key)
    {
        NodeType* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
};

namespace GFx {

class ASStringManager;
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    int              RefCount;
    UInt32           HashFlags;
    UInt32           Size;
    void ReleaseNode();
    void AddRef()  { RefCount++; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};
class ASString;
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr);
    inline ASString CreateString(const char* pstr);
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASString.h
class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    const char* ToCStr() const      { return pNode->pData; }
    UInt32      GetHashFlags() const { return pNode->HashFlags; }

    void Append(const char* str, UPInt len);
    void Append(const ASString& str);

    void operator += (const char* str)      { Append(str, strlen(str)); }
    void operator += (const ASString& str)  { Append(str); }

    bool operator == (const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

inline ASString ASStringManager::CreateString(const char* pstr)
{
    return ASString(CreateStringNode(pstr));
}

struct ASStringHashFunctor
{
    inline UPInt  operator() (const ASString& str) const
    {
        return str.GetHashFlags();
    }
};

template<class U>
class ASStringHash : public HashUncachedLH<ASString, U, ASStringHashFunctor, 324>
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Loader.h (State, StateBag)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None         = 0,
        State_FileOpener   = 12,
        State_SharedObject = 35
    };
protected:
    StateType SType;
public:
    State(StateType st = State_None) : SType(st) { }
    virtual ~State() { }
    inline StateType GetStateType() const { return SType; }
};

class File;
class Log;
class FileOpenerBase : public State
{
public:
    FileOpenerBase() : State(State_FileOpener) { }
    virtual File* OpenFile(const char* purl, int flags = 0, int mode = 0) = 0;
    virtual __int64 GetFileModifyTime(const char* purl) = 0;
    virtual File* OpenFileEx(const char* purl, Log* plog, int flags = 0, int mode = 0) = 0;
};

class SharedObjectVisitor : public RefCountBaseNTS<SharedObjectVisitor, 2>
{
public:
    virtual void Begin() = 0;
    virtual void PushObject(const String& name) = 0;
    virtual void PushArray(const String& name) = 0;
    virtual void AddProperty(const String& name, const String& value, int type) = 0;
    virtual void PopObject() = 0;
    virtual void PopArray() = 0;
    virtual void End() = 0;
};

class SharedObjectManagerBase;

class FileTypeConstants
{
};

class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const;

public:
    virtual ~StateBag () { }

    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    virtual void        GetStatesAddRef(State** pstateList, const State::StateType* pstates, unsigned count) const;

    inline Ptr<FileOpenerBase> GetFileOpener() const
    {
        return *(FileOpenerBase*)GetStateAddRef(State::State_FileOpener);
    }
    inline Ptr<SharedObjectManagerBase> GetSharedObjectManager() const;
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_SharedObject.h
class SharedObjectManagerBase : public State
{
public:
    SharedObjectManagerBase() : State(State_SharedObject) {}
    virtual bool LoadSharedObject(const String& name, const String& localPath,
                                  SharedObjectVisitor* psobj, FileOpenerBase* pfo) = 0;
    virtual SharedObjectVisitor* CreateWriter(const String& name, const String& localPath,
                                              FileOpenerBase* pfileOpener) = 0;
};

inline Ptr<SharedObjectManagerBase> StateBag::GetSharedObjectManager() const
{
    return *(SharedObjectManagerBase*) GetStateAddRef(State::State_SharedObject);
}

class ASMovieRootBase;

class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    Movie();
    ~Movie();
};

class StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_PlayerImpl.h:294, :888
class MovieImpl : public Movie
{
public:
    char Pad20[0xa0];
    Ptr<StateBagImpl> pStateBag;
    MovieImpl(MemoryHeap* pheap);
    ~MovieImpl();
    virtual StateBag* GetStateBagImpl() const { return pStateBag.GetPtr(); }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASMovieRootBase.h
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
protected:
    MovieImpl* pMovieImpl;
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

namespace AS3 {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:66
template <int Stat>
class RefCountBaseGC
{
    template <typename T> friend class SPtr;

    enum
    {
        Mask_State = 0x7,
        Shift_State = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount = 0x03FFFFF
    };

    enum States
    {
        State_InUse = 0
    };

public:
    virtual ~RefCountBaseGC();

private:
    UPInt pRCCRaw;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;

    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }

    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }

    void ReleaseInternal() const;

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h:134
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;

    SPtr(ObjType* v = NULL)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }

    SelfType& operator =(const SelfType& other)
    {
        return Set(other);
    }
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }

    SelfType& SetPtr(ObjType* p);
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();

            pObject = other.pObject;
        }

        return *this;
    }

    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }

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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }

    mutable ObjType* pObject;
};

template <typename T>
inline SPtr<T>& SPtr<T>::SetPtr(ObjType* p)
{
    if (p != pObject)
    {
        if (p)
            p->AddRef();
        Release();

        pObject = p;
    }

    return *this;
}

class VM;
class Traits : public RefCountBaseGC<328>
{
public:
    char Pad28[0x80 - 0x28];
    VM*  pVM;
    VM&   GetVM() const { return *pVM; }
    void* Alloc() const;
};

namespace InstanceTraits {
class Traits : public AS3::Traits
{
};
}

class Object : public RefCountBaseGC<328>
{
public:
    SPtr<Traits> pTraits;
    char         Pad30[0x50 - 0x30];
    const Traits& GetTraits() const { return *pTraits; }
    VM&           GetVM() const { return GetTraits().GetVM(); }
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

namespace Instances { namespace fl_events {
class EventDispatcher : public fl::Object
{
protected:
    EventDispatcher(InstanceTraits::Traits& t);
    char Pad50[0x58 - 0x50];
};
}}

namespace InstanceTraits { namespace fl_net { class SharedObject; } }

namespace Instances { namespace fl_net {
class SharedObject : public Instances::fl_events::EventDispatcher
{
    friend class InstanceTraits::fl_net::SharedObject;
protected:
    SharedObject(InstanceTraits::Traits& t);
public:
    bool    SetNameAndLocalPath(const ASString& name, const ASString& localPath);
    void    SetDataObject(Object* pobj) { DataObj = pobj; }

protected:
    SPtr<Instances::fl::Object> DataObj;
    String                      Name;
    String                      LocalPath;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Net/AS3_Obj_Net_SharedObject.cpp:321
inline SharedObject::SharedObject(InstanceTraits::Traits& t)
: Instances::fl_events::EventDispatcher(t)
{
}
}}

namespace InstanceTraits { namespace fl_net {
class SharedObject : public InstanceTraits::Traits
{
public:
    static Pickable<Instances::fl_net::SharedObject> MakeInstance(SharedObject& t)
    {
        return Pickable<Instances::fl_net::SharedObject>(new(t.Alloc()) Instances::fl_net::SharedObject(t));
    }
};
}}

namespace ClassTraits {
class Traits : public AS3::Traits
{
public:
    char Pad88[0xc8 - 0x88];
    InstanceTraits::Traits* ITraits;
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
};
}

class Class : public Object
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const
    {
        return static_cast<ClassTraits::Traits*>((Traits*)pTraits)->GetInstanceTraits();
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASString.h:884 (ASStringBuiltinManagerT), AS3_StringManager.h:156
class StringManager
{
public:
    ASStringNode*    Builtins[0x41];
    ASStringManager* pStringManager;
    ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }
};

class MovieRoot : public GFx::ASMovieRootBase
{
};

class VM
{
public:
    char           Pad0[0x10];
    StringManager& StringManagerRef;
    StringManager& GetStringManager() const { return StringManagerRef; }
    Pickable<Instances::fl::Object> MakeObject() const;
};

class ASVM : public VM
{
public:
    char       Pad18[0x2d0 - 0x18];
    MovieRoot* pMovieRoot;
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Net/AS3_Obj_Net_SharedObject.cpp:43
class ASSharedObjectLoader : public SharedObjectVisitor
{
public:
    ASSharedObjectLoader(VM* pvm, Instances::fl::Object* psobj)
        : pVM(pvm), pData(psobj), bArrayIsTop(false) {}

    virtual void Begin();
    virtual void PushObject(const String& name);
    virtual void PushArray(const String& name);
    virtual void AddProperty(const String& name, const String& value, int type);
    virtual void PopObject();
    virtual void PopArray();
    virtual void End();

private:
    VM*                             pVM;
    Instances::fl::Object*          pData;
    Array<Instances::fl::Object*>   ObjectStack;
    bool                            bArrayIsTop;
};

namespace Classes { namespace fl_net {

class SharedObject : public Class
{
public:
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

    void getLocal(SPtr<Instances::fl_net::SharedObject>& result, const ASString& name, const ASString& localPath, bool secure);

protected:
    typedef ASStringHash< SPtr<Instances::fl_net::SharedObject> >     SOLookupType;
    SOLookupType        SharedObjects;
};

void SharedObject::getLocal(SPtr<Instances::fl_net::SharedObject>& result, const ASString& name, const ASString& localPath, bool secure)
{
    ASString strFullPath = GetStringManager().CreateString(localPath.ToCStr());
    strFullPath += ":";
    strFullPath += name;

    SPtr<Instances::fl_net::SharedObject>* psavedObj = SharedObjects.Get(strFullPath);
    if (psavedObj)
    {
        // Found a stored shared obj; return it
        result = *psavedObj;
        return;
    }

    InstanceTraits::fl_net::SharedObject& itr = static_cast<InstanceTraits::fl_net::SharedObject&>(GetInstanceTraits());
    SPtr<Instances::fl_net::SharedObject> pthis = itr.MakeInstance(itr);

    // If name and directory aren't formatted correctly, fail
    if (!pthis->SetNameAndLocalPath(name, localPath))
    {
        result = NULL;
        return;
    }

    ASVM& vm = static_cast<ASVM&>(GetVM());
    MovieRoot* proot = vm.GetMovieRoot();
    MovieImpl* pmovie = proot->GetMovieImpl();

    SPtr<Instances::fl::Object> pdataObj = vm.MakeObject();
    ASSharedObjectLoader   loader(&vm, pdataObj);

    Ptr<SharedObjectManagerBase> psoMgr = pmovie->GetSharedObjectManager();
    FileOpenerBase*  pfileopener = pmovie->GetFileOpener();
    Scaleform::String strName(name.ToCStr());
    Scaleform::String strLocalPath(localPath.ToCStr());
    if (!psoMgr || !psoMgr->LoadSharedObject(strName, strLocalPath, &loader, pfileopener))
    {
        result = NULL;
        return;
    }
    else
    {
        pthis->SetDataObject(pdataObj);
        result = pthis;
        // Store for future lookup
        SharedObjects.Add(strFullPath, pthis);
    }
}

}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getLocal

// @f4 0x1421ca740  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:75
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_load {
// src: PC_PDB_2019 0x1421ca740

namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;          // +0x00
    void* pManager;             // +0x08
    ASStringNode* pNextAlloc;   // +0x10
    unsigned long RefCount;     // +0x18
    unsigned long HashFlags;    // +0x1c
    unsigned int Size;          // +0x20

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode() throw();
};

class ASStringManager
{
public:
    char pad00[0x40];
    ASStringNode EmptyStringNode;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    ASStringNode* ToUpperNode() const throw();
    const char* ToCStr() const { return pNode->pData; }
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* pnode)
    {
        pNode = pnode;
        pNode->AddRef();
    }

    ASString(const ASString& other)
    {
        pNode = other.pNode;
        pNode->AddRef();
    }

    ~ASString()
    {
        pNode->Release();
    }

    ASString& operator=(const ASString& other)
    {
        ASStringNode* newNode = other.pNode;
        newNode->AddRef();
        pNode->Release();
        pNode = newNode;
        return *this;
    }

    ASString ToUpper() const
    {
        return ASString(ToUpperNode());
    }
};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    unsigned long pad04;
    void* Bonus;
    unsigned long long value[2];
};

class StringManager
{
public:
    char pad00[0x208];
    ASStringManager* pStringManager;

    ASString CreateEmptyString()
    {
        return ASString(&pStringManager->EmptyStringNode);
    }
};

class MovieRoot;

class VM
{
public:
    char pad00[0x10];
    StringManager* StringManagerRef;

    StringManager& GetStringManager() const { return *StringManagerRef; }
};

class ASVM : public VM
{
public:
    char pad18[0x2d0 - 0x18];
    MovieRoot* pMovieRoot;

    MovieRoot* GetMovieRoot() const { return pMovieRoot; }
};

class Traits
{
public:
    char pad00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

class Object
{
public:
    char pad00[0x28];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
};

namespace Instances {
namespace fl {

class Object : public AS3::Object
{
public:
    char pad30[0x40 - 0x30];
};

} // namespace fl

namespace fl_events {

class EventDispatcher : public fl::Object
{
public:
    char pad40[0x58 - 0x40];
};

} // namespace fl_events

namespace fl_net {
class URLRequest;
class URLLoader;
}
} // namespace Instances

class MovieRoot;

} // namespace AS3

class LoadQueueEntry
{
public:
    enum LoadMethod
    {
        LM_None = 0,
        LM_Get  = 1,
        LM_Post = 2
    };
};

namespace AS3 {

namespace Instances {
namespace fl_net {

class URLRequest : public fl::Object
{
public:
    ASString Url;           // +0x40 (64)
    Value DataObj;          // +0x48 (72)
    ASString Method;        // +0x68 (104)
    ASString ContentType;   // +0x70 (112)
    void* Headers;          // +0x78 (120)

    ASString methodGet()
    {
        ASString result = GetStringManager().CreateEmptyString();
        methodGet(result);
        return result;
    }

    void methodGet(ASString& result)
    {
        result = Method;
    }
};

class URLLoader : public fl_events::EventDispatcher
{
public:
    unsigned long bytesLoaded;  // +0x58 (88)
    unsigned long bytesTotal;   // +0x5c (92)
    Value data;                 // +0x60 (96)
    ASString dataFormat;        // +0x80 (128)

    void load(Value const& result, URLRequest* request);
};

} // namespace fl_net
} // namespace Instances

class MovieRoot
{
public:
    void AddNewLoadQueueEntry(Instances::fl_net::URLRequest* request, Instances::fl_net::URLLoader* loader, GFx::LoadQueueEntry::LoadMethod method) throw();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_net::URLLoader::load(
    Scaleform::GFx::AS3::Value const& result,
    Scaleform::GFx::AS3::Instances::fl_net::URLRequest* request)
{
    ASVM& asvm = static_cast<ASVM&>(GetVM());
    MovieRoot* movieRoot = asvm.GetMovieRoot();

    LoadQueueEntry::LoadMethod method = LoadQueueEntry::LM_None;
    ASString methodStr = request->methodGet().ToUpper();
    if (std::strcmp(methodStr.ToCStr(), "GET") == 0)
        method = LoadQueueEntry::LM_Get;
    else if (std::strcmp(methodStr.ToCStr(), "POST") == 0)
        method = LoadQueueEntry::LM_Post;

    movieRoot->AddNewLoadQueueEntry(request, this, method);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_load

// @f4 0x1421ca910  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h:225
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodGet_AS3_Obj_Net_All {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ASString(const ASString& o) throw() : pNode(o.pNode) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASString& operator=(const ASString& o) throw()
    {
        ASStringNode* n = o.pNode;
        ++n->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = n;
        return *this;
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_net {

class URLRequest
{
public:
    char pad[0x28];
    Traits* pTraits;
    char pad2[0x68 - 0x30];
    ASString Method;
    ASString methodGet();
};

// src: PC_PDB_2019 0x1421ca910
ASString URLRequest::methodGet()
{
    ASString result(&pTraits->pVM->StringManagerRef->builtins->node);
    result = Method;
    return result;
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodGet_AS3_Obj_Net_All

// @f4 0x1421cafb0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_fl_net {
// src: PC_PDB_2019 0x1421cafb0
// Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.pNode->HashFlags; }
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            // src: Scaleform SDK (Kernel/SF_RefCountGC.h)
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                virtual ~RefCountBaseGC();

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject : public RefCountBaseGC<328>
                    {
                    };
                }
            }
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>, Scaleform::GFx::ASStringHashFunctor> NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_fl_net

// @f4 0x1421cb190  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:141
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_toString {
// src: PC_PDB_2019 0x1421cb190 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, member and method names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its virtual slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class, members, constructors, destructor, GetData, ToCStr, GetSize, Clear): a counted string
    // whose data pointer carries the heap type in its low two bits
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Memory::Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask)); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
        void Clear();

        unsigned __int64 HeapTypeBits;
    };

    // src: PDB 1.10.155 (class, members, the constructor with the heap, the destructor, GetLength, ToCStr, AppendChar, AppendString)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* pheap = Scaleform_Memory_pGlobalHeap);
        ~StringBuffer();

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetLength() const;
        void AppendChar(unsigned long ch);
        void AppendString(const char* text, __int64 length = -1);

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (members, the node with its manager)
    template <class Elem, int Id>
    struct AllocatorLH;

    template <class Elem, class Mapped, class HashFn>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        Elem First;
        Mapped Second;
    };

    template <class Elem, class HashFn>
    struct HashsetCachedNodeEntry
    {
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Elem Value;
    };

    // src: PDB 1.10.155 (members, TableType, ConstIterator, Iterator, both Begin, E)
    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator(const HashSetBase* hash, __int64 index) : pHash(hash), Index(index) {}

            const Elem* operator->() const { return &pHash->E(Index).Value; }

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    ++Index;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        ++Index;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            const HashSetBase* pHash;
            __int64 Index;
        };

        class Iterator : public ConstIterator
        {
        public:
            Iterator(const HashSetBase* hash, __int64 index) : ConstIterator(hash, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 index = 0;
            while (index <= pTable->SizeMask && E(index).IsEmpty())
            {
                ++index;
            }
            return Iterator(this, index);
        }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }

        const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSet : public HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry>
    {
    };

    // src: PDB 1.10.155 (member, Begin)
    template <class Elem, class Mapped, class HashFn, class Alloc, class HashNodeType, class Entry, class Container>
    class Hash
    {
    public:
        typedef typename Container::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }

        Container mHash;
    };

    template <class Elem, class Mapped, class HashFn, int Id, class HashNodeType, class Entry>
    class HashLH
        : public Hash<Elem, Mapped, HashFn, AllocatorLH<Elem, Id>, HashNodeType, Entry,
                      HashSet<HashNodeType, typename HashNodeType::NodeHashF, typename HashNodeType::NodeAltHashF,
                              AllocatorLH<Elem, Id>, Entry> >
    {
    };

    namespace GFx
    {
        class ASStringManager;
        class ASString;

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

        // src: PDB 1.10.155 (class, members up to the empty node (gaps), EmptyStringNode, GetEmptyStringNode, CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateStringNode(const char* data);
            ASString CreateString(const char* str);

        private:
            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) { pNode = node; }

            ASStringNode* GetNode() const { return pNode; }
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node, the destructor, the assignment)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& other)
            {
                other.pNode->AddRef();
                pNode->Release();
                pNode = other.pNode;
                return *this;
            }
        };

        // src: PDB 1.10.155 (ASStringManager::CreateString(const char*): the new node wrapped in a string)
        inline ASString ASStringManager::CreateString(const char* str) { return ASString(CreateStringNode(str)); }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString, CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* str) const { return pStringManager->CreateString(str); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: ASUtils::AS3: the URI encoders, free functions
        namespace ASUtils
        {
            namespace AS3
            {
                void EncodeURIComponent(const char* data, unsigned __int64 size, Scaleform::String& out, bool wide);
                void EncodeVar(const char* data, unsigned __int64 size, Scaleform::String& out, bool wide);
            }
        }

        namespace AS3
        {
            class Object;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration, the count)
            enum BuiltinType
            {
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef, GetStringManager); the members around it are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2c0];
            };

            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* operator->() const { return pObject; }

                T* pObject;
            };

            class CheckResult;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, Convert2String)
            class Value
            {
            public:
                CheckResult Convert2String(ASString& result) const;

            private:
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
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
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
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

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, members, DynAttrsKey, GetVM, DynAttrs)
            class Object : public GASRefCountBase
            {
            public:
                // src: PDB 1.10.155 (struct, members Flags and Name, GetName)
                struct DynAttrsKey
                {
                    struct HashFunctor;

                    const ASString& GetName() const { return Name; }

                    unsigned long Flags;
                    ASString Name;
                };

                typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor, 2,
                               HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>,
                                                      HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>::NodeHashF> >
                    DynAttrsType;

                VM& GetVM() const { return pTraits->GetVM(); }
                const DynAttrsType* GetDynamicAttrs() const { return &DynAttrs; }

                SPtr<Traits> pTraits;
                DynAttrsType DynAttrs;
                void* pUserDataHolder;
            };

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

                namespace fl_net
                {
                    // src: PDB 1.10.155 (class, base, toString)
                    class URLVariables : public fl::Object
                    {
                    public:
                        void toString(ASString& result);
                    };

                    // written after the Scaleform GFx 4.3 source: walks the dynamic properties and writes each as name=value
                    // (both URI-encoded, joined by an ampersand) into a buffer, then returns the buffer's text as the result
                    void URLVariables::toString(ASString& result)
                    {
                        StringBuffer sbuf;
                        const Object::DynAttrsType* dynAttrs = GetDynamicAttrs();
                        if (dynAttrs)
                        {
                            Object::DynAttrsType::ConstIterator it = dynAttrs->Begin();
                            for (; !it.IsEnd(); ++it)
                            {
                                const ASString& name = it->First.GetName();
                                const AS3::Value& asval = it->Second;

                                if (sbuf.GetLength() > 0)
                                {
                                    sbuf.AppendChar('&');
                                }
                                String res;
                                ASUtils::AS3::EncodeURIComponent(name.ToCStr(), name.GetSize(), res, true);
                                sbuf.AppendString(res.ToCStr(), res.GetSize());
                                sbuf.AppendChar('=');

                                ASString valueStr(GetVM().GetStringManager().CreateEmptyString());
                                if (asval.Convert2String(valueStr))
                                {
                                    res.Clear();
                                    ASUtils::AS3::EncodeVar(valueStr.ToCStr(), valueStr.GetSize(), res, true);
                                    sbuf.AppendString(res.ToCStr(), res.GetSize());
                                }
                            }
                        }
                        result = GetVM().GetStringManager().CreateString(sbuf.ToCStr());
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_toString
