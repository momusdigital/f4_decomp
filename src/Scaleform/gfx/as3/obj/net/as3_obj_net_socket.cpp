// Functions of Scaleform/gfx/as3/obj/net/as3_obj_net_socket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include "shared/ASStringManager.h"
#include "shared/AllocInfo.h"
#include "shared/ArrData.h"
#include "shared/Condition.h"
#include "shared/ConstructedObject.h"
#include "shared/CreatedObject.h"
#include "shared/RCntPtr.h"
#include "shared/ScaleformHeap.h"
#include "shared/CheckResult.h"
#include "shared/ASStringNode.h"

// @f4 0x1421ba950  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_30 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Socket(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30(target + Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_30

// @f4 0x1421bab60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_31 {
// src: PC_PDB_2019 0x1421bab60
// Scaleform AS3 thunk for Socket method 31 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, long a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_31;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 31, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_31)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_31

// @f4 0x1421bacb0  Scaleform/gfx/as3/obj/net/as3_obj_net_responder.cpp:44
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_net_ResponderCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class Responder : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_net
{
class Responder;
}
}

namespace ClassTraits
{
namespace fl_net
{
class Responder : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Responder(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bacb0
Pickable<Traits> Responder::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Responder), 0)) Responder(vm, Scaleform_GFx_AS3_fl_net_ResponderCI));
    InstanceTraits::fl_net::Responder* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::Responder), 0)) InstanceTraits::fl_net::Responder;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_net_ResponderCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_MakeClassTraits

// @f4 0x1421baf40  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Socket_32 {

struct Value
{
    uint32_t flags;
    uint8_t pad4[0x4];
    void* bonus;
    void* value;
    void* extra;

    CheckResult Convert2UInt32(unsigned long& out) const;
};

struct VM
{
    uint8_t pad0[0xa8];
    uint8_t exception;
};

struct Args
{
    VM* vm;
    Value* result;
    void* arg0;
    unsigned long arg1;
    uint8_t pad1c[0x4];
    unsigned long arg2;
};

extern char Scaleform_GFx_AS3_fl_utils_ByteArrayTI[];
extern int Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32)(void*, Value*, void*, unsigned long, unsigned long);

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM*, void*, Value*, const Value*);

void Scaleform_GFx_AS3_ThunkFunc3_Func_fl_net_32(void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* target = obj->value;
    Args args;
    args.vm = vm;
    args.result = result;
    args.arg0 = 0;
    if (argc > 0)
    {
        Value v;
        v.flags = 0;
        v.bonus = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_utils_ByteArrayTI, &v, &argv[0]);
        args.arg0 = v.value;
        uint32_t flags = v.flags;
        if ((int)(flags & 0x1f) > 9)
        {
            uint32_t shifted = flags >> 9;
            if ((uint8_t)shifted & 1)
            {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v);
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
            }
        }
    }
    args.arg1 = 0;
    if (vm->exception == 0 && argc > 1)
    {
        argv[1].Convert2UInt32(args.arg1);
    }
    args.arg2 = 0;
    if (vm->exception == 0 && argc > 2)
    {
        argv[2].Convert2UInt32(args.arg2);
    }
    if (vm->exception == 0)
    {
        Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32((uint8_t*)target + (int64_t)Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32_at_8, args.result, args.arg0, args.arg1, args.arg2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Socket_32

// @f4 0x1421bb150  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_33 {
// src: PC_PDB_2019 0x1421bb150
// Scaleform AS3 thunk for Socket method 33 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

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
class Object;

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
    CheckResult Convert2Number(double& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, double a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_33;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 33, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_33)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_33

// @f4 0x1421bb580  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_34 {
// src: PC_PDB_2019 0x1421bb580
// Scaleform AS3 thunk for Socket method 34 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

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
class Object;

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
    CheckResult Convert2Number(double& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, double a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_34;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 34, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_34)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_34

// @f4 0x1421bb610  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLLoader {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_URLLoader(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader(Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLLoader

// @f4 0x1421bb6a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_35 {
// src: PC_PDB_2019 0x1421bb6a0
// Scaleform AS3 thunk for Socket method 35 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, long a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_35;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 35, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_35)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_35

// @f4 0x1421bb7c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_21 {
// Scaleform GFx AS3 thunk types (only the fields this function touches). // src: PDB 1.10.155

union VU1 {
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

struct VSUnion {
    VU1 _1;
    void* _2;
};

union VU {
    VSUnion VS;
};

struct Value {
    unsigned int Flags;   // +0x00
    unsigned int m_pad04; // +0x04
    void* m_pad08;        // +0x08
    VU value;             // +0x10
};

struct VM {
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Value::Convert2Boolean -- returns bool in al (8-bit return) // src: PDB 1.10.155
unsigned char Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* value);

extern "C" void (*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21)(void* self, Value* result, unsigned char flag);
extern "C" int Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21_at_8;

// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,21,Scaleform::GFx::AS3::Value const ,bool>::Func  // src: PC_PDB_2019 0x1421bb7c0
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_21(const void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* instancePtr = obj->value.VS._1.VStr;
    unsigned char converted = 0;

    if (argc > 0) {
        converted = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    }

    if (!vm->HandleException) {
        void* method = (char*)instancePtr + Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21_at_8;
        Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21(method, result, converted);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_21

// @f4 0x1421bb820  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Socket_36 {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
class ASStringManager;

// src: PC_PDB_2019 for the type and ReleaseNode, reasoned names for the node fields.
struct ASStringNode
{
    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;
};

// src: PC_PDB_2019 for the type, reasoned name for the node pointer.
class ASString
{
public:
    ASStringNode* pNode;
};

// src: PC_PDB_2019 for the type, reasoned names for the string manager layout.
class ASStringManager
{
public:
    virtual ~ASStringManager();

    MemoryHeap* pHeap;
    ASStringNode* pFreeStringNodes;
    void* pFreeTextBuffers;
    void* pStringNodePages;
    void* pTextBufferPages;
    void* pStringTable;
    size_t StringCount;
    ASStringNode EmptyStringNode;
};

namespace AS3
{
struct ThunkInfo;
class FlashUI;
class XMLSupport;
class Value;

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

// src: PC_PDB_2019 for the type, reasoned names for its built-in string cache.
class StringManager
{
public:
    ASStringNode* Builtins[65];
    ASStringManager* pStringManager;
};

// src: PC_PDB_2019 for the types, reasoned names for the storage fields.
class ValueStack
{
    Value* pCurrent;
    Value* pEnd;
    Value* pPage;
    void* pPages;
};

class ValueRegisterFile
{
    Value* pCurrent;
    Value* pEnd;
    Value* pPage;
    void* pPages;
    size_t Size;
};

// src: PC_PDB_2019 for the VM fields.
class VM
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    struct GCGuard
    {
        void* Collector;
    } GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    struct
    {
        Value* Data;
        size_t Size;
        size_t Capacity;
        MemoryHeap* Heap;
    } ScopeStack;
    bool HandleException;
};

// src: PC_PDB_2019 for Value layout, reasoned names for the object payload.
class Value
{
public:
    unsigned long Flags;
    union Extra
    {
        void* pTraits;
        size_t Index;
    } Bonus;
    union VU
    {
        Instances::fl_net::Socket* pObject;
        struct
        {
            void* pFunction;
            void* pReceiver;
        } Closure;
    } value;
};

// src: PC_PDB_2019 for the templates, reasoned names for the stored arguments.
template <class A1, class A2>
struct DefArgs2
{
    DefArgs2(A1 first, A2 second)
    {
        Arg2 = second;
        const bool releaseFirst = --first.pNode->RefCount == 0;
        Arg1 = first;
        if (releaseFirst)
            first.pNode->ReleaseNode();
        second.pNode->Release();
    }

    ASString Arg1;
    ASString Arg2;
};

template <class R, class A1, class A2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv,
              const DefArgs2<A1, A2>& defaults);

    VM& Vm;
    Value& Result;
    ASString Arg1;
    ASString Arg2;
};

template <class C, int Method, class R, class A1, class A2>
class ThunkFunc2
{
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result,
                     unsigned int argc, const Value* argv);
};

typedef void (Instances::fl_net::Socket::*SocketMethod)(const Value&, const ASString&, const ASString&);
extern "C" SocketMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_36;

// src: PC_PDB_2019 0x1421bb820
template <>
void ThunkFunc2<Instances::fl_net::Socket, 36, const Value, const ASString&, const ASString&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* socket = obj.value.pObject;
    const StringManager& strings = vm.GetStringManager();

    // Q14: Track the default references separately through argument conversion.
    ASString first;
    const ASString second = {&strings.pStringManager->EmptyStringNode};
    second.pNode->AddRef();
    first.pNode = &strings.pStringManager->EmptyStringNode;
    first.pNode->RefCount += 2;
    second.pNode->AddRef();

    UnboxArgV2<const Value, const ASString&, const ASString&> args(
        vm, result, argc, argv, DefArgs2<const ASString&, const ASString&>(first, second));
    if (!vm.IsException())
        (socket->*Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_36)(args.Result, args.Arg1, args.Arg2);

    args.Arg2.pNode->Release();
    args.Arg1.pNode->Release();
    second.pNode->Release();
    first.pNode->Release();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Socket_36

// @f4 0x1421bbde0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_38 {
// src: PC_PDB_2019 0x1421bbde0
// Scaleform AS3 thunk for Socket method 38 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, long a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_38;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 38, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_38)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_38

// @f4 0x1421bbf00  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_39 {
// src: PC_PDB_2019 0x1421bbf00
// Scaleform AS3 thunk for Socket method 39 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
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

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, unsigned long a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_39;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 39, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_39)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_39

// @f4 0x1421bbf70  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_SharedObject_3 {
// src: PC_PDB_2019 0x1421bbf70
// Scaleform AS3 thunk for SharedObject method 3 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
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

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod)(Value& result, unsigned long a0);
extern SharedObjectMethod Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_3;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 3, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_3)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_SharedObject_3

// @f4 0x1421bc2a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SharedObject_4 {
// src: PC_PDB_2019 0x1421bc2a0
// Scaleform AS3 thunk for SharedObject method 4 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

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
class Object;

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
    CheckResult Convert2Number(double& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod)(Value& result, double a0);
extern SharedObjectMethod Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_4;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 4, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_4)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SharedObject_4

// @f4 0x1421bc330  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_Socket_ulong {
// src: PC_PDB_2019 0x1421bc330 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_Socket(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_Socket(VM &vm, const Value &obj, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong(static_cast<char *>(obj.value.Object) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong_at_8, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_net_Socket_ulong

// @f4 0x1421bc4a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_5 {
// src: PC_PDB_2019 0x1421bc4a0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_5(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_5(VM &vm, const Value &obj, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5(static_cast<char *>(obj.value.Object) + Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5_at_8, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_5

// @f4 0x1421bc510  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_1 {
// src: PC_PDB_2019 0x1421bc510 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_1(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_1(VM &vm, const Value &obj, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1(static_cast<char *>(obj.value.Object) + Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1_at_8, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_1

// @f4 0x1421bc5f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SharedObject_6 {
// src: PC_PDB_2019 0x1421bc5f0
// Scaleform AS3 thunk for SharedObject method 6 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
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

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod)(Value& result, unsigned long a0);
extern SharedObjectMethod Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_6;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_6)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SharedObject_6

// @f4 0x1421bc6d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_7 {
// src: PC_PDB_2019 0x1421bc6d0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_7(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_7(VM &vm, const Value &obj, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7(static_cast<char *>(obj.value.Object) + Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7_at_8, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_7

// @f4 0x1421bc7f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_8 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_8(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8(Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_8

// @f4 0x1421bc910  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_9 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_9(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9(Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SharedObject_9

// @f4 0x1421bcae0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_6 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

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
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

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

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_6)(long&);

// src: PC_PDB_2019 0x1421bcae0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 6, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> args(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_6)(args.value);
    args.Commit();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_6

// @f4 0x1421bcc40  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloaderdataformat.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_net_URLLoaderDataFormatCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class URLLoaderDataFormat : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_net
{
class URLLoaderDataFormat;
}
}

namespace ClassTraits
{
namespace fl_net
{
class URLLoaderDataFormat : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    URLLoaderDataFormat(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class URLLoaderDataFormatClass : public Class
{
public:
    __declspec(nothrow) explicit URLLoaderDataFormatClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_vftable;
        binary = "binary";
        text = "text";
        variables = "variables";
    }

private:
    const char* binary;
    const char* text;
    const char* variables;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bcc40
Pickable<Traits> URLLoaderDataFormat::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(URLLoaderDataFormat), 0)) URLLoaderDataFormat(vm, Scaleform_GFx_AS3_fl_net_URLLoaderDataFormatCI));
    InstanceTraits::fl_net::URLLoaderDataFormat* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::URLLoaderDataFormat), 0))
            InstanceTraits::fl_net::URLLoaderDataFormat;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_net_URLLoaderDataFormatCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(URLLoaderDataFormatClass), 0)) URLLoaderDataFormatClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_MakeClassTraits

// @f4 0x1421bcea0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_7 {
// src: PC_PDB_2019 0x1421bcea0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_7(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_7(VM &vm, const Value &obj, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7(static_cast<char *>(obj.value.Object) + Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7_at_8, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_7

// @f4 0x1421bd030  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_8 {
// src: PC_PDB_2019 0x1421bd030
// Scaleform AS3 thunk for Socket method 8 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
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

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, unsigned long a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 8, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_8)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_8

// @f4 0x1421bd0a0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_SharedObject_12 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_SharedObject(uint64_t first, uint64_t second, Object* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12(Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_SharedObject_12

// @f4 0x1421bd1a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_NetConnection_4 {
// src: PC_PDB_2019 0x1421bd1a0
// Scaleform AS3 thunk for NetConnection method 4 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance NetConnection;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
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

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod)(Value& result, unsigned long a0);
extern NetConnectionMethod Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_4;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::NetConnection, 4, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::NetConnection* self = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_4)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_NetConnection_4

// @f4 0x1421bd380  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobjectflushstatus.cpp:64
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_net_SharedObjectFlushStatusCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_net {
class SharedObjectFlushStatus
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SharedObjectFlushStatus(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_vftable;
    }
    static Pickable<SharedObjectFlushStatus> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_net {
class SharedObjectFlushStatus;
}}

namespace Classes { namespace fl_net {
class SharedObjectFlushStatus
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* FLUSHED;
    const char* PENDING;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SharedObjectFlushStatus(ClassTraits::fl_net::SharedObjectFlushStatus& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_vftable;
        FLUSHED = "flushed";
        PENDING = "pending";
    }
};
}}

}}}

// src: PC_PDB_2019 0x1421bd380
Pickable<ClassTraits::fl_net::SharedObjectFlushStatus> ClassTraits::fl_net::SharedObjectFlushStatus::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SharedObjectFlushStatus> ctr(new (mh) SharedObjectFlushStatus(vm, Scaleform_GFx_AS3_fl_net_SharedObjectFlushStatusCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_net::SharedObjectFlushStatus> itr(static_cast<InstanceTraits::fl_net::SharedObjectFlushStatus*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_net_SharedObjectFlushStatusCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_net::SharedObjectFlushStatus> cl(new (mh) Classes::fl_net::SharedObjectFlushStatus(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_MakeClassTraits

// @f4 0x1421bd480  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_5 {
// src: PC_PDB_2019 0x1421bd480 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_5(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_5(VM &vm, const Value &obj, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5(static_cast<char *>(obj.value.Object) + Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5_at_8, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_5

// @f4 0x1421bd4f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_10 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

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
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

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

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_10)(long&);

// src: PC_PDB_2019 0x1421bd4f0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 10, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> args(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_10)(args.value);
    args.Commit();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_10

// @f4 0x1421bd750  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_NetConnection_6 {
// src: PC_PDB_2019 0x1421bd750
// Scaleform AS3 thunk for NetConnection method 6 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance NetConnection;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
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

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod)(Value& result, unsigned long a0);
extern NetConnectionMethod Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_6;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::NetConnection, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::NetConnection* self = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_6)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_NetConnection_6

// @f4 0x1421bd7c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_11 {
// src: PC_PDB_2019 0x1421bd7c0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_11(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_11(VM &vm, const Value &obj, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11(static_cast<char *>(obj.value.Object) + Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11_at_8, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_11

// @f4 0x1421bd8a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_12 {
// src: PC_PDB_2019 0x1421bd8a0
// Scaleform AS3 thunk for Socket method 12 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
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

typedef void (Instances::fl_net::Socket::*SocketMethod)(Value& result, unsigned long a0);
extern SocketMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_12;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 12, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_12)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Socket_12

// @f4 0x1421bda10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_13 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_13(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13(Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_13

// @f4 0x1421bda30  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:855
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_net_SharedObjectCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_net_SharedObject_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class SharedObject : public Traits
{
public:
    SharedObject(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_vftable;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl_net
{
class SharedObject : public Traits
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    SharedObject(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class SharedObjectClass : public Class
{
public:
    __declspec(nothrow) explicit SharedObjectClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_net_SharedObject_vftable;
        field50 = 0;
    }

private:
    volatile unsigned __int64 field50;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bda30
Pickable<Traits> SharedObject::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(SharedObject), 0)) SharedObject(vm, Scaleform_GFx_AS3_fl_net_SharedObjectCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::SharedObject), 0))
            InstanceTraits::fl_net::SharedObject(vm, Scaleform_GFx_AS3_fl_net_SharedObjectCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(SharedObjectClass), 0)) SharedObjectClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_MakeClassTraits

// @f4 0x1421bddc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_15 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_15(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15(Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_15

// @f4 0x1421bde50  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_1 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_1(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1(target + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_1

// @f4 0x1421be0d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_17 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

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
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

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

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_17)(long&);

// src: PC_PDB_2019 0x1421be0d0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 17, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> args(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_17)(args.value);
    args.Commit();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_17

// @f4 0x1421be1b0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_NetConnection_12 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_NetConnection_12(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12(Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_NetConnection_12

// @f4 0x1421be1d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_13 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_13(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13(Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_NetConnection_13

// @f4 0x1421be1f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_3 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_3(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3(target + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_3

// @f4 0x1421be250  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Socket_18 {

struct Value
{
    uint32_t flags;
    uint8_t pad4[0x4];
    void* bonus;
    void* value;
    void* extra;

    CheckResult Convert2UInt32(unsigned long& out) const;
};

struct VM
{
    uint8_t pad0[0xa8];
    uint8_t exception;
};

struct Args
{
    VM* vm;
    Value* result;
    void* arg0;
    unsigned long arg1;
    uint8_t pad1c[0x4];
    unsigned long arg2;
};

extern char Scaleform_GFx_AS3_fl_utils_ByteArrayTI[];
extern int Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18)(void*, Value*, void*, unsigned long, unsigned long);

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM*, void*, Value*, const Value*);

void Scaleform_GFx_AS3_ThunkFunc3_Func_fl_net_18(void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* target = obj->value;
    Args args;
    args.vm = vm;
    args.result = result;
    args.arg0 = 0;
    if (argc > 0)
    {
        Value v;
        v.flags = 0;
        v.bonus = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_utils_ByteArrayTI, &v, &argv[0]);
        args.arg0 = v.value;
        uint32_t flags = v.flags;
        if ((int)(flags & 0x1f) > 9)
        {
            uint32_t shifted = flags >> 9;
            if ((uint8_t)shifted & 1)
            {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v);
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
            }
        }
    }
    args.arg1 = 0;
    if (vm->exception == 0 && argc > 1)
    {
        argv[1].Convert2UInt32(args.arg1);
    }
    args.arg2 = 0;
    if (vm->exception == 0 && argc > 2)
    {
        argv[2].Convert2UInt32(args.arg2);
    }
    if (vm->exception == 0)
    {
        Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18((uint8_t*)target + (int64_t)Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18_at_8, args.result, args.arg0, args.arg1, args.arg2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Socket_18

// @f4 0x1421be5b0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_NetConnection_14 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_NetConnection(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14(Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_net_NetConnection_14

// @f4 0x1421be910  Scaleform/gfx/as3/obj/net/as3_obj_net_filefilter.cpp:68
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_net_FileFilterCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class FileFilter : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_net
{
class FileFilter;
}
}

namespace ClassTraits
{
namespace fl_net
{
class FileFilter : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    FileFilter(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421be910
Pickable<Traits> FileFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(FileFilter), 0)) FileFilter(vm, Scaleform_GFx_AS3_fl_net_FileFilterCI));
    InstanceTraits::fl_net::FileFilter* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::FileFilter), 0)) InstanceTraits::fl_net::FileFilter;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_net_FileFilterCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_MakeClassTraits

// @f4 0x1421bebf0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_6 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_6(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6(Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_URLRequest_6

// @f4 0x1421bec10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_21 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21)(void* self, long* out);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21_at_8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { char data[0x30]; };
class VM { public: char pad00[0xa8]; bool HandleException; };

class Value
{
public:
    void AssignUnsafe(long i) throw()
    {
        VU v;
        Flags = (Flags & 0xffffffe2) | 2;
        v.IValue = i;
        value = v;
    }

    union VU
    {
        long IValue;
        double NValue;
        void* VObj[2];
    };

    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace Instances { namespace fl_net { class Socket; } }

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

struct UnboxArgV0_long
{
    UnboxArgV0_long(VM& v, Value& res) throw() : vm(&v), result(&res), r(0) {}
    VM* vm;
    Value* result;
    long r;
};

// src: PC_PDB_2019 0x1421bec10
template <>
void ThunkFunc0<Instances::fl_net::Socket, 21, long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.value.VObj[0];
    UnboxArgV0_long a(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21((char*)self + Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21_at_8, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_21

// @f4 0x1421bf0a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_23 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_23(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23(Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_23

// @f4 0x1421bf0c0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestmethod.cpp:72
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_net_URLRequestMethodCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_vftable[];
extern const char str_GET[];
extern const char str_PUT[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class URLRequestMethod : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_net
{
class URLRequestMethod;
}
}

namespace ClassTraits
{
namespace fl_net
{
class URLRequestMethod : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    URLRequestMethod(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class URLRequestMethodClass : public Class
{
public:
    __declspec(nothrow) explicit URLRequestMethodClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_vftable;
        methodDelete = "DELETE";
        methodGet = str_GET;
        methodHead = "HEAD";
        methodOptions = "OPTIONS";
        methodPost = "POST";
        methodPut = str_PUT;
    }

private:
    const char* methodDelete;
    const char* methodGet;
    const char* methodHead;
    const char* methodOptions;
    const char* methodPost;
    const char* methodPut;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bf0c0
Pickable<Traits> URLRequestMethod::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(URLRequestMethod), 0)) URLRequestMethod(vm, Scaleform_GFx_AS3_fl_net_URLRequestMethodCI));
    InstanceTraits::fl_net::URLRequestMethod* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::URLRequestMethod), 0))
            InstanceTraits::fl_net::URLRequestMethod;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_net_URLRequestMethodCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(URLRequestMethodClass), 0)) URLRequestMethodClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_MakeClassTraits

// @f4 0x1421bf2f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_24 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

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
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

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

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::Socket::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_24)(long&);

// src: PC_PDB_2019 0x1421bf2f0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 24, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> args(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_24)(args.value);
    args.Commit();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_24

// @f4 0x1421bf590  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_25 {
// src: PC_PDB_2019 0x1421bf590 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_25(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_25(VM &vm, const Value &obj, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25(static_cast<char *>(obj.value.Object) + Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25_at_8, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_25

// @f4 0x1421bf750  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_11 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_11(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11(target + Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_11

// @f4 0x1421bf7b0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_27 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,27,unsigned long>::Func
// Unboxes no arguments, calls the native accessor at its thunk offset and
// stores the returned integer into the result value. // src: PDB 1.10.155

// src: PDB 1.10.155
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PDB 1.10.155
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PDB 1.10.155
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PDB 1.10.155
struct Value
{
    unsigned int Flags;   // +0x00
    unsigned int m_pad04; // +0x04
    void* m_pad08;        // +0x08
    VU value;             // +0x10
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PDB 1.10.155
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27)(char* instance, unsigned long* result);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27_at_8;

void Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_27(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<unsigned long> args;

    args.Vm = vm;
    char* instance = obj->value.VS._1.VStr + Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27_at_8;
    args.Result = result;
    args.r = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27(instance, &args.r);
    if (!args.Vm->HandleException)
    {
        unsigned long nValue = args.r;
        VU returned;
        Value* pResult = args.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 3;
        returned.VS._1.VInt = nValue;
        pResult->value = returned;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Socket_27

// @f4 0x1421bf890  Scaleform/gfx/as3/obj/net/as3_obj_net_objectencoding.cpp:81
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_net_ObjectEncodingCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class ObjectEncoding : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_net
{
class ObjectEncoding;
}
}

namespace ClassTraits
{
namespace fl_net
{
class ObjectEncoding : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ObjectEncoding(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class ObjectEncodingClass : public Class
{
public:
    __declspec(nothrow) explicit ObjectEncodingClass(ClassTraits::Traits& traits) : Class(traits)
    {
        f0 = 0;
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_vftable;
        f1 = 3;
        f2 = 3;
    }

private:
    int f0;
    int f1;
    int f2;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bf890
Pickable<Traits> ObjectEncoding::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ObjectEncoding), 0)) ObjectEncoding(vm, Scaleform_GFx_AS3_fl_net_ObjectEncodingCI));
    InstanceTraits::fl_net::ObjectEncoding* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::ObjectEncoding), 0)) InstanceTraits::fl_net::ObjectEncoding;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_net_ObjectEncodingCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ObjectEncodingClass), 0)) ObjectEncodingClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_MakeClassTraits

// @f4 0x1421bfad0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_13 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_net_URLRequest_13(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13(target + Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_URLRequest_13

// @f4 0x1421bfb30  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_Array_SPtr {
struct Value;
struct Object2;

struct Value
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value*, void*);

void* Scaleform_GFx_AS3_Value_ctor_Array(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Array_SPtr

// @f4 0x1421bfb60  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_NetConnection {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_NetConnection(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_NetConnection

// @f4 0x1421bfb80  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SharedObject {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_SharedObject(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SharedObject

// @f4 0x1421bfba0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Socket {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Socket(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Socket

// @f4 0x1421bfbc0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_URLLoader {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_URLLoader(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_URLLoader

// @f4 0x1421bfbe0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_URLRequest {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_URLRequest(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_URLRequest

// @f4 0x1421bfc00  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_URLRequestHeader {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_URLRequestHeader(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_URLRequestHeader

// @f4 0x1421bfc20  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_URLVariables {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_URLVariables(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_URLVariables

// @f4 0x1421bfe50  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_bool_Scaleform_GFx_AS3_Value {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_Value_Convert2Boolean(void*, void*, void*);

void Scaleform_GFx_AS3_Convert_bool_Scaleform_GFx_AS3_Value(void* vm, Object* to, void* from)
{
    to->m0 = Scaleform_GFx_AS3_Value_Convert2Boolean(from, to, from);
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_bool_Scaleform_GFx_AS3_Value

// @f4 0x1421bfe70  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_fl_net(uint64_t to,uint64_t *from)
{
  uint64_t value1;

  value1 = *from;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Object((uint64_t)(to), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}

// @f4 0x1421bffa0  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_unsigned_int {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Scaleform::MsgFormat::FormatD1<int>  // src: PDB 1.10.155

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

extern "C" bool Scaleform_MsgFormat_NextFormatter(void* self);  // Scaleform::MsgFormat::NextFormatter  // src: PDB 1.10.155
extern "C" void* Scaleform_LongFormatter_ctor_MsgFormat_uint(void* buffer, void* self, int value);  // Scaleform::LongFormatter::LongFormatter  // src: PDB 1.10.155
extern "C" void Scaleform_MsgFormat_Bind(void* self, void* formatter, bool bind);  // Scaleform::MsgFormat::Bind  // src: PDB 1.10.155

struct MemoryHeapVTable
{
    char reserved[0x48];
    void* (*Alloc)(void* self, unsigned __int64 size, unsigned __int64 alignment, const void* info);
};

struct MemoryHeap
{
    MemoryHeapVTable* vtable;
};

struct StackMemPool
{
    MemoryHeap* pHeap;
    char Buff[0x200];
    char* BuffPtr;
    unsigned __int64 BuffSize;
};

struct MsgFormat
{
    void* vtable;
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned char pad0A[0x1D6];
    StackMemPool MemPool;
};

// Scaleform::MsgFormat::FormatD1<unsigned int> in the 2019 PC symbols; placeholder name kept (template: Scaleform::MsgFormat::FormatD1<unsigned int>)
extern "C" void Scaleform_MsgFormat_FormatD1_unsigned_int(MsgFormat* self, int* v)
{
    if (Scaleform_MsgFormat_NextFormatter(self))
    {
        StackMemPool* pool = &self->MemPool;
        while (true)
        {
            char* buffer;
            if (pool->BuffSize >= 0x60)
            {
                buffer = pool->BuffPtr;
                pool->BuffPtr = (char*)((((unsigned __int64)buffer + 0x5F) & ~7ull) + 8);
                unsigned __int64 used = (unsigned __int64)pool->BuffPtr - (unsigned __int64)pool - 8;
                pool->BuffSize = (used < 0x200) ? (0x200 - used) : 0;
            }
            else
            {
                if (pool->pHeap != nullptr)
                    buffer = (char*)(pool->pHeap->vtable)->Alloc(pool->pHeap, 0x60, 8, nullptr);
                else
                    buffer = (char*)((MemoryHeapVTable*)((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->vtable)->Alloc((MemoryHeap*)Scaleform_Memory_pGlobalHeap, 0x60, 8, nullptr);
            }

            Scaleform_MsgFormat_Bind(self, buffer ? Scaleform_LongFormatter_ctor_MsgFormat_uint(buffer, self, *v) : nullptr, true);
            if (!Scaleform_MsgFormat_NextFormatter(self))
                break;
        }
    }

    ++self->FirstArgNum;
}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_unsigned_int

// @f4 0x1421c0090  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_fl_Object {
struct Object;

struct Node
{
	Object* m_key;
	Object* m_value;
	unsigned long long m_hash;
};

// The node storage: the mask at +8, then the 24-byte nodes from +0x18.
struct SetStorage
{
	void* unk00;
	unsigned long long m_mask;  // 08
	void* unk10;
	Node m_nodes[1];            // 18
};

struct Set
{
	SetStorage* m_storage;
	unsigned long long m_count;

	long long Scaleform_HashSetBase_findIndexCore_Object(Object* const& key, unsigned long long alt);

	template <class K>
	Node* Scaleform_HashSetBase_GetAlt_Instances_Object(K const& key);
};

// src: PC_PDB_2019 0x1421c0090
template <class K>
Node* Set::Scaleform_HashSetBase_GetAlt_Instances_Object(K const& key)
{
	SetStorage* storage = m_storage;
	if (storage)
	{
		unsigned long long alt = storage->m_mask & *(unsigned long long const*)&key;
		long long index = Scaleform_HashSetBase_findIndexCore_Object(key, alt);
		if (index >= 0)
		{
			return &storage->m_nodes[index];
		}
	}
	return 0;
}

template Node* Set::Scaleform_HashSetBase_GetAlt_Instances_Object<Object*>(Object* const& key);
}   // namespace ns_Scaleform_HashSetBase_GetAlt_fl_Object

// @f4 0x1421c00d0  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_fl_net {
namespace Scaleform {

template <class T, int SID>
struct AllocatorLH {};

namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x1c];
    uint32_t HashFlags;
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {};

struct ASStringHashFunctor {};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_net {

class SharedObject;

} // namespace fl_net
} // namespace Instances
} // namespace AS3
} // namespace GFx

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    T Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    template <class K>
    C* GetAlt(const K& key);

private:
    template <class K>
    ptrdiff_t findIndexCore(const K& key, size_t hashValue) const;

    TableType* pTable;
};

typedef HashNode<
    GFx::ASString,
    GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>,
    GFx::ASStringHashFunctor>
    SharedObjectHashNode;

// src: PC_PDB_2019 0x1421c00d0
template <>
template <>
SharedObjectHashNode* HashSetBase<
    SharedObjectHashNode,
    SharedObjectHashNode::NodeHashF,
    SharedObjectHashNode::NodeAltHashF,
    AllocatorLH<GFx::ASString, 324>,
    HashsetNodeEntry<SharedObjectHashNode, SharedObjectHashNode::NodeHashF> >::GetAlt<GFx::ASString>(
    const GFx::ASString& key) {
    TableType* t = pTable;
    if (!t) {
        return nullptr;
    }
    ptrdiff_t idx = findIndexCore(key, static_cast<size_t>(key.pNode->HashFlags) & t->SizeMask);
    if (idx >= 0) {
        typedef HashsetNodeEntry<SharedObjectHashNode, SharedObjectHashNode::NodeHashF> Entry;
        return &reinterpret_cast<Entry*>(t + 1)[idx].Value;
    }
    return nullptr;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_GetAlt_fl_net

// @f4 0x1421c0110  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_net_NetConnection {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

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

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_net {
class NetConnection
{
};
}}

// src: PC_PDB_2019 0x1421c0110
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::NetConnection, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_net_NetConnection

// @f4 0x1421c01c0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:39
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_NetConnection_2 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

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

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_net {
class NetConnection
{
};
}}

// src: PC_PDB_2019 0x1421c01c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::NetConnection, 11, 2, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_NetConnection_2

// @f4 0x1421c0240  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:273
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_fl_net_SharedObject_1 {
struct ResultHolder
{
    void* unk00;
};

struct SourceObject
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    void* handler;
};

struct CreatedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_fl_net_SharedObject_1(ResultHolder* result, SourceObject* sm)
{
    void* handler = sm->handler;
    void* object = Scaleform_GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject*)object)->refCount;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_fl_net_SharedObject_1

// @f4 0x1421c02d0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:266
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_fl_net_SharedObject_0 {
struct ResultHolder
{
    void* unk00;
};

struct SourceObject
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    void* handler;
};

struct CreatedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_fl_net_SharedObject_0(ResultHolder* result, SourceObject* sm)
{
    void* handler = sm->handler;
    void* object = Scaleform_GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject*)object)->refCount;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_fl_net_SharedObject_0

// @f4 0x1421c0340  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_net_SharedObject_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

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

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_net {
class SharedObject
{
};
}}

// src: PC_PDB_2019 0x1421c0340
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::SharedObject, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_net_SharedObject_1

// @f4 0x1421c03d0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:252
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_SharedObject_10 {
struct ResultHolder
{
    void* unk00;
};

struct SourceObject
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    void* handler;
};

struct CreatedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_net_10(ResultHolder* result, SourceObject* sm)
{
    void* handler = sm->handler;
    void* object = Scaleform_GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject*)object)->refCount;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_SharedObject_10

// @f4 0x1421c0450  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:259
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_net_SharedObject_14 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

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

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_net {
class SharedObject
{
};
}}

// src: PC_PDB_2019 0x1421c0450
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::SharedObject, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_net_SharedObject_14

// @f4 0x1421c0630  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Socket {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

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

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_net {
class Socket
{
};
}}

// src: PC_PDB_2019 0x1421c0630
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::Socket, 37, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Socket

// @f4 0x1421c0740  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_URLLoader {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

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

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_net {
class URLLoader
{
};
}}

// src: PC_PDB_2019 0x1421c0740
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::URLLoader, 0, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_URLLoader

// @f4 0x1421c0830  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_URLRequest {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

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

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_net {
class URLRequest
{
};
}}

// src: PC_PDB_2019 0x1421c0830
template <>
Value Impl::GetMethodDefArg<Instances::fl_net::URLRequest, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_URLRequest

// @f4 0x1421c0970  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_NetConnection {
// src: PC_PDB_2019 0x1421c0970

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class Socket : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x1421c0970
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_net::Socket>(Pickable<Instances::fl_net::Socket> v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_NetConnection

// @f4 0x1421c0980  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_SharedObject {
// src: PC_PDB_2019 0x1421c0980

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

// A by-value wrapper that hands a wrapped instance over to a value.
template <typename T>
class Pickable
{
public:
    T* pV;  // 0x00
};

class Value
{
public:
    template <typename T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;  // 0x00
};

namespace Instances
{
namespace fl_net
{

class SharedObject : public Object
{
};

}  // namespace fl_net
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SharedObject

// @f4 0x1421c0990  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_net_Socket {
// src: PC_PDB_2019 0x1421c0990
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::URLRequest>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_net {

class URLRequest : public Object
{
};

} } // namespace Instances::fl_net

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_net::URLRequest>(
    Pickable<GFx::AS3::Instances::fl_net::URLRequest> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_net_Socket

// @f4 0x1421c09a0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_URLLoader {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_net
{
class URLLoader : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x1421c09a0
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_net::URLLoader>(Pickable<Instances::fl_net::URLLoader>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_URLLoader

// @f4 0x1421c09b0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_URLRequest {
namespace Scaleform
{
// Smart pointer the script values take by value.
template <class T>
class Pickable
{
public:
    T* pV;   // 0x00
};

namespace GFx
{
namespace AS3
{
class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> p);
};

namespace Instances
{
namespace fl_net
{
class URLVariables : public Object
{
};
}
}

template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

// src: PC_PDB_2019 0x1421c09b0
template void Value::Pick<Instances::fl_net::URLVariables>(Pickable<Instances::fl_net::URLVariables> p);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_URLRequest

// @f4 0x1421c09c0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_URLRequestHeader {
// src: PC_PDB_2019 0x1421c09c0

// The Scaleform AS3 value type is not part of the shared headers, so the part of it this
// template instantiation needs is declared here.

namespace Scaleform
{

// A pointer that hands ownership of the object over to the value it is picked into.
template <class T>
class Pickable
{
public:
    T* pV;
};

namespace GFx
{
namespace AS3
{

// The base of every AS3 object.
class Object
{
public:
    virtual void Unk_00();

    unsigned __int64 m_state;     // 0x08
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    // Takes ownership of the object the pickable hands over.
    template <class T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;          // 0x00
    unsigned __int64 Bonus;       // 0x08
    unsigned __int64 value[2];    // 0x10
};

namespace Instances
{
namespace fl_net
{

// The header of an HTTP request the AS3 net API builds.
class URLRequestHeader : public Object
{
public:
    unsigned __int64 m_name;      // 0x10
};

}  // namespace fl_net
}  // namespace Instances

template void Value::Pick<Instances::fl_net::URLRequestHeader>(
    Pickable<Instances::fl_net::URLRequestHeader> v);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_URLRequestHeader

// @f4 0x1421c09d0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_URLVariables {
// src: PC_PDB_2019 0x1421c09d0
//
// Scaleform::GFx::AS3::Value::Pick<fl_net::URLVariables>: a pickable instance is
// forwarded to the Object* overload, which is where the value is stored.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Object
			{
			};

			// A reference to an instance of one known AS3 class.
			template <class T>
			class Pickable
			{
			public:
				T* m_pObject;
			};

			class Value
			{
			public:
				void Pick(Object* a_pObject);

				template <class T>
				void Pick(Pickable<T> a_value);
			};

			namespace Instances
			{
				namespace fl_net
				{
					class URLVariables : public Object
					{
					};
				}
			}

			template <class T>
			void Value::Pick(Pickable<T> v)
			{
				Pick(v.m_pObject);
			}
		}
	}
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_net::URLVariables>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_net::URLVariables> a_value);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_URLVariables

// @f4 0x1421c09e0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_Array {
// src: PC_PDB_2019 0x1421c09e0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_ArrayTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
namespace Instances { namespace fl { class Array; } }
} } }
using namespace Scaleform::GFx::AS3;
void ReadArg(VM &vm, unsigned int n, Instances::fl::Array *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_ArrayTI), tmp, argv[n]);
        result = static_cast<Instances::fl::Array *>(tmp.Object);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x1421c0a50  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_fl_net {
// src: PC_PDB_2019 0x1421c0a50
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_net_NetConnectionTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_fl_net(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_net_NetConnectionTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_fl_net

// @f4 0x1421c0ac0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_bool {
// src: PC_PDB_2019 0x1421c0ac0
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class Value
{
public:
    struct Extra
    {
        uintptr_t Bits;
    };

    union VU
    {
        double    Number;
        void *    VPtr;
        struct { uintptr_t Lo; uintptr_t Hi; } Pair;
    };

    unsigned long Flags;    // +0
    Extra         Bonus;    // +8
    VU            value;    // +16

    bool Convert2Boolean() const;
};

// Reads optional argument number n into result when it is present.
template <class T>
void ReadArg(VM &vm, unsigned n, T &result, unsigned argc, const Value *argv)
{
    if (argc > n)
        result = argv[n].Convert2Boolean();
}

template void ReadArg<bool>(VM &vm, unsigned n, bool &result, unsigned argc,
                            const Value *argv);

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_bool

// @f4 0x1421c0af0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_Net_All {
// src: PC_PDB_2019 0x1421c0af0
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

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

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
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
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
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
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
    void CheckExpand(void* pheapAddr);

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
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Object;
                }
            }
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::AS3::Instances::fl::Object*, Scaleform::GFx::AS3::Instances::fl::Object*, Scaleform::IdentityHash<Scaleform::GFx::AS3::Instances::fl::Object*> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object*, 2>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType KeyType;

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_Net_All

// @f4 0x1421c0c30  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_Obj_Net_All {
// src: PC_PDB_2019 0x1421c0c30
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

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
    HashNode& operator=(const HashNode& src);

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
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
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
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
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
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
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

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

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
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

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
            void AddRef() { RefCount++; }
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
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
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
                    Mask_RefCount = 0x3FFFFF,
                    Flag_Buffered = 0x400000,
                    Mask_State = 0x70000000
                };

                virtual ~RefCountBaseGC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~(Flag_Buffered | Mask_State);
                }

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
                SPtr(const SPtr& src) : pObject(src.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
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
typedef NodeType KeyType;

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_Obj_Net_All

// @f4 0x1421c0da0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_Net_All_2 {
extern void Scaleform_HashSetBase_setRawCapacity_Object_IdentityHash(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct NodeRef {
    void* const* pFirst;
    void* const* pSecond;
};

struct HashNode {
    void* First;
    void* Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef& o) { First = *o.pFirst; Second = *o.pSecond; }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const NodeRef& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return ((Entry*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts an identity-hashed key-value entry into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x1421c0da0
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_Object_IdentityHash(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_Object_IdentityHash(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = ((size_t)pe->Value.First) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_Net_All_2

// @f4 0x1421c0f30  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_Obj_Net_All_2 {
// src: PC_PDB_2019 0x1421c0f30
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

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src);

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
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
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
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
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
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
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

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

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
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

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
            void AddRef() { RefCount++; }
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
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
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
                    Mask_RefCount = 0x3FFFFF,
                    Flag_Buffered = 0x400000,
                    Mask_State = 0x70000000
                };

                virtual ~RefCountBaseGC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~(Flag_Buffered | Mask_State);
                }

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
                SPtr(const SPtr& src) : pObject(src.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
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
typedef NodeType::NodeRef KeyType;

template <>
inline void HashSetType::CheckExpand(void* pmemAddr)
{
    if (pTable == 0)
    {
        setRawCapacity(pmemAddr, 8);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_Obj_Net_All_2

// @f4 0x1421c1120  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_Object {
struct Object {
    int64_t next;
    uint64_t hash;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t mask;
    Object entries[1];
};

struct HashMap {
    Table* table;
};

int64_t Scaleform_HashSetBase_findIndexCore_Object(HashMap* self, uint64_t* key, int64_t hashValue)
{
    Table* table = self->table;
    int64_t index = hashValue;
    Object* entry = &table->entries[index];
    if (entry->next != -2 && (entry->hash & table->mask) == hashValue)
    {
        uint64_t mask = table->mask;
        for (;;)
        {
            uint64_t hash = entry->hash;
            if ((hash & mask) == hashValue && hash == *key)
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &table->entries[index];
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Object

// @f4 0x1421c1190  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_SPtr {
namespace Scaleform {
namespace GFx {
class ASStringNode { public: const char* pData; uint64_t unk08, unk10; int RefCount; unsigned HashFlags; };
class ASString {
public:
    size_t GetHash() const { return pNode->HashFlags; }
    bool operator==(const ASString& o) const { return pNode == o.pNode; }
    ASStringNode* pNode;
};
struct ASStringHashFunctor { size_t operator()(const ASString& s) const { return s.GetHash(); } };
namespace AS3 {
template <class T> class SPtr { public: T* pObject; };
namespace Instances { namespace fl_net { class SharedObject; } }
}
}
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF { size_t operator()(const HashNode& n) const { return HashF()(n.First); } };
    struct NodeAltHashF {};
    template <class K> bool operator==(const K& key) const { return First == key; }
};
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t maskValue) const { return HashF()(Value) & maskValue; }
    intptr_t NextInChain;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
using namespace Scaleform::GFx;
typedef HashNode<ASString, AS3::SPtr<AS3::Instances::fl_net::SharedObject>, ASStringHashFunctor> SONode;
typedef HashsetNodeEntry<SONode, SONode::NodeHashF> SOEntry;
typedef HashSetBase<SONode, SONode::NodeHashF, SONode::NodeAltHashF, AllocatorLH<ASString, 324>, SOEntry> SOHash;

// src: PC_PDB_2019 0x1421c1190
template <>
template <>
intptr_t SOHash::findIndexCore<ASString>(const ASString& key, size_t hashValue) const {
    size_t index = hashValue;
    const SOEntry* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
        return -1;
    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;
        index = e->NextInChain;
        if (index == (size_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_SPtr

// @f4 0x1421c13b0  Scaleform/gfx/as3/as3_marshalling.h:843
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_Scaleform_GFx_AS3_Value_bool_ctor {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_Value_Convert2Boolean(void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Impl_Coerce_Scaleform_GFx_AS3_Value_bool_ctor(void* apArg1, void* apArg2, Object* to, void* from)
{
    to->m0 = Scaleform_GFx_AS3_Value_Convert2Boolean(from, apArg2, to, from);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_Scaleform_GFx_AS3_Value_bool_ctor

// @f4 0x1421c14a0  Scaleform/gfx/as3/as3_marshalling.h:1497
namespace ns_Scaleform_GFx_AS3_DefArgs2_ctor_ASString {
struct LocalSource;


struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result {
    ASStringNode* object;
    uint32_t flags;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(LocalSource*);
void Scaleform_GFx_AS3_Value_AddRefInternal(LocalSource*);

Result* Scaleform_GFx_AS3_DefArgs2_ctor(Result* result, ASStringNode** a0, Value* a1)
{
    ASStringNode* object = *a0;
    result->object = object;
    object->RefCount++;

    result->flags = a1->flags;
    result->unk10 = a1->unk08;
    result->unk18 = a1->unk10;
    result->unk20 = a1->unk18;

    uint32_t flags = a1->flags;
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((LocalSource*)a1);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((LocalSource*)a1);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs2_ctor_ASString

// @f4 0x1421c1590  Scaleform/gfx/as3/as3_marshalling.h:1522
namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_ASString_AS3_Obj_Net_All {
struct LocalSource;

struct ASStringNode {
    uint64_t pData;
    uint64_t pManager;
    uint64_t pNextAlloc;
    long refCount;
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t value_VS__2;
};

struct Result {
    ASStringNode* first;
    ASStringNode* second;
    uint32_t flags;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(LocalSource*);
void Scaleform_GFx_AS3_Value_AddRefInternal(LocalSource*);

Result* Scaleform_GFx_AS3_DefArgs3_ctor_ASString(Result* result, ASStringNode** a0, ASStringNode** a1, Value* a2)
{
    ASStringNode* a = *a0;
    result->first = a;
    a->refCount++;

    ASStringNode* b = *a1;
    result->second = b;
    b->refCount++;

    result->flags = a2->flags;
    result->unk18 = a2->unk08;
    result->unk20 = a2->unk10;
    result->unk28 = a2->value_VS__2;

    uint32_t flags = a2->flags;
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_AddRefWeakRef(reinterpret_cast<LocalSource*>(a2));
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(reinterpret_cast<LocalSource*>(a2));
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_ASString_AS3_Obj_Net_All

// @f4 0x1421c1620  Scaleform/gfx/as3/as3_marshalling.h:1522
namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_ASString_bool_AS3_Obj_Net_All {
struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Value {
    uint32_t flags;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result {
    ASStringNode* object;
    uint32_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t flag;
};

void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value* source);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value* source);

Result* Scaleform_GFx_AS3_DefArgs3_ctor_bool(Result* result, ASStringNode** a0, Value* a1, uint8_t a2)
{
    ASStringNode* object = *a0;
    uint8_t savedFlag = a2;
    result->object = object;
    ++object->refCount;
    result->unk08 = a1->flags;
    result->unk10 = a1->unk08;
    result->unk18 = a1->unk10;
    result->unk20 = a1->unk18;

    uint32_t flags = a1->flags;
    int32_t low = (int32_t)(flags & 0x1f);
    if (low > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(a1);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(a1);
    }
    result->flag = savedFlag;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_ASString_bool_AS3_Obj_Net_All

// @f4 0x1421c16a0  Scaleform/gfx/as3/as3_marshalling.h:1522
namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_ASString_bool_AS3_Obj_Net_All_2 {
// src: PC_PDB_2019 0x1421c16a0

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad[0x18];
    unsigned int RefCount;
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    __forceinline ASString() { pNode = 0; }
    __forceinline ASString(const ASString& other) {
        pNode = other.pNode;
        ++pNode->RefCount;
    }
};

namespace AS3 {

class Value {
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    __forceinline bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    __forceinline void AddRef() const {
        if ((int)(Flags & 0x1f) > 9) {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    __forceinline Value(const Value& other) {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }
};

template <typename T>
struct Clean {
    typedef T type;
};

template <typename T>
struct Clean<const T&> {
    typedef T type;
};

template <typename T>
struct Clean<T&> {
    typedef T type;
};

template <typename A0>
struct DefArgs1 {
    __forceinline DefArgs1(A0 a0) : _0(a0) {}
    typename Clean<A0>::type _0;
};

template <typename A0, typename A1>
struct DefArgs2 : public DefArgs1<A0> {
    __forceinline DefArgs2(A0 a0, A1 a1) : DefArgs1<A0>(a0), _1(a1) {}
    typename Clean<A1>::type _1;
};

template <typename A0, typename A1, typename A2>
struct DefArgs3 : public DefArgs2<A0, A1> {
    DefArgs3(A0 a0, A1 a1, A2 a2);
    typename Clean<A2>::type _2;
};

template <typename A0, typename A1, typename A2>
DefArgs3<A0, A1, A2>::DefArgs3(A0 a0, A1 a1, A2 a2)
    : DefArgs2<A0, A1>(a0, a1), _2(a2)
{
}

template DefArgs3<Scaleform::GFx::ASString const&, bool, Scaleform::GFx::AS3::Value const&>::DefArgs3(
    Scaleform::GFx::ASString const& a0, bool a1, Scaleform::GFx::AS3::Value const& a2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_ASString_bool_AS3_Obj_Net_All_2

// @f4 0x1421c1720  Scaleform/gfx/as3/as3_marshalling.h:1536
namespace ns_Scaleform_GFx_AS3_DefArgs4_ctor_ASString_bool {
struct ASString;
struct Object2;
struct ASStringNode;
struct Object4;
struct Object5;
struct Value;

struct ASString
{
    ASStringNode* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    void* m28;
    uint8_t m30;
    void* Scaleform_GFx_AS3_DefArgs4_ctor_ASString(ASString* __restrict apArg2, Object4* apArg3, Value* apArg4, unsigned char apArg5);
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    int32_t m18;
};

struct Value
{
    unsigned int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

void Scaleform_GFx_AS3_Value_AddRefInternal(Value*, ASString*, Object4*, Value*);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value*, ASString*, Object4*, Value*);

void* Object2::Scaleform_GFx_AS3_DefArgs4_ctor_ASString(ASString* __restrict a0, Object4* __restrict a1, Value* a2, unsigned char a3)
{
    this->m0 = a0->m0;
    ++(&a0->m0->m18)[0];
    this->m8 = a1->m0;
    ++a1->m0->m18;
    this->m10 = (&a2->m0)[0];
    this->m18 = a2->m8;
    this->m20 = a2->m10;
    this->m28 = (&a2->m18)[0];
    if (((int)((&a2->m0)[0] & 0x1f)) > 9)
    {
        if (0 != (((uint8_t)(a2->m0 >> 9) & 1)))
        {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(a2, a0, a1, a2);
        }
        else
        {
            Scaleform_GFx_AS3_Value_AddRefInternal(a2, a0, a1, a2);
        }
    }
    this->m30 = a3;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs4_ctor_ASString_bool

// @f4 0x1421c17a0  Scaleform/gfx/as3/as3_marshalling.h:1536
namespace ns_Scaleform_GFx_AS3_DefArgs4_ctor_long {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
};

class ASString {
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kThunkFunction,
        kString
    };
    enum {
        kKindMask = 0x1F,
        kWeakRefBit = 9
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value), value2(other.value2) {
        if (other.IsRefCounted()) {
            other.AddRef();
        }
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

    void AddRef() const {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
struct ArgStorage {
    typedef T Type;
};
template <class T>
struct ArgStorage<const T&> {
    typedef T Type;
};

template <class T0, class T1, class T2, class T3>
class DefArgs4 {
public:
    DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : A0(a0), A1(a1), A2(a2), A3(a3) {}

    typename ArgStorage<T0>::Type A0;
    typename ArgStorage<T1>::Type A1;
    typename ArgStorage<T2>::Type A2;
    __declspec(align(8)) typename ArgStorage<T3>::Type A3;
};

// src: PC_PDB_2019 0x1421c17a0
template DefArgs4<const ASString&, const Value&, bool, long>::DefArgs4(const ASString& a0, const Value& a1, bool a2, long a3);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_DefArgs4_ctor_long

// @f4 0x1421c1820  Scaleform/gfx/as3/as3_marshalling.h:1550
namespace ns_Scaleform_GFx_AS3_DefArgs5_ctor_ASString {
struct LocalSource;

struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Value {
    uint32_t flags;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result {
    ASStringNode* ref;
    uint32_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29[7];
    uint32_t unk30;
    uint8_t unk34[4];
    uint8_t unk38;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(LocalSource*);
void Scaleform_GFx_AS3_Value_AddRefInternal(LocalSource*);

Result* Scaleform_GFx_AS3_DefArgs5_ctor_ASString(Result* result, ASStringNode** a0, Value* a1, uint8_t a2, uint32_t a3, uint8_t a4)
{
    ASStringNode* ref = *a0;
    result->ref = ref;
    ++ref->refCount;

    result->unk08 = a1->flags;
    result->unk10 = a1->unk08;
    result->unk18 = a1->unk10;
    result->unk20 = a1->unk18;

    uint32_t flags = a1->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_AddRefWeakRef(reinterpret_cast<LocalSource*>(a1));
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(reinterpret_cast<LocalSource*>(a1));
    }

    result->unk28 = a2;
    result->unk30 = a3;
    result->unk38 = a4;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs5_ctor_ASString

// @f4 0x1421c1c60  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_Array {
// src: PC_PDB_2019 0x1421c1c60 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_ArrayTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_Array(UnboxArg *self, VM *vm, void *result, unsigned int argc, const Value *argv, void *const *da)
{
    self->vm = vm;
    self->second = result;
    self->object = *da;
    if (argc) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_ArrayTI), tmp, *argv);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_Array

// @f4 0x1421c1cf0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_NetConnection {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_net_NetConnectionTI;

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_net { class NetConnection; } }

template <class T>
struct DefArgs1
{
    T v0;
};

template <class R, class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A0>& da);

    VM* vm;
    Value* result;
    A0 r0;
};

// src: PC_PDB_2019 0x1421c1cf0
template <>
UnboxArgV1<const Value, Instances::fl_net::NetConnection*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_net::NetConnection*>& da)
    : vm(&vm), result(&result), r0(da.v0)
{
    if (argc)
    {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_net_NetConnectionTI, v, argv[0]);
        r0 = static_cast<Instances::fl_net::NetConnection*>(v.pObject);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_NetConnection

// @f4 0x1421c1d80  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_bool_ctor {
extern uint64_t Scaleform_GFx_AS3_Value_Convert2Boolean(uint64_t);

uint64_t * Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_bool_ctor(uint64_t *self,uint64_t vm,uint64_t result,int argc, uint64_t argv,uint8_t *da)
{
  uint8_t convert2Boolean;

  *self = vm;
  self[1] = result;
  *(uint8_t *)(self + 2) = *da;
  if (argc != 0) {
    convert2Boolean = (uint8_t)Scaleform_GFx_AS3_Value_Convert2Boolean((uint64_t)(argv));
    *(uint8_t *)(self + 2) = convert2Boolean;
  }
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_bool_ctor

// @f4 0x1421c1e70  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_unsigned_long_ctor {
struct Scaleform_GFx_AS3_Value;
struct VM;
struct StringManager;
struct Scaleform_GFx_AS3_CheckResult;
struct Scaleform_GFx_AS3_DefArgs1_ulong;

struct Scaleform_GFx_AS3_DefArgs1_ulong
{
    unsigned int _0;
};


struct StringManager
{
    char pad[0x208];
    ASStringNode EmptyStringNode;
};

struct VM
{
    char pad[0x10];
    StringManager *StringManagerRef;
};

struct Scaleform_GFx_AS3_CheckResult
{
    bool Result;
};

struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong
{
    VM *Vm;
    Scaleform_GFx_AS3_Value *Result;
    ASStringNode *pNode;
    unsigned int a0;
};

void Scaleform_GFx_AS3_Value_Convert2UInt32(struct Scaleform_GFx_AS3_Value *value, struct Scaleform_GFx_AS3_CheckResult *result, unsigned int *out);

struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong *Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_unsigned_long_ctor(
    struct Scaleform_GFx_AS3_UnboxArgV1_ASString_ulong *pThis,
    struct VM *vm,
    struct Scaleform_GFx_AS3_Value *result,
    unsigned int argc,
    const struct Scaleform_GFx_AS3_Value *argv,
    const struct Scaleform_GFx_AS3_DefArgs1_ulong *da)
{
    const struct Scaleform_GFx_AS3_DefArgs1_ulong *v6 = da;
    struct ASStringNode *p_EmptyStringNode;
    unsigned int argca;

    pThis->Vm = vm;
    pThis->Result = result;
    void *pStringManager = *(void **)((char *)vm->StringManagerRef + 0x208);
    p_EmptyStringNode = (struct ASStringNode *)((char *)pStringManager + 0x40);
    pThis->pNode = p_EmptyStringNode;
    ++p_EmptyStringNode->RefCount;
    pThis->a0 = v6->_0;
    if (argc != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32((struct Scaleform_GFx_AS3_Value *)argv, (struct Scaleform_GFx_AS3_CheckResult *)&argca, &pThis->a0);
    }
    return pThis;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_unsigned_long_ctor

// @f4 0x1421c1ed0  Scaleform/gfx/as3/as3_marshalling.h:2419
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_AS3_Obj_Net_All {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2String_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2String_ASString(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da),
          a1(argc > 1 ? argv[1] : da._1)
    {
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, const Value&>;
}
}
}

// src: PC_PDB_2019 0x1421c1ed0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_AS3_Obj_Net_All

// @f4 0x1421c1f90  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_AS3_Obj_Net_All_2 {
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

        // stand-in: only the null string node (0x68) is reached here
        class ASStringManager
        {
        public:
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
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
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

            // stand-in: only the exception flag (0xa8) is reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

                void* unk00;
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
                ASString _0;
                ASString _1;
            };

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
                UnboxArgV0(VM& vm, R& result) : vm(vm), Result(result) {}

                VM& vm;
                R& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, R& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, R& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
            };

            // src: PC_PDB_2019 0x1421c1f90
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, R& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template struct UnboxArgV2<const Value, const ASString&, const ASString&>;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_AS3_Obj_Net_All_2

// @f4 0x1421c20b0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_long {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2String_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2String_ASString(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, long>;
}
}
}

// src: PC_PDB_2019 0x1421c20b0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_long

// @f4 0x1421c2190  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_bool {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2String_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2String_ASString(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2190
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_bool

// @f4 0x1421c2270  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_utils_ByteArray_ulong {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_utils_ByteArrayTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_utils::ByteArray*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_utils_ByteArrayTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_utils::ByteArray*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_utils::ByteArray*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1421c2270
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_utils_ByteArray_ulong

// @f4 0x1421c2340  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_NetConnection {
struct Value;
struct ASStringNode;
struct ASString;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, Value* outVal, const Value* srcVal);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct CheckResult { bool ok; };
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* self, CheckResult* out, ASString& res);
extern uint8_t Scaleform_GFx_AS3_fl_net_NetConnectionTI;
}

struct ASStringNode {
    uint8_t unk00[0x08];
    ASStringManager* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString {
    ASStringNode* pNode;

    ASString(ASStringNode* n) : pNode(n) {}
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct Value {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~Value();
};

Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair {
    void* d1;
    ASString d2;
};

struct UnboxArgV2 {
    VM* vm;
    Value* result;
    void* v1;
    ASString v2;

    UnboxArgV2() : v2(0) {}
};

// src: PC_PDB_2019 0x1421c2340
UnboxArgV2* Scaleform_GFx_AS3_UnboxArgV2_ctor_NetConnection(UnboxArgV2* self, VM& vm_, Value& r_, uint32_t argc, const Value* argv, const DefPair& da) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = da.d1;
    if (argc > 0) {
        Value conv;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm_, &Scaleform_GFx_AS3_fl_net_NetConnectionTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = da.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode* nn = reinterpret_cast<ASStringNode*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_NetConnection

// @f4 0x1421c2460  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SharedObject {
// src: PC_PDB_2019 0x1421c2460

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    unsigned char pad00[8];
    ASStringNode* pLower;
    unsigned char pad10[8];
    long RefCount;
    void ReleaseNode();
    __forceinline void AddRef() { ++RefCount; }
    __forceinline void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString;

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) : Result(r) {}
    __forceinline operator bool() const { return Result; }
};

class Value {
public:
    unsigned long Flags;
    unsigned char pad04[4];
    unsigned __int64 Bonus;
    struct VU { unsigned __int64 v[2]; } value;
    CheckResult Convert2String(Scaleform::GFx::ASString& str) const;
    __forceinline unsigned int GetKind() const { return Flags & 0x1f; }
};

} // namespace AS3

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASString const& other) : pNode(other.pNode) { pNode->AddRef(); }
    __forceinline ASString& operator=(AS3::Value const& v) {
        unsigned int kind = v.GetKind();
        if (((kind - 0xc <= 3) || kind == 0xa) && v.value.v[0] == 0) {
            ASStringNode* pNew = (ASStringNode*)((char*)pNode->pLower + 0x68);
            pNew->AddRef();
            pNode->Release();
            pNode = pNew;
        } else {
            v.Convert2String(*this);
        }
        return *this;
    }
};

namespace AS3 {

class VM {
public:
    unsigned char pad00[0xa8];
    bool HandleException;
};

template <class T> class SPtr {
public:
    T* p;
    __forceinline SPtr() : p(0) {}
};

namespace Instances {
namespace fl_net { class SharedObject; }
}

template <class T> struct Clean { typedef T type; };
template <class T> struct Clean<T const&> { typedef T type; };

template <class A0> struct DefArgs1 {
    typename Clean<A0>::type _0;
};
template <class A0, class A1> struct DefArgs2 : DefArgs1<A0> {
    typename Clean<A1>::type _1;
};

template <class R> class UnboxArgV0 {
public:
    VM& Vm;
    Value& r;
    R result;
    __forceinline UnboxArgV0(VM& vm, Value& res) : Vm(vm), r(res) {}
};

template <class R, class A0> class UnboxArgV1 : public UnboxArgV0<R> {
public:
    Scaleform::GFx::ASString a0;
    __forceinline UnboxArgV1(VM& vm, Value& res, unsigned int argc, Value const* argv, DefArgs1<A0> const& da)
        : UnboxArgV0<R>(vm, res), a0(da._0) {
        if (argc)
            a0 = argv[0];
    }
};

template <class R, class A0, class A1> class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    Scaleform::GFx::ASString a1;
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, Value const* argv, DefArgs2<A0, A1> const& da);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <>
Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    Scaleform::GFx::ASString const&,
    Scaleform::GFx::ASString const&>::UnboxArgV2(
        Scaleform::GFx::AS3::VM& vm,
        Scaleform::GFx::AS3::Value& result,
        unsigned int argc,
        Scaleform::GFx::AS3::Value const* argv,
        Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const&, Scaleform::GFx::ASString const&> const& da)
    : UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
                 Scaleform::GFx::ASString const&>(vm, result, argc, argv, da),
      a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        a1 = argv[1];
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SharedObject

// @f4 0x1421c2590  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_ulong_AS3_Obj_Net_All {
namespace Scaleform { namespace GFx { class ASString; } }

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" void* Scaleform_GFx_AS3_Value_Convert2String_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringNodeManager
{
public:
    unsigned char m_pad_0000[0x40];         // +0x00
    ASStringNode EmptyStringNode;           // +0x40
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
    unsigned char m_pad_0088[0x208 - 0x88]; // +0x88
    StringNodeManager* pNodeManager;        // +0x208
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(StringManager& arManager)
        : pNode(&arManager.pNodeManager->EmptyStringNode)
    {
        ++pNode->RefCount;
    }
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0x10];         // +0x00
    StringManager& StringManagerRef;        // +0x10
    unsigned char m_pad_0018[0x90];         // +0x18
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2String_ASString(&arValue, &check, &arOut);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(vm.StringManagerRef)
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x20
};

template class UnboxArgV2<ASString, unsigned long, const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1421c2590
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString_ulong_AS3_Obj_Net_All

// @f4 0x1421c2680  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_ASString_bool_AS3_Obj_Net_All {
struct Result {
    uint8_t unk00[0x20];
    uint8_t flag;
};

struct VM {
    uint8_t unk00[0xa8];
    uint8_t flag;
};

struct Arg5 {
    uint8_t unk00[0x40];
    uint8_t unk40;
};

struct Arg6 {
    uint8_t unk00[0x28];
    uint8_t flag;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString(Result* result, VM* arg2, void* arg3, uint32_t arg4, Arg5* arg5, Arg6* arg6);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* arg);

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_ASString_bool(Result* result, VM* vm, void* arg3, uint32_t argc, Arg5* argv, Arg6* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_ASString(result, vm, arg3, argc, argv, da);
    result->flag = da->flag;
    if (vm->flag == 0 && argc > 2)
        result->flag = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->unk40);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_ASString_bool_AS3_Obj_Net_All

// @f4 0x1421c2700  Scaleform/gfx/as3/as3_marshalling.h:2494
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_ASString_bool_AS3_Obj_Net_All_2 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2String_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2String_ASString(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    A1 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da),
          a2(argc > 2 ? argv[2] : da._2)
    {
    }

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, const ASString&, bool, const Value&>;
}
}
}

// src: PC_PDB_2019 0x1421c2700
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_ASString_bool_AS3_Obj_Net_All_2

// @f4 0x1421c2760  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_utils {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}
}

template class UnboxArgV3<const Value, Instances::fl_utils::ByteArray*, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1421c2760
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_utils

// @f4 0x1421c27e0  Scaleform/gfx/as3/as3_marshalling.h:2494
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_SPtr_AS3_Obj_Net_All {
struct Object
{
    uint8_t unk00[0x28];
    void* unk28;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_SharedObject(Object* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5);

Object* Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_net(Object* self, void* vm, void* arg2, uint32_t argc, void* argv, void* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_SharedObject(self, vm, arg2, argc, argv, da);

    void* result;
    if (argc > 2)
        result = (uint8_t*)argv + 0x40;
    else
        result = (uint8_t*)da + 0x10;

    self->unk28 = result;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_SPtr_AS3_Obj_Net_All

// @f4 0x1421c2840  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_SPtr_Instances_fl_net_SharedObject_ASString_bool {
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_net
{
class SharedObject
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    typename StoredArg<T1>::Type a0;        // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    T3 a2;                                  // +0x28
};

template class UnboxArgV3<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2840
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_SPtr_Instances_fl_net_SharedObject_ASString_bool

// @f4 0x1421c28c0  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_ASString_long {
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        long lValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x28
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    typename StoredArg<T1>::Type a0;        // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    typedef typename StoredArg<T4>::Type A3;

    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(argv[3], a3);
    }

    A3 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, const ASString&, const Value&, bool, long>;
}
}
}

// src: PC_PDB_2019 0x1421c28c0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_ASString_long

// @f4 0x1421c2970  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_fl_net {
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_net
{
class SharedObject
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    typename StoredArg<T1>::Type a0;        // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da),
          a2(argc > 2 ? argv[2] : da._2)
    {
    }

    T3 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    typedef typename StoredArg<T4>::Type A3;

    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(argv[3], a3);
    }

    A3 a3;                                  // +0x30
};

template class UnboxArgV4<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&,
                          const Value&, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2970
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_fl_net

// @f4 0x1421c2a00  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_ASString_long {
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x28
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x30
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    typename StoredArg<X>::Type _4;         // +0x38
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    typename StoredArg<T1>::Type a0;        // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    typename StoredArg<T3>::Type a2;        // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    typename StoredArg<T4>::Type a3;        // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, const ASString&, const Value&, bool, long, bool>;
}
}
}

// src: PC_PDB_2019 0x1421c2a00
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_ASString_long

// @f4 0x1421c2ae0  Scaleform/gfx/as3/obj/net/as3_obj_net_filefilter.cpp:61
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_ctor {
// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_ctor

// @f4 0x1421c2b10  Scaleform/gfx/as3/obj/net/as3_obj_net_filereference.cpp:80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_ctor {
struct FileReference;

struct FileReference
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_ctor(FileReference* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_ctor

// @f4 0x1421c2b40  Scaleform/gfx/as3/obj/net/as3_obj_net_filereferencelist.cpp:54
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_ctor {
struct FileReferenceList;

struct FileReferenceList
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_ctor(FileReferenceList* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_ctor

// @f4 0x1421c2b70  Scaleform/gfx/as3/obj/net/as3_obj_net_idynamicpropertyoutput.cpp:51
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_ctor {
struct IDynamicPropertyOutput;

struct IDynamicPropertyOutput
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_ctor(IDynamicPropertyOutput* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_ctor

// @f4 0x1421c2ba0  Scaleform/gfx/as3/obj/net/as3_obj_net_idynamicpropertywriter.cpp:52
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_ctor {
struct IDynamicPropertyWriter;

struct IDynamicPropertyWriter
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_ctor(IDynamicPropertyWriter* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_ctor

// @f4 0x1421c2be0  Scaleform/gfx/as3/obj/net/as3_obj_net_localconnection.cpp:65
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_ctor {
struct LocalConnection;

struct LocalConnection
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_ctor(LocalConnection* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_ctor

// @f4 0x1421c2c10  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:266
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_ctor {
struct NetConnection;

struct NetConnection
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_ctor(NetConnection* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_ctor

// @f4 0x1421c2c40  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:244
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_ctor {
struct NetConnection;

struct NetConnection
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_ctor(NetConnection* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_ctor

// @f4 0x1421c2c70  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:84
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_ctor {
struct NetConnection;

struct NetConnection
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_NetConnection_vftable[];
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_net_NetConnection_ctor(NetConnection* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_net_NetConnection_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_ctor

// @f4 0x1421c2cc0  Scaleform/gfx/as3/obj/net/as3_obj_net_objectencoding.cpp:74
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_ctor {
struct ObjectEncoding;

struct ObjectEncoding
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_ctor(ObjectEncoding* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_ctor

// @f4 0x1421c2cf0  Scaleform/gfx/as3/obj/net/as3_obj_net_objectencoding.cpp:53
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_ctor {
struct ObjectEncoding;

struct ObjectEncoding
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int AMF0; // +0x50
    int AMF3; // +0x54
    int DEFAULT; // +0x58
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_ctor(ObjectEncoding* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_vftable;
    apArg1->AMF0 = 0;
    apArg1->AMF3 = 3;
    apArg1->DEFAULT = 3;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_ctor

// @f4 0x1421c2d30  Scaleform/gfx/as3/obj/net/as3_obj_net_responder.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_ctor {
struct Responder;

struct Responder
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_ctor(Responder* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_ctor

// @f4 0x1421c2d60  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:848
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_ctor {
struct SharedObject;

struct SharedObject
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_ctor(SharedObject* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_ctor

// @f4 0x1421c2d90  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:733
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_net_SharedObject_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_net_SharedObject_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_net_SharedObject_vftable);
  self[10] = 0;
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_ctor

// @f4 0x1421c2dc0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:713
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_ctor {
struct SharedObject;

struct SharedObject
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_ctor(SharedObject* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_ctor

// @f4 0x1421c2df0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:325
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_ctor {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_net_SharedObject_vftable[];
extern void Scaleform_String_ctor_SF_String_2(uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_net_SharedObject_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_net_SharedObject_vftable);
  self[0xb] = 0;
  Scaleform_String_ctor_SF_String_2((uint64_t)(self + 0xc));
  Scaleform_String_ctor_SF_String_2((uint64_t)(self + 0xd));
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_ctor

// @f4 0x1421c2e30  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobjectflushstatus.cpp:57
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_ctor {
struct SharedObjectFlushStatus;

struct SharedObjectFlushStatus
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_ctor(SharedObjectFlushStatus* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_ctor

// @f4 0x1421c2e60  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobjectflushstatus.cpp:37
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_ctor {
struct SharedObjectFlushStatus
{
    const void* vtable;
    uint8_t unk08[0x48];
    const char* FLUSHED;
    const char* PENDING;
};

void Scaleform_GFx_AS3_Class_ctor(SharedObjectFlushStatus* object);

extern const char Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_vftable;

SharedObjectFlushStatus* Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_ctor(SharedObjectFlushStatus* object)
{
    Scaleform_GFx_AS3_Class_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_vftable;
    object->FLUSHED = "flushed";
    object->PENDING = "pending";
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_ctor

// @f4 0x1421c2ec0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1227
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_ctor {
struct Socket;

struct Socket
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_ctor(Socket* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_ctor

// @f4 0x1421c2ef0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1205
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_ctor {
struct Socket;

struct Socket
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_ctor(Socket* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_ctor

// @f4 0x1421c2f20  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:131
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ctor {
// src: PC_PDB_2019 0x1421c2f20

// The instance vtable of this class, written by its constructor.
extern "C" const char Scaleform_GFx_AS3_Instances_fl_net_Socket_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits
{
class Traits;
}

namespace Instances
{

namespace fl_events
{

// ActionScript object that can carry event listeners; the members below it belong to its own
// base classes and are not touched here.
class EventDispatcher
{
protected:
    const void* vfptr;   // 0x00
    void* unk08;         // 0x08
    void* unk10;         // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
    void* unk30;         // 0x30
    void* unk38;         // 0x38
    void* unk40;         // 0x40
    void* unk48;         // 0x48
    void* unk50;         // 0x50

    explicit EventDispatcher(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}

namespace fl_net
{

// The AS3 Socket object. Its two settings are packed into the same 32-bit unit after the base.
class Socket : public fl_events::EventDispatcher
{
public:
    // ObjectEncodingValue: the default object encoding is AMF3, which is 3.
    enum { ObjectEncoding_AMF3 = 3 };
    // EndianValue: little endian is 0.
    enum { Endian_Little = 0 };

protected:
    explicit Socket(Scaleform::GFx::AS3::InstanceTraits::Traits& t);

    unsigned EncodingType : 3;   // 0x58
    unsigned EndianType : 2;
};

Socket::Socket(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : fl_events::EventDispatcher(t)
{
    vfptr = Scaleform_GFx_AS3_Instances_fl_net_Socket_vftable;
    EncodingType = ObjectEncoding_AMF3;
    EndianType = Endian_Little;
}

}

}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ctor

// @f4 0x1421c2f50  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:269
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_ctor {
struct URLLoader;

struct URLLoader
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_ctor(URLLoader* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_ctor

// @f4 0x1421c2f80  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:247
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_ctor {
struct URLLoader;

struct URLLoader
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_ctor(URLLoader* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_ctor

// @f4 0x1421c2fb0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:54
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ctor {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct Inner
{
    uint8_t unk00[0x208];
    RefCounted* unk208;
};

struct Mid
{
    uint8_t unk00[0x10];
    Inner* unk10;
};

struct Outer
{
    uint8_t unk00[0x80];
    Mid* unk80;
};

struct Base
{
    uint8_t unk00[0x28];
    Outer* unk28;
};

struct URLLoader
{
    void* vtable;
    uint8_t unk08[0x50];
    uint64_t unk58;
    uint32_t unk60;
    uint32_t unk64;
    uint64_t unk68;
    uint8_t unk70[0x10];
    RefCounted* unk80;
};

extern void* Scaleform_GFx_AS3_Instances_fl_net_URLLoader_vftable;
extern const char str_text[];

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(URLLoader* object);
void Scaleform_GFx_ASString_operator_assign_char(RefCounted** slot, const char* name);

URLLoader* Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ctor(URLLoader* object)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_net_URLLoader_vftable;
    object->unk58 = 0;
    object->unk60 = 0;
    object->unk68 = 0;

    Base* base = (Base*)object;
    Outer* outer = base->unk28;
    Mid* mid = outer->unk80;
    Inner* inner = mid->unk10;
    RefCounted* ref = (RefCounted*)((uint8_t*)inner->unk208 + 0x40);

    object->unk80 = ref;
    ++ref->unk18;

    Scaleform_GFx_ASString_operator_assign_char(&object->unk80, str_text);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ctor

// @f4 0x1421c3020  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloaderdataformat.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_ctor {
struct URLLoaderDataFormat;

struct URLLoaderDataFormat
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_ctor(URLLoaderDataFormat* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_ctor

// @f4 0x1421c3050  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloaderdataformat.cpp:38
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_ctor {
extern uint8_t str_text[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_vftable);
  self[10] = (uint64_t)"binary";
  self[0xb] = reinterpret_cast<uint64_t>(str_text);
  self[0xc] = (uint64_t)"variables";
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_ctor

// @f4 0x1421c30a0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:394
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_ctor {
struct URLRequest;

struct URLRequest
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_ctor(URLRequest* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_ctor

// @f4 0x1421c30d0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:372
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_ctor {
struct URLRequest;

struct URLRequest
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_ctor(URLRequest* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_ctor

// @f4 0x1421c3100  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:94
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_ctor {
extern unsigned char str_GET[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_URLRequest_vftable[];
__int64 Scaleform_GFx_AS3_VM_MakeArray(__int64, __int64);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits();
__int64 Scaleform_GFx_ASStringManager_CreateStringNode_char(__int64, __int64);

__int64 Scaleform_GFx_AS3_Instances_fl_net_URLRequest_ctor(__int64 obj)
{
    __int64 value3;
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits();
    *(__int64*)obj = (__int64)Scaleform_GFx_AS3_Instances_fl_net_URLRequest_vftable;
    __int64 ptr = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)(obj + 0x28) + 0x80) + 0x10) + 0x208) + 64;
    *(__int64*)(obj + 0x40) = ptr;
    *(int*)(ptr + 0x18) += 1;
    *(int*)(obj + 0x48) = 0;
    *(__int64*)(obj + 0x50) = 0;
    __int64 value = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)(obj + 0x28) + 0x80) + 0x10) + 0x208);
    __int64 ptr2 = Scaleform_GFx_ASStringManager_CreateStringNode_char(value, (__int64)str_GET);
    __int64 value2 = (__int64)&value3;
    *(__int64*)(obj + 0x68) = ptr2;
    *(int*)(ptr2 + 0x18) += 1;
    __int64 ptr3 = *(__int64*)((char*)*(__int64*)((char*)*(__int64*)((char*)*(__int64*)(obj + 0x28) + 0x80) + 0x10) + 0x208) + 64;
    *(__int64*)(obj + 0x70) = ptr3;
    *(int*)(ptr3 + 0x18) += 1;
    __int64 value4 = *(__int64*)((char*)*(__int64*)(obj + 0x28) + 0x80);
    *(__int64*)(obj + 0x78) = *(__int64*)Scaleform_GFx_AS3_VM_MakeArray(value4, value2);
    return obj;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_ctor

// @f4 0x1421c31c0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.cpp:99
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_ctor {
struct URLRequestHeader;

struct URLRequestHeader
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_ctor(URLRequestHeader* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_ctor

// @f4 0x1421c31f0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.cpp:77
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_ctor {
struct URLRequestHeader;

struct URLRequestHeader
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_ctor(URLRequestHeader* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_ctor

// @f4 0x1421c3220  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.cpp:39
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_ctor {
struct RefCounted
{
    uint8_t unk00[0x18];
    int refCount;
};

struct Inner
{
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Mid
{
    uint8_t unk00[0x10];
    Inner* unk10;
};

struct Outer
{
    uint8_t unk00[0x80];
    Mid* unk80;
};

struct Holder
{
    uint8_t unk00[0x208];
    uint8_t* unk208;
};

struct URLRequestHeader
{
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
    RefCounted* unk40;
    RefCounted* unk48;
};

extern char Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_vftable;

void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(URLRequestHeader* self);

URLRequestHeader* Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_ctor(URLRequestHeader* self)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(self);
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_vftable;

    Outer* outer = (Outer*)self->unk28;
    Holder* holder = (Holder*)outer->unk80->unk10;
    RefCounted* first = (RefCounted*)(holder->unk208 + 0x40);
    self->unk40 = first;
    ++first->refCount;

    Outer* outer2 = (Outer*)self->unk28;
    Holder* holder2 = (Holder*)outer2->unk80->unk10;
    RefCounted* second = (RefCounted*)(holder2->unk208 + 0x40);
    self->unk48 = second;
    ++second->refCount;

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_ctor

// @f4 0x1421c3290  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestmethod.cpp:65
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_ctor {
struct URLRequestMethod;

struct URLRequestMethod
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_ctor(URLRequestMethod* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_ctor

// @f4 0x1421c32c0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestmethod.cpp:41
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_ctor {
extern uint8_t str_HEAD[];
extern uint8_t str_GET[];
extern uint8_t str_POST[];
extern uint8_t str_PUT[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_vftable);
  self[10] = (uint64_t)"DELETE";
  self[0xb] = reinterpret_cast<uint64_t>(str_GET);
  self[0xc] = reinterpret_cast<uint64_t>(str_HEAD);
  self[0xd] = (uint64_t)"OPTIONS";
  self[0xe] = reinterpret_cast<uint64_t>(str_POST);
  self[0xf] = reinterpret_cast<uint64_t>(str_PUT);
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_ctor

// @f4 0x1421c3330  Scaleform/gfx/as3/obj/net/as3_obj_net_urlstream.cpp:95
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_ctor {
struct URLStream;

struct URLStream
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_ctor(URLStream* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_ctor

// @f4 0x1421c3360  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:233
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_ctor {
struct URLVariables;

struct URLVariables
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_ctor(URLVariables* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_ctor

// @f4 0x1421c3390  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:211
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_ctor {
struct URLVariables;

struct URLVariables
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_ctor(URLVariables* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_ctor

// @f4 0x1421c33c0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:43
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_ctor {
struct URLVariables;

struct URLVariables
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_URLVariables_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_net_URLVariables_ctor(URLVariables* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_net_URLVariables_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_ctor

// @f4 0x1421c33f0  Scaleform/gfx/as3/obj/net/as3_obj_net_xmlsocket.cpp:57
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_ctor {
struct XMLSocket;

struct XMLSocket
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_ctor(XMLSocket* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_ctor

// @f4 0x1421c34f0
namespace ns_Scaleform_GFx_AS3_DefArgs2_dtor_ASString_Value {
struct FlagObject;
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Item
{
    ASStringNode* target;
    uint32_t flags;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(FlagObject*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(FlagObject*);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_DefArgs2_dtor_ASString(Item* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((FlagObject*)&item->flags);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((FlagObject*)&item->flags);
    }
    ASStringNode* target = item->target;
    if (--target->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)target);
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs2_dtor_ASString_Value

// @f4 0x1421c3580
namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_Value {
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Value
{
    uint32_t flags;
};

struct Holder
{
    ASStringNode* first;
    ASStringNode* second;
    Value flags;
};

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* flags);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* flags);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_DefArgs3_dtor_Value(Holder* holder)
{
    Value* flagObject = &holder->flags;
    int32_t value = (int32_t)flagObject->flags;

    if ((value & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)value >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(flagObject);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(flagObject);
    }

    ASStringNode* second = holder->second;
    if (--second->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)second);

    ASStringNode* first = holder->first;
    if (--first->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)first);
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_Value

// @f4 0x1421c3610
namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_Value_bool {
struct FlagObject;
struct LocalRefCounted;


struct Item
{
    ASStringNode* target;
    uint32_t flags;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(FlagObject*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(FlagObject*);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_DefArgs3_dtor_bool(Item* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((FlagObject*)&item->flags);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((FlagObject*)&item->flags);
    }
    ASStringNode* target = item->target;
    if (--target->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)target);
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_Value_bool

// @f4 0x1421c36b0
namespace ns_Scaleform_GFx_AS3_DefArgs4_dtor_AS3_Obj_Net_All {
struct FlagObject;
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t pData;
    uint64_t pManager;
    uint64_t pLower;
    uint32_t refCount;
};

struct Value
{
    uint32_t flags;
};

struct Holder
{
    ASStringNode* first;
    ASStringNode* second;
    Value flags;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(FlagObject*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(FlagObject*);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_DefArgs4_dtor_AS3_Obj_Net_All(Holder* holder)
{
    Value* flagObject = &holder->flags;
    int32_t value = (int32_t)flagObject->flags;

    if ((value & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)value >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((FlagObject*)flagObject);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((FlagObject*)flagObject);
    }

    ASStringNode* second = holder->second;
    if (--second->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)second);

    ASStringNode* first = holder->first;
    if (--first->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)first);
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs4_dtor_AS3_Obj_Net_All

// @f4 0x1421c3710
namespace ns_Scaleform_GFx_AS3_DefArgs4_dtor_long {
struct FlagObject;
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Item
{
    ASStringNode* target;
    uint32_t flags;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(FlagObject*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(FlagObject*);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_DefArgs4_dtor_long(Item* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((FlagObject*)&item->flags);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((FlagObject*)&item->flags);
    }
    ASStringNode* target = item->target;
    if (--target->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)target);
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs4_dtor_long

// @f4 0x1421c3760
namespace ns_Scaleform_GFx_AS3_DefArgs5_dtor {
struct FlagObject;
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Item
{
    ASStringNode* target;
    uint32_t flags;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(FlagObject*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(FlagObject*);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_DefArgs5_dtor(Item* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((FlagObject*)&item->flags);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((FlagObject*)&item->flags);
    }
    ASStringNode* target = item->target;
    if (--target->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)target);
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs5_dtor

// @f4 0x1421c37b0  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_Object {
struct Element
{
    int64_t unknown000;
    uint8_t CreateArena[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor_Instances(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->Free(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_Object

// @f4 0x1421c3820  Scaleform/kernel/sf_hash.h:1517
namespace ns_Scaleform_HashIdentity_dtor {
struct Element
{
    int64_t unknown000;
    uint8_t CreateArena[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashIdentity_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->Free(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashIdentity_dtor

// @f4 0x1421c3890
namespace ns_Scaleform_HashNode_dtor_SPtr {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_HashNode_dtor_SPtr(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        if ((((unsigned __int64)apArg1->m8) & 1) != 0)
        {
            apArg1->m8 = (Object2*)((uint8_t*)apArg1->m8 - 1);
        }
        else
        {
            if ((apArg1->m8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m8;
                apArg1->m8->m20 = apArg1->m8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value4);
        return;
    }
}
}   // namespace ns_Scaleform_HashNode_dtor_SPtr

// @f4 0x1421c38e0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_Object {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor_Object(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_Object

// @f4 0x1421c3950  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_fl_Object {
struct Element
{
    int64_t unknown000;
    uint8_t CreateArena[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_fl_Object(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->Free(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_fl_Object

// @f4 0x1421c3a70  Scaleform/kernel/sf_hash.h:1460
namespace ns_Scaleform_HashUncached_dtor {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashUncached_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashUncached_dtor

// @f4 0x1421c3c00  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_net {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

// src: PC_PDB_2019 0x1421c3c00
void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_net

// @f4 0x1421c3d80
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_unsigned_long_dtor {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* object, Counter** counter);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter* counter);

void Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_unsigned_long_dtor(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_unsigned_long_dtor

// @f4 0x1421c3e70
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_ASString_ulong {
struct LocalRefCounted;

struct RefCountedItem
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct OwnerObject
{
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct TaskObject
{
    RefCountedItem* firstAt00;
    void* contextAt08;
    RefCountedItem* secondAt10;
    uint8_t unk18[8];
    RefCountedItem* itemAt20;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* context, void* data);

void Scaleform_GFx_AS3_UnboxArgV2_dtor_ASString_ulong(TaskObject* task)
{
    RefCountedItem* first = task->itemAt20;
    if (--first->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)first);

    OwnerObject* owner = (OwnerObject*)task->firstAt00;
    if (owner->flagA8 == 0)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(task->contextAt08, &task->secondAt10);

    RefCountedItem* second = task->secondAt10;
    if (--second->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)second);
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_ASString_ulong

// @f4 0x1421c3f20
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_SPtr_fl_net_SharedObject_ASString_bool {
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

template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2();

    ASString m_value;   // +0x20
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>
    UnboxArgV2Shape;

typedef Scaleform::GFx::AS3::UnboxArgV1<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&>
    UnboxArgV1Base;

// src: PC_PDB_2019 0x1421c3f20
extern "C" void Scaleform_GFx_AS3_UnboxArgV3_dtor_SPtr(UnboxArgV2Shape* self)
{
    self->m_value.~ASString();
    static_cast<UnboxArgV1Base*>(self)->~UnboxArgV1();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_SPtr_fl_net_SharedObject_ASString_bool

// @f4 0x1421c3fa0
namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_dtor {
struct ASSharedObjectLoader;
struct MemoryHeap;

struct ASSharedObjectLoader
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(ASSharedObjectLoader*);

void Scaleform_GFx_AS3_ASSharedObjectLoader_dtor(ASSharedObjectLoader* apArg1)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1->m20);
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_dtor

// @f4 0x1421c3fd0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl_DataWriter_dtor {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct DataWriter
{
    Buffer* VisitedObjects;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl_DataWriter_dtor(DataWriter* object)
{
    if (object->VisitedObjects != NULL)
    {
        uint64_t count = object->VisitedObjects->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->VisitedObjects->elements[i].unknown000 != -2)
                object->VisitedObjects->elements[i].unknown000 = -2;
        }
        if (object->VisitedObjects != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->VisitedObjects);
        object->VisitedObjects = NULL;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl_DataWriter_dtor

// @f4 0x1421c4030
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_dtor

// @f4 0x1421c40a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_dtor

// @f4 0x1421c4100
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReference_dtor

// @f4 0x1421c4160
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_dtor

// @f4 0x1421c41c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_dtor

// @f4 0x1421c4220
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_dtor

// @f4 0x1421c4280
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_dtor

// @f4 0x1421c42e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_dtor

// @f4 0x1421c4360
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_dtor

// @f4 0x1421c43d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_dtor

// @f4 0x1421c4430
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_dtor

// @f4 0x1421c4490
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_dtor {
struct SharedObject;

struct SharedObject
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void Scaleform_GFx_AS3_Class_dtor(void*);
void Scaleform_HashSetBase_dtor_fl_net(void*);

void Scaleform_GFx_AS3_Classes_fl_net_SharedObject_dtor(SharedObject* apArg1)
{
    Scaleform_HashSetBase_dtor_fl_net(&apArg1->m50);
    Scaleform_GFx_AS3_Class_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_dtor

// @f4 0x1421c44c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dtor {
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::~SharedObject (PC_PDB_2019 0x1421c44c0): the body is empty;
// the compiler-generated part releases LocalPath and Name (Scaleform::String, last reference frees the buffer
// through the global heap) and DataObj (SPtr<Object>: a dead weak reference only drops its low bit), then runs
// EventDispatcher's destructor.
namespace Scaleform
{

// The heap interface; only Free (virtual slot 0x60) is called. Q14: throw() on every callee keeps the exception
// frame away that the compiler would otherwise add to the destructor.
class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void Free(void* ptr) throw();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
// Q14: that round trip keeps the two decrements' -1 in a saved register across the first Free call (rbx, saved and
// never read once `lock dec` replaces the exchange-add), which leaves rdi for `this`, as in the original.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        volatile int RefCount;
        char Data[1];

        void Release()
        {
            if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };

    enum HeapType
    {
        HT_Global = 0,
        HT_Local = 1,
        HT_Dynamic = 2,
        HT_Mask = 3
    };

    union DataDescUnion
    {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~static_cast<size_t>(HT_Mask));
        return u.pData;
    }

private:
    union
    {
        DataDesc* pData;
        size_t HeapTypeBits;
    };
};

namespace GFx
{
namespace AS3
{

template <int STAT>
class RefCountBaseGC
{
    void ReleaseInternal() const throw();

public:
    virtual void v0() {}
    void* pRCCRaw;
    void* pNext;
    void* pPrev;
    mutable unsigned int RefCount;

    void Release() const throw()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    // Q14: throw() keeps the exception frame away.
    ~SPtr() throw()
    {
        // A pointer with its low bit set is a weak reference to an object that is gone: drop the flag only.
        if (pObject)
        {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

namespace Instances
{

namespace fl
{
class Object : public RefCountBaseGC<328>
{
};
}

namespace fl_events
{
class EventDispatcher
{
public:
    virtual ~EventDispatcher() throw();

private:
    uint8_t pad00[0x50];
};
}

namespace fl_net
{
// Q14: the original's destructor stores no virtual table pointer of its own; novtable suppresses that store while
// the destructor stays virtual (the decorated name keeps its `U`).
class __declspec(novtable) SharedObject : public fl_events::EventDispatcher
{
public:
    virtual ~SharedObject() throw();

private:
    SPtr<fl::Object> DataObj;
    String Name;
    String LocalPath;
};
}

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c44c0
Scaleform::GFx::AS3::Instances::fl_net::SharedObject::~SharedObject() throw()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dtor

// @f4 0x1421c4560
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_dtor

// @f4 0x1421c45e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_dtor

// @f4 0x1421c4660
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_dtor

// @f4 0x1421c46d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_dtor {
struct FlagObject;
struct LocalRefCounted;

struct RefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct URLLoader
{
    uint8_t unk00[0x60];
    uint32_t flags;
    uint8_t unk64[0x1c];
    RefCounted* ref;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(FlagObject*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(FlagObject*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(URLLoader* object);

void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_dtor(URLLoader* object)
{
    RefCounted* ref = object->ref;
    if (--ref->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)ref);

    int32_t flags = object->flags;
    if ((flags & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((FlagObject*)&object->flags);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((FlagObject*)&object->flags);
    }

    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_dtor

// @f4 0x1421c4730
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_dtor

// @f4 0x1421c47a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_dtor

// @f4 0x1421c4810
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dtor {
struct URLRequest;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct URLRequest
{
    uint8_t pad0[0x40];
    Object5* m40;
    uint32_t m48;
    uint8_t pad4c[0x1c];
    Object4* m68;
    Object3* m70;
    Object2* m78;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*, unsigned int);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*, unsigned int);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dtor(URLRequest* apArg1)
{
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m70;
    if (--apArg1->m70->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value4);
    }
    void* value6 = apArg1->m68;
    if (--apArg1->m68->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value6);
    }
    unsigned int value8 = apArg1->m48;
    if ((int)(value8 & 0x1f) > 9)
    {
        if (((value8 >> 9) & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&apArg1->m48, value8 >> 9);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&apArg1->m48, value8 >> 9);
        }
    }
    void* value11 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value11);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dtor

// @f4 0x1421c48a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_dtor

// @f4 0x1421c4910
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_dtor {
// addr: 0x14216aae0
// src: FUN

struct ASStringNode
{
    char pad00[0x18];
    uint32_t refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct URLRequestHeader
{
    char pad00[0x40];
    ASStringNode* second;
    ASStringNode* first;
};

void Scaleform_GFx_AS3_Instance_dtor(URLRequestHeader* holder);

void Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_dtor(URLRequestHeader* holder)
{
    auto first2 = holder->first;
    if (--first2->refCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(first2);
    }
    auto second2 = holder->second;
    if (--second2->refCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(second2);
    }
    Scaleform_GFx_AS3_Instance_dtor(holder);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_dtor

// @f4 0x1421c4950
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_dtor

// @f4 0x1421c49c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLStream_dtor

// @f4 0x1421c4a20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_dtor

// @f4 0x1421c4aa0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_dtor

// @f4 0x1421c4b20
namespace ns_Scaleform_HashNode_operator_assign_GFx_ASString_AS3_AS3_Obj_Net_All {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
    uint8_t pad0[0x18];
    int RefCount;
};

class ASString
{
public:
    void AssignNode(ASStringNode* p)
    {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
    ASString& operator=(const ASString& src)
    {
        AssignNode(src.pNode);
        return *this;
    }
    ASStringNode* pNode;
};

struct ASStringHashFunctor;

namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
};
}
}

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

template <class T>
class SPtr
{
public:
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject != 0)
            {
                other.pObject->RefCount = (other.pObject->RefCount + 1) & 0x8fbfffff;
            }
            if (pObject != 0)
            {
                if ((((unsigned __int64)pObject) & 1) != 0)
                {
                    pObject = (T*)((uint8_t*)pObject - 1);
                }
                else
                {
                    if ((pObject->RefCount & 0x3fffff) != 0)
                    {
                        T* old = pObject;
                        pObject->RefCount = pObject->RefCount - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
                    }
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    HashNode& operator=(const HashNode& __that);
    C First;
    U Second;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SharedObjectNode;

// src: PC_PDB_2019 0x1421c4b20
template <>
SharedObjectNode& SharedObjectNode::operator=(const SharedObjectNode& __that)
{
    First = __that.First;
    Second = __that.Second;
    return *this;
}
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_ASString_AS3_AS3_Obj_Net_All

// @f4 0x1421c4bb0  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_ASString_AS3_AS3_Obj_Net_All_2 {
struct AStringNode
{
    char pad0[0x18];
    unsigned int RefCount;
};

struct AString
{
    AStringNode* pNode;
};

struct SharedObject
{
    char pad0[0x20];
    unsigned int RefCount;
};

struct SharedObjectPtr
{
    SharedObject* pObject;
};

struct HashNode
{
    AString First;
    SharedObjectPtr Second;
};

struct NodeRef
{
    const AString* pFirst;
    const SharedObjectPtr* pSecond;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(AStringNode* node);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(SharedObject* object);

void Scaleform_HashNode_operator_assign_fl_net(HashNode* thisPtr, const NodeRef& src)
{
    AStringNode* pNode = src.pFirst->pNode;
    ++pNode->RefCount;

    AStringNode* oldNode = thisPtr->First.pNode;
    if (--oldNode->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
    thisPtr->First.pNode = pNode;

    const SharedObjectPtr* pSecond = src.pSecond;
    SharedObjectPtr* p_Second = &thisPtr->Second;
    if (pSecond != p_Second)
    {
        SharedObject* newObject = pSecond->pObject;
        if (newObject != nullptr)
            newObject->RefCount = (newObject->RefCount + 1) & 0x8FBFFFFFu;

        SharedObject* pObject = p_Second->pObject;
        if (pObject != nullptr)
        {
            if (((unsigned char)(size_t)pObject & 1) != 0)
            {
                p_Second->pObject = (SharedObject*)((char*)pObject - 1);
            }
            else
            {
                unsigned int RefCount = pObject->RefCount;
                if ((RefCount & 0x3FFFFFu) != 0)
                {
                    pObject->RefCount = RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
                }
            }
        }
        p_Second->pObject = pSecond->pObject;
    }
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_ASString_AS3_AS3_Obj_Net_All_2

// @f4 0x1421c4c40  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Array {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Array

// @f4 0x1421c4cb0  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Object {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_Object

// @f4 0x1421c4d20  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_net {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_net

// @f4 0x1421c4f90
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_fl_net {
// src: PC_PDB_2019 0x1421c4f90

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char pad_[0x18];
    long refCount_;
    void ReleaseNode();
};

class ASString {
    ASStringNode* node_;
public:
    ~ASString() {
        ASStringNode* node = node_;
        if (--node->refCount_ == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

template <unsigned int N>
class RefCountBaseGC {
    unsigned char pad_[0x20];
    unsigned long refCount_;
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_net {
class SharedObject : public RefCountBaseGC<328> {};
}
}

template <class T>
class SPtr {
    T* ptr_;
public:
    ~SPtr() {
        T* p = ptr_;
        if (!p)
            return;
        if ((uintptr_t)p & 1) {
            ptr_ = (T*)((unsigned char*)p - 1);
            return;
        }
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }
};

} // namespace AS3

struct ASStringHashFunctor {};

template <class K, class V, class H>
class HashNode {
    K First;
    V Second;
public:
    ~HashNode() {}
};

} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::HashNode<
    Scaleform::GFx::ASString,
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    Scaleform::GFx::ASStringHashFunctor> Node;

extern "C" void* Scaleform_HashNode_scalar_deleting_dtor_fl_net(Node* p, unsigned int flags) {
    p->~Node();
    if (flags & 1)
        operator delete(p);
    return p;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_fl_net

// @f4 0x1421c5000
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_SharedObjectVisitor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_SharedObjectVisitor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_SharedObjectVisitor

// @f4 0x1421c5040
namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_scalar_deleting_dtor {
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ASSharedObjectLoader
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void Scaleform_RefCountNTSImplCore_dtor(ASSharedObjectLoader* obj);

ASSharedObjectLoader* Scaleform_GFx_AS3_ASSharedObjectLoader_scalar_deleting_dtor(ASSharedObjectLoader* obj, uint32_t flag)
{
    void* child = obj->unk20;
    if (child)
        Scaleform_Memory_pGlobalHeap->unk60(child);

    Scaleform_RefCountNTSImplCore_dtor(obj);

    if ((uint8_t)flag & 1)
        Scaleform_Memory_pGlobalHeap->unk60(obj);

    return obj;
}
}   // namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_scalar_deleting_dtor

// @f4 0x1421c50a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1421c50a0

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const void* obj);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* obj);

struct MemoryHeap {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Traits {
    uint8_t pad00[0x20];
    uint32_t refCount;
};

struct FileFilter {
    uint8_t pad00[0xC8];
    Traits* ITraits;
};

extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_scalar_deleting_dtor(FileFilter* self, unsigned int flags) {
    Traits* ptr = self->ITraits;
    if (ptr) {
        uintptr_t raw = reinterpret_cast<uintptr_t>(ptr);
        if (raw & 1) {
            self->ITraits = reinterpret_cast<Traits*>(raw - 1);
        } else {
            uint32_t rc = ptr->refCount;
            if ((rc & 0x3FFFFFu) != 0) {
                ptr->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ptr);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileFilter_scalar_deleting_dtor

// @f4 0x1421c5180
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_FileReferenceList_scalar_deleting_dtor

// @f4 0x1421c51f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyOutput_scalar_deleting_dtor

// @f4 0x1421c5260
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_IDynamicPropertyWriter_scalar_deleting_dtor

// @f4 0x1421c52d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_LocalConnection_scalar_deleting_dtor

// @f4 0x1421c5340
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_NetConnection_scalar_deleting_dtor

// @f4 0x1421c53b0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_scalar_deleting_dtor

// @f4 0x1421c53f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_net_NetConnection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_scalar_deleting_dtor

// @f4 0x1421c5430
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_ObjectEncoding_scalar_deleting_dtor

// @f4 0x1421c54a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_ObjectEncoding_scalar_deleting_dtor

// @f4 0x1421c54e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Responder_scalar_deleting_dtor

// @f4 0x1421c5550
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObject_scalar_deleting_dtor

// @f4 0x1421c55c0
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_scalar_deleting_dtor {
struct SharedObject;
struct MemoryHeap;

struct SharedObject
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*);
void Scaleform_HashSetBase_dtor_fl_net(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_net_SharedObject_scalar_deleting_dtor(SharedObject* apArg1, int apArg2)
{
    Scaleform_HashSetBase_dtor_fl_net(&apArg1->m50, apArg2);
    Scaleform_GFx_AS3_Class_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_scalar_deleting_dtor

// @f4 0x1421c5610
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_scalar_deleting_dtor

// @f4 0x1421c5650
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_net_SharedObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_scalar_deleting_dtor

// @f4 0x1421c5690
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_SharedObjectFlushStatus_scalar_deleting_dtor

// @f4 0x1421c5700
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObjectFlushStatus_scalar_deleting_dtor

// @f4 0x1421c5740
namespace ns_Scaleform_GFx_SharedObjectVisitor_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_GFx_SharedObjectVisitor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_SharedObjectVisitor_scalar_deleting_dtor

// @f4 0x1421c5780
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_Socket_scalar_deleting_dtor

// @f4 0x1421c57f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_scalar_deleting_dtor

// @f4 0x1421c5830
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_net_Socket_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_scalar_deleting_dtor

// @f4 0x1421c5870
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoader_scalar_deleting_dtor

// @f4 0x1421c58e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_scalar_deleting_dtor

// @f4 0x1421c5920
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_scalar_deleting_dtor {
struct FlagObject;
struct Manager;
struct Object;
struct LocalRefCounted;

struct URLLoader;

struct MemoryHeap {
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(URLLoader* object);
};

struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct URLLoader {
    uint64_t unk00;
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
    uint32_t flags;
    uint32_t unk64;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    ASStringNode* holder;
};

extern Manager* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(FlagObject*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(FlagObject*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Object*);

URLLoader* Scaleform_GFx_AS3_Instances_fl_net_URLLoader_scalar_deleting_dtor(URLLoader* object, int release)
{
    ASStringNode* holder = object->holder;
    if (--holder->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<LocalRefCounted*>(holder));

    uint32_t flags = object->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint32_t shifted = flags >> 9;
        if ((uint8_t)shifted & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(reinterpret_cast<FlagObject*>(&object->flags));
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(reinterpret_cast<FlagObject*>(&object->flags));
    }

    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(reinterpret_cast<Object*>(object));

    if (release & 1)
    {
        MemoryHeap* manager = (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap));
        manager->unk60(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_scalar_deleting_dtor

// @f4 0x1421c59a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLLoaderDataFormat_scalar_deleting_dtor

// @f4 0x1421c5a10
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_URLLoaderDataFormat_scalar_deleting_dtor

// @f4 0x1421c5a50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequest_scalar_deleting_dtor

// @f4 0x1421c5ac0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_scalar_deleting_dtor

// @f4 0x1421c5b00
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_scalar_deleting_dtor

// @f4 0x1421c5b40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestHeader_scalar_deleting_dtor

// @f4 0x1421c5bb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_scalar_deleting_dtor

// @f4 0x1421c5bf0
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_scalar_deleting_dtor {
struct URLRequestHeader;
struct Object2;
struct Object3;
struct MemoryHeap;

struct URLRequestHeader
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void* Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_scalar_deleting_dtor(URLRequestHeader* apArg1, int apArg2)
{
    void* value = apArg1->m48;
    if (--apArg1->m48->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value);
    }
    void* value3 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value3);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_scalar_deleting_dtor

// @f4 0x1421c5c50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLRequestMethod_scalar_deleting_dtor

// @f4 0x1421c5cc0
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_URLRequestMethod_scalar_deleting_dtor

// @f4 0x1421c5d70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_URLVariables_scalar_deleting_dtor

// @f4 0x1421c5de0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_scalar_deleting_dtor

// @f4 0x1421c5e20
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_net_URLVariables_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLVariables_scalar_deleting_dtor

// @f4 0x1421c5e60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_net_XMLSocket_scalar_deleting_dtor

// @f4 0x1421c5fc0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_AS3Constructor {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLower;
    class ASStringManager* pManager;
    unsigned long RefCount;  // src: reference count used by ASString

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* text, size_t length, unsigned long flags);
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    void Release()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
namespace Instances
{
namespace fl
{
class Namespace;
class XMLList;
}
}

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    typedef RefCountCollector<Stat> Collector;
    typedef void (*ChildVisitor)(Collector*, const RefCountBaseGC**);

    virtual ~RefCountBaseGC();
    virtual void ForEachChild_GC(Collector*, ChildVisitor) const;
    virtual void Finalize_GC();

    void Release() const
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    Collector* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    mutable unsigned int RefCount;
    unsigned int CollectorFlags;
};

typedef RefCountBaseGC<328> GcObject;

// src: PC_PDB_2019 0x1421c5fc0
class Value
{
public:
    Value() : Flags(0) { Bonus.Raw = 0; }
    explicit Value(const ASString&);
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

    bool IsNullOrUndefined() const
    {
        return GetKind() == kUndefined || IsNull();
    }

private:
    enum Kind
    {
        kUndefined = 0,
        kLastPrimitive = 9,
        kObject = 10,
        kFirstNullableObject = 12,
        kLastNullableObject = 15
    };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1f); }
    bool IsNull() const
    {
        const Kind kind = GetKind();
        return (kind >= kFirstNullableObject && kind <= kLastNullableObject || kind == kObject)
               && value.VS.pObject == 0;
    }
    bool IsRefCounted() const { return GetKind() > kLastPrimitive; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    union Extra
    {
        uintptr_t Raw;
    } Bonus;
    union VU
    {
        struct
        {
            GcObject* pObject;
            GcObject* pClosure;
        } VS;
        double Number;
    } value;
};

class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
    void Release()
    {
        Name.Release();
        Ns.Release();
    }

private:
    // src: namespace reference and tag observed in cleanup
    class NamespaceRef
    {
    public:
        void Release()
        {
            if (pObject)
            {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<GcObject*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
        }

    private:
        GcObject* pObject;
    };

    unsigned int Kind;
    NamespaceRef Ns;
    Value Name;
};

class CheckResult
{
public:
    explicit CheckResult(bool result);

private:
    bool Result;
};

class StringManager
{
public:
    ASStringManager& GetManager() const { return *pManager; }

private:
    ASStringNode* Builtins[65];  // src: built-in string manager specialization
    ASStringManager* pManager;
};

// src: VM accessors and the namespace used for public property lookup
class VM
{
public:
    virtual ~VM();

    MemoryHeap* pHeap;
    StringManager* pStringManager;
    class FlashUI* pUI;
    RefCountCollector<328>* pGC;
    class VMAppDomain* pSystemDomain;
    class VMAppDomain* pCurrentDomain;
    class VMFile* pCurrentFile;
    class CallFrame* pCurrentFrame;
    Value Exception;
    Value GlobalObject;
    Value DefaultXMLNamespace;
    class OpStack* pOpStack;
    class ScopeStack* pScopeStack;
    class RegisterFile* pRegisterFile;
    class VMAppDomain* pFrameDomain;
    class ClassesClass* pClassClass;
    class ClassesFunction* pClassFunction;
    class ClassesString* pClassString;
    class InstanceTraitsClass* pITraitsClass;
    class InstanceTraitsObject* pITraitsObject;
    class InstanceTraitsFunction* pITraitsFunction;
    class InstanceTraitsString* pITraitsString;
    class InstanceTraitsNamespace* pITraitsNamespace;
    class InstanceTraitsNumber* pITraitsNumber;
    class InstanceTraitsBoolean* pITraitsBoolean;
    class InstanceTraitsSInt* pITraitsSInt;
    class InstanceTraitsUInt* pITraitsUInt;
    class InstanceTraitsNull* pITraitsNull;
    class InstanceTraitsVoid* pITraitsVoid;
    class InstanceTraitsArray* pITraitsArray;
    class InstanceTraitsDomain* pITraitsDomain;
    class VectorTraits* pITraitsVectorSInt;
    class VectorTraits* pITraitsVectorNumber;
    class VectorTraits* pITraitsVectorString;
    class VectorTraits* pITraitsVectorUInt;
    class NamespaceSet* pNamespaces;
    class Class* pClassUInt;
    class Class* pClassVectorUInt;
    class VTable* pCurrentVTable;
    class NamespaceSet* pNamespacePool;
    class ExceptionTable* pExceptionTable;
    class GlobalObjectScript* pGlobalObject;
    Instances::fl::Namespace* pVectorNamespace;
    Instances::fl::Namespace* pPublicNamespace;
};

// src: Traits accessors and the VM link used by Object
class Traits : public GcObject
{
public:
    Traits* pParent;
    class VTable* pVTable;
    class Class* pConstructor;
    class Slots* pSlots;
    class VMAppDomain* pAppDomain;
    class VMAbcFile* pFile;
    class ScopeStack* pStoredScopeStack;
    size_t FirstOwnSlot;
    unsigned int MemSize;
    unsigned int TraitsFlags;
    const class TypeInfo* pTypeInfo;
    class GlobalObjectScript* pGlobalObject;
    VM* pVM;
};

class SlotInfo
{
public:
    enum Attribute : unsigned int;
};

class Object : public GcObject
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    virtual void Call(const Value& receiver, Value& result, unsigned int argc, const Value* argv);
    virtual void AddDynamicSlotValuePair(const Value& name, const Value& value, SlotInfo::Attribute attrs);
    virtual bool HasProperty(const Multiname& name, bool inherited);
    virtual CheckResult GetProperty(const Multiname& name, Value& result);
    virtual CheckResult SetProperty(const Multiname& name, const Value& value);
    virtual CheckResult DeleteProperty(const Multiname& name);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& name, Value& result, unsigned int argc, const Value* argv);

protected:
    Traits* pTraits;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher : public Object {};
}

namespace fl_net
{
class URLLoader : public fl_events::EventDispatcher
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421c5fc0
void URLLoader::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc < 1)
        return;

    if (argv[0].IsNullOrUndefined())
        return;

    VM& vm = *pTraits->pVM;
    Value result;
    ASString name(vm.pStringManager->GetManager().CreateConstStringNode("load", 4, 0));
    Value nameValue(name);
    Multiname prop_name(*vm.pPublicNamespace, nameValue);
    nameValue.Release();
    name.Release();
    ExecutePropertyUnsafe(prop_name, result, argc, argv);
    prop_name.Release();
    result.Release();
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_AS3Constructor

// @f4 0x1421c6170  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:293
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_AS3Constructor {
namespace Scaleform
{
namespace GFx
{

class ASString
{
public:
	unsigned char m_data[8];
};

namespace AS3
{

class CheckResult
{
public:
	CheckResult(bool result);
	~CheckResult()
	{
	}
	void DoNotCheck() const
	{
	}

private:
	bool Result;
};

class Value
{
public:
	CheckResult Convert2String(ASString& result) const;
};

namespace Instances
{
namespace fl_net
{

class URLRequest
{
public:
	virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
	unsigned char m_head[0x38];
	ASString m_url;
};

// src: PC_PDB_2019 0x1421c6170
void URLRequest::AS3Constructor(unsigned int argc, const Value* argv)
{
	if (argc < 1)
		return;
	argv[0].Convert2String(m_url).DoNotCheck();
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_AS3Constructor

// @f4 0x1421c61a0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.cpp:47
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_AS3Constructor {
struct URLRequestHeader
{
    uint8_t unk00[0x40];
    uint32_t field40;
    uint32_t field44;
    uint32_t field48;
    uint32_t field4c;
};

struct Dest
{
    uint8_t unk00[0x20];
    uint8_t unk20[0x20];
};

void Scaleform_GFx_AS3_Value_Convert2String_ASString(Dest* dest, uint32_t* unused, uint32_t* source);

void Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_AS3Constructor(URLRequestHeader* source, uint32_t count, Dest* argv)
{
    if (count < 1)
        return;

    uint32_t unused;
    Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &unused, &source->field40);

    if (count >= 2)
        Scaleform_GFx_AS3_Value_Convert2String_ASString((Dest*)((uint8_t*)argv + 0x20), &unused, &source->field48);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_AS3Constructor

// @f4 0x1421c62b0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_Object {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_HashSetBase_add_Object_IdentityHash(void*, void*, void*, void*);

void Scaleform_Hash_Add_Object(void* apArg1, Object* key, void* apArg3)
{
    StackObj20 e;
    void* value = key->m0;
    e.m8 = apArg3;
    e.m0 = key;
    Scaleform_HashSetBase_add_Object_IdentityHash(apArg1, apArg1, &e, value);
}
}   // namespace ns_Scaleform_Hash_Add_Object

// @f4 0x1421c62e0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_fl_net {
namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t HashFlags;   // 1c
};
class ASString {
public:
    size_t GetHash() const { return pNode->HashFlags; }
    ASStringNode* pNode;
};
struct ASStringHashFunctor {
    size_t operator()(const ASString& str) const { return str.GetHash(); }
};
namespace AS3 {
template <class T>
class SPtr {
public:
    T* pObject;
};
namespace Instances { namespace fl_net {
class SharedObject;
}}
}
}

template <class T, int SID>
struct AllocatorLH {
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        NodeRef(const C& f, const U& s) {
            pSecond = &s;
            pFirst = &f;
        }
        const C* pFirst;
        const U* pSecond;
    };
    struct NodeHashF {
    };
    struct NodeAltHashF {
    };
    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry {
};

template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
    template <class, class, class, class, class, class, class>
    friend class Hash;
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, size_t hashValue);
    void* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    void Add(const C& key, const U& value);
    Container mHash;
};
}

typedef Scaleform::GFx::ASString SFString;
typedef Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> SharedObjectPtr;
typedef Scaleform::HashNode<SFString, SharedObjectPtr, Scaleform::GFx::ASStringHashFunctor> SharedObjectNode;
typedef Scaleform::AllocatorLH<SFString, 324> SharedObjectAllocator;
typedef Scaleform::HashsetNodeEntry<SharedObjectNode, SharedObjectNode::NodeHashF> SharedObjectEntry;
typedef Scaleform::HashSet<SharedObjectNode, SharedObjectNode::NodeHashF, SharedObjectNode::NodeAltHashF, SharedObjectAllocator, SharedObjectEntry> SharedObjectSet;

// src: PC_PDB_2019 0x1421c62e0
template <>
void Scaleform::Hash<SFString, SharedObjectPtr, Scaleform::GFx::ASStringHashFunctor, SharedObjectAllocator, SharedObjectNode, SharedObjectEntry, SharedObjectSet>::Add(const SFString& key, const SharedObjectPtr& value) {
    SharedObjectNode::NodeRef e(key, value);
    mHash.add(this, e, Scaleform::GFx::ASStringHashFunctor()(key));
}
}   // namespace ns_Scaleform_Hash_Add_fl_net

// @f4 0x1421c67a0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:65
namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_Begin {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;     // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

struct Memory
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <int Stat>
struct AllocatorBaseGH
{
    static void Free(void* p) { Memory::Free(p); }
};

template <class T, int Stat>
struct AllocatorGH : AllocatorBaseGH<Stat> {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    UPInt Size;             // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val);
    void Clear() { this->ResizeNoConstruct(this, 0); }
};

namespace GFx {

class SharedObjectVisitor
{
public:
    virtual ~SharedObjectVisitor();
    virtual void Begin() = 0;
    char pad08[8];
};

namespace AS3 {

class VM;

namespace Instances { namespace fl { class Object; } }

class ASSharedObjectLoader : public SharedObjectVisitor
{
public:
    virtual void Begin();

    VM* pVM;                                                                                 // 0x10
    Instances::fl::Object* pData;                                                            // 0x18
    ArrayData<Instances::fl::Object*, AllocatorGH<Instances::fl::Object*, 2>, ArrayDefaultPolicy> ObjectStack;   // 0x20
    bool bArrayIsTop;                                                                        // 0x38
};

// src: PC_PDB_2019 0x1421c67a0
void ASSharedObjectLoader::Begin()
{
    ObjectStack.Clear();
    ObjectStack.PushBack(pData);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_Begin

// @f4 0x1421c6810  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_fl_Object {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_Object_IdentityHash(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_fl_Object(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_Object_IdentityHash(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_Object_IdentityHash(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_fl_Object

// @f4 0x1421c6860  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_fl_net {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_fl_net(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_fl_net(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_fl_net(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_fl_net(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_fl_net

// @f4 0x1421c68b0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_Object {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_Object(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->Free(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_Object

// @f4 0x1421c6910  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_fl_Object {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_Object(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_fl_Object

// @f4 0x1421c6a40  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_SPtr {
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
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

struct ASStringHashFunctor {};

namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFF)
            {
                p->RefCount = p->RefCount - 1;
                p->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

namespace Instances { namespace fl_net {
class SharedObject : public RefCountBaseGC<328> {};
} }

} }

template <class K, class V, class H>
struct HashNode
{
    struct NodeHashF {};
    K First;
    V Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    void Clear() throw();
    int64_t NextInChain;
    C Value;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SharedNode;

// src: PC_PDB_2019 0x1421c6a40
template <>
void HashsetNodeEntry<SharedNode, SharedNode::NodeHashF>::Clear() throw()
{
    Value.Second.~SPtr();
    Value.First.~ASString();
    NextInChain = -2;
}

}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_SPtr

// @f4 0x1421c6aa0  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Instances_fl_Object_Construct {
namespace Scaleform {

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object;
}
}
}
}

template <class T>
struct ConstructorMov
{
    static void Construct(void* p, T const& source)
    {
        if (p)
            *static_cast<T*>(p) = source;
    }
};

// src: PC_PDB_2019 0x1421c6aa0
template struct ConstructorMov<GFx::AS3::Instances::fl::Object*>;

}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Instances_fl_Object_Construct

// @f4 0x1421c6ab0  Scaleform/kernel/sf_allocator.h:338
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_ConstructArray_AS3() {
}

// @f4 0x1421c6ac0  Scaleform/gfx/as3/as3_vm.h:2411
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinValue_char {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value {
public:
    int GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == 0; }
    bool IsNull() const {
        int kind = GetKind();
        return ((kind >= 12 && kind <= 15) || kind == 10) && value == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    uint32_t Flags; // +0x00
    void* Bonus;    // +0x08
    void* value;    // +0x10
    void* unk18;    // +0x18
};

class VMAppDomain;

class VM {
public:
    CheckResult ConstructBuiltinValue(Value& v, const char* gname, unsigned int argc, const Value* argv);
    bool IsException() const { return HandleException; }

private:
    bool Construct(const char* gname, VMAppDomain& appDomain, Value& result, unsigned int argc, const Value* argv,
                   bool extCall);

public:
    const void* const* vtable;   // +0x000
    bool Initialized;            // +0x008
    bool InDestructor;           // +0x009
    bool LoadingAbcFile;         // +0x00A
    void* StringManagerRef;      // +0x010
    void* GC;                    // +0x018
    void* UI;                    // +0x020
    int InInitializer;           // +0x028
    void* MHeap;                 // +0x030
    void* XMLSupport_;           // +0x038
    void* OpStack[4];            // +0x040
    void* RegisterFile[5];       // +0x060
    void* ScopeStack[4];         // +0x088
    bool HandleException;        // +0x0A8
    Value ExceptionObj;          // +0x0B0
    void* GlobalObjects[3];      // +0x0D0
    void* CallStack[22];         // +0x0E8
    VMAppDomain* SystemDomain;   // +0x198
    VMAppDomain* CurrentDomain;  // +0x1A0
};

// Constructs a builtin class instance by name in the current domain and reports whether a value came back.
CheckResult VM::ConstructBuiltinValue(Value& v, const char* gname, unsigned int argc, const Value* argv)
// src: PC_PDB_2019 0x1421c6ac0
{
    Construct(gname, *CurrentDomain, v, argc, argv, true);
    return CheckResult(!IsException() && !v.IsNullOrUndefined());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinValue_char

// @f4 0x1421c6bf0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:228
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_ASSharedObjectLoader_End() {
}

// @f4 0x1421c6c00  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1061
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteCloseEvent {
struct Socket;
struct Object2;
struct Object3;
struct Object4;
struct RefNode;
struct Event;

struct Socket
{
    uint8_t pad0[0x28];
    Object2* m28;
    void ExecuteCloseEvent();
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208;
};

struct RefNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Event
{
    uint8_t pad0[0x20];
    int refCount;
    uint8_t pad24[0x2c];
    void* target;
};

void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void*, Socket*);
RefNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(void*, void*, int, int);
void* Scaleform_GFx_ASStringNode_ReleaseNode(void*);
void* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(Socket*, void*, void*, int, unsigned char);
void* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(Socket*, void*, int);
unsigned char Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler(Socket*, void*, int);

static inline void ReleaseEventIfNeeded(Event* evt)
{
    if (((uintptr_t)evt & 1) != 0)
        return;
    int count = evt->refCount;
    if ((count & 0x3fffff) == 0)
        return;
    evt->refCount = count - 1;
    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(evt);
}

static inline void ReleaseName(RefNode* node)
{
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
}

void Socket::ExecuteCloseEvent()
{
    Object2* base;
    base = m28;
    int flags;
    flags = 0;
    auto t2 = base->m80->m10->m208;
    RefNode* evtName = Scaleform_GFx_ASStringManager_CreateConstStringNode(t2, "close", 5, flags);
    ++evtName->refCount;

    if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler(this, &evtName, 0) != 0)
    {
        Event* efe;
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(this, &efe, &evtName, 0, 0);
        auto t1 = (uint8_t*)efe;
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(t1 + 0x50, this);
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(this, efe, 0);
        if (efe != 0)
            ReleaseEventIfNeeded(efe);
    }

    ReleaseName(evtName);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteCloseEvent

// @f4 0x1421c6cd0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:153
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteCompleteEvent {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(__int64);          // ReleaseInternal
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(__int64, __int64); // SPtr<Object>::SetPtr
void Scaleform_GFx_ASStringNode_ReleaseNode(__int64);          // ASStringNode::ReleaseNode
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(__int64, __int64, __int64, bool, bool);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(__int64, __int64, bool);
bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler(__int64, __int64, bool);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class ASStringNode  // src: PDB 1.10.155
{
public:
    char pad00[0x18];
    int RefCount;  // 0x18
};

class ASString  // src: PDB 1.10.155
{
public:
    ASStringNode* pNode;
};

template <class T>
class SPtr  // src: PDB 1.10.155
{
public:
    T* pObject;
};

class VM;  // src: PDB 1.10.155

class RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad00[0x20];
    unsigned int RefCount;  // 0x20
};

class VM  // src: PDB 1.10.155
{
public:
    char pad00[0x298];
    ASStringNode* pEventName;  // 0x298, vtable slot 83
};

namespace fl
{
class Object : public RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad24[0x2C];
    SPtr<Object> Target;  // 0x50
    char pad58[0x278];
    VM* pVM;  // 0x2d0
};
}  // namespace fl

namespace fl_events
{
class Event : public fl::Object  // src: PDB 1.10.155
{
};
}  // namespace fl_events

class VMPTraits  // src: PDB 1.10.155
{
public:
    char pad00[0x80];
    fl::Object* pObject;  // 0x80
};

namespace fl_net
{
class URLLoader  // src: PDB 1.10.155
{
public:
    char pad00[0x28];
    VMPTraits* pTraits;  // 0x28

    void ExecuteCompleteEvent();  // src: PC_PDB_2019 0x1421c6cd0
};

// Dispatches the complete event when the loader has a listener.
void URLLoader::ExecuteCompleteEvent()
{
    ASString evtName;
    evtName.pNode = this->pTraits->pObject->pVM->pEventName;
    ++evtName.pNode->RefCount;
    if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler((__int64)this, (__int64)&evtName, false))
    {
        SPtr<fl_events::Event> efe;
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject((__int64)this, (__int64)&efe, (__int64)&evtName, false, false);
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((__int64)&efe.pObject->Target, (__int64)this);
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent((__int64)this, (__int64)efe.pObject, false);
        fl_events::Event* pObject = efe.pObject;
        if (pObject != nullptr && ((__int64)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((__int64)pObject);
            }
        }
    }
    ASStringNode* pNode = evtName.pNode;
    if (--evtName.pNode->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((__int64)pNode);
}
}  // namespace fl_net
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteCompleteEvent

// @f4 0x1421c6d80  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1073
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteConnectEvent {
// src: PC_PDB_2019 0x1421c6d80

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned long RefCount;        // +0x18
    unsigned long HashFlags;
    unsigned int Size;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* node_;
    ~ASString() throw() {
        ASStringNode* n = node_;
        if (--n->RefCount == 0)
            n->ReleaseNode();
    }
};

struct ASStringManager {
    char pad0[0x200];
    ASStringNode* pDummy;
    ASStringNode* CreateConstStringNode(const char* p, unsigned __int64 len, unsigned long flags) throw();
};

struct StrChain3 {
    char pad3[0x208];
    ASStringManager* pMgr; // +0x208
};
struct StrChain2 {
    char pad2[0x10];
    StrChain3* p3; // +0x10
};
struct StrChain1 {
    char pad1[0x80];
    StrChain2* p2; // +0x80
};

namespace AS3 {

namespace Instances {
namespace fl {
class Object {
public:
    char pad[0x28];
    StrChain1* pChain1; // +0x28
};
} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* p) throw();
    ~SPtr() throw();
};

namespace Instances {
namespace fl_events {

class Event;

class EventDispatcher : public Instances::fl::Object {
public:
    bool HasEventHandler(const ASString& name, bool b) const throw();
    SPtr<Event> CreateEventObject(const ASString& name, bool b1, bool b2) throw();
protected:
    bool DispatchSingleEvent(Event* pEvent, bool b) throw();
};

} // namespace fl_events
} // namespace Instances

template <unsigned int N>
class RefCountBaseGC {
private:
    void ReleaseInternal() const throw();
public:
    char pad[0x20];
    unsigned long RefCount; // +0x20
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_events {
class Event : public RefCountBaseGC<328> {
};
} // namespace fl_events
} // namespace Instances

template <class T>
SPtr<T>::~SPtr() throw() {
    T* p = pObject;
    if (!p)
        return;
    if ((uintptr_t)p & 1)
        return;
    if (p->RefCount & 0x3fffff)
    {
        --p->RefCount;
        p->ReleaseInternal();
    }
}

namespace Instances {
namespace fl_net {

class Socket : public Instances::fl_events::EventDispatcher {
public:
    void ExecuteConnectEvent();
};

} // namespace fl_net
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteConnectEvent()
{
    ASString evtName;
    StrChain1* c1 = pChain1;
    StrChain2* c2 = c1->p2;
    StrChain3* c3 = c2->p3;
    ASStringManager* mgr = c3->pMgr;
    evtName.node_ = mgr->CreateConstStringNode("connect", 7, 0);
    ++evtName.node_->RefCount;

    if (HasEventHandler(evtName, false))
    {
        SPtr<Instances::fl_events::Event> efe = CreateEventObject(evtName, false, false);
        ((SPtr<Instances::fl::Object>*)((char*)efe.pObject + 0x50))->SetPtr(this);
        DispatchSingleEvent(efe.pObject, false);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteConnectEvent

// @f4 0x1421c6e50  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:165
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteErrorEvent {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject(void* owner, Node** out, void* arg);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void* ptr, void* owner);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(void* owner, void* node, uint32_t flags);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteErrorEvent(void* owner, void* errorStr)
{
    Node* efe;
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject(owner, &efe, errorStr);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((char*)efe + 0x50, owner);
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(owner, efe, 0);

    Node* last = efe;
    if (last != 0 && ((uint8_t)(uintptr_t)last & 1) == 0)
    {
        uint32_t flags = last->flags;
        if ((flags & 0x3fffff) != 0)
        {
            last->flags = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(last);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteErrorEvent

// @f4 0x1421c6eb0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1099
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteIOErrorEvent {
struct Node;

struct LocalNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject(void*, Node**, void*);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void* ptr, void* owner);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(void* owner, void* node, uint32_t flags);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteIOErrorEvent(void* owner, void* errorStr)
{
    LocalNode* efe;
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject(owner, reinterpret_cast<Node**>(&efe), errorStr);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((char*)efe + 0x50, owner);
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(owner, efe, 0);

    LocalNode* last = efe;
    if (last != 0 && ((uint8_t)(uintptr_t)last & 1) == 0)
    {
        uint32_t flags = last->flags;
        if ((flags & 0x3fffff) != 0)
        {
            last->flags = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(last);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ExecuteIOErrorEvent

// @f4 0x1421c6fc0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteProgressEvent {
// A string node keeps a reference count at a fixed offset.  src: reasoned name
struct ASStringNode {
    char reserved[0x18];
    long refCount;                 // +0x18
};

// A string is a single pointer to its interned node.  src: reasoned name
struct ASString {
    ASStringNode* node;            // +0x00
};

struct Level1 {
    char reserved[0x80];
    void* field80;                 // +0x80
};

struct Level2 {
    char reserved[0x2d0];
    void* field2d0;                // +0x2d0
};

struct Level3 {
    char reserved[0x2a0];
    ASStringNode* field2a0;        // +0x2a0
};

struct Object {
    char opaque;
};

struct Event {
    char reserved0[0x20];
    long gcFlags;                  // +0x20
    char reserved1[0x3c];
    unsigned long long bytesLoaded; // +0x60
    unsigned long long bytesTotal;  // +0x68
};

struct URLLoader {
    char reserved0[0x28];
    Level1* context;               // +0x28
    char reserved1[0x28];
    unsigned long bytesLoaded;     // +0x58
    unsigned long bytesTotal;      // +0x5c
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Event* event);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void* slot, Object* value);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateProgressEventObject(URLLoader* self, Event** outEvent, const ASString& name);
extern "C" bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(URLLoader* self, Event* event, bool bubble);
extern "C" bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler(URLLoader* self, const ASString& name, bool checkHandlers);

// Fires a progress event when the loader has a handler for it.  src: PC_PDB_2019 0x1421c6fc0
extern "C" void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteProgressEvent(URLLoader* self, unsigned long bytesLoaded, unsigned long totalBytes)
{
    ASString evtName;
    evtName.node = ((Level3*)((Level2*)(self->context)->field80)->field2d0)->field2a0;
    ++evtName.node->refCount;

    if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler(self, evtName, false))
    {
        self->bytesLoaded = bytesLoaded;
        self->bytesTotal = totalBytes;

        Event* efe;
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateProgressEventObject(self, &efe, evtName);
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((char*)efe + 0x50, (Object*)self);
        efe->bytesLoaded = bytesLoaded;
        efe->bytesTotal = totalBytes;
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(self, efe, false);

        Event* released = efe;
        if (released)
        {
            if (!((uintptr_t)released & 1))
            {
                if (released->gcFlags & 0x3fffff)
                {
                    --released->gcFlags;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(released);
                }
            }
        }
    }

    ASStringNode* node = evtName.node;
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_ExecuteProgressEvent

// @f4 0x1421c7170  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:502
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl {
namespace Scaleform {
namespace GFx {
class SharedObjectVisitor;
namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject {
protected:
    bool FlushImpl(Scaleform::GFx::SharedObjectVisitor * writer);
};
}
}
}
}
}

extern int64_t * Scaleform_Memory_pGlobalHeap;
uint8_t Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl_DataWriter_VisitMembers(int64_t *, uint64_t);

// src: PC_PDB_2019 0x1421c7170
bool Scaleform::GFx::AS3::Instances::fl_net::SharedObject::FlushImpl(Scaleform::GFx::SharedObjectVisitor * writer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)writer;
    uint64_t v1;
    int64_t v2;
    int64_t index;
    struct { int64_t f0; uint64_t f1; uint8_t *f2; } visitor;

    if (a1 == (uint8_t *)0x0) {
        return false;
    }
    v1 = *(uint64_t *)(self + 0x58);
    visitor.f1 = *(uint64_t *)(*(int64_t *)(self + 0x28) + 0x80);
    visitor.f0 = 0;
    index = 0;
    visitor.f2 = a1;
    (*(void (**)(uint8_t *))(*(int64_t *)a1 + 8))(a1);
    Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl_DataWriter_VisitMembers(&visitor.f0,v1);
    (*(void (**)(uint8_t *))(*(int64_t *)a1 + 0x38))(a1);
    if (visitor.f0 != 0) {
        v2 = *(int64_t *)(visitor.f0 + 8) + 1;
        do {
            if (*(int64_t *)(index + 0x10 + visitor.f0) != -2) {
                *(uint64_t *)(index + 0x10 + visitor.f0) = 0xfffffffffffffffe;
            }
            index = index + 0x18;
            v2 = v2 + -1;
        } while (v2 != 0);
        if (visitor.f0 != 0) {
            (*(void (**)(int64_t *, int64_t))(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,visitor.f0);
        }
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl

// @f4 0x1421c7230  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:807
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_ForEachChild_GC {
// src: PC_PDB_2019 0x1421c7230

namespace Scaleform
{
    template <class T>
    class SPtr
    {
    public:
        const T* pObject;   // +0x00
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            class Class
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padClass[0x48];  // +0x08
            };

            // Keys are string objects; a free slot holds this marker instead.
            const void* const kEmptyKey = (const void*)-2;

            // A hash table of string keyed values, chained over one table of
            // nodes.
            template <class T>
            class ASStringHash
            {
            public:
                typedef unsigned long long UPInt;
                typedef long long          SPInt;

                struct Node
                {
                    const void* Key;    // +0x00
                    UPInt       Hash;   // +0x08
                    T           Value;  // +0x10
                };

                struct Table
                {
                    char  m_pad00[0x08];    // +0x00
                    UPInt Size;             // +0x08
                    Node  Nodes[1];         // +0x10
                };

                class ConstIterator
                {
                public:
                    ConstIterator() : pHash(0), Index(0) {}

                    ConstIterator(const ASStringHash* phash, UPInt index)
                        : pHash(phash), Index(index) {}

                    // The slot count is compared as a signed offset: a walk
                    // that has run past the table has a larger index than any
                    // table can hold.
                    bool IsEnd() const
                    {
                        return !pHash || !pHash->pTable ||
                               (SPInt)Index > (SPInt)pHash->pTable->Size;
                    }

                    const Node* operator->() const
                    {
                        return &pHash->pTable->Nodes[Index];
                    }

                    ConstIterator& operator++()
                    {
                        if ((SPInt)Index > (SPInt)pHash->pTable->Size)
                            return *this;

                        ++Index;

                        while (Index <= pHash->pTable->Size &&
                               pHash->pTable->Nodes[Index].Key == kEmptyKey)
                            ++Index;

                        return *this;
                    }

                private:
                    const ASStringHash* pHash;  // +0x00
                    UPInt               Index;  // +0x08
                };

                // The first occupied slot, or an iterator that is at its end
                // when the table has no slots at all.
                ConstIterator Begin() const
                {
                    if (!pTable)
                        return ConstIterator(0, 0);

                    UPInt index = 0;
                    while (index <= pTable->Size && pTable->Nodes[index].Key == kEmptyKey)
                        ++index;

                    return ConstIterator(this, index);
                }

            private:
                Table* pTable;  // +0x00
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
                    class SharedObject : public Class
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        ASStringHash<SPtr<Instances::fl_net::SharedObject> > SharedObjects;  // +0x50
                    };
                }
            }
        }
    }
}

// Hands the shared objects this class keeps to the collector, after the
// references of the class itself.
void Scaleform::GFx::AS3::Classes::fl_net::SharedObject::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    typedef Scaleform::GFx::AS3::ASStringHash<
        Scaleform::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject> > HashType;

    Class::ForEachChild_GC(prcc, op);

    HashType::ConstIterator it;
    it = SharedObjects.Begin();

    for (; !it.IsEnd(); ++it)
    {
        if (it->Value.pObject)
            op(prcc,
                (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&it->Value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_ForEachChild_GC

// @f4 0x1421c7320  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:287
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(self + 0x78) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x78));
  }
  return;
}

// @f4 0x1421c7370  Scaleform/kernel/sf_hash.h:1215
namespace ns_Scaleform_HashsetNodeEntry_Free_SPtr {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    __int64 m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_HashsetNodeEntry_Free_SPtr(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m8;
    if (--apArg1->m8->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value4);
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_SPtr

// @f4 0x1421c73c0  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_fl_Object {
// src: PC_PDB_2019 0x1421c73c0
// Scaleform Hash<Instances::fl::Object*, Instances::fl::Object*>::Get: looks the object up (identity hash) and
// returns a pointer to the object stored with it, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class Object;
}
}
}
}

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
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

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return (pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef GFx::AS3::Instances::fl::Object* MovieDefKey;
typedef GFx::AS3::Instances::fl::Object* LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorGH<MovieDefKey, 2>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorGH<MovieDefKey, 2>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace ns_Scaleform_Hash_Get_fl_Object

// @f4 0x1421c7410  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_fl_net {
struct ASStringNode {
    void* pData;
    void* pManager;
    void* pNextAlloc;
    unsigned long unk18;
    unsigned long m_hash; // hash value of the string
};

struct ASString {
    ASStringNode* pObject;
};

struct HashHeader {
    void* unk00;
    unsigned long long m_mask;
    void* unk10;
};

struct HashNode {
    void* unk00;
    unsigned long m_value;
    unsigned long unk0c;
    void* unk10;
};

struct HashData {
    HashHeader m_header;
    HashNode m_nodes[1];
};

struct HashOwner {
    HashData* mHash;
};

long long Scaleform_HashSetBase_findIndexCore_SPtr(HashOwner* self, const ASString* key, unsigned long long hashValue);

// src: PC_PDB_2019 0x1421c7410
const unsigned long* Scaleform_Hash_Get_fl_net(const HashOwner* self, const ASString* key)
{
    HashData* hash = self->mHash;
    if (hash) {
        unsigned long long hashValue = key->pObject->m_hash & hash->m_header.m_mask;
        long long index = Scaleform_HashSetBase_findIndexCore_SPtr((HashOwner*)self, key, hashValue);
        if (index >= 0) {
            HashNode* node = hash->m_nodes + index;
            if (node)
                return &node->m_value;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_fl_net

// @f4 0x1421c75b0  Scaleform/gfx/gfx_sharedobject.h:102
namespace ns_Scaleform_GFx_StateBag_GetSharedObjectManager {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetSharedObjectManager(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x23);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetSharedObjectManager

// @f4 0x1421c7600  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:304
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl {
struct URLRequest
{
    char pad[64];
    char f;
    void* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl();
};

void* URLRequest::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl()
{
    return &f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl

// @f4 0x1421c7610  Scaleform/gfx/as3/as3_marshalling.h:2165
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_fl_net {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Instances {
namespace fl_net {
class SharedObject;
}
}

template <class T>
class SPtr {
    T* ptr;
};

template <class T>
class UnboxArgV0 {
public:
    VM& Vm;
    Value& Result;
    SPtr<T> r;

    VM& GetVM() const;
};

// src: PC_PDB_2019 0x1421c7610
VM& UnboxArgV0<SPtr<Instances::fl_net::SharedObject> >::GetVM() const
{
    return Vm;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_fl_net

// @f4 0x1421c7620  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_Object {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_Object(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_Object

// @f4 0x1421c7630  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_SPtr(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_SPtr

// @f4 0x1421c7640  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_fl_net {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_fl_net(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_fl_net

// @f4 0x1421c7660  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:120
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary {
struct URLLoader {
    char pad[0x80];
    ASStringNode* pNode;
    bool IsLoadingBinary();
};

extern "C" int strcmp(const char*, const char*);

bool URLLoader::IsLoadingBinary()
{
    return strcmp(pNode->pData, "binary") == 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary

// @f4 0x1421c76a0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:115
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingText {
// bool Scaleform::GFx::AS3::Instances::fl_net::URLLoader::IsLoadingText() const
// src: PC_PDB_2019 0x1421c76a0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    const char* pData;
};

class ASString
{
public:
    ASStringNode* pNode;
    const char* ToCStr() const { return pNode->pData; }
};

namespace AS3 { namespace Instances { namespace fl_net {

class URLLoader
{
public:
    char pad[0x80];
    ASString dataFormat;
    bool IsLoadingText() const;
};

// src: PC_PDB_2019 0x1421c76a0
bool URLLoader::IsLoadingText() const
{
    return strcmp(dataFormat.ToCStr(), "text") == 0;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingText

// @f4 0x1421c76e0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:110
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingVariables {
struct URLLoader;
struct Object2;

struct URLLoader
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
    bool IsLoadingVariables();
};

struct Object2
{
    void* m0; // +0x0
};

int strcmp_2(void*, const char*);

bool URLLoader::IsLoadingVariables()
{
    return ((strcmp_2(m80->m0, "variables")) == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingVariables

// @f4 0x1421c7720  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.h:222
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_NetConnection_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_net_NetConnection_vftable;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_MakeInstance

// @f4 0x1421c7790  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.h:253
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_SharedObject_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_String_ctor_SF_String_2(void*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(Object*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_MakeInstance(Object2* apArg1, void* t)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_net_SharedObject_vftable;
        result->m58 = 0;
        Scaleform_String_ctor_SF_String_2(&result->m60);
        Scaleform_String_ctor_SF_String_2(&result->m68);
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_SharedObject_MakeInstance

// @f4 0x1421c7820  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.h:515
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_net_Socket_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl_events
{
class EventDispatcher : public Traits {};
}
}

namespace Instances
{
namespace fl_net
{
class Socket;
}
}

namespace InstanceTraits
{
namespace fl_net
{
class Socket : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_net::Socket> MakeInstance(Socket& t);
};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x38];
};
}

namespace fl_events
{
class EventDispatcher : public fl::Object
{
protected:
    __declspec(nothrow) explicit EventDispatcher(InstanceTraits::Traits& traits);

    char dispatchState[0x18];
};
}

namespace fl_net
{
class Socket : public fl_events::EventDispatcher
{
public:
    explicit Socket(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        vtable = Scaleform_GFx_AS3_Instances_fl_net_Socket_vftable;
        status = 3;
        reserved = 0;
    }

private:
    unsigned int status : 2;
    unsigned int reserved : 3;
    unsigned int stateRest : 27;
};
}
}

namespace InstanceTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421c7820
Pickable<Instances::fl_net::Socket> Socket::MakeInstance(Socket& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_net::Socket>(
        storage ? new (storage) Instances::fl_net::Socket(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_MakeInstance

// @f4 0x1421c78a0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.h:170
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_MakeInstance {
// src: PC_PDB_2019 0x1421c78a0 (declaration types; members are read and written at byte offsets)

struct Node { uint8_t pad00[0x18]; uint32_t RefCount; void AddRef() { ++RefCount; } };
struct LocalSM { uint8_t pad00[0x40]; Node EmptyNode; Node* GetEmptyStringNode() { return &EmptyNode; } };
struct BSM { uint8_t pad00[0x208]; LocalSM* pStringManager; LocalSM& GetStringManager() const { return *pStringManager; } };
struct LocalVM { uint8_t pad00[0x10]; BSM* pSM; BSM& GetStringManager() const { return *pSM; } };
struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
    LocalVM& GetVM() const { return *pVM; }
};
struct ASString {
    Node* pNode;
    ASString(Node* n) : pNode(n) { pNode->AddRef(); }
};
extern const void* const Scaleform_GFx_AS3_Instances_fl_net_URLLoader_vftable[];
extern const char str_text[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(void*, uint8_t*) throw();
void Scaleform_GFx_ASString_operator_assign_char(ASString*, const char*) throw();

struct Base {
    const void* vt;
    uint8_t pad08[0x20];
    Traits* pTraits;
    uint8_t pad30[0x28];
    Base(uint8_t* t) { Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(this, t); }
    Traits& GetTraits() const { return *pTraits; }
    LocalVM& GetVM() const { return GetTraits().GetVM(); }
};
struct Value {
    uint32_t Flags;
    void* Bonus;
    uint64_t V[2];
    Value() : Flags(0), Bonus(0) {}
};
struct Mid : Base {
    Mid(uint8_t* t) : Base(t) { vt = Scaleform_GFx_AS3_Instances_fl_net_URLLoader_vftable; }
};
struct Obj : Mid {
    uint32_t bytesLoaded;
    uint32_t bytesTotal;
    Value data;
    ASString dataFormat;
    Obj(uint8_t* t) : Mid(t), bytesLoaded(), bytesTotal(), data(),
        dataFormat(GetVM().GetStringManager().GetStringManager().GetEmptyStringNode()) {
        Scaleform_GFx_ASString_operator_assign_char(&dataFormat, str_text);
    }
};

struct Pickable {
    Obj* pV;
    explicit Pickable(Obj* p) : pV(p) {}
};

Pickable Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_MakeInstance(uint8_t* t)
{
    return Pickable(new (Scaleform_GFx_AS3_Traits_Alloc(t)) Obj(t));
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLLoader_MakeInstance

// @f4 0x1421c7950  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.h:298
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_net_URLRequest_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_net_URLRequest_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_MakeInstance

// @f4 0x1421c79a0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.h:112
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(char* builtinBase)
    {
        pNode = reinterpret_cast<ASStringNode*>(builtinBase + 0x40);
        ++pNode->RefCount;
        return *this;
    }
};

struct StringManager
{
    char managerState[0x208];
    char* pBuiltinBase;
};

struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_net
{
class URLRequestHeader : public fl::Object
{
public:
    __forceinline explicit URLRequestHeader(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_vftable;
        name = pTraits->pVM->StringManagerRef.pBuiltinBase;
        value = pTraits->pVM->StringManagerRef.pBuiltinBase;
    }

    ASString name;
    ASString value;
};
}
}

namespace InstanceTraits
{
namespace fl_net
{
class URLRequestHeader : public fl::Object
{
public:
    static Pickable<Instances::fl_net::URLRequestHeader> MakeInstance(URLRequestHeader& t);
};

// src: PC_PDB_2019 0x1421c79a0
Pickable<Instances::fl_net::URLRequestHeader> URLRequestHeader::MakeInstance(URLRequestHeader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_net::URLRequestHeader>(
        storage ? new (storage) Instances::fl_net::URLRequestHeader(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_MakeInstance

// @f4 0x1421c7a50  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.h:133
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_URLVariables_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_net_URLVariables_vftable;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_MakeInstance

// @f4 0x1421c7ac0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:251
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_NetConnection_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_net_NetConnection_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_NetConnection_MakeObject

// @f4 0x1421c7ba0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1212
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_MakeObject {
// src: PC_PDB_2019 0x1421c7ba0
// Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

struct Value
{
    void* vtable;
    char gap[0x18];
};

struct Traits
{
    void* vtable;
    char gap[0xc8];
};

namespace InstanceTraits {

struct Traits : Scaleform::GFx::AS3::Traits
{
    void* Ns;
};

} // namespace InstanceTraits

extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(const InstanceTraits::Traits* t);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Object(Value* v, Object* obj);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(void* obj, const InstanceTraits::Traits& t);
extern "C" char Scaleform_GFx_AS3_Instances_fl_net_Socket_vftable[];

namespace Instances {
namespace fl_events {

struct EventDispatcher
{
    void* VTable;
    char gap[0x50];
    unsigned long Flags;
    char tail[0xd8];
};

} // namespace fl_events

namespace fl_net {

struct Socket : fl_events::EventDispatcher
{
};

} // namespace fl_net
} // namespace Instances

namespace InstanceTraits {
namespace fl_net {

struct Socket
{
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};

void Socket::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::fl_net::Socket* obj = (Instances::fl_net::Socket*)Scaleform_GFx_AS3_Traits_Alloc(&t);
    Instances::fl_net::Socket* p = obj;
    if (p) {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(obj, t);
        p->VTable = Scaleform_GFx_AS3_Instances_fl_net_Socket_vftable;
        union { unsigned long u; struct { unsigned long bits : 32; } b; } f;
        f.b.bits = p->Flags;
        f.b.bits = f.b.bits & ~0x1Cu;
        f.b.bits = f.b.bits | 3u;
        p->Flags = f.b.bits;
    } else {
        p = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(&result, (Object*)p);
}

} // namespace fl_net
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_Socket_MakeObject

// @f4 0x1421c7cb0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:379
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_net_URLRequest_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequest_MakeObject

// @f4 0x1421c7cf0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequestheader.cpp:84
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_MakeObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t));
    Object* value6;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_net_URLRequestHeader_vftable;
        Object5* first = (Object5*)((uint8_t*)result->m28->m80->m10->m208 + 0x40);
        result->m40 = first;
        ((Object6*)first)->m18++;
        Object5* second = (Object5*)((uint8_t*)result->m28->m80->m10->m208 + 0x40);
        result->m48 = second;
        ((Object6*)second)->m18++;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value6);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLRequestHeader_MakeObject

// @f4 0x1421c7d90  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:218
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_net_URLVariables_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_net_URLVariables_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_net_URLVariables_MakeObject

// @f4 0x1421c7df0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:218
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void Scaleform_GFx_AS3_ASSharedObjectLoader_PopArray(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s5();
    return;
}

// @f4 0x1421c7e00  Scaleform/kernel/sf_array.h:519
struct Range
{
    uint64_t unk00;
    uint64_t end;
};

void Scaleform_ArrayData_Resize_Object(void* self, uint64_t value);

void Scaleform_ArrayBase_PopBack_Instances(Range* range, uint64_t value)
{
    Scaleform_ArrayData_Resize_Object(range, range->end - value);
}

// @f4 0x1421c7e10  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:201
namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_PopObject {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorGH {
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    void PopBack() { Data.Resize(Data.Size - 1); }
    T& Back() { return Data.Data[Data.Size - 1]; }

    ArrayData<T, AllocatorGH<T, SID>, SizePolicy> Data;
};

namespace GFx {

    class SharedObjectVisitor {
    public:
        virtual ~SharedObjectVisitor();
        virtual void PopObject() = 0;

        int RefCount;
    };

    namespace AS3 {

        class VM;

        enum BuiltinTraitsType {
            Traits_Array = 7
        };

        class Traits {
        public:
            BuiltinTraitsType GetTraitsType() const { return TraitsType; }
            bool IsInstanceTraits() const { return (~(Flags >> 5) & 1) != 0; }

            void* vtable;
            uint64_t unk08[13];
            uint8_t Flags;
            uint8_t unk7x[7];
            BuiltinTraitsType TraitsType;
        };

        namespace Instances {
        namespace fl {
            class Object {
            public:
                const Traits& GetTraits() const { return *pTraits; }

                void* vtable;
                uint64_t unk08[4];
                Traits* pTraits;
            };
        }
        }

        class ASSharedObjectLoader : public SharedObjectVisitor {
        public:
            virtual void PopObject();

            VM* pVM;
            Instances::fl::Object* pData;
            Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
            bool bArrayIsTop;
        };

        // src: PC_PDB_2019 0x1421c7e10
        void ASSharedObjectLoader::PopObject()
        {
            ObjectStack.PopBack();
            const Traits& tr = ObjectStack.Back()->GetTraits();
            bArrayIsTop = tr.GetTraitsType() == Traits_Array && tr.IsInstanceTraits();
        }

    }  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ASSharedObjectLoader_PopObject

// @f4 0x1421c8070  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Object {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; } } } }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421c8070
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::Object*, AllocatorGH<GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl::Object* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Object

// @f4 0x1421c83d0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Object {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421c83d0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl::Object*, AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::Instances::fl::Object*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Instances::fl::Object**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl::Object*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl::Object**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl::Object*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Object

// @f4 0x1421c8470  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Object {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Object; } } } }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421c8470
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::Object*, AllocatorGH<GFx::AS3::Instances::fl::Object*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_Object

// @f4 0x1421c84f0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Object {
extern "C" void Scaleform_ArrayDataBase_Reserve_Object(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Object(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Object(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Object

// @f4 0x1421c85a0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_Set

// @f4 0x1421c8610  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_Set

// @f4 0x1421c8680  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Set_fl_net {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_fl_net

// @f4 0x1421c8850  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:468
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_SetNameAndLocalPath {
extern const uint16_t Scaleform_UnicodeSpaceBits[];

namespace Scaleform {

inline int SFiswspace(wchar_t ch)
{
    unsigned page = Scaleform_UnicodeSpaceBits[ch >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    unsigned bits = Scaleform_UnicodeSpaceBits[page + ((ch >> 4) & 15)];
    return (bits & (1u << (ch & 15))) != 0;
}

class String {
    uintptr_t heapTypeBits;
public:
    void operator=(const char*);
};

template<class T> class AutoPtr {
    T* object;
    bool ownsObject;
};

namespace GFx {
struct ASStringNode { const char* pData; };
class ASConstString {
public:
    ASStringNode* pNode;
    unsigned long GetFirstCharAt(size_t index, const char** pstr) const;
    unsigned long GetNextChar(const char** pstr) const;
};
class ASString : public ASConstString {};

namespace AS3 {
class VM;
class Traits;
template<class T> class SPtr { T* pObject; };
template<int Stat> class RefCountBaseGC {
protected:
    virtual ~RefCountBaseGC();
    uintptr_t collectorAndFlags;
    RefCountBaseGC* next;
    RefCountBaseGC* prev;
    unsigned refCount;
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    SPtr<Traits> pTraits;
    class UserDataHolder;
    void* DynAttrs; // Hash table storage.
    UserDataHolder* pUserDataHolder;
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    VM* vm;
    struct EventDispatcherImpl;
    AutoPtr<EventDispatcherImpl> impl;
};
}
namespace fl_net {

class SharedObject : public fl_events::EventDispatcher {
    SPtr<fl::Object> DataObj;
    String Name;
    String LocalPath;
public:
    bool SetNameAndLocalPath(const ASString& name, const ASString& localPath);
};

// src: PC_PDB_2019 0x1421c8850
bool SharedObject::SetNameAndLocalPath(const ASString& name, const ASString& localPath)
{
    const char* pstr;
    for (unsigned long ch = name.GetFirstCharAt(0, &pstr); ch; ch = name.GetNextChar(&pstr)) {
        switch (ch) {
        case '"': case '#': case '%': case '&': case '\'':
        case ',': case ':': case ';': case '<': case '>':
        case '?': case '\\': case '~':
            return false;
        }
        if (SFiswspace(static_cast<wchar_t>(ch)))
            return false;
    }
    Name = name.pNode->pData;
    LocalPath = localPath.pNode->pData;
    return true;
}

} // namespace fl_net
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_SetNameAndLocalPath

// @f4 0x1421c89a0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_SharedObject {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_SharedObject(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_SharedObject

// @f4 0x1421c8a20  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:193
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetTextString {
struct RefObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct StringManager {
    uint8_t unk00[0x208];
    void* pStringManager;
};

struct VM {
    uint8_t unk00[0x10];
    StringManager* StringManagerRef;
};

struct Traits {
    uint8_t unk00[0x80];
    VM* unk80;
};

struct URLLoader {
    uint8_t unk00[0x28];
    Traits* unk28;
    uint8_t unk30[0x30];
    void* unk60;
    void SetTextString(void* tag);
};

struct Value {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

RefObject* Scaleform_GFx_ASStringManager_CreateStringNode_char(void* source, void* tag);
void* Scaleform_GFx_AS3_Value_ctor_ASString(Value* variant, RefObject** objectSlot);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void** target, void* value);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* variant);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject* object);

inline void Value::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

void URLLoader::SetTextString(void* pdata)
{
    void* chainValue = unk28->unk80->StringManagerRef->pStringManager;
    RefObject* object = Scaleform_GFx_ASStringManager_CreateStringNode_char(chainValue, pdata);

    RefObject* dataStr = object;
    ++object->refCount;

    Value variant;
    void* value = Scaleform_GFx_AS3_Value_ctor_ASString(&variant, &dataStr);
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&unk60, value);
    variant.Release();

    RefObject* finalObject = dataStr;
    if (--finalObject->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(finalObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_SetTextString

// @f4 0x1421c8c30  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:1043
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ThrowEOFError {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    bool IsUndefined() const { return kind == 0; }
    bool IsNull() const { return (kind - 12 <= 3 || kind == 10) && pObject == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    void Assign(const Value& other) throw();

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

class VMAppDomain;
namespace Instances { namespace fl_utils { class ByteArray; } }

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the members used here)
class VM
{
public:
    bool IsException() const { return HandleException; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    void Throw(const Value& v) { HandleException = true; ExceptionObj.Assign(v); }

private:
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* gname, VMAppDomain& domain, Value& result, unsigned int argc, const Value* argv, bool extCall) throw();

public:

    char unk000[0xa8];
    bool HandleException;           // a8
    Value ExceptionObj;             // b0
    char unk0d0[0x1a0 - 0xd0];
    VMAppDomain* CurrentDomain;     // 1a0
};

// src: Scaleform SDK (Traits: the VM it belongs to)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk000[0x80];
    VM* pVM;                // 80
};

namespace Instances {

namespace fl {
// src: Scaleform SDK (Instances::fl::Object, reduced to its traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk000[0x28];
    Traits* pTraits;        // 28
};
}

namespace fl_utils {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_utils::ByteArray)
class ByteArray : public fl::Object
{
protected:
    void ThrowEOFError();
};

// src: PC_PDB_2019 0x1421c8c30
void ByteArray::ThrowEOFError()
{
    Value v;
    VM& vm = GetVM();

    vm.Construct("flash.errors.EOFError", vm.GetCurrentAppDomain(), v, 0, 0, true);
    if (!vm.IsException() && !v.IsNullOrUndefined())
        GetVM().Throw(v);
}

}}   // Instances::fl_utils

}}}   // Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_ThrowEOFError

// @f4 0x1421c9540  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:61
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_addEventListener {
namespace Scaleform { namespace GFx { class ASString; namespace AS3 {
class Value;
namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    void addEventListener(const Value&, const ASString&, const Value&, bool, long, bool);
};
}}
}}}

void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_addEventListener(Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher* self, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& type, const Scaleform::GFx::AS3::Value& listener, bool useCapture, long priority, bool useWeakReference)
{
    self->addEventListener(result, type, listener, useCapture, priority, useWeakReference);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_addEventListener

// @f4 0x1421c9560  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:167
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_addHeader {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void addHeader(const Value& result, const ASString&, bool, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::addHeader() is not implemented"
void NetConnection::addHeader(const Value&, const ASString&, bool, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::addHeader() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_addHeader

// @f4 0x1421c9590  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:100
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void authenticateGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::authenticateGet() is not implemented"
void URLRequest::authenticateGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::authenticateGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateGet

// @f4 0x1421c95c0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:107
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void authenticateSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::authenticateSet() is not implemented"
void URLRequest::authenticateSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::authenticateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateSet

// @f4 0x1421c95f0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:141
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesAvailableGet()
{
}

// @f4 0x1421c9600  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:151
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesPendingGet()
{
}

// @f4 0x1421c9610  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:114
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void cacheResponseGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::cacheResponseGet() is not implemented"
void URLRequest::cacheResponseGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::cacheResponseGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseGet

// @f4 0x1421c9640  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:121
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void cacheResponseSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::cacheResponseSet() is not implemented"
void URLRequest::cacheResponseSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::cacheResponseSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseSet

// @f4 0x1421c9670  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:174
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_call {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void call(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::call() is not implemented"
void NetConnection::call(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::call() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_call

// @f4 0x1421c96a0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:386
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clear {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void clear(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clear() is not implemented"
void SharedObject::clear(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clear() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clear

// @f4 0x1421c96d0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:90
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_net {

class NetConnection
{
public:
    void clientGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::clientGet() is not implemented"
void NetConnection::clientGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::clientGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientGet

// @f4 0x1421c9700  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:331
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_net {

class SharedObject
{
public:
    void clientGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clientGet() is not implemented"
void SharedObject::clientGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clientGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientGet

// @f4 0x1421c9730  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void clientSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::clientSet() is not implemented"
void NetConnection::clientSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::clientSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientSet

// @f4 0x1421c9760  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:338
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void clientSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clientSet() is not implemented"
void SharedObject::clientSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clientSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientSet

// @f4 0x1421c9790  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_close {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::close() is not implemented"
void NetConnection::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_close

// @f4 0x1421c97c0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:393
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_close {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::close() is not implemented"
void SharedObject::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_close

// @f4 0x1421c97f0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:268
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_close()
{
}

// @f4 0x1421c9800  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:68
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_close {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLLoader
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLLoader::close() is not implemented"
void URLLoader::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLLoader::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLLoader_close

// @f4 0x1421c9830  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:188
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connect {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void connect(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connect() is not implemented"
void NetConnection::connect(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connect() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connect

// @f4 0x1421c9860  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:400
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_connect {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net { class NetConnection; }
namespace fl_net {

class SharedObject
{
public:
    void connect(const Value& result, fl_net::NetConnection*, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::connect() is not implemented"
void SharedObject::connect(const Value&, fl_net::NetConnection*, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::connect() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_connect

// @f4 0x1421c98a0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:282
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_connect()
{
}

// @f4 0x1421c98b0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:104
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void connectedGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connectedGet() is not implemented"
void NetConnection::connectedGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connectedGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedGet

// @f4 0x1421c98e0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:161
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_connectedGet()
{
}

// @f4 0x1421c98f0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:111
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedProxyTypeGet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void connectedProxyTypeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connectedProxyTypeGet() is not implemented"
void NetConnection::connectedProxyTypeGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connectedProxyTypeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedProxyTypeGet

// @f4 0x1421c9920  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeGet {

struct URLRequest
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    ASStringNode* Url;
    void contentTypeGet(ASStringNode** slot);
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

void URLRequest::contentTypeGet(ASStringNode** result)
{
    ASStringNode* incoming = Url;
    ++incoming->RefCount;

    ASStringNode* previous = *result;
    if (--previous->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeGet

// @f4 0x1421c9960  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:134
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeSet {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {
struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};
}}

namespace Scaleform { namespace GFx {
struct ASString
{
    ASStringNode* node;
};
}}

namespace Scaleform { namespace GFx { namespace AS3 {
struct Value
{
};
}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
struct URLRequest
{
    uint8_t unknown000[0x70];
    Scaleform::GFx::ASStringNode* stringNode;
};
}}}}}

void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeSet(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* node = value.node;
    ++node->refCount;
    Scaleform::GFx::ASStringNode* previous = object->stringNode;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->stringNode = node;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeSet

// @f4 0x1421c9990  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:345
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dataGet {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct SharedObject
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object* ptr;
    void dataGet(Object** target);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

void SharedObject::dataGet(Object** result)
{
    Object* const* slot = &ptr;
    if (slot == result)
        return;

    Object* old = ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    Object* incoming = *result;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *result = (Object*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(incoming);
        }
    }

    *result = ptr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dataGet

// @f4 0x1421c9a10  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:141
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataGet {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void dataGet(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    Value data;
};

// src: STRING "data" (property getter of the ActionScript class flash.net.URLRequest)
void URLRequest::dataGet(Value& result)
{
    result.Assign(data);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataGet

// @f4 0x1421c9a20  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:147
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataSet {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void dataSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    Value data;
};

// src: STRING "data" (property setter of the ActionScript class flash.net.URLRequest)
void URLRequest::dataSet(const Value&, const Value& value)
{
    data.Assign(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataSet

// @f4 0x1421c9f40  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_defaultObjectEncodingSet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void defaultObjectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::defaultObjectEncodingSet() is not implemented"
void NetConnection::defaultObjectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::defaultObjectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_defaultObjectEncodingSet

// @f4 0x1421c9f70  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:351
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_defaultObjectEncodingSet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void defaultObjectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::defaultObjectEncodingSet() is not implemented"
void SharedObject::defaultObjectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::defaultObjectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_defaultObjectEncodingSet

// @f4 0x1421c9fa0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:154
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestGet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void digestGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::digestGet() is not implemented"
void URLRequest::digestGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::digestGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestGet

// @f4 0x1421c9fd0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:161
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestSet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void digestSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::digestSet() is not implemented"
void URLRequest::digestSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::digestSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestSet

// @f4 0x1421ca000  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:171
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_endianGet()
{
}

// @f4 0x1421ca010  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_endianSet {
struct LocalRefCounted;

struct Traits {
    uint8_t unk00[0x80];
    void* worker;
};

struct Socket {
    uint8_t unk00[0x28];
    Traits* subObject;
    uint8_t unk30[0x28];
    uint32_t flags;
    void endianSet(void* unused, const char*** nameHolder);
};


struct Error {
    uint64_t unk00;
    ASStringNode* Message;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(Error* local, uint32_t id, void* worker);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* worker, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Socket::endianSet(void* unused, const char*** value)
{
    const char* name = **value;

    if (strcmp(name, "bigEndian") == 0) {
        flags &= ~0x18u;
    } else if (strcmp(name, "littleEndian") == 0) {
        flags &= ~0x10u;
        flags |= 8u;
    } else {
        void* worker = subObject->worker;
        Error local;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&local, 0x5e4, worker);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(worker, result);
        ASStringNode* ref = local.Message;
        if (--ref->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)ref);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_endianSet

// @f4 0x1421ca210  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:296
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_net_Socket_flush() {
}

// @f4 0x1421ca220  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:168
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsGet {
struct URLRequest;
struct Traits;
struct VM;
struct FlashUI;

struct URLRequest
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
    void followRedirectsGet();
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80; // +0x80
};

struct VM
{
    uint8_t pad0[0x20];
    FlashUI* m20; // +0x20
};

struct FlashUI
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void URLRequest::followRedirectsGet()
{
    m28->m80->m20->vf1(2, "The method URLRequest::followRedirectsGet() is not implemented\012");
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsGet

// @f4 0x1421ca250  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsSet {
struct URLRequest;
struct Object2;
struct Object3;
struct FlashUI;

struct URLRequest
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void followRedirectsSet();
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x20];
    FlashUI* m20; // +0x20
};

struct FlashUI
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void URLRequest::followRedirectsSet()
{
    m28->m80->m20->vf1(2, "The method URLRequest::followRedirectsSet() is not implemented\012");
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsSet

// @f4 0x1421ca280  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:358
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_fpsSet {
struct SharedObject;
struct Object2;
struct Object3;
struct FlashUI;

struct SharedObject
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void fpsSet();
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x20];
    FlashUI* m20; // +0x20
};

struct FlashUI
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void SharedObject::fpsSet()
{
    m28->m80->m20->vf1(2, "The method instance::SharedObject::fpsSet() is not implemented\012");
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_fpsSet

// @f4 0x1421ca710  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:798
namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getRemote {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;
template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net { class SharedObject; }
}

namespace Classes {
namespace fl_net {

class SharedObject
{
public:
    void getRemote(SPtr<Instances::fl_net::SharedObject>& result, const ASString&, const ASString&, const Value&, bool);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::SharedObject::getRemote() is not implemented"
void SharedObject::getRemote(SPtr<Instances::fl_net::SharedObject>&, const ASString&, const ASString&, const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::SharedObject::getRemote() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getRemote

// @f4 0x1421ca870  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:200
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_localAddressGet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class Socket
{
public:
    void localAddressGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::localAddressGet() is not implemented"
void Socket::localAddressGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::localAddressGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_localAddressGet

// @f4 0x1421ca8a0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:207
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_localPortGet()
{
}

// @f4 0x1421ca8b0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:182
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void manageCookiesGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::manageCookiesGet() is not implemented"
void URLRequest::manageCookiesGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::manageCookiesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesGet

// @f4 0x1421ca8e0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:189
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void manageCookiesSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::manageCookiesSet() is not implemented"
void URLRequest::manageCookiesSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::manageCookiesSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesSet

// @f4 0x1421ca980  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:196
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodGet_ASString {

struct URLRequest
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    ASStringNode* target;
    void methodGet(ASStringNode** slot);
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

void URLRequest::methodGet(ASStringNode** result)
{
    ASStringNode* incoming = target;
    ++incoming->RefCount;

    ASStringNode* previous = *result;
    if (--previous->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodGet_ASString

// @f4 0x1421ca9c0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:202
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodSet {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* node;
};

namespace AS3 {

class Value
{
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    uint8_t unknown000[0x68];
    ASStringNode* node;
};

}
}
}
}
}

void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodSet(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* replacement = value.node;
    ++replacement->refCount;
    Scaleform::GFx::ASStringNode* previous = object->node;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->node = replacement;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodSet

// @f4 0x1421ca9f0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void objectEncodingGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::objectEncodingGet() is not implemented"
void NetConnection::objectEncodingGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::objectEncodingGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingGet

// @f4 0x1421caa20  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:365
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void objectEncodingGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::objectEncodingGet() is not implemented"
void SharedObject::objectEncodingGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::objectEncodingGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingGet

// @f4 0x1421caa50  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:217
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingGet {
    struct Socket { unsigned char unknown[0x58]; int value : 3;
    void objectEncodingGet(int* result) const;
};

void Socket::objectEncodingGet(int* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingGet

// @f4 0x1421caa60  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:132
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingSet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void objectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::objectEncodingSet() is not implemented"
void NetConnection::objectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::objectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingSet

// @f4 0x1421caa90  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:372
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingSet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void objectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::objectEncodingSet() is not implemented"
void SharedObject::objectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::objectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingSet

// @f4 0x1421caac0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:223
struct Record { unsigned char unknown[0x58]; unsigned value : 3; };

void Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingSet(Record* self, void*, unsigned long value)
{
    self->value = value;
}

// @f4 0x1421caad0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:139
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeGet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void proxyTypeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::proxyTypeGet() is not implemented"
void NetConnection::proxyTypeGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::proxyTypeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeGet

// @f4 0x1421cab00  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:146
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeSet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void proxyTypeSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::proxyTypeSet() is not implemented"
void NetConnection::proxyTypeSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::proxyTypeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeSet

// @f4 0x1421cab30  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:303
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readBoolean()
{
}

// @f4 0x1421cab40  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:324
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readByte()
{
}

// @f4 0x1421cab50  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:348
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readBytes()
{
}

// @f4 0x1421cab60  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:384
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readDouble()
{
}

// @f4 0x1421cab70  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:408
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readFloat()
{
}

// @f4 0x1421cab80  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:433
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readInt()
{
}

// @f4 0x1421cab90  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:456
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readMultiByte()
{
}

// @f4 0x1421caba0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:532
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_readObject {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class Socket
{
public:
    void readObject(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::readObject() is not implemented"
void Socket::readObject(Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::readObject() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_readObject

// @f4 0x1421cabd0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:539
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readShort()
{
}

// @f4 0x1421cabe0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:638
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTF()
{
}

// @f4 0x1421cabf0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:672
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTFBytes()
{
}

// @f4 0x1421cac00  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:564
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedByte()
{
}

// @f4 0x1421cac10  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:588
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedInt()
{
}

// @f4 0x1421cac20  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:613
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedShort()
{
}

// @f4 0x1421cac30  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:230
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_remoteAddressGet()
{
}

// @f4 0x1421cac40  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:240
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_remotePortGet {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class Socket
{
public:
    void remotePortGet(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::remotePortGet() is not implemented"
void Socket::remotePortGet(SInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::remotePortGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_Socket_remotePortGet

// @f4 0x1421cac70  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:280
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_AS3_Obj_Net_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_AS3_Obj_Net_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_AS3_Obj_Net_All

// @f4 0x1421cac90  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:209
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_SPtr {
struct Array
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint32_t RefCount;
};

struct SPtr
{
    Array* pObject;
};

struct URLRequest
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint64_t base20;
    uint64_t base28;
    uint64_t base30;
    uint64_t base38;
    uint64_t base40;
    uint64_t base48;
    uint64_t base50;
    uint64_t base58;
    uint64_t base60;
    uint64_t base68;
    uint64_t base70;
    SPtr Headers;
    void requestHeadersGet(SPtr& apArg2);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void URLRequest::requestHeadersGet(SPtr& result)
{
    SPtr* source = &Headers;
    if (source == &result)
        return;

    Array* sourceObject = source->pObject;
    if (sourceObject != 0)
        sourceObject->RefCount = (sourceObject->RefCount + 1) & 0x8fbfffff;

    Array* resultObject = result.pObject;
    if (resultObject != 0)
    {
        if (((uintptr_t)resultObject & 1) != 0)
            result.pObject = (Array*)((uintptr_t)resultObject - 1);
        else if ((resultObject->RefCount & 0x3fffff) != 0)
        {
            resultObject->RefCount = resultObject->RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(resultObject);
        }
    }

    result.pObject = source->pObject;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_SPtr

// @f4 0x1421cad10  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:215
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersSet {
extern unsigned char str_flash_net_URLRequestHeader[];
unsigned char Scaleform_GFx_AS3_VM_IsOfType(__int64, __int64, __int64, __int64);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(__int64);
__int64 Scaleform_GFx_AS3_Impl_SparseArray_At(__int64, __int64);

void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersSet(__int64 obj, __int64 result, __int64 obj2)
{
    __int64 index;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr2;
    unsigned int value5;
    if (obj2 != 0) {
        index = 0;
        if ((unsigned __int64)*(__int64*)(obj2 + 0x40) > (unsigned __int64)index) {
            do {
                ptr = *(__int64*)(obj + 0x28);
                value = index;
                value2 = *(__int64*)((char*)*(__int64*)(ptr + 0x80) + 0x1a0);
                value3 = Scaleform_GFx_AS3_Impl_SparseArray_At(obj2 + 64, value);
                value4 = *(__int64*)((char*)*(__int64*)(obj + 0x28) + 0x80);
                if (Scaleform_GFx_AS3_VM_IsOfType(value4, value3, (__int64)str_flash_net_URLRequestHeader, value2) == 0) return;
                index = index + 1;
            } while ((unsigned __int64)index < (unsigned __int64)*(__int64*)(obj2 + 0x40));
        }
    }
    if (obj2 != *(__int64*)(obj + 0x78)) {
        if (obj2 != 0) {
            *(int*)(obj2 + 0x20) = ((unsigned int)*(int*)(obj2 + 0x20) + 1) & -1883242497;
        }
        ptr2 = *(__int64*)(obj + 0x78);
        if (ptr2 != 0) {
            if (((unsigned char)ptr2 & 1) != 0) {
                *(__int64*)(obj + 0x78) = ptr2 + -1;
                goto done;
            }
            value5 = *(int*)(ptr2 + 0x20);
            if ((value5 & 4194303) != 0) {
                *(int*)(ptr2 + 0x20) = value5 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ptr2);
            }
        }
        done:
        *(__int64*)(obj + 0x78) = obj2;
    }
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersSet

// @f4 0x1421cadf0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:444
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_send {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void send(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::send() is not implemented"
void SharedObject::send(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::send() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_send

// @f4 0x1421cae20  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:451
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setDirty {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void setDirty(const Value& result, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::setDirty() is not implemented"
void SharedObject::setDirty(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::setDirty() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setDirty

// @f4 0x1421cae50  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:458
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setProperty {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void setProperty(const Value& result, const ASString&, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::setProperty() is not implemented"
void SharedObject::setProperty(const Value&, const ASString&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::setProperty() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setProperty

// @f4 0x1421cae80  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_fl_Object {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void TotalSize() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void ShouldTrySmallBlockPools() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Object {};
}}}}

typedef GFx::AS3::Instances::fl::Object* ObjPtr;
typedef HashNode<ObjPtr, ObjPtr, IdentityHash<ObjPtr> > ValT;
typedef HashsetNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<ObjPtr, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421cae80
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_fl_Object

// @f4 0x1421cb140  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:379
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_sizeGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void sizeGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::sizeGet() is not implemented"
void SharedObject::sizeGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::sizeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_SharedObject_sizeGet

// @f4 0x1421cb170  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:247
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutGet()
{
}

// @f4 0x1421cb180  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:257
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutSet()
{
}

// @f4 0x1421cb440  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:153
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_uriGet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void uriGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::uriGet() is not implemented"
void NetConnection::uriGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::uriGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_uriGet

// @f4 0x1421cb470  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:238
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_ASString {
struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct URLRequest
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode* target;
    void urlGet(ASStringNode** slot);
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

void URLRequest::urlGet(ASStringNode** result)
{
    ASStringNode* incoming = target;
    ++incoming->refCount;

    ASStringNode* previous = *result;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_ASString

// @f4 0x1421cb4b0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:244
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlSet {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx { namespace AS3
{
    class Value;
} } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class Object
    {
    public:
        virtual ~Object();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };

    class URLRequest : public Object
    {
    public:
        void urlSet(Value const& result, ASString const& value);

        ASString Url;
    };

    // src: PC_PDB_2019 0x1421cb4b0
    void URLRequest::urlSet(Value const& result, ASString const& value)
    {
        Url = value;
    }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlSet

// @f4 0x1421cb4e0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:251
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void useCacheGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::useCacheGet() is not implemented"
void URLRequest::useCacheGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::useCacheGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheGet

// @f4 0x1421cb510  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:258
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void useCacheSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::useCacheSet() is not implemented"
void URLRequest::useCacheSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::useCacheSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheSet

// @f4 0x1421cb540  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:265
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentGet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void userAgentGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::userAgentGet() is not implemented"
void URLRequest::userAgentGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::userAgentGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentGet

// @f4 0x1421cb570  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:272
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentSet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void userAgentSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::userAgentSet() is not implemented"
void URLRequest::userAgentSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::userAgentSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentSet

// @f4 0x1421cb5a0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:160
namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_usingTLSGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void usingTLSGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::usingTLSGet() is not implemented"
void NetConnection::usingTLSGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::usingTLSGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_net_NetConnection_usingTLSGet
