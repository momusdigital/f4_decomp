// Functions of Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "shared/CheckResult.h"
#include "shared/Subject.h"
#include "shared/ThunkInfo.h"

// @f4 0x1423bd350  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_18_Vector3D {
extern double Scaleform_GFx_NumberUtil_NaN();
struct Value;
struct LocalVM;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Value* val, CheckResult* cr, double& out);
extern void Scaleform_GFx_AS3_Impl_CoerceInternal(LocalVM* vm, const void* ti, Value* dst, const Value* src);
extern uint8_t Scaleform_GFx_AS3_fl_geom_Vector3DTI[];
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);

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
    __forceinline LocalVU() {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    LocalVU value;
    __forceinline Value() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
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

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Target : BaseA, BaseB {};

typedef void (Target::*MethodPtr)(Value&, double, void*, void*);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc3_Method_18_Vector3D;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    double a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    void* a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, void* d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            Value tmp;
            Scaleform_GFx_AS3_Impl_CoerceInternal(&v, Scaleform_GFx_AS3_fl_geom_Vector3DTI, &tmp, &argv[1]);
            a2 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    void* a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, void* d2, void* d3)
        : UnboxArgV2(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            Value tmp;
            Scaleform_GFx_AS3_Impl_CoerceInternal(&v, Scaleform_GFx_AS3_fl_geom_Vector3DTI, &tmp, &argv[2]);
            a3 = tmp.value.vptr.p1;
        }
    }
};

struct ThunkInfo {};

struct ThunkFunc3 {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423bd350
void ThunkFunc3::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Target* obj = (Target*)_this.value.vptr.p1;
    UnboxArgV3 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), 0, 0);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_18_Vector3D)(*args.result, args.a1, args.a2, args.a3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_18_Vector3D

// @f4 0x1423bd770  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_12 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_12_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_12)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_12(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_12_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_12

// @f4 0x1423bdbc0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_13 {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_13)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_13_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_13(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_13(Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_13_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_13

// @f4 0x1423bdd00  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Matrix3D_21 {
namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t RefCount;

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
    ASStringNode* CreateConstStringNode(const char* pstr, uint64_t length, unsigned long hashFlags);
};

class ASString
{
public:
    ASString(ASStringNode* pnode) : pNode(pnode)
    {
        if (++pNode->RefCount == 0)
            pNode->ReleaseNode();
    }

    ~ASString()
    {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3
{

namespace Instances
{
namespace fl_vec
{
class Vector_object;
}
namespace fl_geom
{
struct Matrix3DBase1 { uint64_t b1; };
struct Matrix3DBase2 { uint64_t b2; };
class Matrix3D : public Matrix3DBase1, public Matrix3DBase2 {};
}
}

class Value
{
public:
    struct VU
    {
        union
        {
            bool VBool;
            void* VObj;
        };
        uint64_t VHi;
    };

    void SetBool(bool b)
    {
        Flags = (Flags & 0xffffffe1u) | 1u;
        VU v;
        v.VBool = b;
        value = v;
    }

    uint32_t Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;
};

class StringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, uint64_t length)
    {
        ASStringManager* pMgr = pASStringManager;
        return pMgr->CreateConstStringNode(pstr, length, 0);
    }

    uint8_t pad000[0x208];
    ASStringManager* pASStringManager;
};

class VM
{
public:
    StringManager& GetStringManager() { return StringManagerRef; }

    uint64_t unk00;
    uint64_t unk08;
    StringManager& StringManagerRef;
    uint8_t pad18[0x90];
    bool HandleException;
};

struct ThunkInfo
{
    uint64_t data[6];
};

template <class A1, class A2>
struct DefArgs2
{
    DefArgs2(A1 a1, ASStringNode* a2) : Arg1(a1)
    {
        Arg2 = a2;
        if (++a2->RefCount == 0)
            a2->ReleaseNode();
    }

    A1 Arg1;
    ASStringNode* Arg2;
};

template <class R>
class UnboxArgVBase
{
public:
    ~UnboxArgVBase()
    {
        if (!vm.HandleException)
            result.SetBool(ret);
    }

    VM& vm;
    Value& result;
    R ret;
};

template <class R, class A1, class A2>
class UnboxArgV2 : public UnboxArgVBase<R>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<A1, A2>& defs);

    A1 a1;
    ASString a2;
};

typedef void (Instances::fl_geom::Matrix3D::*Matrix3DMethod)(bool&, Instances::fl_vec::Vector_object*, const ASString&);

}
}
}

extern Scaleform::GFx::AS3::Matrix3DMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Matrix3D_21;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T, int Id, class R, class A1, class A2>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423bdd00
template <>
void ThunkFunc2<Instances::fl_geom::Matrix3D, 21, bool, Instances::fl_vec::Vector_object*, const ASString&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    void* self = obj.value.VObj;
    struct Guard { ASStringNode* p; ~Guard() { p->Release(); } } guard = {
        vm.GetStringManager().CreateConstStringNode("eulerAngles", 11)
    };
    UnboxArgV2<bool, Instances::fl_vec::Vector_object*, const ASString&> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_vec::Vector_object*, const ASString&>(0, guard.p));
    if (!vm.HandleException)
    {
        (static_cast<Instances::fl_geom::Matrix3D*>(self)->*Scaleform_GFx_AS3_ThunkFunc2_Method_Matrix3D_21)(args.ret, args.a1, args.a2);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Matrix3D_21

// @f4 0x1423bde20  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_14 {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
// Scaleform::GFx::NumberUtil::NaN  // src: modding community (Buffout 4 PDB)
double Scaleform_GFx_NumberUtil_NaN();
}

namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Vector3D;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(NumberUtil::Scaleform_GFx_NumberUtil_NaN()) {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetNumber(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_Vector3DTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Vector3D argument: argv[0] coerced to a Vector3D when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Vector3D*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Vector3DTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Vector3D*>(value.GetObject());
        }
    }

    Instances::fl_geom::Vector3D* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Vector3D::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_14)(double& result, Instances::fl_geom::Vector3D* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Vector3D, 14, double, Instances::fl_geom::Vector3D*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Vector3D* object = static_cast<Instances::fl_geom::Vector3D*>(obj.GetObject());
    UnboxArgV1<double, Instances::fl_geom::Vector3D*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_14)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_14

// @f4 0x1423bdfc0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_22 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_22_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_22)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_22(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_22_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_22

// @f4 0x1423be100  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector3D_15 {
// Scaleform GFx AS3 method thunk: converts the arguments to the native method's parameter types, stopping at
// the first exception, and unless one was raised calls the native method, which writes the result value itself.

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

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(long v) { VInt = v; }
        explicit VU(unsigned long v) { VUInt = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetBool(bool v) { SetKind(kBoolean); value2 = VU(v); }
    void SetInt32(long v) { SetKind(kInt); value2 = VU(v); }
    void SetUInt32(unsigned long v) { SetKind(kUInt); value2 = VU(v); }
    void SetNumber(double v) { SetKind(kNumber); value2 = VU(v); }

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
    void* GetObject() const { return value2.VObj; }

    bool Convert2Boolean() const;
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2Number(double& result) const;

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
    VU value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// The type information of an AS3 class, for coercing values to it.
template <class T>
struct ClassTypeInfo;

inline void Coerce(VM& vm, const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(VM& vm, const Value& v, unsigned long& result) { v.Convert2UInt32(result); }
inline void Coerce(VM& vm, const Value& v, double& result) { v.Convert2Number(result); }
inline void Coerce(VM& vm, const Value& v, bool& result) { result = v.Convert2Boolean(); }

template <class T>
inline void Coerce(VM& vm, const Value& v, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ClassTypeInfo<T>::Get(), coerced, v);
    result = static_cast<T*>(coerced.GetObject());
}

template <class T>
inline T DefaultArg() { return T(); }

// Converted arguments of a native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

template <class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<A0>
{
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV1<A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<A0, A1>
{
    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV2<A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

template <class A0, class A1, class A2, class A3>
struct UnboxArgV4 : UnboxArgV3<A0, A1, A2>
{
    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV3<A0, A1, A2>(vm, result, argc, argv), a3(DefaultArg<A3>())
    {
        if (!vm.IsException() && argc > 3)
            Coerce(vm, argv[3], a3);
    }

    A3 a3;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

double Scaleform_GFx_NumberUtil_NaN();

inline void ReturnValue(Value& result, bool v) { result.SetBool(v); }
inline void ReturnValue(Value& result, long v) { result.SetInt32(v); }
inline void ReturnValue(Value& result, unsigned long v) { result.SetUInt32(v); }
inline void ReturnValue(Value& result, double v) { result.SetNumber(v); }

template <class R>
inline R DefaultResult() { return R(); }
template <>
inline double DefaultResult<double>() { return Scaleform_GFx_NumberUtil_NaN(); }

// Holds a native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class R>
struct UnboxArgR0
{
    UnboxArgR0(VM& vm, Value& result) : _vm(vm), Result(result), r(DefaultResult<R>()) {}
    ~UnboxArgR0()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    R r;
};

template <class R, class A0>
struct UnboxArgR1 : UnboxArgR0<R>
{
    UnboxArgR1(VM& vm, Value& result, unsigned argc, const Value* argv) : UnboxArgR0<R>(vm, result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgR2 : UnboxArgR1<R, A0>
{
    UnboxArgR2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR1<R, A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgR3 : UnboxArgR2<R, A0, A1>
{
    UnboxArgR3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR2<R, A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

namespace Instances { namespace fl_geom {
class Vector3D : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_geom_Vector3DTI;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_geom::Vector3D>
{
    static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_geom_Vector3DTI; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_geom::Vector3D::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector3D_15)(bool& result, Instances::fl_geom::Vector3D* a0, bool a1);

// src: PC_PDB_2019 0x1423be100
template <>
void ThunkFunc2<Instances::fl_geom::Vector3D, 15, bool, Instances::fl_geom::Vector3D*, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_geom::Vector3D* obj = static_cast<Instances::fl_geom::Vector3D*>(_this.GetObject());
    UnboxArgR2<bool, Instances::fl_geom::Vector3D*, bool> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector3D_15)(args.r, args.a0, args.a1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector3D_15

// @f4 0x1423be220  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_9_Point {
struct Value {
    char field_00[0x10];
    int64_t value_VNumber;
};

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_9_Point)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_9_Point_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_9_Point(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->value_VNumber;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_9_Point(Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_9_Point_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_9_Point

// @f4 0x1423be350  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_16 {
struct Value {
    char field_00[0x10];
    int64_t value_VNumber;
};

extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_16)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_16_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_16(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->value_VNumber;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_16(Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_16_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_16

// @f4 0x1423be490  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Vector3D_17 {
extern double Scaleform_GFx_NumberUtil_NaN();
struct Value;
struct LocalVM;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Value* val, CheckResult* cr, double& out);
extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* val);
extern void Scaleform_GFx_AS3_Impl_CoerceInternal(LocalVM* vm, const void* ti, Value* dst, const Value* src);
extern uint8_t Scaleform_GFx_AS3_fl_geom_Vector3DTI[];
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);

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
__forceinline VU(bool v) : vbool(v) {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU value;
    __forceinline Value() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
    __forceinline void AssignUnsafe(bool v) {
        flags = (flags & ~0x1Fu) | 1u;
        value = VU(v);
    }
};

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Vector3D : BaseA, BaseB {};

typedef void (Vector3D::*MethodPtr)(bool&, void*, double, bool);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc3_Method_Vector3D_17;

struct UnboxBase {
    LocalVM* vm; Value* result; bool r;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res), r(false) {}
    __forceinline ~UnboxBase() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1 : UnboxBase {
    void* a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, void* d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            Value tmp;
            Scaleform_GFx_AS3_Impl_CoerceInternal(&v, Scaleform_GFx_AS3_fl_geom_Vector3DTI, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    double a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, void* d1, double d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    bool a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, void* d1, double d2, bool d3)
        : UnboxArgV2(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            a3 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423be490
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Vector3D* obj = (Vector3D*)_this.value.vptr.p1;
    UnboxArgV3 args(vm, result, argc, argv, 0, Scaleform_GFx_NumberUtil_NaN(), false);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_Vector3D_17)(args.r, args.a1, args.a2, args.a3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Vector3D_17

// @f4 0x1423be7c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_13_Point {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_13_Point)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_13_Point_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_13_Point(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_13_Point(Scaleform_GFx_AS3_ThunkFunc1_Method_13_Point_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_13_Point

// @f4 0x1423be870  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Point_0 {
// src: PC_PDB_2019 0x1423be870
// Scaleform AS3 thunk for Point class method 0 (two Point arguments, returning a Number): unboxes both arguments
// (null when missing); unless the VM is handling an exception the method is called through the thunk's
// member-function pointer and, again unless it is, the number is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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

namespace Classes
{
namespace fl_geom
{
class __multiple_inheritance Point;
}
}
namespace Instances
{
namespace fl_geom
{
class Point;
}
}

typedef void (Classes::fl_geom::Point::*PointMethod)(double& result, Instances::fl_geom::Point* a0,
                                                               Instances::fl_geom::Point* a1);
extern PointMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Point_0;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, Value* argv, const DefArgs2<A0, A1>& da);

    A0 a0;
    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_geom::Point, 0, double, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Point* self = reinterpret_cast<Classes::fl_geom::Point*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Point*, Instances::fl_geom::Point*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Point*, Instances::fl_geom::Point*>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Point_0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Point_0

// @f4 0x1423bea00  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Point {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double POSITIVE_INFINITY();
}

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

template <int Stat>
class RefCountBaseGC {
private:
    void ReleaseInternal() const;

public:
    uint64_t qHeader[4];
    mutable uint32_t RefCount;
    uint32_t Reserved;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffu;
    }
    void Release() const {
        if ((reinterpret_cast<uintptr_t>(this) & 1u) == 0u) {
            uint32_t c = RefCount;
            if ((c & 0x3fffffu) != 0u) {
                RefCount = c - 1u;
                ReleaseInternal();
            }
        }
    }
};

class Object : public RefCountBaseGC<328> {};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    void* pObj;
    uint64_t qExtra;

    CheckResult Convert2Number(double& result) const;
    void AssignUnsafe(Object* v);

    template <class T>
    void AssignUnsafeSPtr(const SPtr<T>& v) {
        SPtr<T> tmp(v);
        AssignUnsafe(tmp.pObject);
    }
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_geom {
    class Point : public Object {};
}
}

namespace Classes {
namespace fl_geom {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class Point : public BaseA, public BaseB {};
}
}

typedef void (Classes::fl_geom::Point::*PtMethod)(
    SPtr<Instances::fl_geom::Point>&,
    Instances::fl_geom::Point*,
    Instances::fl_geom::Point*,
    double);

extern "C" {
    extern PtMethod Scaleform_GFx_AS3_ThunkFunc3_Method_Point;
}

template <class A1, class A2>
struct DefArgs2 {
    A1 a1;
    A2 a2;

    DefArgs2() : a1(0), a2(0) {}
};

template <class A1, class A2, class A3>
struct DefArgs3 : public DefArgs2<A1, A2> {
    A3 a3;

    DefArgs3() : DefArgs2<A1, A2>(), a3(NumberUtil::POSITIVE_INFINITY()) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    R res;

    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafeSPtr(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    A1 a1;
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    A2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<A1, A2>& def);
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    double a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs3<A1, A2, A3>& def, double def3)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv, def), a3(def3) {
        if (!v.IsException() && argc > 2) {
            argv[2].Convert2Number(a3);
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423bea00
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    DefArgs3<A1, A2, A3> def_ags;
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv, def_ags, def_ags.a3);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc3_Method_Point)(args.res, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<
    Classes::fl_geom::Point,
    1,
    SPtr<Instances::fl_geom::Point>,
    Instances::fl_geom::Point*,
    Instances::fl_geom::Point*,
    double>::Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Point

// @f4 0x1423bec00  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Rectangle_15 {
// src: PC_PDB_2019 0x1423bec00
// Scaleform AS3 thunk for Rectangle method 15 (Number and Number arguments, returns a Boolean): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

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
namespace fl_geom
{
class __multiple_inheritance Rectangle;
}
}

typedef void (Instances::fl_geom::Rectangle::*RectangleMethod)(bool& result, double a0, double a1);
extern RectangleMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Rectangle_15;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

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
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(false) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Number(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_geom::Rectangle, 15, bool, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_geom::Rectangle* self = reinterpret_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV2<bool, double, double> args(
        vm, result, argc, argv,
        DefArgs2<double, double>(NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Rectangle_15)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Rectangle_15

// @f4 0x1423bed30  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Point_2 {
extern double Scaleform_GFx_NumberUtil_NaN();
struct RefObj;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObj* obj);
struct Value;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Value* val, CheckResult* cr, double& out);
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value* val, RefObj* obj);

struct RefObj {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr {
    RefObj* pObject;

    __forceinline SPtr(RefObj* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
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

};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU value;
    __forceinline void AssignUnsafe(const SPtr& v) {
        SPtr tmp(v);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.pObject);
    }
};

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Point : BaseA, BaseB {};

typedef void (Point::*MethodPtr)(SPtr&, double, double);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Point_2;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    SPtr r;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1 : UnboxBase {
    double a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    double a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, double d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, a2);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423bed30
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Point* obj = (Point*)_this.value.vptr.p1;
    UnboxArgV2 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Point_2)(args.r, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Point_2

// @f4 0x1423beea0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_22 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_22_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_22)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_22(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_22_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_22

// @f4 0x1423bf1b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_16_Point {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
}
}

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class Point;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetBool(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Point's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_PointTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Point argument: argv[0] coerced to a Point when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Point*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_PointTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Point*>(value.GetObject());
        }
    }

    Instances::fl_geom::Point* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*Scaleform_GFx_AS3_ThunkFunc1_Method_16_Point)(bool& result, Instances::fl_geom::Point* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 16, bool, Instances::fl_geom::Point*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Point*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_16_Point)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_16_Point

// @f4 0x1423bf400  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_18 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetBool(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_RectangleTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_RectangleTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_18)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_18)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_18

// @f4 0x1423bf750  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_ColorTransform {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_ColorTransformTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_ColorTransform)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_ColorTransform_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_ColorTransform(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_ColorTransformTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_ColorTransform(Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_ColorTransform_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_ColorTransform

// @f4 0x1423bfa10  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_21 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_21_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_21)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_21(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_21_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_21

// @f4 0x1423bfb50  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_PerspectiveProjection_Point {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_PerspectiveProjection_Point)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_PerspectiveProjection_Point_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_PerspectiveProjection_Point(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_PerspectiveProjection_Point(Scaleform_GFx_AS3_ThunkFunc1_Method_PerspectiveProjection_Point_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_PerspectiveProjection_Point

// @f4 0x1423bfcb0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_22 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423bf400); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetBool(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_RectangleTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_RectangleTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_22)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_22)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_22

// @f4 0x1423c0070  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_Matrix {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_MatrixTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_Matrix)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_Matrix_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_Matrix(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_MatrixTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_Matrix(Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_Matrix_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_Matrix

// @f4 0x1423c0260  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix_1 {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_MatrixTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_1)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_1_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_geom_Matrix(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_MatrixTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_1(Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_1_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix_1

// @f4 0x1423c0430  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_25_Point {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_25_Point)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_25_Point_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_25_Point(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_25_Point(Scaleform_GFx_AS3_ThunkFunc1_Method_25_Point_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_25_Point

// @f4 0x1423c0700  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_7_Matrix3D {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_Matrix3DTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_7_Matrix3D)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_7_Matrix3D_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_Matrix3D(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Matrix3DTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_7_Matrix3D(Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_7_Matrix3D_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_7_Matrix3D

// @f4 0x1423c0a10  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_2_Vector3D {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_2_Vector3D)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_2_Vector3D_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_Vector3D(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_2_Vector3D(Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_2_Vector3D_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_2_Vector3D

// @f4 0x1423c0e20  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_PerspectiveProjection {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_PerspectiveProjection)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_PerspectiveProjection_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_PerspectiveProjection(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_PerspectiveProjection(Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_PerspectiveProjection_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_PerspectiveProjection

// @f4 0x1423c0ed0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_28 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_28_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_28)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_28(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_28_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_28

// @f4 0x1423c1010  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix_4 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_PointTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_4)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_4(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_4_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix_4

// @f4 0x1423c1150  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_Vector_double {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_vec_Vector_doubleTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_Vector_double)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_Vector_double_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_Vector_double(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_vec_Vector_doubleTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_Vector_double(Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_Vector_double_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_Vector_double

// @f4 0x1423c12b0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector3D_0 {
// src: PC_PDB_2019 0x1423c12b0
// Scaleform AS3 thunk for Vector3D class method 0 (two Vector3D arguments, returning a Number): unboxes both arguments
// (null when missing); unless the VM is handling an exception the method is called through the thunk's
// member-function pointer and, again unless it is, the number is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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

namespace Classes
{
namespace fl_geom
{
class __multiple_inheritance Vector3D;
}
}
namespace Instances
{
namespace fl_geom
{
class Vector3D;
}
}

typedef void (Classes::fl_geom::Vector3D::*Vector3DMethod)(double& result, Instances::fl_geom::Vector3D* a0,
                                                               Instances::fl_geom::Vector3D* a1);
extern Vector3DMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Vector3D_0;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, Value* argv, const DefArgs2<A0, A1>& da);

    A0 a0;
    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_geom::Vector3D, 0, double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Vector3D* self = reinterpret_cast<Classes::fl_geom::Vector3D*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector3D_0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector3D_0

// @f4 0x1423c1390  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_5 {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_Matrix3DTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_5)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_5_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_5(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Matrix3DTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_5(Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_5_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_5

// @f4 0x1423c1440  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_11_Matrix3D {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_11_Matrix3D_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_11_Matrix3D)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_11_Matrix3D(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Transform_11_Matrix3D_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Transform_11_Matrix3D

// @f4 0x1423c1580  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector3D_1 {
// src: PC_PDB_2019 0x1423c1580
// Scaleform AS3 thunk for Vector3D class method 1 (two Vector3D arguments, returning a Number): unboxes both arguments
// (null when missing); unless the VM is handling an exception the method is called through the thunk's
// member-function pointer and, again unless it is, the number is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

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

namespace Classes
{
namespace fl_geom
{
class __multiple_inheritance Vector3D;
}
}
namespace Instances
{
namespace fl_geom
{
class Vector3D;
}
}

typedef void (Classes::fl_geom::Vector3D::*Vector3DMethod)(double& result, Instances::fl_geom::Vector3D* a0,
                                                               Instances::fl_geom::Vector3D* a1);
extern Vector3DMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Vector3D_1;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, Value* argv, const DefArgs2<A0, A1>& da);

    A0 a0;
    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_geom::Vector3D, 1, double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Vector3D* self = reinterpret_cast<Classes::fl_geom::Vector3D*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector3D_1)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector3D_1

// @f4 0x1423c1660  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_6_Vector3D {
extern double Scaleform_GFx_NumberUtil_NaN();
struct Value;
struct LocalVM;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Value* val, CheckResult* cr, double& out);
extern void Scaleform_GFx_AS3_Impl_CoerceInternal(LocalVM* vm, const void* ti, Value* dst, const Value* src);
extern uint8_t Scaleform_GFx_AS3_fl_geom_Vector3DTI[];
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);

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
    __forceinline LocalVU() {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    LocalVU value;
    __forceinline Value() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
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

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Target : BaseA, BaseB {};

typedef void (Target::*MethodPtr)(Value&, double, void*, void*);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc3_Method_6_Vector3D;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    double a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    void* a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, void* d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            Value tmp;
            Scaleform_GFx_AS3_Impl_CoerceInternal(&v, Scaleform_GFx_AS3_fl_geom_Vector3DTI, &tmp, &argv[1]);
            a2 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    void* a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, void* d2, void* d3)
        : UnboxArgV2(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            Value tmp;
            Scaleform_GFx_AS3_Impl_CoerceInternal(&v, Scaleform_GFx_AS3_fl_geom_Vector3DTI, &tmp, &argv[2]);
            a3 = tmp.value.vptr.p1;
        }
    }
};

struct ThunkInfo {};

struct ThunkFunc3 {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423c1660
void ThunkFunc3::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Target* obj = (Target*)_this.value.vptr.p1;
    UnboxArgV3 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), 0, 0);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_6_Vector3D)(*args.result, args.a1, args.a2, args.a3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_6_Vector3D

// @f4 0x1423c1e60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix_10 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_PointTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_10_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_10)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_10(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix_10_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix_10

// @f4 0x1423c2010  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_10_Vector_object {
// src: PC_PDB_2019 0x1423c2010

namespace Scaleform {
namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;          // 00
    ASStringManager* pManager;  // 08
    ASStringNode* pLower;       // 10
    uint32_t RefCount;          // 18

    void AddRef() { ++RefCount; }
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

    ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }
    ASString(const ASString& src) : pNode(src.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }

    void SetNull();
};

class ASStringManager {
public:
    uint8_t pad00[0x68];
    ASStringNode NullStringNode; // 68

    ASStringNode* CreateConstStringNode(const char* pstr, size_t len, unsigned long strFlags);

    ASString CreateConstString(const char* pstr, size_t len) {
        ASString res(CreateConstStringNode(pstr, len, 0));
        return ASString(res);
    }
};

inline void ASString::SetNull() {
    ASStringNode* pnull = &pNode->pManager->NullStringNode;
    pnull->AddRef();
    pNode->Release();
    pNode = pnull;
}

namespace AS3 {

struct ThunkInfo;

class CheckResult {
public:
    bool Result;
    explicit CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;    // 00
    uint32_t pad04;    // 04
    uint64_t pad08;    // 08
    void* VObj;        // 10

    uint32_t GetKind() const { return Flags & 0x1F; }
    bool IsNull() const {
        uint32_t k = GetKind();
        return ((k >= 0xC && k <= 0xF) || k == 0xA) && VObj == 0;
    }

    CheckResult Convert2String(ASString& result) const;
};

struct StringManagerWrapper {
    uint8_t pad00[0x208];
    ASStringManager* pStringManager; // 208
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManagerWrapper* pStringManagerRef; // 10
    uint8_t pad18[0x90];
    bool HandleException;                    // A8

    ASStringManager& GetStringManager() const {
        return *pStringManagerRef->pStringManager;
    }
    bool IsException() const { return HandleException; }
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
};

namespace Instances {
namespace fl {
class Object {
public:
    uint8_t pad00[8];
};
} // namespace fl
namespace fl_vec {
class Vector_object;
} // namespace fl_vec
namespace fl_geom {
class Matrix3DBase {
public:
    uint8_t pad00[8];
};
class Matrix3D : public fl::Object, public Matrix3DBase {
};
} // namespace fl_geom
} // namespace Instances

template <class R, class A1>
struct UnboxArgV1 {
    VM* pVm;
    Value* pResult;
    R RetVal;
    ASString Arg1;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const ASString& def1)
        : pVm(&vm), pResult(&result), RetVal(), Arg1(def1) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                Arg1.SetNull();
            } else {
                argv[0].Convert2String(Arg1);
            }
        }
    }

    ~UnboxArgV1();
};

typedef void (Instances::fl_geom::Matrix3D::*Matrix3DDecomposeMethod)(
    SPtr<Instances::fl_vec::Vector_object>&, const ASString&);

extern Matrix3DDecomposeMethod Scaleform_GFx_AS3_ThunkFunc1_Method_10_Vector_object;

template <class T, int N, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

template <>
void ThunkFunc1<
    Instances::fl_geom::Matrix3D,
    10,
    SPtr<Instances::fl_vec::Vector_object>,
    const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    Instances::fl_geom::Matrix3D* pThis = static_cast<Instances::fl_geom::Matrix3D*>(obj.VObj);
    ASString def = vm.GetStringManager().CreateConstString("eulerAngles", 11);
    UnboxArgV1<SPtr<Instances::fl_vec::Vector_object>, const ASString&> args(vm, result, argc, argv, def);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc1_Method_10_Vector_object)(args.RetVal, args.Arg1);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_10_Vector_object

// @f4 0x1423c2300  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_11_Vector3D {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_11_Vector3D_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_11_Vector3D)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_11_Vector3D(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_11_Vector3D_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_11_Vector3D

// @f4 0x1423c24b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ColorTransform_2 {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_ColorTransformTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_ColorTransform_2)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_ColorTransform_2_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_ColorTransform_2(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_ColorTransformTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_ColorTransform_2(Scaleform_GFx_AS3_ThunkFunc1_Method_ColorTransform_2_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ColorTransform_2

// @f4 0x1423c27d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Point_SPtr {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_PointTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Point_SPtr_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Point_SPtr)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Point_SPtr(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Point_SPtr_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Point_SPtr

// @f4 0x1423c2c30  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Matrix3D_14 {
// src: PC_PDB_2019 0x1423c2c30
// Scaleform AS3 thunk for Matrix3D method 14 (a Matrix3D and a Number argument, result written straight into the
// result value): coerces the first argument to a Matrix3D (null when missing), converts the second (0 when
// missing, skipped after an exception), then, unless the VM is handling an exception, calls the method through the
// thunk's member-function pointer.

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
class VM;
struct TypeInfo;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Number(double& result) const;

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
namespace fl_geom
{
class __multiple_inheritance Matrix3D;
}
}
namespace Instances
{
namespace fl_geom
{
class Matrix3D;
}
}

extern const TypeInfo Scaleform_GFx_AS3_fl_geom_Matrix3DTI;   // the Matrix3D class's type info

typedef void (Instances::fl_geom::Matrix3D::*Matrix3DMethod)(const Value& result,
                                                                             Instances::fl_geom::Matrix3D* a0,
                                                                             double a1);
extern Matrix3DMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Matrix3D_14;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
            ReadArgObject(avm, Scaleform_GFx_AS3_fl_geom_Matrix3DTI, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Number(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_geom::Matrix3D, 14, const Value, Instances::fl_geom::Matrix3D*,
                double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                                     const Value* argv)
{
    Instances::fl_geom::Matrix3D* self = reinterpret_cast<Instances::fl_geom::Matrix3D*>(obj.GetObject());
    UnboxArgV2<const Value, Instances::fl_geom::Matrix3D*, double> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_geom::Matrix3D*, double>(0, NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Matrix3D_14)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Matrix3D_14

// @f4 0x1423c2d40  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Point_3 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423bf400); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetBool(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_PointTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_PointTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*Scaleform_GFx_AS3_ThunkFunc1_Method_Point_3)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_Point_3)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Point_3

// @f4 0x1423c3420  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_17 {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_Matrix3DTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_17)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_17_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_17(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Matrix3DTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_17(Scaleform_GFx_AS3_ThunkFunc1_Method_Matrix3D_17_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Matrix3D_17

// @f4 0x1423c34d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_10 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_10_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_10)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_10(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector3D_10_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector3D_10

// @f4 0x1423c3610  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_3_Point {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_3_Point)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_3_Point_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_Point(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_3_Point(Scaleform_GFx_AS3_ThunkFunc1_Method_Rectangle_3_Point_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Rectangle_3_Point

// @f4 0x1423c37a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Point_6 {
struct Var;
struct Arr;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* name, Var* out, void* arg);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* stack, Arr* arr);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Arr* arr);
extern uint8_t Scaleform_GFx_AS3_fl_geom_PointTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Point_6_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Point_6)(void* self, Arr** out, void* arg);
}

struct VarType {
    uint32_t raw;
    uint64_t complex;
    VarType() : raw(0), complex(0) {}
};

struct Var {
    VarType type;
    void* val10;
    uint64_t val18;
    Var() {}
    ~Var() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct Arr {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr {
    Arr* ptr;
    ArrPtr() : ptr(0) {}
    ~ArrPtr() {
        Arr* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    ArrPtr(const ArrPtr& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct LocalVM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack {
    void Set(const ArrPtr& a) {
        ArrPtr tmp(a);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.ptr);
    }
};

struct Ctx {
    LocalVM* vm;
    Stack* stack;
    ArrPtr res;
    void* val;
    ~Ctx() {
        if (!vm->flag) {
            stack->Set(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod(void* self, LocalVM* vm, Handler* handler, Stack* result, uint32_t argc, void* argv) {
    uint8_t* obj = handler->obj;
    Ctx args;
    args.vm = vm;
    args.stack = result;
    args.val = 0;
    if (argc > 0) {
        Var v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &v, argv);
        args.val = v.val10;
    }
    if (!vm->flag) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Point_6(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_Point_6_at_8, &args.res.ptr, args.val);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Point_6

// @f4 0x1423c5460  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_double_Point {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
// Scaleform::GFx::NumberUtil::NaN  // src: modding community (Buffout 4 PDB)
double NaN();
}

namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Point;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Point's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_PointTI;

// A Point argument: the value coerced to a Point.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_geom::Point*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_PointTI, coerced, value);
    out = static_cast<Instances::fl_geom::Point*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(NumberUtil::NaN()) {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<double, Instances::fl_geom::Point*>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<Instances::fl_geom::Point*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_double_Point

// @f4 0x1423c5730  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_fl_geom_Vector3D {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_Vector3DTI;

// A Vector3D argument: the value coerced to a Vector3D.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_geom::Vector3D*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Vector3DTI, coerced, value);
    out = static_cast<Instances::fl_geom::Vector3D*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl_geom::Vector3D>, Instances::fl_geom::Vector3D*>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<Instances::fl_geom::Vector3D*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_fl_geom_Vector3D

// @f4 0x1423c5a20  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_double_Instances_fl_geom_AS3_Obj_Geom_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Number(double& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.Convert2Number(out);
}

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_Vector3DTI;

// A Vector3D argument: the value coerced to a Vector3D.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_geom::Vector3D*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Vector3DTI, coerced, value);
    out = static_cast<Instances::fl_geom::Vector3D*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<Value, double, Instances::fl_geom::Vector3D*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<double, Instances::fl_geom::Vector3D*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_double_Instances_fl_geom_AS3_Obj_Geom_All

// @f4 0x1423c5bc0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_geom_Vector3D {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_Vector3DTI;

// A Vector3D argument: the value coerced to a Vector3D.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_geom::Vector3D*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Vector3DTI, coerced, value);
    out = static_cast<Instances::fl_geom::Vector3D*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<Value, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_geom_Vector3D

// @f4 0x1423c5ce0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_vec_Vector_double {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_vec {
class Vector_double;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Vector_double's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_vec_Vector_doubleTI;

// A Vector_double argument: the value coerced to a Vector_double.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_vec::Vector_double*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_vec_Vector_doubleTI, coerced, value);
    out = static_cast<Instances::fl_vec::Vector_double*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<Value, Instances::fl_vec::Vector_double*, Instances::fl_vec::Vector_double*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_vec::Vector_double*, Instances::fl_vec::Vector_double*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_vec_Vector_double

// @f4 0x1423c5e00  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_double_Point {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
// Scaleform::GFx::NumberUtil::NaN  // src: modding community (Buffout 4 PDB)
double NaN();
}

namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Point;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Point's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_PointTI;

// A Point argument: the value coerced to a Point.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_geom::Point*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_PointTI, coerced, value);
    out = static_cast<Instances::fl_geom::Point*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(NumberUtil::NaN()) {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<double, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Point*, Instances::fl_geom::Point*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_double_Point

// @f4 0x1423c5f30  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_double_Instances_fl_geom_AS3_Obj_Geom_All_2 {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
// Scaleform::GFx::NumberUtil::NaN  // src: modding community (Buffout 4 PDB)
double NaN();
}

namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_Vector3DTI;

// A Vector3D argument: the value coerced to a Vector3D.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_geom::Vector3D*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Vector3DTI, coerced, value);
    out = static_cast<Instances::fl_geom::Vector3D*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(NumberUtil::NaN()) {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_double_Instances_fl_geom_AS3_Obj_Geom_All_2

// @f4 0x1423c6060  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_Matrix3D {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Matrix3D;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Matrix3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_Matrix3DTI;

// A Matrix3D argument: the value coerced to a Matrix3D.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_geom::Matrix3D*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Matrix3DTI, coerced, value);
    out = static_cast<Instances::fl_geom::Matrix3D*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<SPtr<Instances::fl_geom::Matrix3D>, Instances::fl_geom::Matrix3D*, Instances::fl_geom::Matrix3D*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Matrix3D*, Instances::fl_geom::Matrix3D*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_Matrix3D

// @f4 0x1423c6210  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_Point {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Point;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Point's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_PointTI;

// A Point argument: the value coerced to a Point.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_geom::Point*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_PointTI, coerced, value);
    out = static_cast<Instances::fl_geom::Point*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Point*, Instances::fl_geom::Point*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_Point

// @f4 0x1423c6330  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Vector3D_double {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Number(double& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_geom_Vector3DTI;

// A Vector3D argument: the value coerced to a Vector3D.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_geom::Vector3D*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Vector3DTI, coerced, value);
    out = static_cast<Instances::fl_geom::Vector3D*>(coerced.GetObject());
}

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.Convert2Number(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(false) {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<bool, Instances::fl_geom::Vector3D*, double>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Vector3D*, double>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Vector3D_double

// @f4 0x1423c64e0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Vector_object {
namespace Scaleform
{
	namespace GFx
	{
		class ASStringManager;

		class ASStringNode
		{
		public:
			const char* pData;          // 00
			ASStringManager* pManager;  // 08
			ASStringNode* pNextAlloc;   // 10
			unsigned int RefCount;      // 18
			unsigned int HashFlags;     // 1C
			unsigned int Size;          // 20

			void AddRef() { ++RefCount; }
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			void ReleaseNode();
		};

		class ASStringManager
		{
		public:
			char pad00[0x68];
			ASStringNode NullStringNode;    // 68
		};

		class ASString
		{
		public:
			ASStringNode* pNode;

			ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
			ASStringManager* GetManager() const { return pNode->pManager; }
			void SetNull()
			{
				ASStringNode* pNew = &GetManager()->NullStringNode;
				pNew->AddRef();
				pNode->Release();
				pNode = pNew;
			}
		};

		namespace AS3
		{
			struct TypeInfo;
			class VM;

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_object;
				}
			}

			class CheckResult
			{
			public:
				bool Result;
			};

			class Value
			{
			public:
				enum KindType
				{
					kUndefined = 0,
					kObject = 10,
					kThunk = 9,
					kNumber = 12,
				};

				unsigned int Flags;     // 00
				void* pWeakProxy;       // 08
				void* pObj;             // 10
				void* pObj2;            // 18

				Value() : Flags(0), pWeakProxy(0) {}
				~Value()
				{
					if (IsRefCounted())
						Release();
				}

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				bool IsRefCounted() const { return GetKind() > kThunk; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				void Release()
				{
					if (IsWeakRef())
						ReleaseWeakRef();
					else
						ReleaseInternal();
				}
			private:
				void ReleaseWeakRef();
				void ReleaseInternal();
			public:

				bool IsNullOrUndefined() const
				{
					unsigned int k = (unsigned int)GetKind();
					return (k - 12 <= 3 || k == 10) && pObj == 0;
				}

				CheckResult Convert2String(ASString& result) const;
			};

			class VM
			{
			public:
				char pad00[0xa8];
				bool HandleException;   // A8

				bool IsException() const { return HandleException; }
			};

			namespace Impl
			{
				void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
			}

			namespace fl_vec
			{
			}

			template <class T1>
			struct DefArgs1
			{
				T1 d1;
			};

			template <class T1, class T2>
			struct DefArgs2 : DefArgs1<T1>
			{
				ASString d2;
			};
		}
	}
}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_vec_Vector_objectTI;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			__forceinline void ReadArg(VM& vm, const Value& arg, Instances::fl_vec::Vector_object*& out)
			{
				Value v;
				Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_vec_Vector_objectTI, v, arg);
				out = (Instances::fl_vec::Vector_object*)v.pObj;
			}

			__forceinline void ReadArg(VM& vm, const Value& arg, ASString& out)
			{
				if (arg.IsNullOrUndefined())
					out.SetNull();
				else
					arg.Convert2String(out);
			}

			template <class R>
			struct UnboxArgV0
			{
				VM& vm;
				Value& Result;
				R r;

				__forceinline UnboxArgV0(VM& avm, Value& result) : vm(avm), Result(result), r(false) {}
			};

			template <class R, class T1>
			struct UnboxArgV1 : UnboxArgV0<R>
			{
				T1 _1;

				__forceinline UnboxArgV1(VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
					: UnboxArgV0<R>(avm, result), _1(da.d1)
				{
					if (argc > 0)
						ReadArg(avm, argv[0], _1);
				}
			};

			template <class R, class T1, class T2>
			struct UnboxArgV2 : UnboxArgV1<R, T1>
			{
				ASString _2;

				UnboxArgV2(VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
			};
		}
	}
}

// src: PC_PDB_2019 0x1423c64e0
template <>
Scaleform::GFx::AS3::UnboxArgV2<bool, Scaleform::GFx::AS3::Instances::fl_vec::Vector_object*, const Scaleform::GFx::ASString&>::UnboxArgV2(
	VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<Instances::fl_vec::Vector_object*, const ASString&>& da)
	: UnboxArgV1<bool, Instances::fl_vec::Vector_object*>(avm, result, argc, argv, da), _2(da.d2)
{
	if (!avm.IsException() && argc > 1)
		ReadArg(avm, argv[1], _2);
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Vector_object

// @f4 0x1423cc640  Scaleform/gfx/as3/obj/geom/as3_obj_geom_point.cpp:68
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_add {
// src: PC_PDB_2019 0x1423cc640 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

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

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = (reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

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
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ErrorID, Error, ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowTypeError(const Error& e);   // VM::ThrowTypeError (src: PDB 1.10.155)

                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, add)
                    class Point : public fl::Object
                    {
                    public:
                        void add(SPtr<Point>& result, Point* v);

                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                    };

                    void Point::add(SPtr<Point>& result, Point* v)
                    {
                        // a missing operand is a type error; otherwise the VM builds a new point from the sum
                        if (!v)
                        {
                            return GetVM().ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        Value args[] = {Value(x + v->x), Value(y + v->y)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Point", 2, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_add

// @f4 0x1423cf030  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:535
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_decompose_AS3_Obj_Geom_All {
// A garbage-collected object.  src: modding community (Scaleform GFx AS3 RefCountBaseGC)
struct ASStringNode {
    uint8_t unk00[0x18];
    int32_t refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

// A value holding a counted reference.
struct Error {
    ~Error() {
        ASStringNode* held = object;
        if (--held->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(held);
        }
    }

    uint64_t kind;
    ASStringNode* object;
};

struct ResultPointer {
    ResultPointer() : object(0) {}

    void* object;
};

struct Traits {
    uint8_t unk00[0x80];
    void* machine;
};

struct Matrix3D {
    uint8_t unk00[0x28];
    Traits* context;

    ResultPointer Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_decompose_AS3_Obj_Geom_All();
};

Error Scaleform_GFx_AS3_VM_Error_ctor(uint32_t id, void* machine);
void Scaleform_GFx_AS3_VM_ThrowError(void* machine, const Error& value);

// Throws error 1001 in the context's VM and returns an empty result.
ResultPointer Matrix3D::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_decompose_AS3_Obj_Geom_All() {
    ResultPointer result;
    void* machine = context->machine;
    Scaleform_GFx_AS3_VM_ThrowError(machine, Scaleform_GFx_AS3_VM_Error_ctor(0x3e9, machine));
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_decompose_AS3_Obj_Geom_All

// @f4 0x1423cf190  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix.cpp:177
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_deltaTransformPoint_SPtr {
// src: PC_PDB_2019 0x1423cf190 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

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

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = (reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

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
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ErrorID, Error, ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& e);   // the source calls ThrowTypeError here; the map gives this address the name ThrowUninitializedError

                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members)
                    class Point : public fl::Object
                    {
                    public:
                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                    };

                    // src: PDB 1.10.155 (base, members, deltaTransformPoint)
                    class Matrix : public fl::Object
                    {
                    public:
                        void deltaTransformPoint(SPtr<Point>& result, Point* point);

                        uint8_t unknown030[0x10];
                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    void Matrix::deltaTransformPoint(SPtr<Point>& result, Point* point)
                    {
                        // a missing point is a type error; otherwise the point is mapped by the matrix without the translation
                        if (!point)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        double pointX = point->x;
                        double pointY = point->y;
                        Value args[] = {Value(a * pointX + c * pointY), Value(b * pointX + d * pointY)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Point", 2, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_deltaTransformPoint_SPtr

// @f4 0x1423cf7c0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_vector3d.cpp:249
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_equals {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullArgumentError = 0x3f1
    };

    class Error {
    public:
        ErrorID ID;
        unsigned int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    void ThrowUninitializedError(const Error& e);
};

struct Traits {
    char pad00[0x80];
    VM* pVM;
};

struct Vector3D {
    char pad00[0x28];
    Traits* pTraits;
    char pad30[0x10];
    double x;
    double y;
    double z;
    double w;

    void equals(bool& result, const Vector3D* toCompare, bool allFour);
};

void Vector3D::equals(bool& result, const Vector3D* toCompare, bool allFour) {
    if (!toCompare) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    result = (x == toCompare->x && y == toCompare->y && z == toCompare->z);
    if (allFour) {
        result = result && (w == toCompare->w);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_equals

// @f4 0x1423cff00  Scaleform/gfx/as3/obj/geom/as3_obj_geom_vector3d.cpp:261
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_incrementBy {
struct ASStringNode {
    uint8_t unk00[0x18];
    int32_t refCount;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

struct Error {
    __forceinline ~Error() {
        ASStringNode* o = object;
        if (--o->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(o);
        }
    }
    uint64_t unk00;
    ASStringNode* object;
};

struct World;
Error Scaleform_GFx_AS3_VM_Error_ctor(uint32_t id, World* world);
void Scaleform_GFx_AS3_VM_ThrowTypeError(World* world, const Error& ref);

struct Traits {
    uint8_t unk00[0x80];
    World* world;
};

struct Vector3D {
    void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_incrementBy(void* unused, const Vector3D* other);

    uint8_t unk00[0x28];
    Traits* owner;
    uint8_t unk30[0x10];
    double x;
    double y;
    double z;
};

// Adds other's offset, or resets through the world when there is none.
void Vector3D::Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_incrementBy(void* result, const Vector3D* v) {
    if (!v) {
        World* world = owner->world;
        Scaleform_GFx_AS3_VM_ThrowTypeError(world, Scaleform_GFx_AS3_VM_Error_ctor(0x3f1, world));
    } else {
        x = v->x + x;
        y = v->y + y;
        z = v->z + z;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_incrementBy

// @f4 0x1423d00d0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_point.cpp:237
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_interpolate {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;
class Value;
namespace Classes { namespace fl_geom { class Point; } }
extern const char str_flash_geom_Point[];
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f };
    enum { kNumber = 4 };

    Value(double n) throw() : Flags(kNumber)
    {
        Bonus.pWeak = 0;
        value.NumberValue = n;
    }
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
    union { double NumberValue; void* VObj; } value;
    void* extra;
};

template <class T>
class SPtr
{
public:
    T* pObject;
};

class CheckResult
{
public:
    bool Result;
};

class VM
{
public:
    friend class Classes::fl_geom::Point;
private:
    CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
};

class ClassTraits
{
public:
    char pad00[0x80];
    VM* pVM;                            // 0x80
    VM& GetVM() { return *pVM; }
};

namespace Instances { namespace fl_geom {
class Point
{
public:
    char pad00[0x40];
    double x;                           // 0x40
    double y;                           // 0x48
};
} }

class Class
{
public:
    char pad00[0x28];
    ClassTraits* pTraits;               // 0x28
};

namespace Classes { namespace fl_geom {

class Point : public Class
{
public:
    void interpolate(SPtr<Instances::fl_geom::Point>& result, Instances::fl_geom::Point* pt1, Instances::fl_geom::Point* pt2, double f);
};

// src: PC_PDB_2019 0x1423d00d0
void Point::interpolate(SPtr<Instances::fl_geom::Point>& result, Instances::fl_geom::Point* pt1, Instances::fl_geom::Point* pt2, double f)
{
    Value args[2] = { Value((pt1->x - pt2->x) * f + pt2->x), Value((pt1->y - pt2->y) * f + pt2->y) };
    pTraits->GetVM().constructBuiltinObject((SPtr<Object>&)result, str_flash_geom_Point, 2, args);
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_interpolate

// @f4 0x1423d0470  Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.cpp:345
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_intersects {
// src: PC_PDB_2019 0x1423d0470 (Scaleform/GFx/AS3/Obj/Geom/AS3_Obj_Geom_All.cpp)
// Rectangle::intersects: throws a null-pointer error for a missing argument; otherwise true when both rectangles
// are non-empty and overlap (edges touching counts).

namespace Scaleform {
namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

// src: PC_PDB_2019 (AS3::VM, the members used here)
class VM
{
public:
    enum ErrorID
    {
        eNullPointerError = 1009
    };

    // src: Scaleform SDK (VM::Error)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;              // 00
        ASString Message;    // 08
    };

    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits {

// src: Scaleform SDK (InstanceTraits::Traits, the VM reference)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    void* pVtable;             // 00
    void* pRCCRaw;             // 08
    void* pPrev;               // 10
    void* pNext;               // 18
    unsigned RefCount;         // 20
    void* pParent;             // 28
    void* pConstructor;        // 30
    void* pScope;              // 38
    void* pFile;               // 40
    void* pName;               // 48
    void* pNamespace;          // 50
    void* pSlots;              // 58
    void* pMethods;            // 60
    void* pVTable;             // 68
    void* pFirstOwnSlot;       // 70
    void* pMemSize;            // 78
    VM* pVM;                   // 80
};

} // namespace InstanceTraits

namespace Instances {
namespace fl {

// src: Scaleform SDK (Instances::fl::Object, the traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    void* pVtable;                     // 00
    void* pRCCRaw;                     // 08
    void* pPrev;                       // 10
    void* pNext;                       // 18
    unsigned RefCount;                 // 20
    InstanceTraits::Traits* pTraits;   // 28
    void* pDynAttrs;                   // 30
    void* pDynAttrsTail;               // 38
};

} // namespace fl

namespace fl_geom {

// src: PC_PDB_2019 (Instances::fl_geom::Rectangle)
class Rectangle : public fl::Object
{
public:
    void intersects(bool& result, Rectangle* toIntersect);

    double height;   // 40
    double width;    // 48
    double x;        // 50
    double y;        // 58
};

// src: PC_PDB_2019 0x1423d0470
void Rectangle::intersects(bool& result, Rectangle* toIntersect)
{
    if (!toIntersect)
        return GetVM().ThrowUninitializedError(VM::Error(VM::eNullPointerError, GetVM()));

    if (toIntersect->width <= 0 || toIntersect->height <= 0 || width <= 0 || height <= 0)
    {
        result = false;
        return;
    }
    if (y + height >= toIntersect->y && toIntersect->y + toIntersect->height >= y &&
        toIntersect->x + toIntersect->width >= x && x + width >= toIntersect->x)
        result = true;
    else
        result = false;
}

} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_intersects

// @f4 0x1423d3d90  Scaleform/gfx/as3/obj/geom/as3_obj_geom_point.cpp:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_subtract {
// src: PC_PDB_2019 0x1423d3d90 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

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

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = (reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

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
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ErrorID, Error, ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowTypeError(const Error& e);   // VM::ThrowTypeError (src: PDB 1.10.155)

                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, subtract)
                    class Point : public fl::Object
                    {
                    public:
                        void subtract(SPtr<Point>& result, Point* v);

                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                    };

                    void Point::subtract(SPtr<Point>& result, Point* v)
                    {
                        // a missing operand is a type error; otherwise the VM builds a new point from the difference
                        if (!v)
                        {
                            return GetVM().ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        Value args[] = {Value(x - v->x), Value(y - v->y)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Point", 2, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_subtract

// @f4 0x1423d54e0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_point.cpp:137
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_toString {
// src: PC_PDB_2019 0x1423d54e0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode): a shared string's node, freed when its count
        // falls to zero
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member, constructor)
        class ASStringNodeHolder
        {
        public:
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (base, constructors, destructor, operator+=, operator+, Append): a counted reference to a
        // string node
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator+=(const ASString& text) { Append(text); }
            ASString operator+(const ASString& text) const;
            void Append(const ASString& text);
        };

        // src: PDB 1.10.155 (CreateConstString, CreateConstStringNode and their parameters)
        class ASStringManager
        {
        public:
            ASString CreateConstString(const char* text)
            {
                return ASString(CreateConstStringNode(text, strlen(text), 0));
            }

            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long stringFlags);
        };

        namespace AS3
        {
            enum BuiltinType : int;
        }

        template <class Kind, int Count>
        class ASStringBuiltinManagerT;

        // src: PDB 1.10.155 (members, CreateConstString): the built-in names, then the manager that makes every other
        // string
        template <>
        class ASStringBuiltinManagerT<AS3::BuiltinType, 65>
        {
        public:
            ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }

        private:
            uint8_t unknown000[0x208];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructor, destructor, Release
            // and the helpers it calls): an ActionScript value; its value union as the PDB declares it, of which only
            // the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    VStruct VS;
                };

                Value(double number) : Flags(kNumber), value(number) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (member, GetStringManager, AsString)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                ASString AsString(const Value& value);

            private:
                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetStringManager)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

            private:
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, toString)
                    class Point : public fl::Object
                    {
                    public:
                        void toString(ASString& result);

                    private:
                        double x;
                        double y;
                    };

                    // ActionScript's Point.toString: appends "(x=<x>, y=<y>)" to the result, each coordinate written as
                    // ActionScript writes a number.
                    void Point::toString(ASString& result)
                    {
                        result += GetStringManager().CreateConstString("(x=") + GetVM().AsString(Value(x)) +
                                  GetStringManager().CreateConstString(", ") + GetStringManager().CreateConstString("y=") +
                                  GetVM().AsString(Value(y)) + GetStringManager().CreateConstString(")");
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_toString

// @f4 0x1423d5c80  Scaleform/gfx/as3/obj/geom/as3_obj_geom_vector3d.cpp:349
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_toString {
// src: PC_PDB_2019 0x1423d5c80 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, base classes,
// template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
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

    // src: PDB 1.10.155 (struct, T, ExchangeAdd_NoSync)
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* target, T amount) { return _InterlockedExchangeAdd(target, amount); }
    };

    // src: PDB 1.10.155 (class, C2T_union with its members, ExchangeAdd_NoSync): the value passes through a union of
    // the class and the raw type
    template <class Counted>
    class AtomicOps
    {
        union C2T_union
        {
            Counted c;
            AtomicOpsRaw_4ByteImpl::T t;
        };

    public:
        static Counted ExchangeAdd_NoSync(volatile Counted* target, Counted amount)
        {
            C2T_union u;
            u.c = amount;
            u.t = AtomicOpsRaw_4ByteImpl::ExchangeAdd_NoSync(target, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (members with their union, DataDesc with its members, Release, GetLengthFlagBit and GetSize,
    // HeapType with its enumerators, the constructors, the destructor, GetData, the conversion to a C string, ToCStr,
    // GetSize, operator+): a counted UTF-8 string; the low bits of the data pointer hold the heap type
    class String
    {
    public:
        struct DataDesc
        {
            // the last user frees the data
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                {
                    Memory::Free(this);
                }
            }

            // the top bit of Size says whether the length equals the size
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        String(const char*);
        String(const char*, unsigned __int64);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask)); }
        operator const char*() const { return GetData()->Data; }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

        String operator+(const char*) const;
        String operator+(const String&) const;

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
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
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member, ToCStr, GetSize)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned __int64 GetSize() const { return pNode->Size; }

        protected:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, the destructor, Append, operator+=)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            void Append(const char*, unsigned __int64);
            void Append(const char* text) { Append(text, strlen(text)); }
            void operator+=(const char* text) { Append(text); }
        };
    }

    // a C string and an ActionScript string, joined
    inline String operator+(const char* left, const GFx::ASString& right)
    {
        return String(left) + String(right.ToCStr(), right.GetSize());
    }

    inline String operator+(const String& left, const GFx::ASString& right)
    {
        return left + String(right.ToCStr(), right.GetSize());
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class WeakProxy;
            class VM;

            // src: PDB 1.10.155 (class, members, the kinds and masks used here, Extra with its member and constructor, V1U,
            // V2U, VStruct and VU with their members, the constructor from a number, the destructor, Release and the
            // helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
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

                Value(double number) : Flags(kNumber)
                {
                    value.VNumber = number;
                }
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (AsString)
            class VM
            {
            public:
                ASString AsString(const Value&);
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, the dereference)
            template <class Element>
            class SPtr
            {
            public:
                Element& operator*() const { return *pObject; }

            private:
                Element* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, toString)
                    class Vector3D : public fl::Object
                    {
                    public:
                        void toString(ASString& result);

                    private:
                        double x;
                        double y;
                        double z;
                        double w;
                    };

                    // Appends the vector as "(x=..., y=..., z=...)", each coordinate as ActionScript prints a Number.
                    void Vector3D::toString(ASString& result)
                    {
                        VM& machine = GetVM();

                        result += "(x=" + machine.AsString(Value(x)) +
                                  ", y=" +
                                  machine.AsString(Value(y)) +
                                  ", z=" +
                                  machine.AsString(Value(z)) +
                                  ")";
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_toString

// @f4 0x1423d5ff0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.cpp:200
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftGet_SPtr {
// The object that receives the point lookup: the call is made on its +0x80
// member.  src: reasoned name
struct Traits {
    uint8_t pad000[0x80];
    void* pVM;        // 0x80
};

// The source of the two coordinates.  src: reasoned name
struct Rectangle {
    uint8_t pad000[0x28];
    Traits* pTraits;    // 0x28
    uint8_t pad030[0x20];
    double x;            // 0x50
    double y;            // 0x58
    void topLeftGet(void* argument);
};

// A script value: the type tag, a pointer word and the numeric payload.
// src: reasoned name
struct GFxValue;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(GFxValue* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(GFxValue* value);

struct GFxValue {
    int32_t m_type;         // 0x00
    uint32_t m_pad4;        // 0x04
    uint64_t m_field8;      // 0x08
    double m_number;        // 0x10
    uint64_t m_pad18;       // 0x18

    void SetNumber(double value)
    {
        m_type = 4;
        m_field8 = 0;
        m_number = value;
    }

    ~GFxValue() throw()
    {
        if ((m_type & 0x1f) > 9) {
            unsigned char managed = (unsigned char)((unsigned int)m_type >> 9);
            if (managed & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

// The script method name.  src: STRING "flash.geom.Point"
extern "C" char str_flash_geom_Point[];

extern "C" void Scaleform_GFx_AS3_VM_constructBuiltinObject(void* object, void* out, void* argument, const char* name,
                              int count, GFxValue* values);

// Looks the point up on the script object and leaves the result in the caller's
// out value.  src: reasoned name
void Rectangle::topLeftGet(void* result)
{
    GFxValue args[2];
    args[0].SetNumber(x);
    args[1].SetNumber(y);

    void* out;
    Scaleform_GFx_AS3_VM_constructBuiltinObject(pTraits->pVM, &out, result, str_flash_geom_Point, 2, args);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftGet_SPtr
