// Functions of Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <math.h>
#include <new>
#include <atomic>
#include <string.h>
#include "shared/AnimationContext.h"
#include "shared/CallContext.h"
#include "shared/CallState.h"
#include "shared/ConstructedObject.h"
#include "shared/Counted.h"
#include "shared/Less.h"
#include "shared/MovieRoot.h"
#include "shared/NativeBaseA.h"
#include "shared/NativeBaseB.h"
#include "shared/ResultSlot.h"
#include "shared/ResultValue.h"
#include "shared/ScaleformVMState.h"
#include "shared/ThunkInfo.h"
#include "shared/CheckResult.h"
#include "shared/ScaleformHeap.h"
#include "shared/MemoryHeap.h"
#include "shared/HandlerBaseA.h"
#include "shared/HandlerBaseB.h"

// @f4 0x1423d7320  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_GlowFilter_2 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_2;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_2)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_GlowFilter_2

// @f4 0x1423d7390  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_10 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_10;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_10)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_10

// @f4 0x1423d7400  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_3 {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_3)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_3(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_3(Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_3_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_3

// @f4 0x1423d7490  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_11 {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_11)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_11(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_11(Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_11_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_11

// @f4 0x1423d7520  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BevelFilter_0 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_0;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_0)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BevelFilter_0

// @f4 0x1423d7590  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_4 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_4;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_4)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_4

// @f4 0x1423d7600  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_12 {
struct DropShadowFilter : NativeBaseA, NativeBaseB
{
};

extern void (DropShadowFilter::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_12)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    DropShadowFilter* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_12(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_12)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_12

// @f4 0x1423d7670  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ColorMatrixFilter_Array {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_ColorMatrixFilter_Array(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ColorMatrixFilter_Array

// @f4 0x1423d7720  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BitmapFilter {
extern "C" {
    extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter)(void* target, void** out);
    extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter_at_8;
}

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* context, void* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct RefObject {
    uint8_t pad[0x20];
    uint32_t refCount;
};

struct Value {
    uint8_t pad[0x10];
    void* base;
};

struct VM {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Frame {
    VM* caller;
    void* target;
    RefObject* value;
    void* spare;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BitmapFilter(void* context, VM* vm, Value* obj, void* result)
{
    Frame args;
    args.caller = vm;
    args.target = result;
    args.value = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter((void*)((int64_t)Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter_at_8 + (int64_t)obj->base), (void**)&args.value);
    if (args.caller->flag == 0) {
        void* t = args.target;
        RefObject* extra = args.value;
        if (extra != 0) {
            ++extra->refCount;
            extra->refCount &= 0x8fbfffffu;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, extra);
        if (extra != 0 && ((uintptr_t)extra & 1) == 0) {
            uint32_t count = extra->refCount;
            if ((count & 0x3fffff) != 0) {
                --count;
                extra->refCount = count;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(extra);
            }
        }
    }
    RefObject* v = args.value;
    if (v != 0 && ((uintptr_t)v & 1) == 0) {
        uint32_t count = v->refCount;
        if ((count & 0x3fffff) != 0) {
            --count;
            v->refCount = count;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BitmapFilter

// @f4 0x1423d77d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_5 {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_5)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_5(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_5(Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_5_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_5

// @f4 0x1423d7860  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_13 {
struct Value {
    char pad[0x10];
    char* value_VNumber;
};

struct VM {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_13_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_13)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_13(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->value_VNumber;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_13(data + Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_13_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_13

// @f4 0x1423d7970  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_BevelFilter {
struct VM {
    char pad[0xa8];
    uint8_t HandleException;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_BevelFilter(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->HandleException == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_BevelFilter

// @f4 0x1423d7a00  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_6 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char HandleException;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_6(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6_at_8) + obj->offset, &args.code);
    if (args.context->HandleException == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_6

// @f4 0x1423d7a70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_14 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 14, bool>::Func
// Unboxes no arguments, calls the native accessor at its thunk offset and
// stores the returned bool into the result value. // src: PDB 1.10.155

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

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14)(char* instance, bool* result);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14_at_8;

void Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_14(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<bool> args;

    args.Vm = vm;
    char* instance = obj->value.VS._1.VStr + Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14_at_8;
    args.Result = result;
    args.r = false;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14(instance, &args.r);
    if (!args.Vm->HandleException)
    {
        bool bValue = args.r;
        VU returned;
        Value* pResult = args.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_14

// @f4 0x1423d7ae0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ColorMatrixFilter_BitmapFilter {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_ColorMatrixFilter_BitmapFilter(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ColorMatrixFilter_BitmapFilter

// @f4 0x1423d7b90  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BevelFilter_2 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_2;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_2)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BevelFilter_2

// @f4 0x1423d7c00  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_7 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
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
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance GlowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::GlowFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_7)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::GlowFilter, 7, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::GlowFilter* object = static_cast<Instances::fl_filters::GlowFilter*>(obj.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_7)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_7

// @f4 0x1423d7c70  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_15 {
struct Value {
    char pad[0x10];
    char* data;
};

struct VM {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_15_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_15)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_15(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_15(data + Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_15_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_15

// @f4 0x1423d7cd0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:201
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_ColorMatrixFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class ColorMatrixFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorMatrixFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_vftable;
    }
    static Pickable<ColorMatrixFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class ColorMatrixFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorMatrixFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class ColorMatrixFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0e0a0 (TypeInfo "ColorMatrixFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::ColorMatrixFilter> ClassTraits::fl_filters::ColorMatrixFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ColorMatrixFilter> ctr(new (mh) ColorMatrixFilter(vm, Scaleform_GFx_AS3_fl_filters_ColorMatrixFilterCI));
    Pickable<InstanceTraits::fl_filters::ColorMatrixFilter> itr(new (mh) InstanceTraits::fl_filters::ColorMatrixFilter(vm, Scaleform_GFx_AS3_fl_filters_ColorMatrixFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_MakeClassTraits

// @f4 0x1423d7db0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_3 {
// Scaleform AS3 value: only the member read by this thunk. // src: PDB 1.10.155
struct Value
{
    char pad[0x10];
    char* str;
};

// Scaleform AS3 VM: only the exception flag read by this thunk. // src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    unsigned char handleException;
};

// Arguments gathered for the AS3 thunk call. // src: PDB 1.10.155
struct UnboxArgs
{
    VM* vm;
    void* self;
    double value;
};

// src: PDB 1.10.155
extern double Scaleform_GFx_NumberUtil_NaN();

// src: PDB 1.10.155
extern void Scaleform_GFx_AS3_Value_Convert2Number(const void* argv, unsigned int* pResult, double* pValue);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3)(char* thisPtr, void* result, double value);
extern unsigned int Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3_at_8;

void Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_3(const void* formal, VM* vm, const Value* obj, void* result, unsigned int argc, const void* argv)
{
    char* thisPtr = obj->str;
    VM* savedVm = vm;
    void* savedResult = result;
    UnboxArgs args;
    args.value = Scaleform_GFx_NumberUtil_NaN();
    args.vm = savedVm;
    args.self = savedResult;
    if (argc > 0)
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.value);
    if (savedVm->handleException == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3(thisPtr + (int)Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3_at_8, args.self, args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_3

// @f4 0x1423d7e40  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_8 {
struct GlowFilter : NativeBaseA, NativeBaseB
{
};

extern void (GlowFilter::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_8)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    GlowFilter* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_8(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_8)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_8

// @f4 0x1423d7eb0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_16 {
struct DropShadowFilter : NativeBaseA, NativeBaseB
{
};

extern void (DropShadowFilter::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_16)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    DropShadowFilter* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_16(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_16)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_16

// @f4 0x1423d7f20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_4 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_4;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_4)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_4

// @f4 0x1423d7f90  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilterquality.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_BitmapFilterQualityCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BitmapFilterQuality
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterQuality(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_vftable;
    }
    static Pickable<BitmapFilterQuality> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BitmapFilterQuality;
}}

namespace Classes { namespace fl_filters {
class BitmapFilterQuality
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t HIGH;
    uint32_t LOW;
    uint32_t MEDIUM;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterQuality(ClassTraits::fl_filters::BitmapFilterQuality& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_vftable;
        HIGH = 3;
        LOW = 1;
        MEDIUM = 2;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c080 (TypeInfo "BitmapFilterQuality", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BitmapFilterQuality> ClassTraits::fl_filters::BitmapFilterQuality::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BitmapFilterQuality> ctr(new (mh) BitmapFilterQuality(vm, Scaleform_GFx_AS3_fl_filters_BitmapFilterQualityCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_filters::BitmapFilterQuality> itr(static_cast<InstanceTraits::fl_filters::BitmapFilterQuality*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_filters_BitmapFilterQualityCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_filters::BitmapFilterQuality> cl(new (mh) Classes::fl_filters::BitmapFilterQuality(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_MakeClassTraits

// @f4 0x1423d8090  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_9 {
struct MovieState {
    char pad[0xa8];
    bool paused;
};

struct MovieObject {
    char pad[0x10];
    char* base;
};

class Handler {
public:
    void Call(MovieState* state, MovieObject* object, void* result, uint32_t argCount, void* args);
};

bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_9)(void* target, void* result, bool flag);

// src: reasoned name (forwards the first argument as a bool to the bound setter unless paused)
void Handler::Call(MovieState* vm, MovieObject* obj, void* result, uint32_t argc, void* argv)
{
    char* base = obj->base;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->paused)
        Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_9(base + Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_9_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_9

// @f4 0x1423d80f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_17 {
struct Value {
    char pad[0x10];
    char* data;
};

struct VM {
    char pad[0xa8];
    bool HandleException;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_17_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_17)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_17(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->HandleException)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_17(data + Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_17_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_17

// @f4 0x1423d8150  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:454
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_BevelFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BevelFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BevelFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_vftable;
    }
    static Pickable<BevelFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BevelFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BevelFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class BevelFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0e040 (TypeInfo "BevelFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BevelFilter> ClassTraits::fl_filters::BevelFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BevelFilter> ctr(new (mh) BevelFilter(vm, Scaleform_GFx_AS3_fl_filters_BevelFilterCI));
    Pickable<InstanceTraits::fl_filters::BevelFilter> itr(new (mh) InstanceTraits::fl_filters::BevelFilter(vm, Scaleform_GFx_AS3_fl_filters_BevelFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_MakeClassTraits

// @f4 0x1423d8230  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_5 {
class __multiple_inheritance Listener;
struct Movie;
struct Event;
struct VM
{
    void* movieState[21];
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    Movie* movie;
    Listener* listener;
};

class ConversionResult
{
    bool succeeded;

public:
    ConversionResult(bool success) : succeeded(success) {}
};

struct Value
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double* number) const;
};

struct CallbackArguments
{
    VM* context;
    Event* event;
    double number;
};

double Scaleform_GFx_NumberUtil_NaN();
extern void (Listener::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_5)(Event*, double);

void Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_5(void* handler, VM* vm, const CallbackTarget* obj,
    Event* result, uint32_t argc, const Value* argv)
{
    Listener* listener = obj->listener;
    const double number = Scaleform_GFx_NumberUtil_NaN();
    CallbackArguments args = { vm, result, number };
    if (argc > 0)
        argv[0].Scaleform_GFx_AS3_Value_Convert2Number(&args.number);

    if (!vm->blockCallbacks)
        (listener->*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_5)(args.event, args.number);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_5

// @f4 0x1423d82c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_10 {
struct GlowFilter : NativeBaseA, NativeBaseB
{
};

extern void (GlowFilter::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_10)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    GlowFilter* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_10(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_10)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_10

// @f4 0x1423d8330  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_18 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_18(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_18

// @f4 0x1423d83a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_6 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_6;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_6)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_6

// @f4 0x1423d8410  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_11 {
struct Value {
    char pad[0x10];
    char* value_VNumber;
};

struct VM {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_11)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_11(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->value_VNumber;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_11(data + Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_11_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_11

// @f4 0x1423d8470  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_19 {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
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
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance DropShadowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::DropShadowFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_19)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::DropShadowFilter, 19, Value, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::DropShadowFilter* object = static_cast<Instances::fl_filters::DropShadowFilter*>(obj.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_19)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_19

// @f4 0x1423d84e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_7 {
struct VM {
    char pad[0xa8];
    uint8_t HandleException;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_7(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->HandleException == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7(Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_7

// @f4 0x1423d8570  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_12 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char HandleException;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int Flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_12(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12_at_8) + obj->offset, &args.code);
    if (args.context->HandleException == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->Flags;
        target->Flags = (flags & 0xffffffe2) | 2;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_12

// @f4 0x1423d85e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_20 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_20;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_20)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_20

// @f4 0x1423d8650  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_8 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_8;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_8)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_8

// @f4 0x1423d86c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_13 {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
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
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance GlowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::GlowFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_13)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::GlowFilter, 13, Value, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::GlowFilter* object = static_cast<Instances::fl_filters::GlowFilter*>(obj.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_13)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_13

// @f4 0x1423d8730  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_21 {
struct VM
{
    uint8_t unk00[0xA8];
    bool    readOnly; // 0xA8
};

struct Holder
{
    uint8_t  unk00[0x10];
    uint8_t* object; // 0x10
};

struct Value
{
    void Scaleform_GFx_AS3_Value_Convert2Number(uint32_t* count, double* value);
};

// The setter currently bound to the member, and the member's offset.
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_21)(void* member, void* context, double value);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_21_at_8;

struct Assignment
{
    VM* target;
    void*             context;
    double            value;
};

struct ThunkInfo
{
    double Scaleform_GFx_NumberUtil_NaN(VM* target, Holder* holder, void* context);
    void   Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_21(VM* target, Holder* holder, void* context, uint32_t count,
                         Value* converter);
};

// Evaluates the value, lets the converter adjust it when there are arguments, and stores it in the bound member.
void ThunkInfo::Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_21(VM* vm, Holder* obj, void* result, uint32_t argc,
                                      Value* argv)
{
    uint8_t* object = obj->object;
    Assignment args;
    args.value = Scaleform_GFx_NumberUtil_NaN(vm, obj, result);
    args.target = vm;
    args.context = result;
    if (argc > 0)
    {
        argv->Scaleform_GFx_AS3_Value_Convert2Number(&argc, &args.value);
    }
    if (!vm->readOnly)
    {
        Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_21(object + Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_21_at_8, args.context, args.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_21

// @f4 0x1423d87c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfiltertype.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_BitmapFilterTypeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BitmapFilterType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterType(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_vftable;
    }
    static Pickable<BitmapFilterType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BitmapFilterType;
}}

namespace Classes { namespace fl_filters {
class BitmapFilterType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* FULL;
    const char* INNER;
    const char* OUTER;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterType(ClassTraits::fl_filters::BitmapFilterType& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_vftable;
        FULL = "full";
        INNER = "inner";
        OUTER = "outer";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c4c0 (TypeInfo "BitmapFilterType", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BitmapFilterType> ClassTraits::fl_filters::BitmapFilterType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BitmapFilterType> ctr(new (mh) BitmapFilterType(vm, Scaleform_GFx_AS3_fl_filters_BitmapFilterTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_filters::BitmapFilterType> itr(static_cast<InstanceTraits::fl_filters::BitmapFilterType*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_filters_BitmapFilterTypeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_filters::BitmapFilterType> cl(new (mh) Classes::fl_filters::BitmapFilterType(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_MakeClassTraits

// @f4 0x1423d88d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_9 {
struct VM {
    char pad[0xa8];
    uint8_t HandleException;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_9(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->HandleException == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9(Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_9

// @f4 0x1423d8960  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_14 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_14;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_14)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_14

// @f4 0x1423d89d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_BitmapFilter {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_22(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_BitmapFilter

// @f4 0x1423d8a80  Scaleform/gfx/as3/obj/filters/as3_obj_filters_convolutionfilter.cpp:95
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_ConvolutionFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class ConvolutionFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ConvolutionFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_vftable;
    }
    static Pickable<ConvolutionFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class ConvolutionFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ConvolutionFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class ConvolutionFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c568 (TypeInfo "ConvolutionFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::ConvolutionFilter> ClassTraits::fl_filters::ConvolutionFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ConvolutionFilter> ctr(new (mh) ConvolutionFilter(vm, Scaleform_GFx_AS3_fl_filters_ConvolutionFilterCI));
    Pickable<InstanceTraits::fl_filters::ConvolutionFilter> itr(new (mh) InstanceTraits::fl_filters::ConvolutionFilter(vm, Scaleform_GFx_AS3_fl_filters_ConvolutionFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_MakeClassTraits

// @f4 0x1423d8b60  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_10 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_10(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_10

// @f4 0x1423d8bd0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_15 {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_15_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_15)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_15(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_15(Scaleform_GFx_AS3_ThunkFunc1_Method_GlowFilter_15_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_GlowFilter_15

// @f4 0x1423d8c60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:438
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_DisplacementMapFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class DisplacementMapFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplacementMapFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_vftable;
    }
    static Pickable<DisplacementMapFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class DisplacementMapFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplacementMapFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class DisplacementMapFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0bb70 (TypeInfo "DisplacementMapFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::DisplacementMapFilter> ClassTraits::fl_filters::DisplacementMapFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DisplacementMapFilter> ctr(new (mh) DisplacementMapFilter(vm, Scaleform_GFx_AS3_fl_filters_DisplacementMapFilterCI));
    Pickable<InstanceTraits::fl_filters::DisplacementMapFilter> itr(new (mh) InstanceTraits::fl_filters::DisplacementMapFilter(vm, Scaleform_GFx_AS3_fl_filters_DisplacementMapFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_MakeClassTraits

// @f4 0x1423d8d40  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_11 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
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
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance BevelFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::BevelFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_11)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::BevelFilter, 11, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::BevelFilter* object = static_cast<Instances::fl_filters::BevelFilter*>(obj.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_11)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_11

// @f4 0x1423d8db0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_BitmapFilter {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_16(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GlowFilter_BitmapFilter

// @f4 0x1423d8e60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfiltermode.cpp:68
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_DisplacementMapFilterModeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class DisplacementMapFilterMode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplacementMapFilterMode(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_vftable;
    }
    static Pickable<DisplacementMapFilterMode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class DisplacementMapFilterMode;
}}

namespace Classes { namespace fl_filters {
class DisplacementMapFilterMode
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CLAMP;
    const char* COLOR;
    const char* IGNORE;
    const char* WRAP;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplacementMapFilterMode(ClassTraits::fl_filters::DisplacementMapFilterMode& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_vftable;
        CLAMP = "clamp";
        COLOR = "color";
        IGNORE = "ignore";
        WRAP = "wrap";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c9c0 (TypeInfo "DisplacementMapFilterMode", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::DisplacementMapFilterMode> ClassTraits::fl_filters::DisplacementMapFilterMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DisplacementMapFilterMode> ctr(new (mh) DisplacementMapFilterMode(vm, Scaleform_GFx_AS3_fl_filters_DisplacementMapFilterModeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_filters::DisplacementMapFilterMode> itr(static_cast<InstanceTraits::fl_filters::DisplacementMapFilterMode*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_filters_DisplacementMapFilterModeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_filters::DisplacementMapFilterMode> cl(new (mh) Classes::fl_filters::DisplacementMapFilterMode(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_MakeClassTraits

// @f4 0x1423d8f70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_12 {
struct BevelFilter : NativeBaseA, NativeBaseB
{
};

extern void (BevelFilter::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_12)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    BevelFilter* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_12(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_12)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_12

// @f4 0x1423d8fe0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_13 {
struct Value {
    char pad[0x10];
    char* data;
};

struct VM {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_13_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_13)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_13(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_13(data + Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_13_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_13

// @f4 0x1423d9040  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_14 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_14(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_14

// @f4 0x1423d90b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_15 {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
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
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance BevelFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::BevelFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_15)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::BevelFilter, 15, Value, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::BevelFilter* object = static_cast<Instances::fl_filters::BevelFilter*>(obj.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_15)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_15

// @f4 0x1423d9120  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_16 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_16;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_16)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_16

// @f4 0x1423d9190  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_17 {
struct VM {
    char pad[0xa8];
    uint8_t HandleException;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_17(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->HandleException == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17(Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_17

// @f4 0x1423d9220  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_DisplacementMapFilter_0 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_0;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_0)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_DisplacementMapFilter_0

// @f4 0x1423d9290  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_18 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char HandleException;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_18(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18_at_8) + obj->offset, &args.code);
    if (args.context->HandleException == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_18

// @f4 0x1423d9300  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_DisplacementMapFilter {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_DisplacementMapFilter_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_DisplacementMapFilter)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_DisplacementMapFilter(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_DisplacementMapFilter(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_DisplacementMapFilter_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_DisplacementMapFilter

// @f4 0x1423d9390  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_19 {

class BevelFilter;

// A script value.
struct Value {
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(uint32_t& number) const;

    uint64_t unk00;
    uint64_t unk08;
    BevelFilter* object;
    uint64_t unk18;
};

// The script machine; only its error flag is used here.
struct VM {
    bool IsException() const { return exception; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t StringManagerRef;
    uint64_t GC_GC;
    uint64_t UI;
    uint64_t unk28;
    uint64_t MHeap;
    uint64_t XMLSupport__pObject;
    uint64_t OpStack_pCurrent;
    uint64_t OpStack_pStack;
    uint64_t OpStack_pCurrentPage;
    uint64_t OpStack_pReserved;
    uint64_t unk60;
    uint64_t RegisterFile_pRF;
    uint64_t unk70;
    uint64_t RegisterFile_pCurrentPage;
    uint64_t RegisterFile_pReserved;
    uint64_t ScopeStack_Data_Data;
    uint64_t ScopeStack_Data_Size;
    uint64_t ScopeStack_Data_Policy_Capacity;
    uint64_t ScopeStack_Data_pHeap;
    bool exception;
};


// The two bases of the script class.  Its member function pointers carry an adjustment of `this`, so the class has
// more than one base; what they are is not known.
struct ScriptObjectBase {
    uint64_t unk00;
};
struct ScriptObjectSecondBase {
    uint64_t unk00;
};
class BevelFilter : public ScriptObjectBase, public ScriptObjectSecondBase {};

// The member function this thunk calls.
extern void (BevelFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_19)(Value& result, uint32_t number);

// The arguments of a one-number call, converted from script values.
struct NumberArgument {
    NumberArgument(VM& machine, Value& callResult, uint32_t argc, const Value* argv)
        : vm(machine), result(callResult), number(0)
    {
        if (argc > 0) {
            argv[0].Scaleform_GFx_AS3_Value_Convert2UInt32(number);
        }
    }

    VM& vm;
    Value& result;
    uint32_t number;
};

// Script thunk: converts the first argument to a number and calls the member function on the object behind `self`,
// unless the conversion raised an error.
void Scaleform_GFx_AS3_ThunkFunc1_Func_19_ulong(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, uint32_t argc, const Value* argv)
{
    BevelFilter* object = obj.object;
    NumberArgument args(vm, result, argc, argv);
    if (vm.IsException()) {
        return;
    }
    (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_19)(args.result, args.number);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_19

// @f4 0x1423d9400  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_DisplacementMapFilter_ulong {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char HandleException;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_2(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong_at_8) + obj->offset, &args.code);
    if (args.context->HandleException == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_DisplacementMapFilter_ulong

// @f4 0x1423d9470  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_20 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_20;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_20)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_20

// @f4 0x1423d94e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_3 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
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
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance DisplacementMapFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Scaleform_GFx_AS3_Value_Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::DisplacementMapFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_3)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, 3, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::DisplacementMapFilter* object = static_cast<Instances::fl_filters::DisplacementMapFilter*>(obj.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_3)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_3

// @f4 0x1423d9550  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_21 {
class __multiple_inheritance Listener;
struct Movie;
struct Event;
struct VM
{
    std::aligned_storage<0xa8, 8>::type movieState;
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    Movie* movie;
    Listener* listener;
};

class ConversionResult
{
    bool succeeded;

public:
    ConversionResult(bool success) : succeeded(success) {}
};

struct Value
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double* number) const;
};

struct CallbackArguments
{
    VM* context;
    Event* event;
    double number;
};

double Scaleform_GFx_NumberUtil_NaN();
extern void (Listener::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_21)(Event*, double);

void Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_21(void* handler, VM* vm, const CallbackTarget* obj,
    Event* result, uint32_t argc, const Value* argv)
{
    Listener* listener = obj->listener;
    const double number = Scaleform_GFx_NumberUtil_NaN();
    CallbackArguments args = { vm, result, number };
    if (argc > 0)
        argv[0].Scaleform_GFx_AS3_Value_Convert2Number(&args.number);

    if (!vm->blockCallbacks)
        (listener->*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_21)(args.event, args.number);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_21

// @f4 0x1423d95e0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:196
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_BlurFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BlurFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BlurFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_vftable;
    }
    static Pickable<BlurFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BlurFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BlurFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class BlurFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0ca80 (TypeInfo "BlurFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BlurFilter> ClassTraits::fl_filters::BlurFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BlurFilter> ctr(new (mh) BlurFilter(vm, Scaleform_GFx_AS3_fl_filters_BlurFilterCI));
    Pickable<InstanceTraits::fl_filters::BlurFilter> itr(new (mh) InstanceTraits::fl_filters::BlurFilter(vm, Scaleform_GFx_AS3_fl_filters_BlurFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_MakeClassTraits

// @f4 0x1423d96c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_4 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char HandleException;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_4(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4_at_8) + obj->offset, &args.code);
    if (args.context->HandleException == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_4

// @f4 0x1423d9730  Scaleform/gfx/as3/obj/filters/as3_obj_filters_gradientbevelfilter.cpp:103
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_GradientBevelFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class GradientBevelFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GradientBevelFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_vftable;
    }
    static Pickable<GradientBevelFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class GradientBevelFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GradientBevelFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class GradientBevelFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d140 (TypeInfo "GradientBevelFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::GradientBevelFilter> ClassTraits::fl_filters::GradientBevelFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GradientBevelFilter> ctr(new (mh) GradientBevelFilter(vm, Scaleform_GFx_AS3_fl_filters_GradientBevelFilterCI));
    Pickable<InstanceTraits::fl_filters::GradientBevelFilter> itr(new (mh) InstanceTraits::fl_filters::GradientBevelFilter(vm, Scaleform_GFx_AS3_fl_filters_GradientBevelFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_MakeClassTraits

// @f4 0x1423d9810  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_22 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct ASStringNode {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct ASStringManager {
    uint8_t pad0[0x40];
    ASStringNode object;
};

struct StringManager {
    uint8_t pad0[0x208];
    ASStringManager* attachment;
};

struct VM {
    uint8_t pad0[0x10];
    StringManager* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct Frame {
    VM* object;
    void* target;
    ASStringNode* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_22(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_22

// @f4 0x1423d9880  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_5 {

struct ConvertResult
{
    bool ok;
    ConvertResult() {}
};

struct Value
{
    ConvertResult Scaleform_GFx_AS3_Value_Convert2UInt32(uint32_t* out) const;
};


struct DisplacementMapFilter : public HandlerBaseA, public HandlerBaseB
{
};

typedef void (DisplacementMapFilter::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_5;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    DisplacementMapFilter* handler;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool HandleException;
};

struct CallArgs
{
    VM* caller;
    void* data;
    uint32_t value;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_5_ulong(void* self, VM* vm, Owner* obj, void* result, uint32_t argc, const Value* argv)
{
    DisplacementMapFilter* handler = obj->handler;
    CallArgs args = { vm, result, 0 };
    if (argc > 0)
    {
        argv->Scaleform_GFx_AS3_Value_Convert2UInt32(&args.value);
    }
    if (!vm->HandleException)
    {
        (handler->*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_5)(args.data, args.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_5

// @f4 0x1423d99f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_6 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int Flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_6(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->Flags;
        target->Flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_6

// @f4 0x1423d9a60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:404
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_DropShadowFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class DropShadowFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DropShadowFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_vftable;
    }
    static Pickable<DropShadowFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class DropShadowFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DropShadowFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class DropShadowFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c5c8 (TypeInfo "DropShadowFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::DropShadowFilter> ClassTraits::fl_filters::DropShadowFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DropShadowFilter> ctr(new (mh) DropShadowFilter(vm, Scaleform_GFx_AS3_fl_filters_DropShadowFilterCI));
    Pickable<InstanceTraits::fl_filters::DropShadowFilter> itr(new (mh) InstanceTraits::fl_filters::DropShadowFilter(vm, Scaleform_GFx_AS3_fl_filters_DropShadowFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_MakeClassTraits

// @f4 0x1423d9b40  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BlurFilter_0 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_0;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_0)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BlurFilter_0

// @f4 0x1423d9bb0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_24_BitmapFilter {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t Bonus;
    char* value_VNumber;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_BevelFilter_24(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter(holder->value_VNumber + Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_24_BitmapFilter

// @f4 0x1423d9c60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_7 {

struct ConvertResult
{
    bool ok;
    ConvertResult() {}
};

struct Value
{
    ConvertResult Scaleform_GFx_AS3_Value_Convert2UInt32(uint32_t* out) const;
};


struct DisplacementMapFilter : public HandlerBaseA, public HandlerBaseB
{
};

typedef void (DisplacementMapFilter::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_7;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    DisplacementMapFilter* handler;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool HandleException;
};

struct CallArgs
{
    VM* caller;
    void* data;
    uint32_t value;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_7_ulong(void* self, VM* vm, Owner* obj, void* result, uint32_t argc, const Value* argv)
{
    DisplacementMapFilter* handler = obj->handler;
    CallArgs args = { vm, result, 0 };
    if (argc > 0)
    {
        argv->Scaleform_GFx_AS3_Value_Convert2UInt32(&args.value);
    }
    if (!vm->HandleException)
    {
        (handler->*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_7)(args.data, args.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_7

// @f4 0x1423d9cd0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_gradientglowfilter.cpp:103
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_MakeClassTraits {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable[];
extern const ObjectDefinition Scaleform_GFx_AS3_fl_filters_GradientGlowFilterCI;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void Scaleform_GFx_AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct VM
{
    MovieRoot* root;

    VM* Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_MakeClassTraits(MovieLoadContext* context);
};

VM* VM::Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_MakeClassTraits(MovieLoadContext* vm)
{
    MovieHeap* heap = vm->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(newRoot, vm, &Scaleform_GFx_AS3_fl_filters_GradientGlowFilterCI);
        newRoot->dispatch = Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_vftable;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(child, vm, &Scaleform_GFx_AS3_fl_filters_GradientGlowFilterCI);
        child->dispatch = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable;
    }
    else
        child = nullptr;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        Scaleform_GFx_AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_MakeClassTraits

// @f4 0x1423d9db0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_BlurFilter {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t value_VNumber;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BlurFilter_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BlurFilter)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_BlurFilter(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->value_VNumber;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BlurFilter(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BlurFilter_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_BlurFilter

// @f4 0x1423d9e40  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_BitmapData {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t StringManagerRef;
    uint64_t GC;
    uint64_t UI;
    uint64_t unk28;
    uint64_t MHeap;
    uint64_t XMLSupport_;
    uint64_t OpStack_pCurrent;
    uint64_t OpStack_pStack;
    uint64_t OpStack_pCurrentPage;
    uint64_t OpStack_pReserved;
    uint64_t unk60;
    uint64_t RegisterFile_pRF;
    uint64_t unk70;
    uint64_t RegisterFile_pCurrentPage;
    uint64_t RegisterFile_pReserved;
    uint64_t ScopeStack_Data_Data;
    uint64_t ScopeStack_Data_Size;
    uint64_t ScopeStack_Data_Policy;
    uint64_t ScopeStack_Data_pHeap;
    bool HandleException;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_BitmapData(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData_at_8, &l.obj);
    if (!l.ctx->HandleException) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_BitmapData

// @f4 0x1423d9ef0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BlurFilter_2 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_2;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_2)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_BlurFilter_2

// @f4 0x1423da010  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BlurFilter_3 {
struct VM {
    char pad[0xa8];
    uint8_t HandleException;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_BlurFilter_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_BlurFilter_3)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_BlurFilter_3(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->HandleException == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_BlurFilter_3(Scaleform_GFx_AS3_ThunkFunc1_Method_BlurFilter_3_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BlurFilter_3

// @f4 0x1423da0a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_Point {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_Point(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_Point

// @f4 0x1423da150  Scaleform/gfx/as3/obj/filters/as3_obj_filters_shaderfilter.cpp:76
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_ShaderFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class ShaderFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ShaderFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_vftable;
    }
    static Pickable<ShaderFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class ShaderFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ShaderFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class ShaderFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0daa0 (TypeInfo "ShaderFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::ShaderFilter> ClassTraits::fl_filters::ShaderFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ShaderFilter> ctr(new (mh) ShaderFilter(vm, Scaleform_GFx_AS3_fl_filters_ShaderFilterCI));
    Pickable<InstanceTraits::fl_filters::ShaderFilter> itr(new (mh) InstanceTraits::fl_filters::ShaderFilter(vm, Scaleform_GFx_AS3_fl_filters_ShaderFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_MakeClassTraits

// @f4 0x1423da230  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BlurFilter_4 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char HandleException;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int VS__1_VInt;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_BlurFilter_4(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4_at_8) + obj->offset, &args.code);
    if (args.context->HandleException == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BlurFilter_4

// @f4 0x1423da350  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_DropShadowFilter_0 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_0;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_0)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_DropShadowFilter_0

// @f4 0x1423da3c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BlurFilter_5 {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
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
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance BlurFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::BlurFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_BlurFilter_5)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::BlurFilter, 5, Value, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::BlurFilter* object = static_cast<Instances::fl_filters::BlurFilter*>(obj.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_BlurFilter_5)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BlurFilter_5

// @f4 0x1423da430  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_12 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct ASStringNode {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct ASStringManager {
    uint8_t pad0[0x40];
    ASStringNode object;
};

struct StringManager {
    uint8_t pad0[0x208];
    ASStringManager* attachment;
};

struct VM {
    uint8_t pad0[0x10];
    StringManager* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct Frame {
    VM* object;
    void* target;
    ASStringNode* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_12(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_12

// @f4 0x1423da4a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BlurFilter_BitmapFilter {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_BlurFilter_BitmapFilter(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BlurFilter_BitmapFilter

// @f4 0x1423da550  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_DropShadowFilter {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_DropShadowFilter_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_DropShadowFilter)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_DropShadowFilter(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_DropShadowFilter(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_DropShadowFilter_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_DropShadowFilter

// @f4 0x1423da6e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_DropShadowFilter_2 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_2;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_2)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_DropShadowFilter_2

// @f4 0x1423da750  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_14 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_14;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_14)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_14

// @f4 0x1423da7c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.cpp:102
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_BitmapFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BitmapFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_vftable;
    }
    static Pickable<BitmapFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BitmapFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class BitmapFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d080 (TypeInfo "BitmapFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BitmapFilter> ClassTraits::fl_filters::BitmapFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BitmapFilter> ctr(new (mh) BitmapFilter(vm, Scaleform_GFx_AS3_fl_filters_BitmapFilterCI));
    Pickable<InstanceTraits::fl_filters::BitmapFilter> itr(new (mh) InstanceTraits::fl_filters::BitmapFilter(vm, Scaleform_GFx_AS3_fl_filters_BitmapFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_MakeClassTraits

// @f4 0x1423da8a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_3 {
struct VM {
    char pad[0xa8];
    uint8_t HandleException;
};

struct Value {
    char pad[0x10];
    int64_t value_VNumber;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_3)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_3(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->value_VNumber;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->HandleException == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_3(Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_3_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_3

// @f4 0x1423da930  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_15 {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_15_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_15)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_15(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_15(Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_15_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_15

// @f4 0x1423da9c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:328
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_filters_GlowFilterCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class GlowFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GlowFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_vftable;
    }
    static Pickable<GlowFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class GlowFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GlowFilter(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_vftable;
    }
};
}}

namespace Classes { namespace fl_filters {
class GlowFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d0e0 (TypeInfo "GlowFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::GlowFilter> ClassTraits::fl_filters::GlowFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GlowFilter> ctr(new (mh) GlowFilter(vm, Scaleform_GFx_AS3_fl_filters_GlowFilterCI));
    Pickable<InstanceTraits::fl_filters::GlowFilter> itr(new (mh) InstanceTraits::fl_filters::GlowFilter(vm, Scaleform_GFx_AS3_fl_filters_GlowFilterCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_MakeClassTraits

// @f4 0x1423daaa0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_4 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_4;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_4)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_4

// @f4 0x1423dab10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_16 {
class __multiple_inheritance Listener;

struct VM
{
    void* movieState[21];
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    void* movie;
    Listener* listener;
};

struct Value
{
    uint32_t type;
    void* objectInterface;
    double number;
    double auxiliary;
};

union CallbackResult
{
    Value* value;
    double storage;
};

struct CallbackArguments
{
    VM* context;
    CallbackResult result;
    double number;
};

double Scaleform_GFx_NumberUtil_NaN();
extern void (Listener::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_16)(double*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_16_double(void* handler, VM* vm, const CallbackTarget* obj,
                  Value* result)
{
    Listener* listener = obj->listener;
    CallbackArguments args;
    args.context = vm;
    args.result.value = result;
    args.number = Scaleform_GFx_NumberUtil_NaN();

    (listener->*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_16)(&args.number);
    if (!args.context->blockCallbacks)
    {
        Value* value = args.result.value;
        const uint32_t type = value->type;
        value->number = args.number;
        value->type = (type & ~0x1bu) | 4;
        value->auxiliary = args.result.storage;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_16

// @f4 0x1423dab80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_5 {
struct VM {
    char pad[0xa8];
    uint8_t HandleException;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_5)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_5(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->HandleException == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_5(Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_5_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_5

// @f4 0x1423dac10  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_17 {
// A tagged script value: a five-bit type tag at +0 and the payload at +0x10.
struct ScriptValue {
    uint32_t type;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    double number;
};

// The object a script property belongs to.  While mirrorOnly is set the value
// stays on the mirror side and the property handler is not called.
struct PropertyOwner {
    uint8_t unk00[0xa8];
    uint8_t mirrorOnly;
};

// The mirror object the installed handler forwards the property write to.
struct PropertyMirror {
    void* unk00;
    void* unk08;
    char* target;
};

// The property write handed to the handler.
struct PropertyCall {
    PropertyOwner* owner;
    void* value;
    double number;
};

typedef void (*PropertyHandler)(char* target, void* value, double number);

// Installed by the UI layer: the handler, and the offset of the target inside
// the mirror it is called with.
extern PropertyHandler Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_17;
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_17_at_8;

double Scaleform_GFx_NumberUtil_NaN();
ScriptValue* Scaleform_GFx_AS3_Value_Convert2Number(ScriptValue* value, bool* read, double* out);

// Writes a script value as the Y scale of the property's mirror.
// src: STRING "scaleY"
void SetScaleY(void* self, PropertyOwner* vm, PropertyMirror* obj, void* result,
               uint32_t argc, ScriptValue* argv)
{
    char* target = obj->target;
    PropertyCall args;
    args.number = Scaleform_GFx_NumberUtil_NaN();
    args.owner = vm;
    args.value = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, reinterpret_cast<bool*>(&argc), &args.number);
    }
    if (vm->mirrorOnly == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_17(target + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_17_at_8, args.value, args.number);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_17

// @f4 0x1423daca0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_6 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_6;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_6)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_6

// @f4 0x1423dad10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_BitmapFilter {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct VM
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_BitmapFilter(void* unused, VM* ctx, Value* holder, void* target)
{
    struct Locals
    {
        VM* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplacementMapFilter_BitmapFilter

// @f4 0x1423dadc0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_7 {
struct DropShadowFilter;

struct VM {
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};


struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    DropShadowFilter* object;

    CheckResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;
};

struct InstanceBase0 {
    void* unk00;
};

struct InstanceBase1 {
    void* unk08;
};

struct DropShadowFilter : InstanceBase0, InstanceBase1 {
};

double Scaleform_GFx_NumberUtil_NaN();

extern void (DropShadowFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_7)(Value& result, double a0);

struct DefaultArgs1 {
    double a0;
    DefaultArgs1(double v0) : a0(v0) {}
};

struct UnboxArgs0 {
    VM& vm;
    Value& result;
    UnboxArgs0(VM& v, Value& r) : vm(v), result(r) {}
};

struct UnboxArgs1 : UnboxArgs0 {
    double a0;
    UnboxArgs1(VM& v, Value& r, unsigned argc, const Value* argv, const DefaultArgs1& defaults)
        : UnboxArgs0(v, r), a0(defaults.a0)
    {
        if (argc > 0)
            argv[0].Scaleform_GFx_AS3_Value_Convert2Number(a0);
    }
};

// Calls the bound one-number method on the instance held by the this value.
void Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_7(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    DropShadowFilter* object = obj.object;
    UnboxArgs1 args(vm, result, argc, argv, DefaultArgs1(Scaleform_GFx_NumberUtil_NaN()));
    if (!vm.IsException())
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_7)(args.result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_7

// @f4 0x1423dae50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_GlowFilter_0 {
union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_0;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* obj, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)obj->data.first;
    ScaleformNumberResult args;
    args.vm = vm;
    args.result = result;
    args.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_0)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_filters_GlowFilter_0

// @f4 0x1423daec0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_8 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    VU value;
};

struct Lookup {
    VM* context;
    Value* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_8(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DropShadowFilter_8

// @f4 0x1423daf30  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_GlowFilter {
struct VM {
    char pad[0xa8];
    uint8_t disabled;
};

struct Value {
    char pad[0x10];
    int64_t base;
};

struct Request {
    VM* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, VM* object, Value* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_GlowFilter_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_GlowFilter)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_GlowFilter(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    Request args;

    args.amount = Scaleform_GFx_NumberUtil_NaN(first, vm, obj);
    args.object = vm;
    args.target = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.amount);
    }
    if (vm->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_GlowFilter(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_GlowFilter_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_filters_GlowFilter

// @f4 0x1423dafc0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_9 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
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
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance DropShadowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::DropShadowFilter::*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_9)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::DropShadowFilter, 9, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::DropShadowFilter* object = static_cast<Instances::fl_filters::DropShadowFilter*>(obj.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_DropShadowFilter_9)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DropShadowFilter_9

// @f4 0x1423db090  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_BevelFilter {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_BevelFilter(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_BevelFilter

// @f4 0x1423db0b0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_BitmapFilter {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_BitmapFilter(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_BitmapFilter

// @f4 0x1423db0d0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_BlurFilter {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_BlurFilter(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_BlurFilter

// @f4 0x1423db0f0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_ColorMatrixFilter(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}

// @f4 0x1423db110  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_DisplacementMapFilter {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_DisplacementMapFilter(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_DisplacementMapFilter

// @f4 0x1423db130  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_DropShadowFilter {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_DropShadowFilter(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_DropShadowFilter

// @f4 0x1423db150  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_GlowFilter {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_GlowFilter(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_GlowFilter

// @f4 0x1423db170  Scaleform/gfx/as3/as3_marshalling.h:1201
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_fl_filters {
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* self, void* obj);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

extern "C" void Scaleform_GFx_AS3_ConvertUnsafe_fl_filters(void* to, RefCounted** from)
{
    RefCounted* obj = *from;
    if (obj != nullptr) {
        obj->flags = (obj->flags + 1) & 0x8fbfffff;
    }
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(to, obj);
    if (obj != nullptr && (reinterpret_cast<uintptr_t>(obj) & 1) == 0) {
        uint32_t flags = obj->flags;
        if ((flags & 0x3fffff) != 0) {
            obj->flags = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_fl_filters

// @f4 0x1423db4b0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_BevelFilter {
// Scaleform_GFx_AS3_Value_Pick_BevelFilter: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_BevelFilter(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_BevelFilter

// @f4 0x1423db4c0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_BitmapFilter {
// Scaleform_GFx_AS3_Value_Pick_BitmapFilter: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_BitmapFilter(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_BitmapFilter

// @f4 0x1423db4d0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_BlurFilter {
// Scaleform_GFx_AS3_Value_Pick_BlurFilter: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_BlurFilter(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_BlurFilter

// @f4 0x1423db4e0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_ColorMatrixFilter {
// Scaleform_GFx_AS3_Value_Pick_ColorMatrixFilter: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_ColorMatrixFilter(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_ColorMatrixFilter

// @f4 0x1423db4f0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_DisplacementMapFilter {
// Scaleform_GFx_AS3_Value_Pick_DisplacementMapFilter: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_DisplacementMapFilter(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_DisplacementMapFilter

// @f4 0x1423db500  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_DropShadowFilter {
// Scaleform_GFx_AS3_Value_Pick_DropShadowFilter: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_DropShadowFilter(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_DropShadowFilter

// @f4 0x1423db510  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_GlowFilter {
// Scaleform_GFx_AS3_Value_Pick_GlowFilter: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_GlowFilter(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_GlowFilter

// @f4 0x1423db520  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_filters {

struct Holder { char pad[1]; };
struct Value { char pad[1]; };

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value* target, Counted* value);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* value);

Holder* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_filters(Holder* self, Value* to, Counted** from)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(to, *from);
    Counted* value = *from;
    if (value)
    {
        if ((uintptr_t)value & 1)
        {
            *from = (Counted*)((uintptr_t)value - 1);
            return self;
        }
        if (value->refs & 0x3fffff)
        {
            --value->refs;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value);
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_filters

// @f4 0x1423db640  Scaleform/render/Render_Filters.h:235
namespace ns_Scaleform_Render_BevelFilter_ctor_uint {
// Scaleform::RefCountImplCore vftable
extern const void* const Scaleform_RefCountImplCore_vftable[];
// Scaleform::Render::BevelFilter vftable
extern const void* const Scaleform_Render_BevelFilter_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::BevelFilter vftable (Scaleform_Render_BevelFilter_vftable) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7BevelFilter.
        class __declspec(novtable) BevelFilter : public BlurFilterImpl
        {
        public:
            BevelFilter(float blurx = 4.0f, float blury = 4.0f, unsigned passes = 1);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x1423db640
        BevelFilter::BevelFilter(float blurx, float blury, unsigned passes) : BlurFilterImpl(Filter_Bevel)
        {
    *reinterpret_cast<const void* const**>(this) = Scaleform_Render_BevelFilter_vftable;
    Params.BlurX = blurx * 20.0f;
    Params.BlurY = blury * 20.0f;
    Params.Passes = passes;
    SetAngleDistance(0.7853982f, 80.0f);
    Params.Mode |= BlurFilterParams_Inner | BlurFilterParams_Highlight;
    Params.Colors[0].SetRGBA(0, 0, 0, 0xFF);
    Params.Colors[1].SetRGBA(0xFF, 0xFF, 0xFF, 0xFF);
        }
    }
}
}   // namespace ns_Scaleform_Render_BevelFilter_ctor_uint

// @f4 0x1423db750  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:447
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_ctor

// @f4 0x1423db780  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:425
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_ctor

// @f4 0x1423db7b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:88
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_ctor {
struct BevelFilter;
struct MemoryHeap;

struct BevelFilter
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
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
    virtual void* vf10(int, int);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_vftable[];
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);
void* Scaleform_Render_BevelFilter_ctor_uint(void*, float, float, int);

void* Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_ctor(BevelFilter* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_vftable;
    void* result2 = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x48, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = Scaleform_Render_BevelFilter_ctor_uint(result2, 4.0f, 4.0f, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_ctor

// @f4 0x1423db830  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.cpp:95
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_ctor

// @f4 0x1423db860  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.cpp:73
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_ctor

// @f4 0x1423db890  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.cpp:41
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_ctor {
struct BitmapFilter
{
	void** pVtable;
	char pad08[0x38];
	volatile unsigned __int64 uiValue;
};
extern void* Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(BitmapFilter* apThis);

BitmapFilter* Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_ctor(BitmapFilter* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_ctor

// @f4 0x1423db8c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilterquality.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_ctor

// @f4 0x1423db8f0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilterquality.cpp:38
namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_ctor {
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* self);
extern "C" void* Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_vftable;

struct BitmapFilterQuality {
    void* vtable;
    uint8_t unk08[0x48];
    uint32_t HIGH;
    uint32_t LOW;
    uint32_t MEDIUM;
};

extern "C" BitmapFilterQuality* Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_ctor(BitmapFilterQuality* self)
{
    Scaleform_GFx_AS3_Class_ctor(self);
    self->vtable = &Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_vftable;
    self->HIGH = 3;
    self->LOW = 1;
    self->MEDIUM = 2;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_ctor

// @f4 0x1423db930  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfiltertype.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_ctor

// @f4 0x1423db960  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfiltertype.cpp:38
namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_ctor {
// Constructor: runs the base constructor, installs the vtable and names the three modes "full", "inner", "outer".
// src: reasoned name unknown; kept as the placeholder.

struct BitmapFilterType {
    const void* vtable;
    uint8_t unk08[0x48];
    const char* FULL;
    const char* INNER;
    const char* OUTER;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_vftable[];   // the class vtable

void Scaleform_GFx_AS3_Class_ctor(BitmapFilterType* object);   // base constructor

BitmapFilterType* Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_ctor(BitmapFilterType* object)
{
    Scaleform_GFx_AS3_Class_ctor(object);
    object->vtable = Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_vftable;
    object->FULL = "full";
    object->INNER = "inner";
    object->OUTER = "outer";
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_ctor

// @f4 0x1423db9b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:189
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_ctor

// @f4 0x1423db9e0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:167
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_ctor

// @f4 0x1423dba10  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:52
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_ctor {
// Scaleform::RefCountImplCore vftable
extern const void* const Scaleform_RefCountImplCore_vftable[];
// Scaleform::Render::BlurFilter vftable
extern const void* const Scaleform_Render_BlurFilter_vftable[];
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter vftable
extern const void* const Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::BlurFilter vftable (Scaleform_Render_BlurFilter_vftable) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7BlurFilter.
        class __declspec(novtable) BlurFilter : public BlurFilterImpl
        {
        public:
            __forceinline BlurFilter(float blurx = 80.0f, float blury = 80.0f, unsigned passes = 1) : BlurFilterImpl(Filter_Blur)
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_Render_BlurFilter_vftable;
                Params.BlurX = blurx;
                Params.BlurY = blury;
                Params.Passes = passes;
            }
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace InstanceTraits
            {
                class Traits;
            }

            // Stand-in without virtuals: the AS3 vftables have no symbol-map names,
            // so the BlurFilter ctor stores its vftable (Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_vftable) by hand.
            class GASRefCountBase
            {
            public:
                const void* const* vfptr;
                void* pRCCRaw;
                unsigned __int64 RefCountRaw;
                void* pNextRoot;
                unsigned int RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public GASRefCountBase
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        void* pTraits;
                        void* pDynAttrsTable;
                        void* pUserDataHolder;
                    };
                }

                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    protected:
                        BitmapFilter(InstanceTraits::Traits& t) : fl::Object(t) {}

                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class BlurFilter : public BitmapFilter
                    {
                    protected:
                        BlurFilter(InstanceTraits::Traits& t);
                    };

                    // src: PC_PDB_2019 0x1423dba10
                    BlurFilter::BlurFilter(InstanceTraits::Traits& t) : BitmapFilter(t)
                    {
                        vfptr = Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_vftable;
                        FilterData = new Render::BlurFilter();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_ctor

// @f4 0x1423dbb00  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:194
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_ctor

// @f4 0x1423dbb30  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:172
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_ctor

// @f4 0x1423dbb60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:45
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor {
struct ColorMatrixFilter;
struct MemoryHeap;

struct ColorMatrixFilter
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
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
    virtual void* vf10(int, int);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_vftable[];
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);
void* Scaleform_Render_ColorMatrixFilter_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor(ColorMatrixFilter* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_vftable;
    void* result2 = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x68, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = Scaleform_Render_ColorMatrixFilter_ctor(result2);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor

// @f4 0x1423dbbd0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_convolutionfilter.cpp:88
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_ctor {
// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_ctor

// @f4 0x1423dbc00  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:430
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_ctor

// @f4 0x1423dbc30  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:408
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_ctor

// @f4 0x1423dbc60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:79
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_ctor {
// src: PC_PDB_2019 0x1423dbc60

extern "C" void  Scaleform_RefCountImpl_Release(void* p);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" char  Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_vftable[];   // fl_filters::DisplacementMapFilter vftable

// -------------------- AS3 side --------------------
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits {};
}
namespace Instances {
namespace fl {
class Object {
    void* m_vptr;
protected:
    Object(InstanceTraits::Traits& t);
};
}
namespace fl_filters {

class DisplacementMapFilter : public fl::Object {
public:
    char   pad[0x40 - 0x08];
    void*  m_pFilter;   // +0x40
    void*  MapBitmap;   // +0x48

    // ??0DisplacementMapFilter@fl_filters@Instances@AS3@GFx@Scaleform@@IEAA@AEAVTraits@InstanceTraits@345@@Z
    DisplacementMapFilter(InstanceTraits::Traits& t);
};

}
}
}
}
}

// -------------------- Render side --------------------
namespace Scaleform {
namespace Render {

class Image;

template <class T> class Point {
public:
    Point() : X(T(0)), Y(T(0)) {}
    Point(const Point& o) : X(o.X), Y(o.Y) {}
    T X, Y;
};

namespace DrawableImage { enum ChannelBits { CH_0 = 0, CH_1 = 1 }; }

class Color {
public:
    Color() : value(0) {}
    Color(const Color& o) : value(o.value) {}
    unsigned int value;
};

class DisplacementMapFilter {
public:
    enum DisplacementMode { DM_WRAP = 0, DM_CLAMP = 1 };
    // ??0DisplacementMapFilter@Render@Scaleform@@QEAA@PEAVImage@12@V?$Point@M@12@W4ChannelBits@DrawableImage@12@2W4DisplacementMode@012@MMVColor@12@@Z
    DisplacementMapFilter(Image*, Point<float>, DrawableImage::ChannelBits,
                          DrawableImage::ChannelBits, DisplacementMode, float, float, Color) throw();
};

}
}

// -------------------- target --------------------
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_filters {

DisplacementMapFilter::DisplacementMapFilter(InstanceTraits::Traits& t)
    : fl::Object(t)
{
    m_pFilter = 0;
    *(void**)this = Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_vftable;
    void** pMap = &MapBitmap;
    *pMap = 0;

    void* heap = Scaleform_Memory_pGlobalHeap;
    typedef void* (__fastcall *AllocFn)(void*, unsigned, unsigned);
    void* mem = ((AllocFn)(*(void***)heap)[0x50/8])(heap, 0x40, 0);

    void* newFilter = 0;
    if (mem) {
        Scaleform::Render::Point<float> pt;
        Scaleform::Render::Color col;
        newFilter = new (mem) Scaleform::Render::DisplacementMapFilter(
            (Scaleform::Render::Image*)0, pt,
            Scaleform::Render::DrawableImage::CH_1,
            Scaleform::Render::DrawableImage::CH_1,
            Scaleform::Render::DisplacementMapFilter::DM_WRAP, 0.0f, 0.0f, col);
    }

    void* old = m_pFilter;
    if (old) Scaleform_RefCountImpl_Release(old);
    m_pFilter = newFilter;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_ctor

// @f4 0x1423dbd10  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfiltermode.cpp:61
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_ctor

// @f4 0x1423dbd40  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfiltermode.cpp:39
namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_ctor {
struct DisplacementMapFilterMode
{
	void** pVtable;
	char pad08[0x48];
	void** CLAMP;
	void** COLOR;
	void** IGNORE;
	void** WRAP;
};
extern void* Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_vftable[];
void Scaleform_GFx_AS3_Class_ctor(DisplacementMapFilterMode* apThis);
extern void* str_clamp[];
extern void* str_color[];
extern void* str_ignore[];
extern void* str_wrap[];

DisplacementMapFilterMode* Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_ctor(DisplacementMapFilterMode* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_vftable;
	apThis->CLAMP = str_clamp;
	apThis->COLOR = str_color;
	apThis->IGNORE = str_ignore;
	apThis->WRAP = str_wrap;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_ctor

// @f4 0x1423dbd90  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:397
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_ctor

// @f4 0x1423dbdc0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:375
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_ctor

// @f4 0x1423dbdf0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:84
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_ctor {
struct DropShadowFilter;
struct MemoryHeap;

struct DropShadowFilter
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};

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
    virtual void* DestroyArena(int, int);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_vftable[];
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);
void* Scaleform_Render_ShadowFilter_ctor_uint(void*, float, float, float, float, int);

void* Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_ctor(DropShadowFilter* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_vftable;
    void* result2 = Scaleform_Memory_pGlobalHeap->DestroyArena(0 + 0x48, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = Scaleform_Render_ShadowFilter_ctor_uint(result2, 0.7853982f, 4.0f, 4.0f, 4.0f, 1);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_ctor

// @f4 0x1423dbe80  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:321
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_ctor

// @f4 0x1423dbeb0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:299
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_ctor

// @f4 0x1423dbee0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:72
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_ctor {
// Scaleform::RefCountImplCore vftable
extern const void* const Scaleform_RefCountImplCore_vftable[];
// Scaleform::Render::GlowFilter vftable
extern const void* const Scaleform_Render_GlowFilter_vftable[];
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter vftable
extern const void* const Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::GlowFilter vftable (Scaleform_Render_GlowFilter_vftable) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7GlowFilter.
        class __declspec(novtable) GlowFilter : public BlurFilterImpl
        {
        public:
            __forceinline GlowFilter(float blurx = 120.0f, float blury = 120.0f, float strength = 2.0f, unsigned passes = 1) : BlurFilterImpl(Filter_Glow)
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_Render_GlowFilter_vftable;
                Params.BlurX = blurx;
                Params.BlurY = blury;
                Params.Passes = passes;
                Params.Offset = Point<float>(0, 0);
                Params.Colors[0].SetRGBA(0xFF, 0, 0, 0xFF);
                Params.Strength = strength;
            }
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace InstanceTraits
            {
                class Traits;
            }

            // Stand-in without virtuals: the AS3 vftables have no symbol-map names,
            // so the GlowFilter ctor stores its vftable (Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_vftable) by hand.
            class GASRefCountBase
            {
            public:
                const void* const* vfptr;
                void* pRCCRaw;
                unsigned __int64 RefCountRaw;
                void* pNextRoot;
                unsigned int RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public GASRefCountBase
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        void* pTraits;
                        void* pDynAttrsTable;
                        void* pUserDataHolder;
                    };
                }

                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    protected:
                        BitmapFilter(InstanceTraits::Traits& t) : fl::Object(t) {}

                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter : public BitmapFilter
                    {
                    protected:
                        GlowFilter(InstanceTraits::Traits& t);
                    };

                    // src: PC_PDB_2019 0x1423dbee0
                    GlowFilter::GlowFilter(InstanceTraits::Traits& t) : BitmapFilter(t)
                    {
                        vfptr = Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_vftable;
                        FilterData = new Render::GlowFilter();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_ctor

// @f4 0x1423dbff0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_gradientbevelfilter.cpp:96
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_ctor

// @f4 0x1423dc020  Scaleform/gfx/as3/obj/filters/as3_obj_filters_gradientglowfilter.cpp:96
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_ctor

// @f4 0x1423dc050  Scaleform/gfx/as3/obj/filters/as3_obj_filters_shaderfilter.cpp:69
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_ctor {
class VM;
struct ClassInfo;

extern const void* Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_vftable[];

struct TraitsBase
{
    const void* const* vtable;  // 00
};

TraitsBase* Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(TraitsBase* self, VM& vm, const ClassInfo& info);

struct ShaderFilter : TraitsBase
{
    ShaderFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_ctor(VM& vm, const ClassInfo& info);
};

// Constructor: builds the base traits from the same arguments, then installs this class's vtable.
ShaderFilter* ShaderFilter::Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_ctor(VM& vm, const ClassInfo& ci)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
    vtable = Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_ctor

// @f4 0x1423dc080  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_filters {
struct VM
{
    char field_00[0xa8];
    uint8_t skip;
};

struct BitmapFilter
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    VM* context;
    void* target;
    BitmapFilter* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, BitmapFilter* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(BitmapFilter* object);

inline bool IsTagged(BitmapFilter* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(BitmapFilter* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_filters(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        BitmapFilter* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, object);
        Release(object);
    }
    BitmapFilter* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<BitmapFilter*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_filters

// @f4 0x1423dc120
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct BevelFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_dtor(BevelFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_dtor

// @f4 0x1423dc190
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void Scaleform_GFx_AS3_Instance_dtor(void* param);
}

void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_dtor(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    Scaleform_GFx_AS3_Instance_dtor(param);
}

// @f4 0x1423dc1c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct BitmapFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_dtor(BitmapFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_dtor

// @f4 0x1423dc230
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void Scaleform_GFx_AS3_Instance_dtor(void* param);
}

void Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_dtor(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    Scaleform_GFx_AS3_Instance_dtor(param);
}

// @f4 0x1423dc260
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct BitmapFilterQuality {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_dtor(BitmapFilterQuality* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_dtor

// @f4 0x1423dc2d0
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    void Release()
    {
        if ((refCount & 0x3FFFFF) != 0) {
            --refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// A counted reference to a collected object; bit 0 of the pointer marks a reference that does not count.
struct CollectedPointer {
    void Release()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }

    CollectedObject* object;
};

struct ScriptInstance {
    void Scaleform_GFx_AS3_Traits_dtor();
    void Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_dtor();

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
    CollectedPointer reference;
};

// Tears the instance down: drops its reference at 0xC8, then runs the base class's teardown.
void ScriptInstance::Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_dtor()
{
    reference.Release();
    Scaleform_GFx_AS3_Traits_dtor();
}

// @f4 0x1423dc340
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct BlurFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_dtor(BlurFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_dtor

// @f4 0x1423dc3b0
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void Scaleform_GFx_AS3_Instance_dtor(void* param);
}

void Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_dtor(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    Scaleform_GFx_AS3_Instance_dtor(param);
}

// @f4 0x1423dc3e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ColorMatrixFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_dtor(ColorMatrixFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_dtor

// @f4 0x1423dc450
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void Scaleform_GFx_AS3_Instance_dtor(void* param);
}

void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_dtor(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    Scaleform_GFx_AS3_Instance_dtor(param);
}

// @f4 0x1423dc480
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ConvolutionFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_dtor(ConvolutionFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_dtor

// @f4 0x1423dc4e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct DisplacementMapFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_dtor(DisplacementMapFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_dtor

// @f4 0x1423dc550
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_dtor {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_GFx_AS3_Instance_dtor(void* self);

struct DisplacementMapFilter {
    uint8_t unk00[0x40];
    void* ptr40;
    void* ptr48;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_dtor(DisplacementMapFilter* self)
{
    void* p = self->ptr48;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptr48 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v -= 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    if (self->ptr40 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr40);
    }
    Scaleform_GFx_AS3_Instance_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_dtor

// @f4 0x1423dc5a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_dtor {
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilterMode::~DisplacementMapFilterMode  // src: PDB 1.10.155

struct Traits  // src: PDB 1.10.155
{
    char unused[0x20];
    unsigned int RefCount;
};

struct DisplacementMapFilterMode  // src: PDB 1.10.155
{
    char unused[0xc8];
    Traits* ITraits;
};

void Scaleform_GFx_AS3_Traits_dtor(DisplacementMapFilterMode* self);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Traits* pObject);

void Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_dtor(DisplacementMapFilterMode* self)
{
    Traits* pObject = self->ITraits;
    if (pObject != nullptr)
    {
        if (((uintptr_t)pObject & 1) != 0)
        {
            self->ITraits = (Traits*)((char*)pObject - 1);
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        unsigned int RefCount = pObject->RefCount;
        if ((RefCount & 0x3FFFFF) != 0)
        {
            pObject->RefCount = RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_dtor

// @f4 0x1423dc610
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct DropShadowFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_dtor(DropShadowFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_dtor

// @f4 0x1423dc680
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_dtor {
void Scaleform_RefCountImpl_Release(void* object);

class Base_Scaleform_GFx_AS3_Instance_dtor
{
public:
    ~Base_Scaleform_GFx_AS3_Instance_dtor() throw();
    char pad[0x40];
};

class DropShadowFilter : public Base_Scaleform_GFx_AS3_Instance_dtor
{
public:
    void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_dtor();

    void* child;   // 0x40
};

void DropShadowFilter::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_dtor()
{
    if (child)
        Scaleform_RefCountImpl_Release(child);
    this->Base_Scaleform_GFx_AS3_Instance_dtor::~Base_Scaleform_GFx_AS3_Instance_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_dtor

// @f4 0x1423dc6b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct GlowFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_dtor(GlowFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_dtor

// @f4 0x1423dc720
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void Scaleform_GFx_AS3_Instance_dtor(void* param);
}

void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_dtor(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    Scaleform_GFx_AS3_Instance_dtor(param);
}

// @f4 0x1423dc750
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct GradientBevelFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_dtor(GradientBevelFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_dtor

// @f4 0x1423dc7b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct GradientGlowFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_dtor(GradientGlowFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_dtor

// @f4 0x1423dc810
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ShaderFilter {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_dtor(ShaderFilter* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_dtor

// @f4 0x1423dc870  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_operator_assign_AS3_Obj_Filters_All {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Filter_operator_assign_AS3_Obj_Filters_All(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Filter_operator_assign_AS3_Obj_Filters_All(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_operator_assign_AS3_Obj_Filters_All

// @f4 0x1423dc8b0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_filters {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* Scaleform_GFx_AS3_SPtr_operator_assign_fl_filters(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_filters

// @f4 0x1423dc9b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_scalar_deleting_dtor {
struct BevelFilter {
    char field_00[0xc8];
    int64_t tagged;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(BevelFilter* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
BevelFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_scalar_deleting_dtor(BevelFilter* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BevelFilter_scalar_deleting_dtor

// @f4 0x1423dca20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_scalar_deleting_dtor

// @f4 0x1423dca60
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_GFx_AS3_Instance_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct BevelFilter {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" BevelFilter* Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_scalar_deleting_dtor(BevelFilter* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk40);
    }
    Scaleform_GFx_AS3_Instance_dtor(self);
    if ((flags & 1) != 0) {
        void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x60 / 8]);
        func(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_scalar_deleting_dtor

// @f4 0x1423dcab0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_scalar_deleting_dtor {
struct BitmapFilter {
    char field_00[0xc8];
    int64_t tagged;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(BitmapFilter* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
BitmapFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_scalar_deleting_dtor(BitmapFilter* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilter_scalar_deleting_dtor

// @f4 0x1423dcb20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_scalar_deleting_dtor

// @f4 0x1423dcb60
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_GFx_AS3_Instance_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct BitmapFilter {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" BitmapFilter* Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_scalar_deleting_dtor(BitmapFilter* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk40);
    }
    Scaleform_GFx_AS3_Instance_dtor(self);
    if ((flags & 1) != 0) {
        void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x60 / 8]);
        func(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_scalar_deleting_dtor

// @f4 0x1423dcbb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_scalar_deleting_dtor {
struct BitmapFilterQuality {
    char field_00[0xc8];
    int64_t ITraits;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(BitmapFilterQuality* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
BitmapFilterQuality* Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_scalar_deleting_dtor(BitmapFilterQuality* object, uint32_t flags)
{
    int64_t tagged = object->ITraits;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->ITraits = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterQuality_scalar_deleting_dtor

// @f4 0x1423dcc20
namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterQuality_scalar_deleting_dtor

// @f4 0x1423dcc60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_scalar_deleting_dtor {
struct BitmapFilterType {
    char field_00[0xc8];
    int64_t ITraits;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(BitmapFilterType* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
BitmapFilterType* Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_scalar_deleting_dtor(BitmapFilterType* object, uint32_t flags)
{
    int64_t tagged = object->ITraits;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->ITraits = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BitmapFilterType_scalar_deleting_dtor

// @f4 0x1423dccd0
namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_BitmapFilterType_scalar_deleting_dtor

// @f4 0x1423dcd10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_scalar_deleting_dtor {
struct BlurFilter {
    char field_00[0xc8];
    int64_t tagged;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(BlurFilter* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
BlurFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_scalar_deleting_dtor(BlurFilter* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_BlurFilter_scalar_deleting_dtor

// @f4 0x1423dcd80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_scalar_deleting_dtor

// @f4 0x1423dcdc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_scalar_deleting_dtor {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Realloc();
    virtual void Free(void* object);  // 0C
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct SharedData;
void Scaleform_RefCountImpl_Release(SharedData* data);

struct BlurFilter;
void Scaleform_GFx_AS3_Instance_dtor(BlurFilter* object);

struct BlurFilter
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SharedData* data;  // 40

    BlurFilter* Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_scalar_deleting_dtor(uint32_t flags);
};

BlurFilter* BlurFilter::Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_scalar_deleting_dtor(uint32_t flags)
{
    if (data)
        Scaleform_RefCountImpl_Release(data);
    Scaleform_GFx_AS3_Instance_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_scalar_deleting_dtor

// @f4 0x1423dce10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_scalar_deleting_dtor {
struct ColorMatrixFilter {
    char field_00[0xc8];
    int64_t tagged;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(ColorMatrixFilter* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
ColorMatrixFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_scalar_deleting_dtor(ColorMatrixFilter* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ColorMatrixFilter_scalar_deleting_dtor

// @f4 0x1423dce80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_scalar_deleting_dtor

// @f4 0x1423dcec0
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_scalar_deleting_dtor {
// Forward declarations for Scaleform types (not in shared headers)

struct Scaleform__Render__Filter; // src: PDB 1.10.155

struct Scaleform__GFx__AS3__Instance // src: PDB 1.10.155
{
    // Instance base — destructor at Scaleform_GFx_AS3_Instance_dtor
};

void Scaleform_GFx_AS3_Instance_dtor(Scaleform__GFx__AS3__Instance* pInstance); // src: PDB 1.10.155
void Scaleform_RefCountImpl_Release(Scaleform__Render__Filter* pFilter); // src: PDB 1.10.155

struct ColorMatrixFilter // src: PDB 1.10.155
    : Scaleform__GFx__AS3__Instance
{
    char        pad_00[0x40];
    Scaleform__Render__Filter* pObject; // offset 0x40
};

struct Scaleform__Memory__GlobalHeap // src: PDB 1.10.155
{
    __int64* vtable;
};
extern Scaleform__Memory__GlobalHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::`scalar deleting destructor' // src: PDB 1.10.155
ColorMatrixFilter* Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_scalar_deleting_dtor(
    ColorMatrixFilter* pThis, int a2)
{
    Scaleform__Render__Filter* pObject = pThis->pObject;
    if (pObject != nullptr)
        Scaleform_RefCountImpl_Release(pObject);
    Scaleform_GFx_AS3_Instance_dtor(pThis);
    if ((a2 & 1) != 0)
    {
        Scaleform__Memory__GlobalHeap* pHeap = Scaleform_Memory_pGlobalHeap;
        void (*pFree)(Scaleform__Memory__GlobalHeap*, void*) =
            (void (*)(Scaleform__Memory__GlobalHeap*, void*))pHeap->vtable[0x60 / 8];
        pFree(pHeap, pThis);
    }
    return pThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_scalar_deleting_dtor

// @f4 0x1423dcf10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_scalar_deleting_dtor {
struct ConvolutionFilter {
    char field_00[0xc8];
    int64_t ITraits;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(ConvolutionFilter* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
ConvolutionFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_scalar_deleting_dtor(ConvolutionFilter* object, uint32_t flags)
{
    int64_t tagged = object->ITraits;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->ITraits = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ConvolutionFilter_scalar_deleting_dtor

// @f4 0x1423dcf80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_scalar_deleting_dtor {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct GcPointer
{
    uintptr_t taggedObject;

    void Release()
    {
        const uintptr_t value = taggedObject;
        if (value)
        {
            if (value & 1)
            {
                taggedObject = value - 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(value);
                const uint32_t state = object->referenceState;
                if (state & 0x3fffff)
                {
                    object->referenceState = state - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
};


struct ScriptObject
{
    std::aligned_storage<0xb8, 8>::type objectState;
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(ScriptObject* object);

struct DisplacementMapFilter : ScriptObject
{
    std::aligned_storage<0x10, 8>::type linkState;
    GcPointer linkedObject;
    DisplacementMapFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_scalar_deleting_dtor(uint32_t destroyFlags);
};

DisplacementMapFilter* DisplacementMapFilter::Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_scalar_deleting_dtor(uint32_t destroyFlags)
{
    linkedObject.Release();
    Scaleform_GFx_AS3_Traits_dtor(this);
    if (destroyFlags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilter_scalar_deleting_dtor

// @f4 0x1423dcff0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_scalar_deleting_dtor

// @f4 0x1423dd030
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scalar_deleting_dtor {
uint64_t Scaleform_GFx_AS3_Instance_dtor(uint64_t);
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Free(uint64_t) = 0;
};
uint64_t Scaleform_RefCountImpl_Release(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value131 == 0)) {
        if (!((static_cast<uint8_t>(value131) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value131 - 0x1;
        } else {
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(value131 + 0x20);
            if (!((value391 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value131 + 0x20) = (value391 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value131);
            }
        }
    }
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value591 == 0)) {
        Scaleform_RefCountImpl_Release(value591);
    }
    Scaleform_GFx_AS3_Instance_dtor(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value871 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
        reinterpret_cast<MemoryHeap*>(value871)->Free(arg1);
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scalar_deleting_dtor

// @f4 0x1423dd0b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_scalar_deleting_dtor {
struct DisplacementMapFilterMode {
    char field_00[0xc8];
    int64_t ITraits;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(DisplacementMapFilterMode* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
DisplacementMapFilterMode* Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_scalar_deleting_dtor(DisplacementMapFilterMode* object, uint32_t flags)
{
    int64_t tagged = object->ITraits;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->ITraits = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DisplacementMapFilterMode_scalar_deleting_dtor

// @f4 0x1423dd120
namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_filters_DisplacementMapFilterMode_scalar_deleting_dtor

// @f4 0x1423dd160
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_scalar_deleting_dtor {
struct DropShadowFilter {
    char field_00[0xc8];
    int64_t tagged;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(DropShadowFilter* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
DropShadowFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_scalar_deleting_dtor(DropShadowFilter* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_DropShadowFilter_scalar_deleting_dtor

// @f4 0x1423dd1d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_scalar_deleting_dtor

// @f4 0x1423dd210
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_scalar_deleting_dtor {
struct Attachment;
struct Object;

struct MemoryHeap
{
    virtual void Destroy();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void* Allocate(size_t bytes);
    virtual void* AllocateAligned(size_t bytes, size_t alignment);
    virtual void* Reallocate(void* memory, size_t bytes);
    virtual void FreeAligned(void* memory);
    virtual size_t AllocationSize(const void* memory);
    virtual void Collect();
    virtual void Lock();
    virtual void Unlock();
    virtual void Report();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(Attachment* attachment);
void Scaleform_GFx_AS3_Instance_dtor(Object* object);

Object* Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    const size_t attachmentOffset = 0x40;
    Attachment* attachment = *reinterpret_cast<Attachment**>(
        reinterpret_cast<unsigned char*>(object) + attachmentOffset);
    if (attachment)
        Scaleform_RefCountImpl_Release(attachment);
    Scaleform_GFx_AS3_Instance_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_scalar_deleting_dtor

// @f4 0x1423dd260
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_scalar_deleting_dtor {
// Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_scalar_deleting_dtor: releases a tagged reference held by an owner and notifies the tracking manager.

void Scaleform_GFx_AS3_Traits_dtor(void* self);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* ref);

// Object whose intrusive reference count lives at offset 0x20.
struct Traits {
    uint32_t unk00, unk04, CreateArena, unk0c;
    uint32_t DestroyArena, unk14, unk18, unk1c;
    uint32_t refCount; // +0x20
};

// Manager notified when a reference is dropped; the notification is virtual slot 0x60.
class MemoryHeap {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void NotifyDropped(void* owner); // +0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlowFilter {
    uint64_t unk00, CreateArena, DestroyArena, unk18;
    uint64_t CreateHeap, SetLimitHandler, SetLimit, unk38;
    uint64_t Release, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8;
    uint64_t unkc0;
    Traits* ref; // +0xc8
};

GlowFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_scalar_deleting_dtor(GlowFilter* self, int notify) {
    Traits* ref = self->ref;
    if (ref) {
        if ((uintptr_t)ref & 1) {
            self->ref = (Traits*)((uintptr_t)ref - 1);
        } else if (ref->refCount & 0x3fffff) {
            --ref->refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ref);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (notify & 1)
        Scaleform_Memory_pGlobalHeap->NotifyDropped(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GlowFilter_scalar_deleting_dtor

// @f4 0x1423dd2d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_scalar_deleting_dtor

// @f4 0x1423dd310
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_scalar_deleting_dtor {
void Scaleform_RefCountImpl_Release(void* object);

class MemoryHeap
{
public:
    virtual void v0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void v9();
    virtual void v10();
    virtual void Realloc();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Base_Scaleform_GFx_AS3_Instance_dtor
{
public:
    ~Base_Scaleform_GFx_AS3_Instance_dtor() throw();
    char pad[0x40];
};

class GlowFilter : public Base_Scaleform_GFx_AS3_Instance_dtor
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_scalar_deleting_dtor(uint32_t flags);

    void* child;   // 0x40
};

void* GlowFilter::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_scalar_deleting_dtor(uint32_t flags)
{
    if (child)
        Scaleform_RefCountImpl_Release(child);
    this->Base_Scaleform_GFx_AS3_Instance_dtor::~Base_Scaleform_GFx_AS3_Instance_dtor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_scalar_deleting_dtor

// @f4 0x1423dd360
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_scalar_deleting_dtor {
struct GradientBevelFilter {
    char field_00[0xc8];
    int64_t ITraits;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(GradientBevelFilter* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
GradientBevelFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_scalar_deleting_dtor(GradientBevelFilter* object, uint32_t flags)
{
    int64_t tagged = object->ITraits;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->ITraits = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientBevelFilter_scalar_deleting_dtor

// @f4 0x1423dd3d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_scalar_deleting_dtor {
struct GradientGlowFilter {
    char field_00[0xc8];
    int64_t ITraits;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(GradientGlowFilter* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
GradientGlowFilter* Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_scalar_deleting_dtor(GradientGlowFilter* object, uint32_t flags)
{
    int64_t tagged = object->ITraits;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->ITraits = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_GradientGlowFilter_scalar_deleting_dtor

// @f4 0x1423dd440
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_scalar_deleting_dtor {
// Scaleform AS3 reference-counted object; a stored pointer with bit 0 set is a weak
// (non-owning) reference and is released by clearing that bit.  // src: PDB 1.10.155
struct Traits
{
    void** vfTable;
    void* pRCC;
    Traits* pNext;
    Traits* pPrev;
    unsigned int RefCount;
};

// Class-traits object: its payload holds the instance traits at 0xc8.  // src: PDB 1.10.155
struct ShaderFilter
{
    unsigned char traitsData[0xc8];
    Traits* ITraits;
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // src: PDB 1.10.155 pGlobalHeap

void Scaleform_GFx_AS3_Traits_dtor(ShaderFilter* self);      // src: PDB 1.10.155 Traits::~Traits
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Traits* self);   // src: PDB 1.10.155 ReleaseInternal

// Scalar deleting destructor of the ShaderFilter class traits.  // src: PDB 1.10.155
void* Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_scalar_deleting_dtor(ShaderFilter* self, int flags)
{
    Traits* itraits = self->ITraits;

    if (itraits != nullptr)
    {
        if (((unsigned __int64)itraits & 1) != 0)
        {
            self->ITraits = (Traits*)((char*)itraits - 1);
        }
        else
        {
            unsigned int refCount = itraits->RefCount;

            if ((refCount & 0x3FFFFF) != 0)
            {
                itraits->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(itraits);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_filters_ShaderFilter_scalar_deleting_dtor

// @f4 0x1423dda70  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_AS3Constructor {
struct ArrayTraits
{
    std::aligned_storage<0x70, 8>::type traitState;
    uint64_t attributes;
    uint32_t type;
};

struct ScriptArray
{
    std::aligned_storage<0x28, 8>::type objectState;
    const ArrayTraits* traits;
};

struct Value
{
    uint32_t flags;
    void* reference;
    ScriptArray* object;
    uint64_t extra;
};

struct ColorMatrixFilter;

void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixSet(ColorMatrixFilter* filter, Value* result, ScriptArray* entries);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_AS3Constructor(ColorMatrixFilter* filter, uint32_t argc, const Value* argv)
{
    if (!argc)
        return;
    const uint32_t type = argv->flags & 0x1f;
    if (type < 12 || type > 15)
        return;

    ScriptArray* entries = argv->object;
    if (!entries || entries->traits->type != 7)
        return;

    const uint8_t attributes = static_cast<uint8_t>(entries->traits->attributes);
    if ((static_cast<uint8_t>(~(attributes >> 5)) & 1) == 0)
        return;

    Value result;
    result.flags = 0;
    result.reference = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixSet(filter, &result, entries);

    const uint32_t flags = result.flags;
    if (static_cast<int32_t>(flags & 0x1f) > 9)
    {
        if ((flags & 0x200) ? true : false)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_AS3Constructor

// @f4 0x1423dde90  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:282
#pragma push_macro("SF_DEGTORAD")
#pragma push_macro("SF_MATH_PI")
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_AS3Constructor {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Filters/AS3_Obj_Filters_DropShadowFilter.cpp (AS3Constructor and the
//      inline setters it calls), Src/GFx/AS3/AS3_Value.h, Src/Render/Render_Filters.h, Render_FilterParams.h,
//      Render_Color.h (reduced to what this one function needs)
// src: Kernel/SF_Alg.h (Min, Max, Clamp), Kernel/SF_Math.h (SF_MATH_PI, SF_DEGTORAD), Render/Render_Twips.h
//      (PixelsToTwips), Render/Render_Types2D.h (Point)
// src: PC_PDB_2019 0x1423dde90 (unit AS3_Obj_Filters_All.obj). The game's build is older than 4.3.28: the line map
//      shows ten argument conversions and no argc >= 12 check, hide is never read from argv, and the listing shows
//      the mode setters only OR their flag in (no clearing), so hideObjectSet(result, false) emits no code (line 311).
extern "C" float __cdecl cosf(float);
extern "C" float __cdecl sinf(float);

namespace Scaleform {
typedef unsigned char       UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef double              Double;
}

namespace Scaleform { namespace Alg {

template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }

template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }

template <typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }

}}

namespace Scaleform { namespace Render {

template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }

struct Rgb32
{
    UByte Blue;
    UByte Green;
    UByte Red;
    UByte Alpha;
};

class Color
{
public:
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };

    inline UByte GetAlpha() const               { return Channels.Alpha; }
    inline void  SetAlpha(UByte a)              { Channels.Alpha = a; }
    inline void  SetColor(UInt32 raw, UByte a8) { Raw = raw; SetAlpha(a8); }
};

template <class T>
class Point
{
public:
    T   x;
    T   y;

    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }

    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }

    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};

typedef Point<float> PointF;

struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_Knockout       = 0x10,
        Mode_Inner          = 0x20,
        Mode_HideObject     = 0x40
    };

    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];

    static PointF CalcOffsetByAngleDistance(float angle, float distance)
    {
        return PointF(cosf(angle) * distance, sinf(angle) * distance);
    }
};

class Filter
{
public:
    virtual ~Filter();
protected:
    int         RefCount;
    int         Type;
    bool        Frozen;
};

class BlurFilterImpl : public Filter
{
public:
    BlurFilterParams& GetParams()   { return Params; }
    float   GetDistance() const     { return Distance; }
    float   GetAngle() const        { return Angle; }

    void  SetAngleDistance(float angle, float distance)
    {
        Angle = angle;
        Distance = distance;
        Params.Offset = BlurFilterParams::CalcOffsetByAngleDistance(angle, distance);
    }

protected:
    BlurFilterParams Params;
    float            Distance, Angle;
};

class ShadowFilter : public BlurFilterImpl
{
};

}}

#define SF_MATH_PI                     (double(3.14159265358979323846))
#define SF_DEGTORAD(d)                 (double(d)*(SF_MATH_PI)/(double(180.0)))

namespace Scaleform { namespace GFx { namespace AS3
{
class WeakProxy;

class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
    CheckResult(const CheckResult& other)
        : Result(other.Result)
    {
    }
    ~CheckResult()
    {
    }

public:
    operator bool() const
    {
        return Result;
    }
    bool operator !() const
    {
        return !Result;
    }
private:
    bool Result;
};

class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

    CheckResult Convert2Number(Number& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    CheckResult Convert2Int32(SInt32& result) const;
    bool Convert2Boolean() const;

    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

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

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };

    UInt32  Flags;
    Extra   Bonus;
    void*   value_1;
    void*   value_2;
};

namespace Instances { namespace fl_filters
{
    class BitmapFilter
    {
    protected:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        char            Instance_pad[0x38];
        Render::Filter* FilterData;     // Ptr<Render::Filter>
    };

    class DropShadowFilter : public BitmapFilter
    {
    protected:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        Render::ShadowFilter* GetShadowFilterData() const
        {
            return static_cast<Render::ShadowFilter*>(FilterData);
        }
    public:
        void alphaSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().Colors[0].SetAlpha((UByte)(value * 255));
        }
        void angleSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->SetAngleDistance((float)SF_DEGTORAD((float)value), GetShadowFilterData()->GetDistance());
        }
        void blurXSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().BlurX = Render::PixelsToTwips((float)value);
        }
        void blurYSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().BlurY = Render::PixelsToTwips((float)value);
        }
        void colorSet(const Value& result, UInt32 value)
        {
            Render::Color& c = GetShadowFilterData()->GetParams().Colors[0];
            c.SetColor(value, c.GetAlpha());
        }
        void distanceSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->SetAngleDistance(GetShadowFilterData()->GetAngle(), Render::PixelsToTwips((float)value));
        }
        void hideObjectSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_HideObject : 0);
        }
        void innerSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_Inner : 0);
        }
        void knockoutSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_Knockout : 0);
        }
        void qualitySet(const Value& result, SInt32 value)
        {
            GetShadowFilterData()->GetParams().Passes = Alg::Clamp<unsigned>(value, 0, 15);
        }
        void strengthSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().Strength = (float)value;
        }
    };

    void DropShadowFilter::AS3Constructor(unsigned argc, const Value* argv)
    {
        Value::Number dist(4), angl(45);
        UInt32 color(0);
        Value::Number alpha(1), blurX(4), blurY(4), stren(1);
        SInt32 qual(1);
        bool inner(false), knock(false), hide(false);

        if ( argc >= 1 && !argv[0].Convert2Number(dist)) return;
        if ( argc >= 2 && !argv[1].Convert2Number(angl)) return;
        if ( argc >= 3 && !argv[2].Convert2UInt32(color)) return;
        if ( argc >= 4 && !argv[3].Convert2Number(alpha)) return;
        if ( argc >= 5 && !argv[4].Convert2Number(blurX)) return;
        if ( argc >= 6 && !argv[5].Convert2Number(blurY)) return;
        if ( argc >= 7 && !argv[6].Convert2Number(stren)) return;
        if ( argc >= 8 && !argv[7].Convert2Int32(qual)) return;
        if ( argc >= 9 ) inner = argv[8].Convert2Boolean();
        if ( argc >= 10 ) knock = argv[9].Convert2Boolean();

        Value result;
        distanceSet(result, dist);
        angleSet(result, angl);
        colorSet(result, color);
        alphaSet(result, alpha);
        blurXSet(result, blurX);
        blurYSet(result, blurY);
        strengthSet(result, stren);
        qualitySet(result, qual);
        innerSet(result, inner);
        knockoutSet(result, knock);
        hideObjectSet(result, hide);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_AS3Constructor
#pragma pop_macro("SF_DEGTORAD")
#pragma pop_macro("SF_MATH_PI")

// @f4 0x1423de1f0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:224
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_AS3Constructor {
namespace Scaleform
{
    typedef size_t UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImplCore
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float unk3c;
            float unk40;
        };

        class GlowFilter : public BlurFilterImpl
        {
        };
    }
    class MemoryHeap;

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
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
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

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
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

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }


                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter : public BitmapFilter
                    {
                    public:
                        void alphaSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void blurXSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetGlowFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void innerSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Inner : 0; }
                        void knockoutSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualitySet(const Value& result, long value) { GetGlowFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void strengthSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Strength = (float)value; }

                        Render::GlowFilter* GetGlowFilterData() const { return static_cast<Render::GlowFilter*>(FilterData.GetPtr()); }

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                    };

                    // src: PC_PDB_2019 0x1423de1f0
                    void GlowFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        unsigned long color = 0xFF0000;
                        double alpha = 1.0;
                        double blurX = 6.0;
                        double blurY = 6.0;
                        double stren = 2.0;
                        long qual = 1;
                        bool inner = false;
                        bool knockout = false;

                        if (argc >= 1 && !argv[0].Convert2UInt32(color))
                            return;
                        if (argc >= 2 && !argv[1].Convert2Number(alpha))
                            return;
                        if (argc >= 3 && !argv[2].Convert2Number(blurX))
                            return;
                        if (argc >= 4 && !argv[3].Convert2Number(blurY))
                            return;
                        if (argc >= 5 && !argv[4].Convert2Number(stren))
                            return;
                        if (argc >= 6 && !argv[5].Convert2Int32(qual))
                            return;
                        if (argc >= 7)
                            inner = argv[6].Convert2Boolean();
                        if (argc >= 8)
                            knockout = argv[7].Convert2Boolean();

                        Value result;
                        colorSet(result, color);
                        alphaSet(result, alpha);
                        blurXSet(result, blurX);
                        blurYSet(result, blurY);
                        strengthSet(result, stren);
                        qualitySet(result, qual);
                        innerSet(result, inner);
                        knockoutSet(result, knockout);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_AS3Constructor

// @f4 0x1423de440  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.h:101
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_GetBevelFilterData {
struct BevelFilter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_GetBevelFilterData(BevelFilter* self) {
    return self->unk40;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_GetBevelFilterData

// @f4 0x1423de450  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.h:95
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_GetBlurFilterData {
struct BlurFilter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* GetBlurFilterData();
};

void* BlurFilter::GetBlurFilterData() {
    return unk40;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_GetBlurFilterData

// @f4 0x1423de460  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.h:94
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_GetColorMatrixFilterData {
struct ColorMatrixFilter {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* GetColorMatrixFilterData();
};

void* ColorMatrixFilter::GetColorMatrixFilterData() {
    return unk40;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_GetColorMatrixFilterData

// @f4 0x1423de470  Scaleform/render/Render_Color.h:213
// A 24-bit id held in a 4-byte struct.
struct Id24
{
	unsigned int m_value;  // 00
};

// An object whose low 24 bits of the word at +0 are its id.
struct PackedIdHolder
{
	unsigned int m_packed;  // 00

	Id24 Scaleform_Render_Color_GetColorRGB() const;
};

// Returns the id as a struct (through the hidden result pointer).
Id24 PackedIdHolder::Scaleform_Render_Color_GetColorRGB() const
{
	Id24 result;
	result.m_value = m_packed & 0xFFFFFF;
	return result;
}

// @f4 0x1423de480  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.h:115
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_GetDisplacementMapFilterData {
struct DisplacementMapFilter {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    void* unk40;
    void* GetDisplacementMapFilterData();
};

void* DisplacementMapFilter::GetDisplacementMapFilterData() {
    return unk40;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_GetDisplacementMapFilterData

// @f4 0x1423de490  Scaleform/render/Render_Filters.h:119
namespace ns_Scaleform_Render_BlurFilterImpl_GetDistance {
struct BlurFilterImpl {
    char m_pad[0x3c];
    float Distance;
    float GetDistance();
};

float BlurFilterImpl::GetDistance() { return Distance; }
}   // namespace ns_Scaleform_Render_BlurFilterImpl_GetDistance

// @f4 0x1423de4a0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.h:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_GetGlowFilterData {
struct GlowFilter {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    void* unk40;
    void* GetGlowFilterData();
};

void* GlowFilter::GetGlowFilterData() {
    return unk40;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_GetGlowFilterData

// @f4 0x1423de4b0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_BevelFilter {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Pickable_GetPtr_BevelFilter(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_BevelFilter

// @f4 0x1423de4c0  Scaleform/kernel/SF_RefCount.h:339
__int64 Scaleform_Pickable_GetPtr_BitmapFilter(const __int64* value)
{
    return *value;
}

// @f4 0x1423de4d0  Scaleform/kernel/SF_RefCount.h:339
__int64 Scaleform_Pickable_GetPtr_BlurFilter(const __int64* value)
{
    return *value;
}

// @f4 0x1423de4e0  Scaleform/kernel/SF_RefCount.h:339
__int64 Scaleform_Pickable_GetPtr_ColorMatrixFilter(const __int64* value)
{
    return *value;
}

// @f4 0x1423de4f0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_DisplacementMapFilter {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Pickable_GetPtr_DisplacementMapFilter(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_DisplacementMapFilter

// @f4 0x1423de500  Scaleform/kernel/SF_RefCount.h:339
__int64 Scaleform_Pickable_GetPtr_DropShadowFilter(const __int64* value)
{
    return *value;
}

// @f4 0x1423de510  Scaleform/kernel/SF_RefCount.h:339
__int64 Scaleform_Pickable_GetPtr_GlowFilter(const __int64* value)
{
    return *value;
}

// @f4 0x1423de520  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.h:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_GetShadowFilterData {
struct DropShadowFilter {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    void* unk40;
    void* GetShadowFilterData();
};

void* DropShadowFilter::GetShadowFilterData() {
    return unk40;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_GetShadowFilterData

// @f4 0x1423de530  Scaleform/gfx/as3/as3_marshalling.h:2170
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_filters {
struct Inner
{
    uint8_t unk00[0x10];
    void* value; // 0x10
};

struct Object
{
    void* Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_filters() const;

    Inner* inner; // 0x00
};

// Returns the inner object's value.
void* Object::Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_filters() const
{
    return inner->value;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_filters

// @f4 0x1423de540  Scaleform/gfx/as3/as3_marshalling.h:2165
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_fl_filters {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_GFx_AS3_UnboxArgV0_GetVM_fl_filters(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_fl_filters

// @f4 0x1423de550  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:137
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_IsValidArrayObject {
struct Data
{
    uint8_t  unk00[0x70];
    volatile uint8_t flags; // 0x70, bit 5

    bool IsNotBit5() const
    {
        uint8_t f = ~(flags >> 5);
        return f & 1;
    }
    uint8_t  unk71[7];
    int32_t  kind;  // 0x78
};

struct Inner
{
    uint8_t         unk00[0x28];
    Data* data; // 0x28
};

struct Value
{
    uint32_t         type;  // 0x00, low 5 bits
    uint8_t          unk04[0xc];
    Inner* inner; // 0x10
};

struct ColorMatrixFilter
{
    bool Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_IsValidArrayObject(const Value* ref) const;
};

bool ColorMatrixFilter::Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_IsValidArrayObject(const Value* v) const
{
    bool result = false;
    switch (v->type & 0x1f)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        if (v->inner)
        {
            Data* data = v->inner->data;
            if (data->kind == 7)
            {
                if (data->IsNotBit5())
                {
                    result = true;
                }
            }
        }
        break;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_IsValidArrayObject

// @f4 0x1423de590  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.h:304
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_MakeInstance

// @f4 0x1423de5e0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h:129
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_MakeInstance {
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint64_t, uint64_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_vftable[];

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_MakeInstance(uint64_t arg1, uint64_t t)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(callResult1, t);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_vftable);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_MakeInstance

// @f4 0x1423de660  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.h:172
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}

// @f4 0x1423de6b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.h:138
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_MakeInstance

// @f4 0x1423de700  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.h:267
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_MakeInstance

// @f4 0x1423de750  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.h:288
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_MakeInstance

// @f4 0x1423de7a0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.h:246
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}

// @f4 0x1423de7f0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:432
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BevelFilter_MakeObject

// @f4 0x1423de830  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.cpp:80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_MakeObject {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* self);
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void* self, void* arg);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Object(void* self, void* arg);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_vftable;

extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_MakeObject(void* self, void* result, void* t)
{
    void* r = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (r != nullptr) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(r, t);
        *static_cast<void**>(r) = &Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_vftable;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(r) + 0x40) = 0;
    } else {
        r = nullptr;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, r);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BitmapFilter_MakeObject

// @f4 0x1423de890  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:174
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_BlurFilter_MakeObject

// @f4 0x1423de8d0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:179
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_filters_ColorMatrixFilter_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Object(destination, found);
}

// @f4 0x1423de910  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:415
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DisplacementMapFilter_MakeObject

// @f4 0x1423de950  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:382
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_DropShadowFilter_MakeObject

// @f4 0x1423de990  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:306
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_MakeObject {
class ScaleformValue;
class ScaleformMovieView;

void* Scaleform_GFx_AS3_Traits_Alloc(ScaleformMovieView* movie);
void* Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_ctor(void* object, ScaleformMovieView* movie);
void Scaleform_GFx_AS3_Value_Pick_Object(ScaleformValue* value, void* object);

// src: reasoned name (looks up an object in the movie and stores it in the result value)
void AssignResolvedObjectToValue(void* context, ScaleformValue* result, ScaleformMovieView* t)
{
    void* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object)
        object = Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_ctor(object, t);
    Scaleform_GFx_AS3_Value_Pick_Object(result, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_filters_GlowFilter_MakeObject

// @f4 0x1423de9d0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_fl_filters {
// src: PC_PDB_2019 0x1423de9d0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::Pick

struct BitmapFilter
{
    char reserved[0x20];
    uint32_t refCount;
};

struct Pickable
{
    BitmapFilter* pV;
};

struct SPtr
{
    BitmapFilter* pObject;

    SPtr& Pick(Pickable v);
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(BitmapFilter* p);

SPtr& SPtr::Pick(Pickable v)
{
    BitmapFilter* old = pObject;
    if (v.pV == old)
        return *this;
    if (old)
    {
        if ((uintptr_t)old & 1)
            pObject = (BitmapFilter*)((uintptr_t)old - 1);
        else
        {
            uint32_t refs = old->refCount;
            if ((refs & 0x3FFFFFu) != 0)
            {
                old->refCount = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
    }
    pObject = v.pV;
    return *this;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_fl_filters

// @f4 0x1423dea60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:86
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_alphaGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::alphaGet(double& result)
{
    const uint8_t alpha = pFilter->alpha;
    result = alpha == 0 ? 0.0f : alpha / 255.0f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_alphaGet

// @f4 0x1423deaa0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:91
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_alphaGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::alphaGet(double& result)
{
    result = pFilter->alpha / 255.0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_alphaGet

// @f4 0x1423deac0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:79
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_alphaGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::alphaGet(double& result)
{
    result = pFilter->alpha / 255.0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_alphaGet

// @f4 0x1423deae0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:94
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_alphaSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(static_cast<float>(value) * 255.0f);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_alphaSet

// @f4 0x1423deb00  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_alphaSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(value * 255.0);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_alphaSet

// @f4 0x1423deb20  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:85
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_alphaSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(value * 255.0);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_alphaSet

// @f4 0x1423deb40  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:95
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleGet {
// Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleGet: reports the object's angle (radians, at +0x40 of its data, slot 20) in degrees.

struct AngleData
{
    unsigned char pad00[0x40];
    float angle;
};

class BevelFilter
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual AngleData* GetData();

    void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleGet(double* a_degrees);
};

void BevelFilter::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleGet(double* result)
{
    *result = static_cast<double>(GetData()->angle) * 180.0 / 3.141592653589793;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleGet

// @f4 0x1423deb80  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:104
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_angleGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    float angle;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void angleGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "angle" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::angleGet(double& result)
{
    result = pFilter->angle * 180.0 / 3.14159265358979323846;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_angleGet

// @f4 0x1423debb0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:101
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleSet {
extern "C" float cosf_2(float x);
extern "C" float sinf_2(float x);
extern "C" double real_400921fb54442d18;
extern "C" double real_4066800000000000;

struct BevelFilter {
    virtual void* FUN_0000();
    virtual void* FUN_0008();
    virtual void* FUN_0010();
    virtual void* FUN_0018();
    virtual void* FUN_0020();
    virtual void* FUN_0028();
    virtual void* FUN_0030();
    virtual void* FUN_0038();
    virtual void* FUN_0040();
    virtual void* FUN_0048();
    virtual void* FUN_0050();
    virtual void* FUN_0058();
    virtual void* FUN_0060();
    virtual void* FUN_0068();
    virtual void* FUN_0070();
    virtual void* FUN_0078();
    virtual void* FUN_0080();
    virtual void* FUN_0088();
    virtual void* FUN_0090();
    virtual void* FUN_0098();
    virtual void* FUN_00a0();
};

struct Sub {
    uint8_t unk00[0x28];
    float unk28;
    float unk2c;
    uint8_t unk30[0xc];
    float unk3c;
    float unk40;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleSet(BevelFilter* self, double result, double value)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    Sub* p = static_cast<Sub*>(reinterpret_cast<void*(*)(BevelFilter*)>(vtbl[0x14])(self));
    float f8 = p->unk3c;
    float f7 = static_cast<float>(static_cast<double>(static_cast<float>(value)) * real_400921fb54442d18 / real_4066800000000000);
    void** vtbl2 = *reinterpret_cast<void***>(self);
    Sub* q = static_cast<Sub*>(reinterpret_cast<void*(*)(BevelFilter*)>(vtbl2[0x14])(self));
    q->unk40 = f7;
    q->unk3c = f8;
    float c = cosf_2(f7) * f8;
    float s = sinf_2(f7) * f8;
    q->unk28 = c;
    q->unk2c = s;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleSet

// @f4 0x1423dec50  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:110
extern double real_400921fb54442d18;
extern double real_4066800000000000;
float cosf_2(float, double);
float sinf_2(float);

float Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_angleSet(__int64 obj, __int64 unused, double value)
{
    __int64 target = *(__int64*)(obj + 0x40);
    float scale = *(float*)(target + 0x3c);
    double ratio = (double)(float)value * real_400921fb54442d18;
    *(float*)(*(__int64*)(obj + 0x40) + 0x3c) = scale;
    ratio = ratio / real_4066800000000000;
    float f = (float)ratio;
    *(float*)(target + 0x40) = f;
    float x = cosf_2(f, ratio) * scale;
    float y = sinf_2(f) * scale;
    *(float*)(target + 0x28) = x;
    *(float*)(target + 0x2c) = y;
    return y;
}

// @f4 0x1423dece0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:108
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXGet {
// The scale applied to the object's value.  src: reasoned name
extern "C" float real_3d4ccccd;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct BevelFilter
{
    SelfVtbl* m_pVtbl;  // 0x00
    void blurXGet(double* result);
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x20];
    float m_f20;  // 0x20
};

// Stores the scaled value as a double.
// src: reasoned name
void BevelFilter::blurXGet(double* result)
{
    Object* obj = (Object*)m_pVtbl->m_pfnA0(this);
    *result = (double)(obj->m_f20 * 0.05f);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXGet

// @f4 0x1423ded10  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:59
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurXGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurXGet

// @f4 0x1423ded30  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurXGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurXGet

// @f4 0x1423ded50  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:92
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurXGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurXGet

// @f4 0x1423ded70  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:114
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXSet {
class BevelFilter;
struct Result0;

class BevelFilter
{

public:
	virtual void ForEachChild_GC();
	virtual void V1();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual Result0* GetBevelFilterData();
};

struct Result0
{
	char pad00[0x20];
	float f20;
};

void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXSet(BevelFilter* apThis, void*, double value)
{
	Result0* r0 = apThis->GetBevelFilterData();
	Result0* v0 = r0;
	r0->f20 = (float)value * 20.0f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXSet

// @f4 0x1423deda0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:65
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurXSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property setter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurXSet(const Value&, double value)
{
    pFilter->blurX = static_cast<float>(value) * 20.0f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurXSet

// @f4 0x1423dedc0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurXSet {
struct Data { unsigned char unknown[0x20]; float value; };
struct Binding { unsigned char unknown[0x40]; Data* data; };
extern const float real_41a00000;

void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurXSet(Binding* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * real_41a00000;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurXSet

// @f4 0x1423dede0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:98
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurXSet {
struct Data { unsigned char unknown[0x20]; float value; };
struct Binding { unsigned char unknown[0x40]; Data* data; };
extern const float real_41a00000;

void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurXSet(Binding* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * real_41a00000;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurXSet

// @f4 0x1423dee00  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:121
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYGet {
// The scale applied to the object's value.  src: reasoned name
extern "C" float real_3d4ccccd;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct BevelFilter
{
    SelfVtbl* m_pVtbl;  // 0x00
    void blurYGet(double* result);
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x24];
    float m_f24;  // 0x24
};

// Stores the scaled value as a double.
// src: reasoned name
void BevelFilter::blurYGet(double* result)
{
    Object* obj = (Object*)m_pVtbl->m_pfnA0(this);
    *result = (double)(obj->m_f24 * 0.05f);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYGet

// @f4 0x1423dee30  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:72
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurYGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurYGet

// @f4 0x1423dee50  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:130
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurYGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurYGet

// @f4 0x1423dee70  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:105
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurYGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurYGet

// @f4 0x1423dee90  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:127
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYSet {
class BevelFilter;
struct Result0;

class BevelFilter
{

public:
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual Result0* V20();
};

struct Result0
{
	char pad00[0x24];
	float f24;
};

void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYSet(BevelFilter* apThis, void*, double value)
{
	Result0* r0 = apThis->V20();
	Result0* v0 = r0;
	r0->f24 = (float)value * 20.0f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYSet

// @f4 0x1423deec0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:78
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurYSet {
struct Data { unsigned char unknown[0x24]; float value; };
struct Binding { unsigned char unknown[0x40]; Data* data; };
extern const float real_41a00000;

void Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurYSet(Binding* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * real_41a00000;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurYSet

// @f4 0x1423deee0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:136
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurYSet {
struct Data { unsigned char unknown[0x24]; float value; };
struct Binding { unsigned char unknown[0x40]; Data* data; };
extern const float real_41a00000;

void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurYSet(Binding* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * real_41a00000;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurYSet

// @f4 0x1423def00  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:111
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurYSet {
struct Data { unsigned char unknown[0x24]; float value; };
struct Binding { unsigned char unknown[0x40]; Data* data; };
extern const float real_41a00000;

void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurYSet(Binding* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * real_41a00000;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurYSet

// @f4 0x1423def20  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:314
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_AS3_Obj_Filters_All {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_AS3_Obj_Filters_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_SPtr(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_AS3_Obj_Filters_All

// @f4 0x1423df460  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.cpp:47
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_clone {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct BitmapFilter { unsigned char unknown[0x28]; Runtime* runtime;
    void clone() const;
};
extern const char str_The_method_instance_BitmapFilter_clone_i[];

void BitmapFilter::clone() const
{
    runtime->services->log->Write(2, str_The_method_instance_BitmapFilter_clone_i);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_clone

// @f4 0x1423df490  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_AS3_Obj_Filters_All {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_AS3_Obj_Filters_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_SPtr(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_AS3_Obj_Filters_All

// @f4 0x1423df4b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:98
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_SPtr {
// src: PC_PDB_2019 0x1423df4b0

extern "C" {
    void* Scaleform_GFx_AS3_Traits_Alloc(void* traits);
    void* Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_ctor(void* mem, void* traits);
    void  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* p);
    void  Scaleform_GFx_AS3_Value_ReleaseInternal(void* p);
}

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_filters {

class BitmapFilter {
public:
    char  pad00[0x28];
    void* Traits;
    char  pad30[0x10];
    void* FilterData;
};

struct BlurFilterData {
    char     pad00[0x1c];
    uint32_t Passes;
    float    BlurX;
    float    BlurY;
};

struct RCBase {
    char     pad00[0x20];
    uint32_t RefCount;
};

}} // Instances::fl_filters

template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Value {
public:
    uint32_t Flags;
    union Extra {
        void* pWeakProxy;
        Extra() : pWeakProxy(0) {}
    } Bonus;
    union VU {
        uint64_t v[2];
        VU() {}
    } value;
    Value() : Flags(0) {}
private:
    void ReleaseWeakRef();
public:
    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef()) ReleaseWeakRef();
            else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

namespace Instances { namespace fl_filters {

class BlurFilter : public BitmapFilter {
public:
    void clone(SPtr<BitmapFilter>& result);
};

}} // Instances::fl_filters
}}} // Scaleform::GFx::AS3

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_filters;

static inline double TwipsToPixels(float x) { return (double)(x * 0.05f); }
static inline float  PixelsToTwips(double x) { return (float)x * 20.0f; }

void BlurFilter::clone(SPtr<BitmapFilter>& result)
{
    void* traits = Traits;
    void* mem = Scaleform_GFx_AS3_Traits_Alloc(traits);
    BlurFilter* r = mem ? (BlurFilter*)Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_ctor(mem, traits) : 0;

    uint32_t passes = ((BlurFilterData*)FilterData)->Passes;
    uint32_t qual = passes < 15 ? passes : 15;
    double blurX = TwipsToPixels(((BlurFilterData*)FilterData)->BlurX);
    double blurY = TwipsToPixels(((BlurFilterData*)FilterData)->BlurY);

    Value tempResult;

    ((BlurFilterData*)r->FilterData)->BlurX = PixelsToTwips(blurX);
    ((BlurFilterData*)r->FilterData)->BlurY = PixelsToTwips(blurY);
    ((BlurFilterData*)r->FilterData)->Passes = qual;

    BitmapFilter* old = result.pObject;
    if (r != old) {
        if (old) {
            if ((uintptr_t)old & 1)
                result.pObject = (BitmapFilter*)((uintptr_t)old - 1);
            else {
                uint32_t refs = ((RCBase*)old)->RefCount;
                if ((refs & 0x3fffff) != 0) {
                    ((RCBase*)old)->RefCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
                }
            }
        }
        result.pObject = r;
    }
    tempResult.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_SPtr

// @f4 0x1423df5e0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:121
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_AS3_Obj_Filters_All {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_AS3_Obj_Filters_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_SPtr(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_AS3_Obj_Filters_All

// @f4 0x1423df600  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:98
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_SPtr {
struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

struct ColorMatrixFilter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void clone(RefCounted** slot);
};

void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor(void* a, void* b);
void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_SPtr(ColorMatrixFilter* holder, void** out);
void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixSet(void* a, Variant* variant, void* c);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* object);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);

inline void Variant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

void ColorMatrixFilter::clone(RefCounted** slot)
{
    void* inner = (void*)unk28;
    void* found = Scaleform_GFx_AS3_Traits_Alloc(inner);
    RefCounted* result = found != 0 ? (RefCounted*)Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_ctor(found, inner) : 0;

    void* matrix = 0;
    Variant tempResult;
    tempResult.bits = 0;
    tempResult.value = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_SPtr(this, &matrix);
    void* localCopy = matrix;
    Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixSet(result, &tempResult, localCopy);

    RefCounted* previous = *slot;
    if (result != previous) {
        if (previous != 0) {
            if ((uintptr_t)previous & 1) {
                *slot = (RefCounted*)((uintptr_t)previous - 1);
            } else {
                uint32_t count = previous->refCount;
                if ((count & 0x3fffff) != 0) {
                    previous->refCount = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        *slot = result;
    }

    tempResult.Release();

    if (localCopy != 0 && !((uintptr_t)localCopy & 1)) {
        RefCounted* obj = (RefCounted*)localCopy;
        uint32_t count = obj->refCount;
        if ((count & 0x3fffff) != 0) {
            obj->refCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_SPtr

// @f4 0x1423df710  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:294
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_clone_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_clone_AS3_Obj_Filters_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_clone_SPtr(self, out);
    return out;
}

// @f4 0x1423df730  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:241
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_clone_SPtr {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{
class Traits;
}
namespace Instances
{
namespace fl_filters
{
class DisplacementMapFilter;
}
}
}
}
}

Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter*
Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_ctor(void* memory, Scaleform::GFx::AS3::InstanceTraits::Traits& traits);

namespace Scaleform
{
namespace Render
{
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};

// src: PC_PDB_2019, filter properties
union Color
{
    struct Channels
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    } channels;
    uint32_t Raw;

    float GetAlpha() const
    {
        if (!channels.Alpha)
            return 0.0f;
        return static_cast<float>(channels.Alpha) / 255.0f;
    }

    void SetAlpha(float alpha)
    {
        channels.Alpha = static_cast<uint8_t>(static_cast<unsigned>(alpha * 255.0f));
    }

    void SetRGB(Color color)
    {
        channels.Red = static_cast<uint8_t>(color.Raw >> 16);
        channels.Green = static_cast<uint8_t>(color.Raw >> 8);
        channels.Blue = color.channels.Blue;
    }
};

template <class T>
struct Point
{
    T x;
    T y;
};

struct DisplacementMapFilter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    DrawableImage* Map;
    Point<float> MapPoint;
    uint32_t ComponentX;
    uint32_t ComponentY;
    enum ModeType
    {
        Wrap,
        Clamp,
        Ignore,
        UseColor
    } Mode;
    float ScaleX;
    float ScaleY;
    Color FillColor;
};
}

namespace GFx
{
// src: PC_PDB_2019
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLowercase;
    void* pManager;
    int RefCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;

    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

    void operator=(const char* text);
};

// src: reasoned layout of the interned empty string
struct ASStringManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode EmptyStringNode;
};

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class BitmapData;
}
}

namespace InstanceTraits
{
class Traits;
}

struct StringManager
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    ASStringManager* pASStringManager;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;
};

// src: PC_PDB_2019
class Traits
{
public:
    void* Alloc() const;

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
};
}

// src: PC_PDB_2019
template <unsigned Stat>
class RefCountBaseGC
{
    void ReleaseInternal() const;

public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }

    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;
};

class Object : public RefCountBaseGC<328>
{
public:
    InstanceTraits::Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
};

// src: PC_PDB_2019
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    void Release()
    {
        if (pObject && !(reinterpret_cast<uintptr_t>(pObject) & 1))
            pObject->Release();
    }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.pObject;
        }
        return *this;
    }

    SPtr& SetPtr(T* object);

    void Pick(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_display::BitmapData>&
SPtr<Instances::fl_display::BitmapData>::SetPtr(Instances::fl_display::BitmapData* object);

// src: PC_PDB_2019
class Value
{
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    Value() : Flags(0), ValueData(0) {}
    void Release()
    {
        const uint32_t flags = Flags;
        const int kind = static_cast<int>(flags & 0x1f);
        if (kind > 9)
        {
            if (static_cast<uint8_t>(flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned Flags;
    unsigned Bonus;
    uint64_t ValueData;
    uint64_t ClosureData;
};

namespace Instances
{
namespace fl_display
{
class BitmapData : public Object
{
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
};
}

namespace fl_geom
{
// src: reasoned layout of the map point coordinates
class Point : public Object
{
public:
    double x;
    double y;
};
}

namespace fl_filters
{
// src: PC_PDB_2019
class BitmapFilter : public Object
{
public:
    Render::DisplacementMapFilter* pFilter;
};

class DisplacementMapFilter : public BitmapFilter
{
protected:
    explicit DisplacementMapFilter(InstanceTraits::Traits& traits);

public:
    void clone(SPtr<BitmapFilter>& result);

    void alphaGet(double& result) const
    {
        result = pFilter->FillColor.GetAlpha();
    }

    void colorGet(uint32_t& result) const
    {
        Render::Color color = pFilter->FillColor;
        color.channels.Alpha = 0;
        result = color.Raw;
    }

    void componentXGet(uint32_t& result) const { result = pFilter->ComponentX; }
    void componentYGet(uint32_t& result) const { result = pFilter->ComponentY; }
    void scaleXGet(double& result) const { result = pFilter->ScaleX; }
    void scaleYGet(double& result) const { result = pFilter->ScaleY; }

    void alphaSet(const Value&, double alpha)
    {
        pFilter->FillColor.SetAlpha(static_cast<float>(alpha));
    }

    void colorSet(const Value&, uint32_t rgb)
    {
        Render::Color color;
        color.Raw = rgb;
        pFilter->FillColor.SetRGB(color);
    }

    void componentXSet(const Value&, uint32_t value) { pFilter->ComponentX = value; }
    void componentYSet(const Value&, uint32_t value) { pFilter->ComponentY = value; }

    void scaleXSet(const Value&, double value) { pFilter->ScaleX = static_cast<float>(value); }
    void scaleYSet(const Value&, double value) { pFilter->ScaleY = static_cast<float>(value); }

    void mapBitmapSet(const Value&, fl_display::BitmapData* bitmapData)
    {
        MapBitmap.SetPtr(bitmapData);
        Render::DrawableImage* image = 0;
        if (MapBitmap.pObject)
            image = bitmapData->getDrawableImageFromBitmapData(bitmapData);
        Render::DisplacementMapFilter* filter = pFilter;
        if (image)
            image->AddRef();
        if (filter->Map)
            filter->Map->Release();
        filter->Map = image;
    }

    void mapPointGet(SPtr<fl_geom::Point>& result)
    {
        result.pObject->x = pFilter->MapPoint.x;
        result.pObject->y = pFilter->MapPoint.y;
    }

    const char* getModeName() const
    {
        switch (pFilter->Mode)
        {
        case Render::DisplacementMapFilter::Wrap:
            return "wrap";
        case Render::DisplacementMapFilter::Clamp:
            return "clamp";
        case Render::DisplacementMapFilter::Ignore:
            return "ignore";
        case Render::DisplacementMapFilter::UseColor:
            return "color";
        default:
            return "wrap";
        }
    }

    static void mapPointSet(Render::DisplacementMapFilter& filter, const Value&, fl_geom::Point* point)
    {
        double x = 0.0;
        double y = 0.0;
        if (point)
        {
            x = point->x;
            y = point->y;
        }
        filter.MapPoint.x = static_cast<float>(x);
        filter.MapPoint.y = static_cast<float>(y);
    }

    static void modeSet(Render::DisplacementMapFilter& filter, const Value&, const ASString& mode)
    {
        const char* text = mode.pNode->pData;
        if (strcmp(text, "wrap") == 0 || strcmp(text, "clamp") == 0 || strcmp(text, "ignore") == 0)
            filter.Mode = Render::DisplacementMapFilter::Wrap;
        else
            filter.Mode = Render::DisplacementMapFilter::Wrap;
    }

    SPtr<fl_display::BitmapData> MapBitmap;
};

// src: PC_PDB_2019 0x1423df730
void DisplacementMapFilter::clone(SPtr<BitmapFilter>& result)
{
    InstanceTraits::Traits& traits = *pTraits;
    void* memory = traits.Alloc();
    DisplacementMapFilter* filter = memory ? Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_ctor(memory, traits) : 0;
    SPtr<fl_display::BitmapData> mapBitmap;
    ASString mode(&pTraits->pVM->pStringManager->pASStringManager->EmptyStringNode);

    double alpha;
    uint32_t color;
    uint32_t componentX;
    uint32_t componentY;
    alphaGet(alpha);
    colorGet(color);
    componentXGet(componentX);
    componentYGet(componentY);
    mapBitmap = MapBitmap;

    SPtr<fl_geom::Point> mapPoint;
    mapPointGet(mapPoint);
    mode = getModeName();

    double scaleX;
    double scaleY;
    scaleXGet(scaleX);
    scaleYGet(scaleY);

    Value tempResult;
    filter->alphaSet(tempResult, alpha);
    filter->colorSet(tempResult, color);
    filter->componentXSet(tempResult, componentX);
    filter->componentYSet(tempResult, componentY);

    filter->mapBitmapSet(tempResult, mapBitmap.pObject);

    Render::DisplacementMapFilter* renderFilter = filter->pFilter;
    mapPointSet(*renderFilter, tempResult, mapPoint.pObject);
    modeSet(*renderFilter, tempResult, mode);

    filter->scaleXSet(tempResult, scaleX);
    filter->scaleYSet(tempResult, scaleY);
    result.Pick(filter);
    tempResult.Release();
    mode.Release();
    mapBitmap.Release();
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_clone_SPtr

// @f4 0x1423dfa90  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:275
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_AS3_Obj_Filters_All {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_AS3_Obj_Filters_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_SPtr(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_AS3_Obj_Filters_All

// @f4 0x1423dfda0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:217
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_AS3_Obj_Filters_All {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_AS3_Obj_Filters_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_SPtr(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_AS3_Obj_Filters_All

// @f4 0x1423dff80  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:101
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_colorGet {
struct Color { unsigned char rgb[3], alpha; };
struct Data { unsigned char unknown[0x3c]; Color color; };
    struct DisplacementMapFilter { unsigned char unknown[0x40]; Data* data;
    void colorGet(Color* result);
};

void DisplacementMapFilter::colorGet(Color* result)
{
    Color rawColor = data->color;
    rawColor.alpha = 0;
    *result = rawColor;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_colorGet

// @f4 0x1423dffa0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:143
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_colorGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint32_t color;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::colorGet(UInt32& result)
{
    result = pFilter->color & 0x00FFFFFF;       // without the alpha channel
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_colorGet

// @f4 0x1423dffb0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_colorGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint32_t color;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::colorGet(UInt32& result)
{
    result = pFilter->color & 0x00FFFFFF;       // without the alpha channel
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_colorGet

// @f4 0x1423dffc0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:109
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_colorSet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        channels.red = static_cast<uint8_t>(rgb >> 16);
        channels.green = static_cast<uint8_t>(rgb >> 8);
        channels.blue = static_cast<uint8_t>(rgb);
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void colorSet(Value& result, unsigned long value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::colorSet(Value&, unsigned long value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_colorSet

// @f4 0x1423dffe0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:150
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_colorSet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        const uint8_t alpha = channels.alpha;
        raw = rgb;
        channels.alpha = alpha;
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void colorSet(Value& result, unsigned long value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::colorSet(Value&, unsigned long value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_colorSet

// @f4 0x1423dfff0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_colorSet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        const uint8_t alpha = channels.alpha;
        raw = rgb;
        channels.alpha = alpha;
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void colorSet(Value& result, unsigned long value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::colorSet(Value&, unsigned long value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_colorSet

// @f4 0x1423e0000  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentXGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t componentX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void componentXGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "componentX" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::componentXGet(UInt32& result)
{
    result = pFilter->componentX;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentXGet

// @f4 0x1423e0010  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentXSet {
struct Data { unsigned char unknown[0x28]; unsigned value; };
struct Owner { unsigned char unknown[0x40]; Data* data; };

void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentXSet(Owner* self, void*, unsigned long value)
{
    self->data->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentXSet

// @f4 0x1423e0020  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:130
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentYGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t unk28;
    uint32_t componentY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void componentYGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "componentY" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::componentYGet(UInt32& result)
{
    result = pFilter->componentY;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentYGet

// @f4 0x1423e0030  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:136
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentYSet {
struct Data { unsigned char unknown[0x2c]; unsigned value; };
struct Owner { unsigned char unknown[0x40]; Data* data; };

void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentYSet(Owner* self, void*, unsigned long value)
{
    self->data->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentYSet

// @f4 0x1423e0040  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:134
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_distanceGet {
// The scale applied to the object's value.  src: reasoned name
extern "C" float real_3d4ccccd;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct BevelFilter
{
    SelfVtbl* m_pVtbl;  // 0x00
    void distanceGet(double* result);
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x3c];
    float m_f3c;  // 0x3c
};

// Stores the scaled value as a double.
// src: reasoned name
void BevelFilter::distanceGet(double* result)
{
    Object* obj = (Object*)m_pVtbl->m_pfnA0(this);
    *result = (double)(obj->m_f3c * 0.05f);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_distanceGet

// @f4 0x1423e0070  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:158
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_distanceGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    float distance;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void distanceGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "distance" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::distanceGet(double& result)
{
    result = pFilter->distance * 0.05f;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_distanceGet

// @f4 0x1423e0090  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:140
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_distanceSet {
extern float real_41a00000;

extern "C" float cosf_2(float);
extern "C" float sinf_2(float);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;
    uint8_t pad08[8 - sizeof(unsigned long)];
    uint64_t Bonus;
    uint64_t value;
};

namespace Instances
{
namespace fl_filters
{
class BevelFilterData
{
public:
    uint8_t pad00[0x28];
    float x;
    float y;
    uint8_t pad30[0xC];
    float magnitude;
    float angle;
};

class BevelFilter
{
public:
    void** vtable;

    BevelFilterData* getData()
    {
        return ((BevelFilterData* (__fastcall*)(BevelFilter*))vtable[0xa0 / 8])(this);
    }

    void distanceSet(const Value& result, double value);
};

// src: PC_PDB_2019 0x1423e0090
void BevelFilter::distanceSet(const Value& result, double value)
{
    BevelFilterData* data = getData();
    float angle = data->angle;
    float magnitude = (float)value * real_41a00000;
    data = getData();
    data->angle = angle;
    data->magnitude = magnitude;
    float x = cosf_2(angle) * magnitude;
    float y = sinf_2(angle) * magnitude;
    data->x = x;
    data->y = y;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_distanceSet

// @f4 0x1423e0130  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:164
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_distanceSet {
extern "C" float cosf_2(float x);
extern "C" float sinf_2(float x);
extern "C" float real_41a00000;

struct DropShadowFilter {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Cls_inner {
    uint8_t unk00[0x28];
    float volatile unk28;
    float volatile unk2c;
    uint8_t unk30[0xc];
    float volatile unk3c;
    float volatile unk40;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_distanceSet(DropShadowFilter* self, double result, double value)
{
    Cls_inner* rbx = static_cast<Cls_inner*>(self->unk40);
    float xmm7 = rbx->unk40;
    rbx->unk40 = xmm7;
    float xmm8 = static_cast<float>(value) * real_41a00000;
    rbx->unk3c = xmm8;
    float xmm6 = cosf_2(xmm7) * xmm8;
    float s = sinf_2(xmm7) * xmm8;
    rbx->unk28 = xmm6;
    rbx->unk2c = s;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_distanceSet

// @f4 0x1423e01b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:171
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_hideObjectGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_HideObject = 0x40 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void hideObjectGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "hideObject" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::hideObjectGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_HideObject) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_hideObjectGet

// @f4 0x1423e01c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:177
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_hideObjectSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_HideObject = 0x40 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void hideObjectSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "hideObject" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::hideObjectSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_HideObject : 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_hideObjectSet

// @f4 0x1423e01d0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:147
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightAlphaGet {
// A colour of four bytes: red, green, blue, alpha.
struct Color32
{
	unsigned char r;  // 00
	unsigned char g;  // 01
	unsigned char b;  // 02
	unsigned char a;  // 03
};

// The record the owner hands out from its twenty-first virtual function: two colours at +0x34 and +0x38.
struct ColorRecord
{
	void* m_00;                     // 00
	void* m_08;                     // 08
	void* m_10;                     // 10
	void* m_18;                     // 18
	void* m_20;                     // 20
	void* m_28;                     // 28
	unsigned int m_30;              // 30
	Color32 m_color34;    // 34
	Color32 m_color38;    // 38
};

// An object whose record comes from virtual slot 20.
struct BevelFilter
{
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
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual ColorRecord* GetRecord();
    void highlightAlphaGet(double* a_result);
};

// Hands back the alpha of the owner's second colour as a fraction of 255.
void BevelFilter::highlightAlphaGet(double* result)
{
	*result = GetRecord()->m_color38.a / 255.0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightAlphaGet

// @f4 0x1423e0200  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:153
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightAlphaSet {
extern double real_406fe00000000000;

struct Result
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
};

struct BevelFilter
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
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
    virtual Result* unknown0a0(uint32_t index, double scale);
    void highlightAlphaSet(uint32_t index, double scale);
};

void BevelFilter::highlightAlphaSet(uint32_t index, double scale)
{
    scale *= real_406fe00000000000;
    int64_t value = (int64_t)scale;
    Result* result = unknown0a0(index, scale);
    result->unknown03b = (uint8_t)value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightAlphaSet

// @f4 0x1423e0230  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:160
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightColorGet {
class BevelFilter {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t GetBevelFilterData() = 0;
};

uint64_t Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightColorGet(uint64_t self, uint64_t result)
{
    const uint64_t callResult1 = reinterpret_cast<BevelFilter*>(self)->GetBevelFilterData();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x38);
    *reinterpret_cast<uint32_t*>(result) = (value3 & 0xffffff);
    return callResult1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightColorGet

// @f4 0x1423e0260  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:167
struct BSRecord {
    uint8_t pad[0x38];
    union {
        uint32_t value;
        struct {
            uint8_t valueBytes[3];
            uint8_t flags;
        };
    };
};

class BSRecordOwner {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual BSRecord* GetRecord();
};

BSRecord* Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightColorSet(BSRecordOwner* self, int unused, uint32_t value)
{
    BSRecord* record = self->GetRecord();
    uint8_t savedFlags = record->flags;
    record->value = value;
    record->flags = savedFlags;
    return record;
}

// @f4 0x1423e0290  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:184
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_innerGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void innerGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::innerGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Inner) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_innerGet

// @f4 0x1423e02a0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:133
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_innerGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void innerGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::innerGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Inner) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_innerGet

// @f4 0x1423e02b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:190
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_innerSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void innerSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::innerSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Inner : 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_innerSet

// @f4 0x1423e02c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:139
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_innerSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void innerSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::innerSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Inner : 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_innerSet

// @f4 0x1423e02d0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutGet {
class BevelFilter {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t GetBevelFilterData() = 0;
};

uint64_t Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutGet(uint64_t self, uint64_t result)
{
    const uint64_t callResult1 = reinterpret_cast<BevelFilter*>(self)->GetBevelFilterData();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    *reinterpret_cast<uint8_t*>(result) = (static_cast<uint8_t>((value3 >> 4)) & 1);
    return callResult1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutGet

// @f4 0x1423e0300  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:197
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_knockoutGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void knockoutGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::knockoutGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Knockout) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_knockoutGet

// @f4 0x1423e0310  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:146
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_knockoutGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void knockoutGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::knockoutGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Knockout) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_knockoutGet

// @f4 0x1423e0320  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:181
struct Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutSet_Entry
{
    uint8_t  unk00[0x18];
    uint32_t flags; // 0x18
};

// Reasoned: adds flag 0x10 to the looked-up entry when asked.
class Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutSet_Table
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();    virtual Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutSet_Entry* Get(void* key); // 0xa0

    void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutSet(void* key, bool set);
};

void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutSet_Table::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutSet(void* key, bool set)
{
    Get(key)->flags |= set ? 0x10 : 0;
}

// @f4 0x1423e0350  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:203
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_knockoutSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void knockoutSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::knockoutSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Knockout : 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_knockoutSet

// @f4 0x1423e0360  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:152
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_knockoutSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void knockoutSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::knockoutSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Knockout : 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_knockoutSet

// @f4 0x1423e0370  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:282
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_AS3_Obj_Filters_All {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_AS3_Obj_Filters_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_SPtr(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_AS3_Obj_Filters_All

// @f4 0x1423e0390  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:143
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_SPtr {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

class BitmapData {
public:
    void* unk00;
    void* _pRCC;
    void* pNext;
    void* pPrev;
    uint32_t RefCount;
};

class DisplacementMapFilter {
public:
    void* unk00;
    void* _pRCC;
    void* pNext;
    void* pPrev;
    void* unk20;
    void* pTraits;
    void* DynAttrs;
    void* pUserDataHolder;
    void* unk40;
    BitmapData* m_48;

    void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_SPtr(BitmapData** dst);
};

void DisplacementMapFilter::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_SPtr(BitmapData** result)
{
    if (&m_48 == result)
        return;
    BitmapData* src = m_48;
    if (src)
        src->RefCount = (src->RefCount + 1) & 0x8FBFFFFF;
    BitmapData* old = *result;
    if (old) {
        if ((uintptr_t)old & 1) {
            *result = (BitmapData*)((uintptr_t)old - 1);
            goto assign;
        }
        if (old->RefCount & 0x3FFFFF) {
            old->RefCount = old->RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
        }
    }
assign:
    *result = m_48;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_SPtr

// @f4 0x1423e0410  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:149
struct DisplayObject;

struct RenderNode {
    virtual void Destroy();
    virtual void AddRef();
    virtual void Release();
};

struct DisplayPointer {
    DisplayObject* object;
    DisplayPointer& Scaleform_GFx_AS3_SPtr_SetPtr_BitmapData(DisplayObject* source);
};

RenderNode* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getDrawableImageFromBitmapData(DisplayObject* owner, DisplayObject* source);

struct RenderBinding {
    uint64_t bindingState[3];
    RenderNode* node;

    void SetNode(RenderNode* replacement)
    {
        if (replacement)
            replacement->AddRef();
        if (node)
            node->Release();
        node = replacement;
    }
};

struct DisplayBinding {
    uint64_t displayState[8];
    RenderBinding* renderBinding;
    DisplayPointer source;

    void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapSet(void*, DisplayObject* display);
};

void DisplayBinding::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapSet(void*, DisplayObject* display)
{
    RenderBinding* binding;
    source.Scaleform_GFx_AS3_SPtr_SetPtr_BitmapData(display);
    RenderNode* replacement = 0;
    if (source.object)
        replacement = Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getDrawableImageFromBitmapData(display, display);
    binding = renderBinding;
    binding->SetNode(replacement);
}

// @f4 0x1423e04d0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:164
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapPointGet {
namespace Scaleform {
namespace GFx {

struct FilterOffset
{
    float x, y;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FilterOffset offset;
};

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances { namespace fl_geom {
class Point
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
};
} }

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void mapPointGet(SPtr<fl_geom::Point>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mapPoint" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::mapPointGet(SPtr<fl_geom::Point>& result)
{
    const FilterParameters* const filter = pFilter;
    fl_geom::Point* const point = result.pObject;
    point->x = filter->offset.x;
    point->y = filter->offset.y;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapPointGet

// @f4 0x1423e0500  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:171
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapPointSet {
namespace Scaleform {
namespace GFx {

struct FilterOffset
{
    FilterOffset(float newX, float newY) : x(newX), y(newY) {}
    FilterOffset& operator=(const FilterOffset& other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }

    float x, y;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FilterOffset offset;
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_geom {
class Point
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
};
} }

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void mapPointSet(const Value& result, fl_geom::Point* value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mapPoint" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::mapPointSet(const Value&, fl_geom::Point* value)
{
    FilterParameters* const filter = pFilter;
    if (value)
        filter->offset = FilterOffset(static_cast<float>(value->x), static_cast<float>(value->y));
    else
        memset(&filter->offset, 0, sizeof(filter->offset));
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapPointSet

// @f4 0x1423e0530  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:115
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_AS3_Obj_Filters_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_SPtr(self, out);
    return out;
}

// @f4 0x1423e0700  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:73
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixSet {
namespace Scaleform {
namespace Render {

class ColorMatrixFilter {
public:
    unsigned char pad00[0x18];
    float Matrix[20];
};

}  // namespace Render

namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value {
public:
    unsigned char pad00[0x20];
    CheckResult Convert2Number(double& result) const;
};

namespace Impl {

class SparseArray {
public:
    size_t Length;
    const Value& At(size_t index) const;
};

}  // namespace Impl

namespace Instances {
namespace fl {

class Object {
public:
    unsigned char pad00[0x40];
};

class Array : public Object {
public:
    Impl::SparseArray SA;
};

}  // namespace fl

namespace fl_filters {

class BitmapFilter {
public:
    unsigned char pad00[0x40];
    Render::ColorMatrixFilter* FilterData;
};

class ColorMatrixFilter : public BitmapFilter {
public:
    void matrixSet(const Value& result, fl::Array* value);
};

// src: PC_PDB_2019 0x1423e0700
void ColorMatrixFilter::matrixSet(const Value& result, fl::Array* value) {
    (void)result;
    if (value) {
        Render::ColorMatrixFilter* filter = FilterData;
        for (unsigned int i = 0; i < value->SA.Length; ++i) {
            double n;
            if (!value->SA.At(i).Convert2Number(n)) {
                break;
            }
            if (i < 20) {
                float f = static_cast<float>(n);
                unsigned int row = i / 5;
                unsigned int col = i % 5;
                unsigned int idx;
                if (col == 4) {
                    f /= 255.0f;
                    idx = row + 16;
                } else {
                    idx = i - row;
                }
                filter->Matrix[idx] = f;
            }
        }
    }
}

}  // namespace fl_filters
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixSet

// @f4 0x1423e07c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_modeGet {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void operator=(const char* text);

    void* pNode;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Mode_Wrap, Mode_Clamp, Mode_Ignore, Mode_Color };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t mode;
};

// The ActionScript name of a displacement mode.
inline const char* GetModeName(uint32_t mode)
{
    switch (mode)
    {
    case FilterParameters::Mode_Wrap:
        return "wrap";
    case FilterParameters::Mode_Clamp:
        return "clamp";
    case FilterParameters::Mode_Ignore:
        return "ignore";
    case FilterParameters::Mode_Color:
        return "color";
    }
    return "wrap";
}

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void modeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mode" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::modeGet(ASString& result)
{
    result = GetModeName(pFilter->mode);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_modeGet

// @f4 0x1423e0820  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:196
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_modeSet {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const char* text) const { return strcmp(ToCStr(), text) == 0; }

    ASStringNode* pNode;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t mode;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void modeSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mode" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::modeSet(const Value&, const ASString& value)
{
    // Every name stores the first mode.
    if (value == "wrap")
        pFilter->mode = 0;
    else if (value == "clamp")
        pFilter->mode = 0;
    else if (value == "ignore")
        pFilter->mode = 0;
    else if (value == "color")
        pFilter->mode = 0;
    else
        pFilter->mode = 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_modeSet

// @f4 0x1423e08f0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:188
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_qualityGet {
class BevelFilter {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_qualityGet(uint64_t self, uint64_t result)
{
    const uint64_t callResult1 = reinterpret_cast<BevelFilter*>(self)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x1c);
    *reinterpret_cast<uint32_t*>(result) = value3;
    return callResult1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_qualityGet

// @f4 0x1423e0910  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:85
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_qualityGet {
struct Data { unsigned char unknown[0x1c]; unsigned value; };
    struct BlurFilter { unsigned char unknown[0x40]; Data* data;
    void qualityGet(unsigned* result) const;
};

void BlurFilter::qualityGet(unsigned* result) const
{
    *result = data->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_qualityGet

// @f4 0x1423e0920  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:210
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_qualityGet {
struct Data { unsigned char unknown[0x1c]; unsigned value; };
    struct DropShadowFilter { unsigned char unknown[0x40]; Data* data;
    void qualityGet(unsigned* result) const;
};

void DropShadowFilter::qualityGet(unsigned* result) const
{
    *result = data->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_qualityGet

// @f4 0x1423e0930  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:159
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_qualityGet {
struct Data { unsigned char unknown[0x1c]; unsigned value; };
    struct GlowFilter { unsigned char unknown[0x40]; Data* data;
    void qualityGet(unsigned* result) const;
};

void GlowFilter::qualityGet(unsigned* result) const
{
    *result = data->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_qualityGet

// @f4 0x1423e0940  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:194
class DispatchInterface_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_qualitySet(uint64_t self, uint64_t result, uint64_t value)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_15*>(self)->Invoke();
    *reinterpret_cast<uint32_t*>(callResult1 + 0x1c) = (static_cast<uint32_t>(value) < 15) ? static_cast<uint32_t>(value) : 15;
    return;
}

// @f4 0x1423e0970  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:91
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_qualitySet {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_qualitySet

// @f4 0x1423e0990  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:216
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_qualitySet {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_qualitySet

// @f4 0x1423e09b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:165
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_qualitySet {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_qualitySet

// @f4 0x1423e09d0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:215
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleXGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    float scaleX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleX" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleXGet(double& result)
{
    result = pFilter->scaleX;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleXGet

// @f4 0x1423e09f0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:221
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleXSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    float scaleX;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleX" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleXSet(const Value&, double value)
{
    pFilter->scaleX = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleXSet

// @f4 0x1423e0a10  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:228
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleYGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    float scaleY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleY" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleYGet(double& result)
{
    result = pFilter->scaleY;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleYGet

// @f4 0x1423e0a30  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:234
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleYSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    float scaleY;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleY" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleYSet(const Value&, double value)
{
    pFilter->scaleY = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleYSet

// @f4 0x1423e0a50  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:201
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowAlphaGet {
// A colour of four bytes: red, green, blue, alpha.
struct Color32
{
	unsigned char r;  // 00
	unsigned char g;  // 01
	unsigned char b;  // 02
	unsigned char a;  // 03
};

// The record the owner hands out from its twenty-first virtual function: two colours at +0x34 and +0x38.
struct ColorRecord
{
	void* m_00;                     // 00
	void* m_08;                     // 08
	void* m_10;                     // 10
	void* m_18;                     // 18
	void* m_20;                     // 20
	void* m_28;                     // 28
	unsigned int m_30;              // 30
	Color32 m_color34;    // 34
	Color32 m_color38;    // 38
};

// An object whose record comes from virtual slot 20.
struct BevelFilter
{
	virtual void ForEachChild_GC();
	virtual void Slot01();
	virtual void Finalize_GC();
	virtual void SetProperty();
	virtual void GetProperty();
	virtual void GetDynamicProperty();
	virtual void HasProperty();
	virtual void GetDescendants();
	virtual void DeleteProperty();
	virtual void Call();
	virtual void ExecutePropertyUnsafe();
	virtual void AS3Constructor();
	virtual void Construct();
	virtual void InitInstance();
	virtual void AddDynamicSlotValuePair();
	virtual void GetNextPropertyName();
	virtual void GetNextDynPropIndex();
	virtual void GetNextPropertyValue();
	virtual void FindDynamicSlot();
	virtual void InitializeOnDemand();
	virtual ColorRecord* GetRecord();
    void shadowAlphaGet(double* a_result);
};

// Hands back the alpha of the owner's first colour as a fraction of 255.
void BevelFilter::shadowAlphaGet(double* result)
{
	*result = GetRecord()->m_color34.a / 255.0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowAlphaGet

// @f4 0x1423e0a80  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:207
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowAlphaSet {
class BevelFilter {
public:
    virtual void* Slot00() = 0;
    virtual void* Slot01() = 0;
    virtual void* Slot02() = 0;
    virtual void* Slot03() = 0;
    virtual void* Slot04() = 0;
    virtual void* Slot05() = 0;
    virtual void* Slot06() = 0;
    virtual void* Slot07() = 0;
    virtual void* Slot08() = 0;
    virtual void* Slot09() = 0;
    virtual void* Slot10() = 0;
    virtual void* Slot11() = 0;
    virtual void* Slot12() = 0;
    virtual void* Slot13() = 0;
    virtual void* Slot14() = 0;
    virtual void* Slot15() = 0;
    virtual void* Slot16() = 0;
    virtual void* Slot17() = 0;
    virtual void* Slot18() = 0;
    virtual void* Slot19() = 0;
    virtual void* Slot20() = 0;
public:
    void shadowAlphaSet(int32_t, double aValue);
};

void BevelFilter::shadowAlphaSet(int32_t, double value)
{
    int64_t scaled = static_cast<int64_t>(value * 255.0);
    uint8_t* target = reinterpret_cast<uint8_t*>(Slot20());
    target[0x37] = static_cast<uint8_t>(scaled);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowAlphaSet

// @f4 0x1423e0ab0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:214
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorGet {
class BevelFilter {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorGet(uint64_t self, uint64_t result)
{
    const uint64_t callResult1 = reinterpret_cast<BevelFilter*>(self)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x34);
    *reinterpret_cast<uint32_t*>(result) = (value3 & 0xffffff);
    return callResult1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorGet

// @f4 0x1423e0ae0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:221
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet {
struct Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet_Entry
{
    uint8_t  unk00[0x34];
    union
    {
        uint32_t value;    // 0x34 (low 24 bits)
        uint8_t  bytes[4];
    };
};

// Reasoned: sets the 24-bit value of the looked-up entry.
class BevelFilter
{
public:
    virtual void ForEachChild_GC();
    virtual void Unk001();
    virtual void Finalize_GC();
    virtual void SetProperty();
    virtual void GetProperty();
    virtual void GetDynamicProperty();
    virtual void HasProperty();
    virtual void GetDescendants();
    virtual void DeleteProperty();
    virtual void Call();
    virtual void ExecutePropertyUnsafe();
    virtual void AS3Constructor();
    virtual void Construct();
    virtual void InitInstance();
    virtual void AddDynamicSlotValuePair();
    virtual void GetNextPropertyName();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyValue();
    virtual void FindDynamicSlot();
    virtual void InitializeOnDemand();    virtual Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet_Entry* Get(void* key); // 0xa0

    void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet(void* key, unsigned long value);
};

void BevelFilter::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet(void* result, unsigned long value)
{
    Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet_Entry* entry = Get(result);
    uint8_t top = entry->bytes[3];
    entry->value = value;
    entry->bytes[3] = top;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet

// @f4 0x1423e0b10  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:229
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthGet {
struct Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthGet_Entry
{
    uint8_t unk00[0x30];
    float   value; // 0x30
};

// Reasoned: writes the entry's value (0x30) as a double.
class BevelFilter
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();    virtual Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthGet_Entry* Get(double* key); // 0xa0

    void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthGet(double* out);
};

void BevelFilter::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthGet(double* result)
{
    *result = Get(result)->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthGet

// @f4 0x1423e0b40  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:223
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_strengthGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void strengthGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::strengthGet(double& result)
{
    result = pFilter->strength;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_strengthGet

// @f4 0x1423e0b60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:172
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_strengthGet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void strengthGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::strengthGet(double& result)
{
    result = pFilter->strength;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_strengthGet

// @f4 0x1423e0b80  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:235
struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual void U18();
  virtual void U20();
  virtual void U28();
  virtual void U30();
  virtual void U38();
  virtual void U40();
  virtual void U48();
  virtual void U50();
  virtual void U58();
  virtual void U60();
  virtual void U68();
  virtual void U70();
  virtual void U78();
  virtual void U80();
  virtual void U88();
  virtual void U90();
  virtual void U98();
  virtual void *SlotA0();
};

void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthSet(VirtualObject *object, void *, double value) {
  void *result = object->SlotA0();
  float converted = static_cast<float>(value);
  *reinterpret_cast<float *>(static_cast<char *>(result) + 0x30) = converted;
}

// @f4 0x1423e0bb0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:229
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_strengthSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void strengthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::strengthSet(const Value&, double value)
{
    pFilter->strength = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_strengthSet

// @f4 0x1423e0bd0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:178
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_strengthSet {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void strengthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::strengthSet(const Value&, double value)
{
    pFilter->strength = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_strengthSet

// @f4 0x1423e0bf0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:242
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_typeGet {
class BevelFilter {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Scaleform_GFx_ASString_operator_assign_char(uint64_t, uint64_t);

extern unsigned char str_inner[];
extern unsigned char str_outer[];

uint64_t Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_typeGet(uint64_t self, uint64_t result)
{
    const uint64_t callResult1 = reinterpret_cast<BevelFilter*>(self)->Invoke();
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x18);
    if ((value3 & 0x20) != 0) {
        return Scaleform_GFx_ASString_operator_assign_char(result, reinterpret_cast<uintptr_t>(str_inner));
    }
    return Scaleform_GFx_ASString_operator_assign_char(result, reinterpret_cast<uintptr_t>(str_outer));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_typeGet

// @f4 0x1423e0c30  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:251
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_typeSet {
extern const char str_The_method_instance_BevelFilter_typeSet[];

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3
{
class Value;

class FlashUI
{
public:
    virtual void Unknown0();
    virtual void Output(unsigned level, const char* pMessage);
};

struct AS3VM
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    FlashUI* pUI;
};

struct ClassTraits
{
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
    AS3VM* pVM;
};

namespace Instances
{
namespace fl_filters
{
struct BevelFilterData
{
    unsigned long unk00;
    unsigned long unk04;
    unsigned long unk08;
    unsigned long unk0C;
    unsigned long unk10;
    unsigned long unk14;
    unsigned long Mode;
};

class BitmapFilter
{
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual BevelFilterData* GetBevelFilterData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    ClassTraits* pTraits;
};

class BevelFilter : public BitmapFilter
{
public:
    void typeSet(const AS3::Value& result, const ASString& value);
};
} // namespace fl_filters
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1423e0c30
void Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::typeSet(const Scaleform::GFx::AS3::Value& result,
                                                                     const Scaleform::GFx::ASString& value)
{
    const char* pType = value.pNode->pData;

    if (strcmp(pType, "inner") == 0)
        GetBevelFilterData()->Mode |= 0x20;
    else if (strcmp(pType, "outer") == 0)
        GetBevelFilterData()->Mode &= ~0x20;
    else if (strcmp(pType, "full") == 0)
        pTraits->pVM->pUI->Output(2, str_The_method_instance_BevelFilter_typeSet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_typeSet

// @f4 0x142b352e0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:58
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_2()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_2 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_2

// @f4 0x142b35310  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_4 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_4

// @f4 0x142b35340  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_6 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_distanceGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_6()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_6 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_distanceGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_6

// @f4 0x142b35370  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_8 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightAlphaGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_8()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_8 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightAlphaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_8

// @f4 0x142b353a0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:66
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightColorGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightColorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_10

// @f4 0x142b353d0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:56
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_0()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_0 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BevelFilter_0

// @f4 0x142b35400  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:72
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_16 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowAlphaGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_16)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_16()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_16 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowAlphaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_16

// @f4 0x142b35430  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:74
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_18

// @f4 0x142b35460  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:76
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_20)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_20()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_20 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_strengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_20

// @f4 0x142b35490  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:78
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_typeGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_typeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_22

// @f4 0x142b354c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_24_BitmapFilter

// @f4 0x142b354f0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:68
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_12 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_12()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_12 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_knockoutGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_12

// @f4 0x142b35520  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_qualityGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_qualityGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BevelFilter_14

// @f4 0x142b35550  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.cpp:32
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_clone();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BitmapFilter

// @f4 0x142b35580  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurYGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_2()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_2 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_2

// @f4 0x142b355b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:42
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_qualityGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_qualityGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_4

// @f4 0x142b355e0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:44
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BlurFilter_BitmapFilter

// @f4 0x142b35610  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:38
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurXGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_0()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_0 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_blurXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_BlurFilter_0

// @f4 0x142b35640  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:37
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_BitmapFilter

// @f4 0x142b35670  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:35
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ColorMatrixFilter_Array

// @f4 0x142b356a0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:55
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_colorGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_colorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_ulong

// @f4 0x142b356d0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:57
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentXGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_4

// @f4 0x142b35700  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:59
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentYGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_componentYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_6

// @f4 0x142b35730  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:61
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData {


// Handler class with two bases, so its member-function pointers carry a this adjustment.
struct DualBaseHandler : HandlerBaseA, HandlerBaseB
{
    void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_SPtr();
};

typedef void (DualBaseHandler::*HandlerMethod)();

extern HandlerMethod Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData;

// Dynamic initializer: points the handler method at its implementation.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData = &DualBaseHandler::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapBitmapGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapData

// @f4 0x142b35760  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:63
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapPointGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_mapPointGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_Point

// @f4 0x142b35790  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:53
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_alphaGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_0()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_0 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_alphaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DisplacementMapFilter_0

// @f4 0x142b357c0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:69
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_16 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleYGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_16)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_16()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_16 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_16

// @f4 0x142b357f0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:71
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_clone_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_BitmapFilter

// @f4 0x142b35820  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:65
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_modeGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_modeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_12

// @f4 0x142b35850  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:67
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_14 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleXGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_14()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_14 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_scaleXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplacementMapFilter_14

// @f4 0x142b35880  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:56
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_angleGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_2()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_2 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_angleGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_2

// @f4 0x142b358b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:58
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurXGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_4 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_4

// @f4 0x142b358e0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_6 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurYGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_6()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_6 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_blurYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_6

// @f4 0x142b35910  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_colorGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_colorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_8

// @f4 0x142b35940  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_distanceGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_10()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_10 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_distanceGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_10

// @f4 0x142b35970  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:54
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_alphaGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_0()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_0 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_alphaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_DropShadowFilter_0

// @f4 0x142b359a0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_16 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_knockoutGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_16)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_16()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_16 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_knockoutGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_16

// @f4 0x142b359d0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:72
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_qualityGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_qualityGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_18

// @f4 0x142b35a00  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:74
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_strengthGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_20)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_20()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_20 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_strengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_20

// @f4 0x142b35a30  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:76
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_BitmapFilter

// @f4 0x142b35a60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:66
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_12 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_hideObjectGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_12()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_12 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_hideObjectGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_12

// @f4 0x142b35a90  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:68
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_innerGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_innerGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DropShadowFilter_14

// @f4 0x142b35ac0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurXGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_2()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_2 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_2

// @f4 0x142b35af0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:52
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurYGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_4 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_blurYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_4

// @f4 0x142b35b20  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:54
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_colorGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_colorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_6

// @f4 0x142b35b50  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:56
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_8 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_innerGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_8()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_8 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_innerGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_8

// @f4 0x142b35b80  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:58
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_knockoutGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_10()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_10 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_knockoutGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_10

// @f4 0x142b35bb0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:48
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_alphaGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_0()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_0 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_alphaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_filters_GlowFilter_0

// @f4 0x142b35be0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_BitmapFilter

// @f4 0x142b35c10  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_qualityGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_qualityGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_12

// @f4 0x142b35c40  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_14 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_strengthGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_14()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_14 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_strengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GlowFilter_14

// @f4 0x142b35c70  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:57
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_angleSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_filters_BevelFilter

// @f4 0x142b35ca0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:59
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_3

// @f4 0x142b35cd0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:61
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_5 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_5()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_5 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_blurYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_5

// @f4 0x142b35d00  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:63
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_distanceSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_distanceSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_7

// @f4 0x142b35d30  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:65
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightAlphaSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_highlightAlphaSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_9

// @f4 0x142b35d60  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:73
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowAlphaSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowAlphaSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_17

// @f4 0x142b35d90  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:75
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_19 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_19)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_19()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_19 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_shadowColorSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_19
