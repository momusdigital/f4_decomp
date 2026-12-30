// Functions of Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/AllocatorStub.h"
#include "shared/AnimationContext.h"
#include "shared/CallContext.h"
#include "shared/CallState.h"
#include "shared/ConstructedObject.h"
#include "shared/Counted.h"
#include "shared/CreatedObject.h"
#include "shared/Frame.h"
#include "shared/HandlerBaseA.h"
#include "shared/HandlerBaseB.h"
#include "shared/Less.h"
#include "shared/Matrix3x4.h"
#include "shared/MovieRoot.h"
#include "shared/NativeBaseA.h"
#include "shared/NativeBaseB.h"
#include "shared/ResultSlot.h"
#include "shared/ResultValue.h"
#include "shared/ScaleformVMState.h"
#include "shared/StaticDispatchReceiver_State.h"
#include "shared/StaticDispatchReceiver_Target.h"
#include "shared/ScaleformHeap.h"
#include "shared/ASStringNode.h"

// @f4 0x1423b8cf0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_5 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_5(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_5

// @f4 0x1423b8d80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_6 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_6

// @f4 0x1423b8df0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_7 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_7(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_7

// @f4 0x1423b8e80  Scaleform/gfx/as3/obj/media/as3_obj_media_soundmixer.cpp:88
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_media_SoundMixerCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundMixer
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundMixer(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_vftable;
    }
    static Pickable<SoundMixer> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundMixer;
}}

namespace Classes { namespace fl_media {
class SoundMixer
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundMixer(ClassTraits::fl_media::SoundMixer& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05a90 (TypeInfo "SoundMixer", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundMixer> ClassTraits::fl_media::SoundMixer::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundMixer> ctr(new (mh) SoundMixer(vm, Scaleform_GFx_AS3_fl_media_SoundMixerCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::SoundMixer> itr(static_cast<InstanceTraits::fl_media::SoundMixer*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_media_SoundMixerCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::SoundMixer> cl(new (mh) Classes::fl_media::SoundMixer(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_MakeClassTraits

// @f4 0x1423b8f70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_8 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_8

// @f4 0x1423b8fe0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_9 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_9(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_9

// @f4 0x1423b9070  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:255
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_media_SoundTransformCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundTransform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundTransform(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_vftable;
    }
    static Pickable<SoundTransform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundTransform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundTransform(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_vftable;
    }
};
}}

namespace Classes { namespace fl_media {
class SoundTransform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f068f0 (TypeInfo "SoundTransform", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundTransform> ClassTraits::fl_media::SoundTransform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundTransform> ctr(new (mh) SoundTransform(vm, Scaleform_GFx_AS3_fl_media_SoundTransformCI));
    Pickable<InstanceTraits::fl_media::SoundTransform> itr(new (mh) InstanceTraits::fl_media::SoundTransform(vm, Scaleform_GFx_AS3_fl_media_SoundTransformCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_MakeClassTraits

// @f4 0x1423b9150  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_10 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_10

// @f4 0x1423b91c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_11 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_11(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_11

// @f4 0x1423b9250  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_ulong {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_0(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong_at_8) + obj->offset, &args.code);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_ulong

// @f4 0x1423b92c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_1 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_1(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        VU result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_1

// @f4 0x1423b9330  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ID3Info {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_ID3Info(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info(holder->value_VNumber + Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ID3Info

// @f4 0x1423b93e0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:211
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_media_SoundChannelCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundChannel
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundChannel(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_vftable;
    }
    static Pickable<SoundChannel> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundChannel
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundChannel(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_vftable;
    }
};
}}

namespace Classes { namespace fl_media {
class SoundChannel;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05e30 (TypeInfo "SoundChannel", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundChannel> ClassTraits::fl_media::SoundChannel::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundChannel> ctr(new (mh) SoundChannel(vm, Scaleform_GFx_AS3_fl_media_SoundChannelCI));
    Pickable<InstanceTraits::fl_media::SoundChannel> itr(new (mh) InstanceTraits::fl_media::SoundChannel(vm, Scaleform_GFx_AS3_fl_media_SoundChannelCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_MakeClassTraits

// @f4 0x1423b94c0  Scaleform/gfx/as3/as3_marshalling.h:2626
struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3)(bool& result);

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_3(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}

// @f4 0x1423b9530  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_4 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_4

// @f4 0x1423b95a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_5 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct ASStringNode {
    uint8_t pad0[0x18];
    int32_t RefCount;

    void Release() {
        if (--RefCount == 0)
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

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_5(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->RefCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_5

// @f4 0x1423b9610  Scaleform/gfx/as3/as3_marshalling.h:2626
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_6(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6_at_8, apD);
}

// @f4 0x1423b9630  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_media {
struct VM
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Value
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_media(Result* result, VM* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_fl_media(void* context, VM* vm, Value* obj, uint64_t result, int32_t argc, uint64_t argv)
{
    uint8_t* data = obj->unknown010;
    Result args;
    Aux def_ags = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_media(&args, vm, result, argc, argv, &def_ags);
    if (vm->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media(data + Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media_at_8, args.unknown008, args.unknown010, args.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_media

// @f4 0x1423b97f0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:370
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_media_SoundCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Sound
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Sound(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_vftable;
    }
    static Pickable<Sound> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Sound
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Sound(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_vftable;
    }
};
}}

namespace Classes { namespace fl_media {
class Sound;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05fb0 (TypeInfo "Sound", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Sound> ClassTraits::fl_media::Sound::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Sound> ctr(new (mh) Sound(vm, Scaleform_GFx_AS3_fl_media_SoundCI));
    Pickable<InstanceTraits::fl_media::Sound> itr(new (mh) InstanceTraits::fl_media::Sound(vm, Scaleform_GFx_AS3_fl_media_SoundCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_MakeClassTraits

// @f4 0x1423b98d0  Scaleform/gfx/as3/obj/media/as3_obj_media_camera.cpp:123
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_media_CameraCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_Camera_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Camera
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Camera(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_vftable;
    }
    static Pickable<Camera> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Camera;
}}

namespace Classes { namespace fl_media {
class Camera
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Camera(ClassTraits::fl_media::Camera& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_media_Camera_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06708 (TypeInfo "Camera", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Camera> ClassTraits::fl_media::Camera::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Camera> ctr(new (mh) Camera(vm, Scaleform_GFx_AS3_fl_media_CameraCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::Camera> itr(static_cast<InstanceTraits::fl_media::Camera*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_media_CameraCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::Camera> cl(new (mh) Classes::fl_media::Camera(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_MakeClassTraits

// @f4 0x1423b99c0  Scaleform/gfx/as3/obj/media/as3_obj_media_id3info.cpp:99
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_media_ID3InfoCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class ID3Info
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ID3Info(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_vftable;
    }
    static Pickable<ID3Info> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class ID3Info
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ID3Info(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_vftable;
    }
};
}}

namespace Classes { namespace fl_media {
class ID3Info;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06600 (TypeInfo "ID3Info", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::ID3Info> ClassTraits::fl_media::ID3Info::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ID3Info> ctr(new (mh) ID3Info(vm, Scaleform_GFx_AS3_fl_media_ID3InfoCI));
    Pickable<InstanceTraits::fl_media::ID3Info> itr(new (mh) InstanceTraits::fl_media::ID3Info(vm, Scaleform_GFx_AS3_fl_media_ID3InfoCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_MakeClassTraits

// @f4 0x1423b9aa0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_0 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_0

// @f4 0x1423b9b10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_1 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_1

// @f4 0x1423b9b80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_2 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_2

// @f4 0x1423b9bf0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SoundChannel_SoundTransform {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_SoundTransform(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SoundChannel_SoundTransform

// @f4 0x1423b9ca0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.cpp:89
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_MakeClassTraits {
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

extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_vftable[];
extern const ObjectDefinition Scaleform_GFx_AS3_fl_media_SoundLoaderContextCI;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void Scaleform_GFx_AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct VM
{
    MovieRoot* root;

    VM* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_MakeClassTraits(MovieLoadContext* context);
};

VM* VM::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_MakeClassTraits(MovieLoadContext* vm)
{
    MovieHeap* heap = vm->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(newRoot, vm, &Scaleform_GFx_AS3_fl_media_SoundLoaderContextCI);
        newRoot->dispatch = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_vftable;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(child, vm, &Scaleform_GFx_AS3_fl_media_SoundLoaderContextCI);
        child->dispatch = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_vftable;
    }
    else
        child = nullptr;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        Scaleform_GFx_AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_MakeClassTraits

// @f4 0x1423b9e30  Scaleform/gfx/as3/as3_marshalling.h:2626
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5_at_8, apD);
}

// @f4 0x1423b9e50  Scaleform/gfx/as3/obj/media/as3_obj_media_microphone.cpp:115
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_media_MicrophoneCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_Microphone_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Microphone
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Microphone(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_vftable;
    }
    static Pickable<Microphone> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Microphone;
}}

namespace Classes { namespace fl_media {
class Microphone
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Microphone(ClassTraits::fl_media::Microphone& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_media_Microphone_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06890 (TypeInfo "Microphone", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Microphone> ClassTraits::fl_media::Microphone::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Microphone> ctr(new (mh) Microphone(vm, Scaleform_GFx_AS3_fl_media_MicrophoneCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::Microphone> itr(static_cast<InstanceTraits::fl_media::Microphone*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_media_MicrophoneCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::Microphone> cl(new (mh) Classes::fl_media::Microphone(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_MakeClassTraits

// @f4 0x1423b9f40  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_0 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_0

// @f4 0x1423b9fb0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_1 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_1(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_1

// @f4 0x1423ba040  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_2 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_2

// @f4 0x1423ba0b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_3 {
// Unknown purpose: computes a value, passes it through an optional list of modifiers, then hands it to a
// handler stored as a global pointer to member unless the owner's flag at +0xa8 is set.
class __multiple_inheritance Target;
struct Owner;

struct Value {
    void* unk00;
    void* unk08;
    Target* target;
};

typedef void (Target::*Handler)(void* arg, double value);

extern Handler Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3;

double Scaleform_GFx_NumberUtil_NaN(void* context, Owner* owner, Value* holder, void* arg);
void Scaleform_GFx_AS3_Value_Convert2Number(void* modifiers, uint32_t* count, double* value);

struct Params {
    Owner* owner;
    void* arg;
    double value;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_3(void* context, Owner* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    Target* target = obj->target;
    Params args;
    args.value = Scaleform_GFx_NumberUtil_NaN(context, vm, obj, result);
    args.owner = vm;
    args.arg = result;
    if (argc > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &argc, &args.value);
    }
    bool disabled = *((bool*)vm + 0xa8);
    if (!disabled) {
        (target->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3)(args.arg, args.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_3

// @f4 0x1423ba140  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_4 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_4

// @f4 0x1423ba1b0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ID3Info {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_ID3Info(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ID3Info

// @f4 0x1423ba1d0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Sound {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Sound(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Sound

// @f4 0x1423ba1f0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundChannel {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_SoundChannel(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundChannel

// @f4 0x1423ba210  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundLoaderContext {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_SoundLoaderContext(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundLoaderContext

// @f4 0x1423ba230  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundTransform {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_SoundTransform(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundTransform

// @f4 0x1423ba260  Scaleform/gfx/as3/as3_marshalling.h:1209
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI[];

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* a_value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* a_value);

void Scaleform_GFx_AS3_Convert_fl_media(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue value;
    value.type = 0;
    value.objectInterface = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(a_owner, Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value); else Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
}

// @f4 0x1423ba2c0  Scaleform/gfx/as3/as3_marshalling.h:1201
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_ID3Info {
// Releases a reference to an engine object.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

// Stores the object in a pending-reference record.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* record, void* object);

// A reference-counted object: its count shares a word with flag bits at 0x20.
// src: reasoned name
struct RefObject {
    uint8_t pad00[0x20];
    uint32_t refCount;  // 0x20
};

// The slot holding the referenced object; the low bit may carry a tag.
// src: reasoned name
struct RefSlot {
    void* value;  // 0x00
};

// Bumps the object's count, hands it to the record and then drops the
// temporary reference again.  src: reasoned name
void RefSlot_Reset(void* to, RefSlot* from)
{
    void* object = from->value;
    if (object != NULL) {
        RefObject* ref = (RefObject*)object;
        ref->refCount = (ref->refCount + 1) & 0x8fbfffff;
    }

    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(to, object);

    if (object != NULL && ((uintptr_t)object & 1) == 0) {
        RefObject* ref = (RefObject*)object;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0) {
            ref->refCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_ID3Info

// @f4 0x1423ba3f0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_ID3Info {
// Scaleform_GFx_AS3_Value_Pick_ID3Info: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_ID3Info(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_ID3Info

// @f4 0x1423ba400  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_media_Sound {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_media_Sound: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_media_Sound(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_media_Sound

// @f4 0x1423ba410  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundChannel {
// Scaleform_GFx_AS3_Value_Pick_SoundChannel: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_SoundChannel(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundChannel

// @f4 0x1423ba420  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundLoaderContext {
struct ScriptValue;
struct ScriptObject;
struct ObjectPointer {
    ScriptObject* object;
    explicit ObjectPointer(ScriptObject* source) : object(source) {}
};

extern void Scaleform_GFx_AS3_Value_Pick_Object(ScriptValue* value, ScriptObject* object);

void Scaleform_GFx_AS3_Value_Pick_SoundLoaderContext(ScriptValue* value, ObjectPointer v) {
    Scaleform_GFx_AS3_Value_Pick_Object(value, v.object);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundLoaderContext

// @f4 0x1423ba430  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundTransform {
// Scaleform_GFx_AS3_Value_Pick_SoundTransform: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_SoundTransform(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundTransform

// @f4 0x1423ba440  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_SoundLoaderContext {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* r);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* r);
extern char Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI;

void Scaleform_GFx_AS3_ReadArg_fl_media(void* vm, uint32_t n, void** c, uint32_t argc, uint64_t argv)
{
    if (argc <= n)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI, &result, argv + ((uint64_t)n << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_SoundLoaderContext

// @f4 0x1423ba4b0  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_SoundLoaderContext {
struct Var
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    uint64_t result;    // 0x10

    int8_t GetType() const { return (int8_t)(type & 0x1f); }
    bool IsHeap() const { return (type >> 9) & 1; }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* table, Var* out);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
extern char Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI;

void* Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_media(void* self, void* vm, uint64_t* to)
{
    Var r;
    r.type = 0;
    r.value = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI, &r);
    *to = r.result;
    if ((int)(r.type & 0x1f) > 9)
    {
        if (r.IsHeap()) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&r); else Scaleform_GFx_AS3_Value_ReleaseInternal(&r);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_SoundLoaderContext

// @f4 0x1423ba530  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ID3Info {
struct Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry {
    uint8_t base[0x20];
    uint32_t refCount;
};

struct Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Handle {
    Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry* entry;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry* entry);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry* entry);

// Passes the handle's entry to the target and then drops the handle: tagged handles are untagged, pooled entries lose a reference.
void* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media(void* result, void* to, Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Handle* from)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(to, from->entry);
    Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry* entry = from->entry;
    if (entry) {
        if ((uintptr_t)entry & 1) {
            from->entry = (Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry*)((uintptr_t)entry - 1);
        } else if (entry->refCount & 0x3fffff) {
            --entry->refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(entry);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ID3Info

// @f4 0x1423ba670  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_double_ctor_AS3_Obj_Media_All {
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
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2Number(double& result) const;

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
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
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
    value.Scaleform_GFx_AS3_Value_Convert2Number(out);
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
template UnboxArgV1<Value, double>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<double>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_double_ctor_AS3_Obj_Media_All

// @f4 0x1423ba7d0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_long_ctor {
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
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2Number(double& result) const;
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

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
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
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
    value.Scaleform_GFx_AS3_Value_Convert2Number(out);
}

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.Convert2Int32(out);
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
template UnboxArgV2<Value, double, long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<double, long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_long_ctor

// @f4 0x1423ba860  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_media {
// src: reasoned name
struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct VM {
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
    uint8_t HandleException;   // 0xa8
};

// src: reasoned name
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_long_ctor(Result* self, VM* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* context, const void* name, Variant* out, uint64_t* slot);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
extern char Scaleform_GFx_AS3_fl_media_SoundTransformTI;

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

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_media(Result* self, VM* vm, void* result, uint32_t argc, Frame* argv, Source* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_long_ctor(self, vm, result, argc, argv, da);
    self->unk20 = da->unk10;
    if (vm->HandleException == 0 && argc > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_media_SoundTransformTI, &variant, &argv->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_media

// @f4 0x1423ba930  Scaleform/gfx/as3/obj/media/as3_obj_media_camera.cpp:116
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_ctor {
// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_ctor

// @f4 0x1423ba960  Scaleform/gfx/as3/obj/media/as3_obj_media_camera.cpp:89
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Camera_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_Camera_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_media_Camera_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_media_Camera_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_media_Camera_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Camera_ctor

// @f4 0x1423ba990  Scaleform/gfx/as3/obj/media/as3_obj_media_id3info.cpp:92
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_ctor

// @f4 0x1423ba9c0  Scaleform/gfx/as3/obj/media/as3_obj_media_id3info.cpp:70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_ctor

// @f4 0x1423ba9f0  Scaleform/gfx/as3/obj/media/as3_obj_media_id3info.cpp:44
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor {
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void* self);
extern "C" float Scaleform_GFx_AS3_Instances_fl_media_ID3Info_vftable;

struct ID3Info {
    void* vtable;
    uint8_t unk08[0x20];
    void* pTraits;
    uint8_t unk30[0x10];
    void* album;
    void* artist;
    void* comment;
    void* genre;
    void* songName;
    void* track;
    void* year;
};

struct RefCounted {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" ID3Info* Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(ID3Info* self)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(self);
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_media_ID3Info_vftable;

    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pTraits) + 0x80);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    void* p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->album = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pTraits) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->artist = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pTraits) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->comment = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pTraits) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->genre = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pTraits) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->songName = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pTraits) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->track = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pTraits) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->year = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor

// @f4 0x1423bab00  Scaleform/gfx/as3/obj/media/as3_obj_media_microphone.cpp:108
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_ctor

// @f4 0x1423bab30  Scaleform/gfx/as3/obj/media/as3_obj_media_microphone.cpp:84
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Microphone_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_Microphone_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_media_Microphone_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_media_Microphone_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_media_Microphone_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Microphone_ctor

// @f4 0x1423bab60  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:363
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_ctor

// @f4 0x1423bab90  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:341
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_ctor

// @f4 0x1423babc0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:78
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_media_Sound_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_media_Sound_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_ctor

// @f4 0x1423babf0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:204
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_ctor

// @f4 0x1423bac20  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:182
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_ctor

// @f4 0x1423bac50  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:51
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_ctor

// @f4 0x1423bac80  Scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.cpp:82
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_ctor

// @f4 0x1423bacb0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.cpp:60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_ctor

// @f4 0x1423bace0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.cpp:39
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_ctor {
struct SoundLoaderContext
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 bufferTime;
	unsigned char checkPolicyFile;
};
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(SoundLoaderContext* apThis);
extern void* Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable[];

SoundLoaderContext* Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_ctor(SoundLoaderContext* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable;
	apThis->checkPolicyFile = 0;
	apThis->bufferTime = 0x408f400000000000;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_ctor

// @f4 0x1423bad20  Scaleform/gfx/as3/obj/media/as3_obj_media_soundmixer.cpp:81
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_ctor

// @f4 0x1423bad50  Scaleform/gfx/as3/obj/media/as3_obj_media_soundmixer.cpp:53
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_ctor

// @f4 0x1423bad80  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:248
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_ctor

// @f4 0x1423badb0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:226
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_ctor

// @f4 0x1423bade0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:62
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_ctor

// @f4 0x1423bae40  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_ID3Info {
struct VM
{
    char field_00[0xa8];
    uint8_t HandleException;
};

struct ID3Info
{
    char field_00[0x20];
    uint32_t RefCount;
};

struct Holder
{
    VM* context;
    void* target;
    ID3Info* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, ID3Info* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ID3Info* object);

inline bool IsTagged(ID3Info* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(ID3Info* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->RefCount;
        if ((refs & 0x3fffff) != 0) {
            object->RefCount = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_media(Holder* holder)
{
    if (!holder->context->HandleException) {
        void* target = holder->target;
        ID3Info* object = holder->object;
        if (object) {
            object->RefCount = (object->RefCount + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, object);
        Release(object);
    }
    ID3Info* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<ID3Info*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->RefCount;
        if ((refs & 0x3fffff) != 0) {
            held->RefCount = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_ID3Info

// @f4 0x1423baf20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Camera {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_dtor(Camera* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_dtor

// @f4 0x1423baf90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ID3Info {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_dtor(ID3Info* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_dtor

// @f4 0x1423bb000
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor {

struct ID3Info {
    void* field00;
    void* _pRCC;
    void* pNext;
    void* pPrev;
    void* field20;
    void* pTraits;
    void* DynAttrs;
    void* pUserDataHolder;
    ASStringNode* album;
    ASStringNode* artist;
    ASStringNode* comment;
    ASStringNode* genre;
    ASStringNode* songName;
    ASStringNode* track;
    ASStringNode* year;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* rep);
void Scaleform_GFx_AS3_Instance_dtor(ID3Info* self);

void Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor(ID3Info* self)
{
    {
        ASStringNode* rep = self->year;
        if (--rep->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        ASStringNode* rep = self->track;
        if (--rep->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        ASStringNode* rep = self->songName;
        if (--rep->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        ASStringNode* rep = self->genre;
        if (--rep->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        ASStringNode* rep = self->comment;
        if (--rep->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        ASStringNode* rep = self->artist;
        if (--rep->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        ASStringNode* rep = self->album;
        if (--rep->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor

// @f4 0x1423bb080
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Microphone {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_dtor(Microphone* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_dtor

// @f4 0x1423bb0f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Sound {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_dtor(Sound* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_dtor

// @f4 0x1423bb170
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct SoundChannel {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_dtor(SoundChannel* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_dtor

// @f4 0x1423bb1f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct SoundLoaderContext {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_dtor(SoundLoaderContext* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_dtor

// @f4 0x1423bb270
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct SoundMixer {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_dtor(SoundMixer* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_dtor

// @f4 0x1423bb2e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct SoundTransform {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_dtor(SoundTransform* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_dtor

// @f4 0x1423bb360
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_scalar_deleting_dtor {
struct Camera {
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

void Scaleform_GFx_AS3_Traits_dtor(Camera* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Camera* Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_scalar_deleting_dtor(Camera* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_scalar_deleting_dtor

// @f4 0x1423bb3d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Camera_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_media_Camera_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Camera_scalar_deleting_dtor

// @f4 0x1423bb410
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_scalar_deleting_dtor {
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
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff)
                {
                    --object->referenceState;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
};


extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct ID3Info
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* pNext;
    GcObject* pPrev;
    uint32_t RefCount;
    uint32_t objectFlags;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t propertyData68;
    uint64_t Flags;
    uint64_t propertyData78;
    uint64_t pVM;
    GcPointer pConstructor;
    GcPointer pParent;
    uint64_t pVTable_pObject;
    uint64_t memberDataA0;
    void* InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    GcPointer retainedObject;

    ID3Info* Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_scalar_deleting_dtor(unsigned deleteFlags);
};

void Scaleform_GFx_AS3_Traits_dtor(ID3Info* object);

ID3Info* ID3Info::Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_scalar_deleting_dtor(unsigned deleteFlags)
{
    retainedObject.Release();
    Scaleform_GFx_AS3_Traits_dtor(this);
    if (deleteFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_scalar_deleting_dtor

// @f4 0x1423bb480
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_scalar_deleting_dtor

// @f4 0x1423bb4c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_media_ID3Info_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_scalar_deleting_dtor

// @f4 0x1423bb500
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_scalar_deleting_dtor {
struct Microphone {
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

void Scaleform_GFx_AS3_Traits_dtor(Microphone* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Microphone* Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_scalar_deleting_dtor(Microphone* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_scalar_deleting_dtor

// @f4 0x1423bb570
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Microphone_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_media_Microphone_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Microphone_scalar_deleting_dtor

// @f4 0x1423bb5b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_scalar_deleting_dtor {
struct Sound {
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

void Scaleform_GFx_AS3_Traits_dtor(Sound* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Sound* Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_scalar_deleting_dtor(Sound* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_scalar_deleting_dtor

// @f4 0x1423bb620
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_scalar_deleting_dtor

// @f4 0x1423bb660
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Destroy(unsigned int flag);
};

void *ObjectStub::Destroy(unsigned int flag)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_scalar_deleting_dtor

// @f4 0x1423bb6a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_scalar_deleting_dtor {
struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk09();
    virtual void unk0A();
    virtual void Realloc();
    virtual void Free(void* block); // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Traits
{
    uint8_t  unk00[0x20];
    uint32_t RefCount; // 0x20, low 22 bits count references
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Traits* resource);

struct SoundChannel
{
    SoundChannel* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_scalar_deleting_dtor(uint32_t flags);

    uint8_t unk00[0xC8];
    // 0xC8: a resource pointer, or a tagged value when the low bit is set
    Traits* ITraits;
};

void Scaleform_GFx_AS3_Traits_dtor(SoundChannel* object); // base destructor

// Deleting destructor: releases the resource, runs the base destructor and frees the object when bit 0 is set.
SoundChannel* SoundChannel::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_scalar_deleting_dtor(uint32_t flags)
{
    Traits* r = ITraits;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            ITraits = reinterpret_cast<Traits*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->RefCount;
            if (count & 0x3FFFFF)
            {
                r->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(r);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_scalar_deleting_dtor

// @f4 0x1423bb710
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_scalar_deleting_dtor

// @f4 0x1423bb750
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_scalar_deleting_dtor {
struct Deletable;

// The allocator singleton: a virtual interface whose Free slot the deleting destructor uses.  src: reasoned name
class MemoryHeap {
public:
    virtual void unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown48();
    virtual void unknown50();
    virtual void Realloc();
    virtual void Free(void* object);  // 0x60
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Deletable* self);

// Destroys the object and releases its storage through the allocator when the low flag asks for it.
// src: reasoned name
Deletable* Deletable_ScalarDeletingDtor(Deletable* self, unsigned int flags)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(self);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_scalar_deleting_dtor

// @f4 0x1423bb790
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor {
struct SoundLoaderContext {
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

void Scaleform_GFx_AS3_Traits_dtor(SoundLoaderContext* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
SoundLoaderContext* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor(SoundLoaderContext* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor

// @f4 0x1423bb800
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor

// @f4 0x1423bb840
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instance_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_scalar_deleting_dtor

// @f4 0x1423bb880
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_scalar_deleting_dtor {
struct SoundMixer {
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

void Scaleform_GFx_AS3_Traits_dtor(SoundMixer* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
SoundMixer* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_scalar_deleting_dtor(SoundMixer* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_scalar_deleting_dtor

// @f4 0x1423bb8f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_scalar_deleting_dtor

// @f4 0x1423bb9a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_scalar_deleting_dtor

// @f4 0x1423bb9e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instance_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_scalar_deleting_dtor

// @f4 0x1423bbad0  Scaleform/gfx/as3/obj/media/as3_obj_media_id3info.h:116
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeInstance

// @f4 0x1423bbb20  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.h:240
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeInstance {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable[];

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);

ObjectOutput* Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeInstance(ObjectOutput* output, void* t)
{
    CreatedObject* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(object, t);
        output->object = object;
        object->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeInstance

// @f4 0x1423bbb90  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.h:176
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeInstance {
extern void* Scaleform_GFx_AS3_Traits_Alloc(void*);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(void*, void*);
extern char Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable;          // the games vtable

// Created object: manual vtable store at 0.
struct New151 {
    void* vtbl;                 // +0x00
};

// Stand-in (Q5 flagged until include/ has the class).
class SoundChannel {
public:
    void* f00;                  // +0x00 holder slot

    SoundChannel* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeInstance(void* p2);
};

SoundChannel* SoundChannel::Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeInstance(void* t)
{
    New151* o = (New151*)Scaleform_GFx_AS3_Traits_Alloc(t);
    if (o) {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(o, t);
        f00 = o;
        o->vtbl = &Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable;
    } else {
        f00 = 0;
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeInstance

// @f4 0x1423bbc00  Scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.h:111
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeInstance {
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint64_t, uint64_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable[];

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeInstance(uint64_t arg1, uint64_t t)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(callResult1, t);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0x408f400000000000ULL;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeInstance

// @f4 0x1423bbc80  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.h:209
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeInstance {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable[];

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(CreatedObject* object, void* source);

ObjectOutput* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeInstance(ObjectOutput* output, void* t)
{
    CreatedObject* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(object, t);
        output->object = object;
        object->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeInstance

// @f4 0x1423bbcf0  Scaleform/gfx/as3/obj/media/as3_obj_media_id3info.cpp:77
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeObject

// @f4 0x1423bbd30  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:348
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeObject

// @f4 0x1423bbd90  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:189
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeObject

// @f4 0x1423bbdf0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundloadercontext.cpp:67
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeObject {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* t);
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void* obj, void* t);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Object(void* result, void* obj);
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable[];

// Allocated GFx AS3 object layout (src: reasoned)
struct GfxAs3Object
{
    void* pStaticData;   // offset 0x00
    unsigned char pad8[0x38];
    void* pVTable;       // offset 0x40
    unsigned char unkFlag; // offset 0x48
};

// src: PDB 1.10.155
void Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeObject(void* this_, void* result, void* t)
{
    GfxAs3Object* v5 = reinterpret_cast<GfxAs3Object*>(Scaleform_GFx_AS3_Traits_Alloc(t));
    GfxAs3Object* v6 = v5;
    if (v5 != nullptr) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(v5, t);
        v6->unkFlag = 0;
        v6->pStaticData = (void*)Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable;
        v6->pVTable = reinterpret_cast<void*>(0x408F400000000000ULL);
    } else {
        v6 = nullptr;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v6);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeObject

// @f4 0x1423bbe60  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:233
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeObject

// @f4 0x1423bbef0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:88
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void bytesLoadedGet() const;
};
extern const char str_The_method_Sound_bytesLoadedGet_is_not_i[];

void Sound::bytesLoadedGet() const
{
    runtime->services->log->Write(2, str_The_method_Sound_bytesLoadedGet_is_not_i);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet

// @f4 0x1423bbf20  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:101
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void bytesTotalGet() const;
};
extern const char str_The_method_Sound_bytesTotalGet_is_not_im[];

void Sound::bytesTotalGet() const
{
    runtime->services->log->Write(2, str_The_method_Sound_bytesTotalGet_is_not_im);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet

// @f4 0x1423bbf50  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:153
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_close {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void close() const;
};
extern const char str_The_method_Sound_close_is_not_implemente[];

void Sound::close() const
{
    runtime->services->log->Write(2, str_The_method_Sound_close_is_not_implemente);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_close

// @f4 0x1423bbfc0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:114
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void id3Get() const;
};
extern const char str_The_method_Sound_id3Get_is_not_implement[];

void Sound::id3Get() const
{
    runtime->services->log->Write(2, str_The_method_Sound_id3Get_is_not_implement);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr

// @f4 0x1423bbff0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:121
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void isBufferingGet() const;
};
extern const char str_The_method_Sound_isBufferingGet_is_not_i[];

void Sound::isBufferingGet() const
{
    runtime->services->log->Write(2, str_The_method_Sound_isBufferingGet_is_not_i);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet

// @f4 0x1423bc020  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:57
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundChannel { unsigned char unknown[0x28]; Runtime* runtime;
    void leftPeakGet() const;
};
extern const char str_The_method_SoundChannel_leftPeakGet_is_n[];

void SoundChannel::leftPeakGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundChannel_leftPeakGet_is_n);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet

// @f4 0x1423bc050  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:72
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void leftToLeftGet() const;
};
extern const char str_The_method_SoundTransform_leftToLeftGet[];

void SoundTransform::leftToLeftGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_leftToLeftGet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet

// @f4 0x1423bc080  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:79
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void leftToLeftSet() const;
};
extern const char str_The_method_SoundTransform_leftToLeftSet[];

void SoundTransform::leftToLeftSet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_leftToLeftSet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet

// @f4 0x1423bc0b0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:86
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void leftToRightGet() const;
};
extern const char str_The_method_SoundTransform_leftToRightGet[];

void SoundTransform::leftToRightGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_leftToRightGet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet

// @f4 0x1423bc0e0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:93
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void leftToRightSet() const;
};
extern const char str_The_method_SoundTransform_leftToRightSet[];

void SoundTransform::leftToRightSet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_leftToRightSet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet

// @f4 0x1423bc110  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void lengthGet() const;
};
extern const char str_The_method_Sound_lengthGet_is_not_implem[];

void Sound::lengthGet() const
{
    runtime->services->log->Write(2, str_The_method_Sound_lengthGet_is_not_implem);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet

// @f4 0x1423bc140  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:170
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_load {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void load() const;
};
extern const char str_The_method_Sound_load_is_not_implemented[];

void Sound::load() const
{
    runtime->services->log->Write(2, str_The_method_Sound_load_is_not_implemented);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_load

// @f4 0x1423bc170  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:100
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void panGet() const;
};
extern const char str_The_method_SoundTransform_panGet_is_not[];

void SoundTransform::panGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_panGet_is_not);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet

// @f4 0x1423bc1a0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:111
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void panSet() const;
};
extern const char str_The_method_SoundTransform_panSet_is_not[];

void SoundTransform::panSet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_panSet_is_not);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet

// @f4 0x1423bc1d0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:189
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_play {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void play() const;
};
extern const char str_The_method_Sound_play_is_not_implemented[];

void Sound::play() const
{
    runtime->services->log->Write(2, str_The_method_Sound_play_is_not_implemented);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_play

// @f4 0x1423bc200  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:64
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundChannel { unsigned char unknown[0x28]; Runtime* runtime;
    void positionGet() const;
};
extern const char str_The_method_SoundChannel_positionGet_is_n[];

void SoundChannel::positionGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundChannel_positionGet_is_n);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet

// @f4 0x1423bc230  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:78
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundChannel { unsigned char unknown[0x28]; Runtime* runtime;
    void rightPeakGet() const;
};
extern const char str_The_method_SoundChannel_rightPeakGet_is[];

void SoundChannel::rightPeakGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundChannel_rightPeakGet_is);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet

// @f4 0x1423bc260  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void rightToLeftGet() const;
};
extern const char str_The_method_SoundTransform_rightToLeftGet[];

void SoundTransform::rightToLeftGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_rightToLeftGet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet

// @f4 0x1423bc290  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:130
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void rightToLeftSet() const;
};
extern const char str_The_method_SoundTransform_rightToLeftSet[];

void SoundTransform::rightToLeftSet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_rightToLeftSet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet

// @f4 0x1423bc2c0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:137
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void rightToRightGet() const;
};
extern const char str_The_method_SoundTransform_rightToRightGe[];

void SoundTransform::rightToRightGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_rightToRightGe);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet

// @f4 0x1423bc2f0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:144
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void rightToRightSet() const;
};
extern const char str_The_method_SoundTransform_rightToRightSe[];

void SoundTransform::rightToRightSet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_rightToRightSe);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet

// @f4 0x1423bc320  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:138
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_AS3_Obj_Media_All {
extern const char str_The_method_SoundChannel_soundTransformGe[];

// Receives messages at a severity level.
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Post(int level, const char* message);
};

struct VM
{
    uint8_t pad00[0x20];
    FlashUI* sink;  // 0x20
};

struct Traits
{
    uint8_t pad00[0x80];
    VM* owner;  // 0x80
};

// An empty result handle.
struct ResultHandle
{
    ResultHandle() : object(0) {}

    void* object;
};

struct SoundChannel
{
    uint8_t pad00[0x28];
    Traits* pTraits;  // 0x28

    ResultHandle Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_AS3_Obj_Media_All();
};

// Reports that the query is unsupported and returns an empty handle.
ResultHandle SoundChannel::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_AS3_Obj_Media_All()
{
    ResultHandle result;
    pTraits->owner->sink->Post(2, str_The_method_SoundChannel_soundTransformGe);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_AS3_Obj_Media_All

// @f4 0x1423bc360  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:85
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundChannel { unsigned char unknown[0x28]; Runtime* runtime;
    void soundTransformGet() const;
};
extern const char str_The_method_SoundChannel_soundTransformGe[];

void SoundChannel::soundTransformGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundChannel_soundTransformGe);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr

// @f4 0x1423bc390  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:106
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundChannel { unsigned char unknown[0x28]; Runtime* runtime;
    void soundTransformSet() const;
};
extern const char str_The_method_SoundChannel_soundTransformSe[];

void SoundChannel::soundTransformSet() const
{
    runtime->services->log->Write(2, str_The_method_SoundChannel_soundTransformSe);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet

// @f4 0x1423bc3c0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:124
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundChannel { unsigned char unknown[0x28]; Runtime* runtime;
    void stop() const;
};
extern const char str_The_method_SoundChannel_stop_is_not_impl[];

void SoundChannel::stop() const
{
    runtime->services->log->Write(2, str_The_method_SoundChannel_stop_is_not_impl);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop

// @f4 0x1423bc3f0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:142
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct Sound { unsigned char unknown[0x28]; Runtime* runtime;
    void urlGet() const;
};
extern const char str_The_method_Sound_urlGet_is_not_implement[];

void Sound::urlGet() const
{
    runtime->services->log->Write(2, str_The_method_Sound_urlGet_is_not_implement);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet

// @f4 0x1423bc420  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:151
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void volumeGet() const;
};
extern const char str_The_method_SoundTransform_volumeGet_is_n[];

void SoundTransform::volumeGet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_volumeGet_is_n);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet

// @f4 0x1423bc450  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct SoundTransform { unsigned char unknown[0x28]; Runtime* runtime;
    void volumeSet() const;
};
extern const char str_The_method_SoundTransform_volumeSet_is_n[];

void SoundTransform::volumeSet() const
{
    runtime->services->log->Write(2, str_The_method_SoundTransform_volumeSet_is_n);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet

// @f4 0x142b335b0  Scaleform/kernel/sf_hash.h:1209
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142b335f0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:63
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1

// @f4 0x142b33620  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info

// @f4 0x142b33650  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:65
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3

// @f4 0x142b33680  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:66
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4

// @f4 0x142b336b0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:67
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5

// @f4 0x142b336e0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:68
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6

// @f4 0x142b33710  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong

// @f4 0x142b33740  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:39
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1

// @f4 0x142b33770  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2

// @f4 0x142b337a0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:41
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform

// @f4 0x142b337d0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:43
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5

// @f4 0x142b33800  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:38
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0

// @f4 0x142b33830  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:45
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2

// @f4 0x142b33860  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:47
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4

// @f4 0x142b33890  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:49
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6

// @f4 0x142b338c0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:51
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8

// @f4 0x142b338f0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:53
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10

// @f4 0x142b33920  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:43
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0

// @f4 0x142b33950  Scaleform/gfx/as3/obj/media/as3_obj_media_soundchannel.cpp:42
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel

// @f4 0x142b33980  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:44
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1

// @f4 0x142b339b0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:46
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3

// @f4 0x142b339e0  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:48
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5

// @f4 0x142b33a10  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7

// @f4 0x142b33a40  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:52
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9

// @f4 0x142b33a70  Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform.cpp:54
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11

// @f4 0x142b33aa0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:69
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_load();
};

// Handler-table entry initialized here: the callback and its zero adjustment.
// src: reasoned name (a handler-table entry whose callback is Scaleform_GFx_AS3_Instances_fl_media_Sound_load)
extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media = &Handler::Scaleform_GFx_AS3_Instances_fl_media_Sound_load;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media

// @f4 0x142b33ad0  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_play(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media() {
    Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_play;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media
