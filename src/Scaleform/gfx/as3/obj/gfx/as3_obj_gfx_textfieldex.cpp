// Functions of Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <type_traits>
#include "shared/ASStringManager.h"
#include "shared/AnimationContext.h"
#include "shared/CallContext.h"
#include "shared/CallState.h"
#include "shared/Counted.h"
#include "shared/CreatedObject.h"
#include "shared/Frame.h"
#include "shared/HandleTarget.h"
#include "shared/Less.h"
#include "shared/Matrix3x4.h"
#include "shared/NativeBaseA.h"
#include "shared/NativeBaseB.h"
#include "shared/ResultSlot.h"
#include "shared/ResultValue.h"
#include "shared/ScaleformVMState.h"
#include "shared/MemoryHeap.h"
#include "shared/CheckResult.h"
#include "shared/Container.h"
#include "shared/ThunkInfo.h"
#include "shared/HandlerBaseA.h"
#include "shared/HandlerBaseB.h"
#include "shared/ASStringNode.h"

// @f4 0x142406380  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SystemEx_0 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_0_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_0)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_SystemEx_0(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_0(data + Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_0_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SystemEx_0

// @f4 0x1424063e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GamePadAnalogEvent_9 {
struct RefCountedMember { char pad0[0x18]; int32_t refCount; };
struct SubsystemBlock { char pad0[0x40]; RefCountedMember member; };
struct Subsystem { char pad0[0x208]; SubsystemBlock* block; };
struct OwnerNode { char pad0[0x10]; Subsystem* subsystem; char pad1[0x90]; uint8_t suppressed; };
struct ContextNode { char pad0[0x10]; char* base; };
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9)(void* adjusted, RefCountedMember** holder);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* target, RefCountedMember** holder);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCountedMember* holder);
struct CallFrame {
    OwnerNode* owner;
    void* target;
    RefCountedMember* holder;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_GamePadAnalogEvent_9(void*, OwnerNode* vm, ContextNode* obj, void* result)
{
    char* base = obj->base;
    CallFrame args;
    args.owner = vm;
    args.target = result;
    OwnerNode* node = args.owner;
    args.holder = &node->subsystem->block->member;
    args.holder->refCount++;
    Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9(base + Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9_at_8, &args.holder);
    if (args.owner->suppressed == 0) {
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.holder);
    }
    RefCountedMember* holder = args.holder;
    if (--holder->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(holder);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GamePadAnalogEvent_9

// @f4 0x142406450  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_0 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_0(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0(data + Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_0

// @f4 0x142406600  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_FocusManager_1 {
struct FocusManager : NativeBaseA, NativeBaseB
{
};

extern void (FocusManager::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_1)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    FocusManager* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_FocusManager_1(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_1)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_FocusManager_1

// @f4 0x142406670  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_SystemEx_1 {
struct SystemEx : NativeBaseA, NativeBaseB
{
};

extern void (SystemEx::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_1)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    SystemEx* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_SystemEx_1(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_1)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_SystemEx_1

// @f4 0x142406790  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:328
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_ExtensionsCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class Extensions
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Extensions(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_vftable;
    }
    static Pickable<Extensions> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class Extensions;
}}

namespace Classes { namespace fl_gfx {
class Extensions
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t EDGEAA_INHERIT;
    uint32_t EDGEAA_ON;
    uint32_t EDGEAA_OFF;
    uint32_t EDGEAA_DISABLE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Extensions(ClassTraits::fl_gfx::Extensions& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_vftable;
        EDGEAA_INHERIT = 0;
        EDGEAA_ON = 1;
        EDGEAA_OFF = 2;
        EDGEAA_DISABLE = 3;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f145b0 (TypeInfo "Extensions", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::Extensions> ClassTraits::fl_gfx::Extensions::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Extensions> ctr(new (mh) Extensions(vm, Scaleform_GFx_AS3_fl_gfx_ExtensionsCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::Extensions> itr(static_cast<InstanceTraits::fl_gfx::Extensions*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_gfx_ExtensionsCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::Extensions> cl(new (mh) Classes::fl_gfx::Extensions(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_MakeClassTraits

// @f4 0x142406880  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_2 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_2(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2(data + Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_2

// @f4 0x1424068e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SystemEx_2 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_2)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_SystemEx_2(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_2(Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_2_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SystemEx_2

// @f4 0x142406a60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.cpp:102
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_KeyboardEventExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class KeyboardEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyboardEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_vftable;
    }
    static Pickable<KeyboardEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class KeyboardEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyboardEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_vftable;
    }
};
}}

namespace Classes { namespace fl_gfx {
class KeyboardEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16190 (TypeInfo "KeyboardEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::KeyboardEventEx> ClassTraits::fl_gfx::KeyboardEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<KeyboardEventEx> ctr(new (mh) KeyboardEventEx(vm, Scaleform_GFx_AS3_fl_gfx_KeyboardEventExCI));
    Pickable<InstanceTraits::fl_gfx::KeyboardEventEx> itr(new (mh) InstanceTraits::fl_gfx::KeyboardEventEx(vm, Scaleform_GFx_AS3_fl_gfx_KeyboardEventExCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_MakeClassTraits

// @f4 0x142406b40  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_FocusManager_3 {
struct FocusManager : NativeBaseA, NativeBaseB
{
};

extern void (FocusManager::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_3)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    FocusManager* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_FocusManager(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_3)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_FocusManager_3

// @f4 0x142406bb0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_SystemEx_3 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3_at_8;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_SystemEx(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_SystemEx_3

// @f4 0x142406d20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_SystemEx_4 {
struct StringManager;
struct MovieValue;
struct Movie;
struct CallbackContext;

struct StringNode
{
    char* text;
    StringManager* manager;
    StringNode* link;
    uint32_t references;
};

struct MovieString
{
    StringNode* node;
};

struct CallbackArguments
{
    void* callback;
    MovieValue* arguments;
    Movie* movie;

    bool HasException() const
    {
        const size_t exceptionOffset = 0xa8;
        return *(reinterpret_cast<const char*>(this) + exceptionOffset);
    }
};

struct CallbackTarget
{
    void* vtable;
    void* binding;
    char* target;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(MovieValue* result, const MovieString* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode* node);

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4)(void* object, MovieString* result);

inline StringNode* EmptyString(Movie* movie)
{
    const size_t stringManagerOffset = 0x208;
    const size_t emptyStringOffset = 0x40;
    StringManager* manager = *reinterpret_cast<StringManager**>(
        reinterpret_cast<char*>(movie) + stringManagerOffset);
    return reinterpret_cast<StringNode*>(reinterpret_cast<char*>(manager) + emptyStringOffset);
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_SystemEx_4(CallbackContext*, CallbackArguments* arguments, CallbackTarget* obj, MovieValue* result)
{
    struct Invocation
    {
        CallbackArguments* arguments;
        MovieValue* result;
        MovieString value;
    };

    char* object = obj->target;
    Invocation invocation;
    invocation.arguments = arguments;
    invocation.result = result;
    invocation.value.node = EmptyString(invocation.arguments->movie);
    ++invocation.value.node->references;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4(object + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4_at_8, &invocation.value);
    if (!invocation.arguments->HasException())
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(invocation.result, &invocation.value);

    StringNode* node = invocation.value.node;
    if (--node->references == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_SystemEx_4

// @f4 0x142406d90  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_InteractiveObjectEx_0_InteractiveObject {
extern "C" {
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* object, void* key, void* result, void* context);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* value);
extern void* Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
extern int Scaleform_GFx_AS3_ThunkFunc2_Method_InteractiveObjectEx_0_InteractiveObject_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_InteractiveObjectEx_0_InteractiveObject)(void* target, void* context, void* data, bool truthy);
}

// A temporary script value whose reference is released when the value goes out of scope.
struct ScriptValue {
    int32_t type;
    int32_t reserved;
    void* ref;
    void* data;
    uint64_t extra;

    ScriptValue() : type(0), ref(nullptr) {}

    ~ScriptValue()
    {
        if ((type & 0x1f) > 9) {
            uint8_t flags = (uint8_t)((uint32_t)type >> 9);
            if ((flags & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

struct VM {
    char reserved[0xa8];
    bool skipDispatch;
};

struct Value {
    char reserved[0x10];
    void* table;
};

struct Context {
    char reserved[0x20];
    uint32_t testValue;
};

// Looks up a script value for the given context, then dispatches it unless the owner suppresses dispatch.
extern "C" void Scaleform_GFx_AS3_ThunkFunc2_Func_InteractiveObjectEx(void* arg1, VM* vm, Value* obj, void* result, uint32_t argc, Context* argv)
{
    void* table = obj->table;
    Context* extraPtr = argv;
    void* data = nullptr;
    void* contextPtr = result;
    VM* ownerPtr = vm;

    if (argc > 0) {
        ScriptValue value;
        Scaleform_GFx_AS3_Impl_CoerceInternal(ownerPtr, &Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, &value, extraPtr);
        data = value.data;
    }

    bool truthy = false;
    if (!ownerPtr->skipDispatch && argc > 1)
        truthy = Scaleform_GFx_AS3_Value_Convert2Boolean(&extraPtr->testValue);

    if (!ownerPtr->skipDispatch)
        Scaleform_GFx_AS3_ThunkFunc2_Method_InteractiveObjectEx_0_InteractiveObject((char*)table + Scaleform_GFx_AS3_ThunkFunc2_Method_InteractiveObjectEx_0_InteractiveObject_at_8, contextPtr, data, truthy);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_InteractiveObjectEx_0_InteractiveObject

// @f4 0x142406fb0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions_10 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_Extensions_10(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10_at_8) + obj->offset, &args.code);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions_10

// @f4 0x142407020  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SystemEx_Array {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_SystemEx_Array(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SystemEx_Array

// @f4 0x1424071c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Extensions_11 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_Extensions_11(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Extensions_11

// @f4 0x142407270  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.cpp:124
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_TextEventExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_vftable;
    }
    static Pickable<TextEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_vftable;
    }
};
}}

namespace Classes { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* LINK_MOUSE_OVER;
    const char* LINK_MOUSE_OUT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(ClassTraits::fl_gfx::TextEventEx& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_vftable;
        LINK_MOUSE_OVER = "linkMouseOver";
        LINK_MOUSE_OUT = "linkMouseOut";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16328 (TypeInfo "TextEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::TextEventEx> ClassTraits::fl_gfx::TextEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextEventEx> ctr(new (mh) TextEventEx(vm, Scaleform_GFx_AS3_fl_gfx_TextEventExCI));
    Pickable<InstanceTraits::fl_gfx::TextEventEx> itr(new (mh) InstanceTraits::fl_gfx::TextEventEx(vm, Scaleform_GFx_AS3_fl_gfx_TextEventExCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::TextEventEx> cl(new (mh) Classes::fl_gfx::TextEventEx(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_MakeClassTraits

// @f4 0x1424077a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions_12 {
struct Extensions : NativeBaseA, NativeBaseB
{
};

extern void (Extensions::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_12)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    Extensions* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_Extensions_12(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_12)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions_12

// @f4 0x142407910  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_0 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};


struct StringManager {
    uint8_t pad00[0x208];
    Container* pStringManager;
};

struct VM {
    uint8_t pad00[0x10];
    StringManager* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct Value {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_0_at_8;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_0;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(Args* args, VM* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_0(void* formal, VM* vm, Value* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->pStringManager + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VM* vmCopy = vm;

    DefArgs def_ags;
    def_ags.pad00 = 0;
    def_ags.result = str;

    if (++str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(&args, vmCopy, arg, argc, (void*)argv, &def_ags);

      if (vmCopy->flag == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_0_at_8;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_0(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_0

// @f4 0x142407c60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepad.cpp:141
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_GamePadCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class GamePad
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePad(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_vftable;
    }
    static Pickable<GamePad> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class GamePad;
}}

namespace Classes { namespace fl_gfx {
class GamePad;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14920 (TypeInfo "GamePad", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::GamePad> ClassTraits::fl_gfx::GamePad::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GamePad> ctr(new (mh) GamePad(vm, Scaleform_GFx_AS3_fl_gfx_GamePadCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::GamePad> itr(static_cast<InstanceTraits::fl_gfx::GamePad*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_gfx_GamePadCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x3f0, 0);
    if (cl)
        Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_MakeClassTraits

// @f4 0x142407d40  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_InteractiveObject {
// Garbage-collected script object; its reference count and flag bits share the dword at +0x20.
class GCObject
{
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t refCount;

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    void AddRef()
    {
        ++refCount;
        refCount &= 0x8fbfffff;
    }

    void Release()
    {
        uint32_t count = refCount;
        if ((count & 0x3fffff) == 0)
            return;
        refCount = count - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
    }
};

// Counted pointer whose low bit marks a weak reference.
struct ObjectPtr
{
    GCObject* object;

    void Release()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1))
            object->Release();
    }
};


class InstanceBase
{
public:
    virtual ~InstanceBase();
};

class InstanceTraits
{
public:
    virtual ~InstanceTraits();
};

class FocusManager : public InstanceBase, public InstanceTraits
{
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    FocusManager* object;
    void* unk18;

    CheckResult Convert2UInt32(uint32_t& out) const;
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(GCObject* value);
};

class VM
{
public:
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};


extern void (FocusManager::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_InteractiveObject)(ObjectPtr& result, uint32_t argument);

struct UnboxArgs
{
    VM& vm;
    Value& result;
    ObjectPtr r;
    uint32_t a0;

    UnboxArgs(VM& v, Value& res, unsigned argc, const Value* argv) : vm(v), result(res)
    {
        r.object = 0;
        a0 = 0;
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    void Finish()
    {
        if (!vm.IsException())
        {
            Value& target = result;
            ObjectPtr value = r;
            if (value.object)
                value.object->AddRef();
            target.Scaleform_GFx_AS3_Value_AssignUnsafe_Object(value.object);
            value.Release();
        }
        r.Release();
    }
};

// Script method thunk: unboxes one unsigned argument, calls the bound method and boxes the object it returns.
void Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_InteractiveObject(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    FocusManager* object = obj.object;
    UnboxArgs args(vm, result, argc, argv);
    if (!vm.IsException())
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_InteractiveObject)(args.r, args.a0);
    args.Finish();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_InteractiveObject

// @f4 0x142407e40  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_1 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};


struct StringManager {
    uint8_t pad00[0x208];
    Container* container;
};

struct VM {
    uint8_t pad00[0x10];
    StringManager* holder;
    uint8_t pad18[0x90];
    uint8_t HandleException;
};

struct Value {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_1_at_8;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_1;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(Args* args, VM* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_1(void* formal, VM* vm, Value* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VM* vmCopy = vm;

    DefArgs def_ags;
    def_ags.pad00 = 0;
    def_ags.result = str;

    if (++str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(&args, vmCopy, arg, argc, (void*)argv, &def_ags);

      if (vmCopy->HandleException == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_1_at_8;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_1(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_1

// @f4 0x142407f20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_FocusManager_8 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_FocusManager_8(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8_at_8) + obj->offset, &args.code);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_FocusManager_8

// @f4 0x142408180  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:704
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_TextFieldExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class TextFieldEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_vftable;
    }
    static Pickable<TextFieldEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class TextFieldEx;
}}

namespace Classes { namespace fl_gfx {
class TextFieldEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14cc8 (TypeInfo "TextFieldEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::TextFieldEx> ClassTraits::fl_gfx::TextFieldEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFieldEx> ctr(new (mh) TextFieldEx(vm, Scaleform_GFx_AS3_fl_gfx_TextFieldExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::TextFieldEx> itr(static_cast<InstanceTraits::fl_gfx::TextFieldEx*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_gfx_TextFieldExCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0xa8, 0);
    if (cl)
        Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_MakeClassTraits

// @f4 0x142408260  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_3 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};


struct StringManager {
    uint8_t pad00[0x208];
    Container* container;
};

struct VM {
    uint8_t pad00[0x10];
    StringManager* holder;
    uint8_t pad18[0x90];
    uint8_t HandleException;
};

struct Value {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_3_at_8;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_3;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(Args* args, VM* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_3(void* formal, VM* vm, Value* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VM* vmCopy = vm;

    DefArgs def_ags;
    def_ags.pad00 = 0;
    def_ags.result = str;

    if (++str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(&args, vmCopy, arg, argc, (void*)argv, &def_ags);

      if (vmCopy->HandleException == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_3_at_8;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_3(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_3

// @f4 0x142408620  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GamePad {
struct GamePad : NativeBaseA, NativeBaseB
{
};

extern void (GamePad::*Scaleform_GFx_AS3_ThunkFunc0_Method_GamePad)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    GamePad* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_GamePad(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_GamePad)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_GamePad

// @f4 0x142408690  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_5 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};


struct StringManager {
    uint8_t pad00[0x208];
    Container* container;
};

struct VM {
    uint8_t pad00[0x10];
    StringManager* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct Value {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_5_at_8;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_5;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(Args* args, VM* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_5(void* formal, VM* vm, Value* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VM* vmCopy = vm;

    DefArgs def_ags;
    def_ags.pad00 = 0;
    def_ags.result = str;

    if (++str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(&args, vmCopy, arg, argc, (void*)argv, &def_ags);

      if (vmCopy->flag == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_5_at_8;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_5(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_5

// @f4 0x142408ab0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_14_Sprite {
struct RefCount { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct FocusManager : BaseA, BaseB {};

extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* self, CheckResult* outRet, uint32_t* outVal);
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value* dst, RefCount* obj);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCount* obj);

struct SPtr {
    RefCount* pObject;
    SPtr() : pObject(nullptr) {}
    void Release() {
        RefCount* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
};

typedef void (FocusManager::*Method)(SPtr&, uint32_t);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc1_Method_14_Sprite;

struct CallState {
    VM& vm;
    Value& result;
    SPtr resVal;
    uint32_t a1;
    CallState(VM& v, Value& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x142408ab0
void Func(
    const void* ti,
    VM& vm,
    const Value& selfVal,
    Value& result,
    uint32_t argc,
    const Value* argv)
{
    (void)ti;
    FocusManager* obj = reinterpret_cast<FocusManager*>(selfVal.val0);
    CallState args(vm, result);
    if (argc > 0) {
        CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, &args.a1);
    }
    if (!vm.exception) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_14_Sprite)(args.resVal, args.a1);
    }
    if (!args.vm.exception) {
        Value* r = &args.result;
        RefCount* p = args.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    args.resVal.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_14_Sprite

// @f4 0x142408bb0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.cpp:109
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_MouseCursorEventCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_vftable;
    }
    static Pickable<MouseCursorEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_vftable;
    }
};
}}

namespace Classes { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* MOUSE_CURSOR_CHANGE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(ClassTraits::fl_gfx::MouseCursorEvent& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_vftable;
        MOUSE_CURSOR_CHANGE = "mouseCursorChange";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14c68 (TypeInfo "MouseCursorEvent", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::MouseCursorEvent> ClassTraits::fl_gfx::MouseCursorEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseCursorEvent> ctr(new (mh) MouseCursorEvent(vm, Scaleform_GFx_AS3_fl_gfx_MouseCursorEventCI));
    Pickable<InstanceTraits::fl_gfx::MouseCursorEvent> itr(new (mh) InstanceTraits::fl_gfx::MouseCursorEvent(vm, Scaleform_GFx_AS3_fl_gfx_MouseCursorEventCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::MouseCursorEvent> cl(new (mh) Classes::fl_gfx::MouseCursorEvent(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_MakeClassTraits

// @f4 0x142408e50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:547
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_FocusManagerCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class FocusManager
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusManager(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_vftable;
    }
    static Pickable<FocusManager> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class FocusManager;
}}

namespace Classes { namespace fl_gfx {
class FocusManager
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusManager(ClassTraits::fl_gfx::FocusManager& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f153b0 (TypeInfo "FocusManager", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::FocusManager> ClassTraits::fl_gfx::FocusManager::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FocusManager> ctr(new (mh) FocusManager(vm, Scaleform_GFx_AS3_fl_gfx_FocusManagerCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::FocusManager> itr(static_cast<InstanceTraits::fl_gfx::FocusManager*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_gfx_FocusManagerCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::FocusManager> cl(new (mh) Classes::fl_gfx::FocusManager(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_MakeClassTraits

// @f4 0x1424091a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.cpp:134
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_MouseEventExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_vftable;
    }
    static Pickable<MouseEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_vftable;
    }
};
}}

namespace Classes { namespace fl_gfx {
class MouseEventEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t LEFT_BUTTON;
    uint32_t RIGHT_BUTTON;
    uint32_t MIDDLE_BUTTON;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseEventEx(ClassTraits::fl_gfx::MouseEventEx& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_vftable;
        LEFT_BUTTON = 0;
        RIGHT_BUTTON = 1;
        MIDDLE_BUTTON = 2;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14d28 (TypeInfo "MouseEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::MouseEventEx> ClassTraits::fl_gfx::MouseEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseEventEx> ctr(new (mh) MouseEventEx(vm, Scaleform_GFx_AS3_fl_gfx_MouseEventExCI));
    Pickable<InstanceTraits::fl_gfx::MouseEventEx> itr(new (mh) InstanceTraits::fl_gfx::MouseEventEx(vm, Scaleform_GFx_AS3_fl_gfx_MouseEventExCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::MouseEventEx> cl(new (mh) Classes::fl_gfx::MouseEventEx(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_MakeClassTraits

// @f4 0x1424092a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.cpp:119
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_IMEEventExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMEEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_vftable;
    }
    static Pickable<IMEEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMEEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_vftable;
    }
};
}}

namespace Classes { namespace fl_gfx {
class IMEEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f152f0 (TypeInfo "IMEEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMEEventEx> ClassTraits::fl_gfx::IMEEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMEEventEx> ctr(new (mh) IMEEventEx(vm, Scaleform_GFx_AS3_fl_gfx_IMEEventExCI));
    Pickable<InstanceTraits::fl_gfx::IMEEventEx> itr(new (mh) InstanceTraits::fl_gfx::IMEEventEx(vm, Scaleform_GFx_AS3_fl_gfx_IMEEventExCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x90, 0);
    if (cl)
        Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_MakeClassTraits

// @f4 0x142409700  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:159
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_DisplayObjectExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class DisplayObjectEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplayObjectEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_vftable;
    }
    static Pickable<DisplayObjectEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class DisplayObjectEx;
}}

namespace Classes { namespace fl_gfx {
class DisplayObjectEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplayObjectEx(ClassTraits::fl_gfx::DisplayObjectEx& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15918 (TypeInfo "DisplayObjectEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::DisplayObjectEx> ClassTraits::fl_gfx::DisplayObjectEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DisplayObjectEx> ctr(new (mh) DisplayObjectEx(vm, Scaleform_GFx_AS3_fl_gfx_DisplayObjectExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::DisplayObjectEx> itr(static_cast<InstanceTraits::fl_gfx::DisplayObjectEx*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_gfx_DisplayObjectExCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::DisplayObjectEx> cl(new (mh) Classes::fl_gfx::DisplayObjectEx(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_MakeClassTraits

// @f4 0x142409bd0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.cpp:103
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_FocusEventExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class FocusEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_vftable;
    }
    static Pickable<FocusEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class FocusEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusEventEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_vftable;
    }
};
}}

namespace Classes { namespace fl_gfx {
class FocusEventEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f158a0 (TypeInfo "FocusEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::FocusEventEx> ClassTraits::fl_gfx::FocusEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FocusEventEx> ctr(new (mh) FocusEventEx(vm, Scaleform_GFx_AS3_fl_gfx_FocusEventExCI));
    Pickable<InstanceTraits::fl_gfx::FocusEventEx> itr(new (mh) InstanceTraits::fl_gfx::FocusEventEx(vm, Scaleform_GFx_AS3_fl_gfx_FocusEventExCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_MakeClassTraits

// @f4 0x142409db0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:303
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_MakeClassTraits {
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

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_GamePadAnalogEventCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_vftable;
    }
    static Pickable<GamePadAnalogEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_vftable;
    }
};
}}

namespace Classes { namespace fl_gfx {
class GamePadAnalogEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* GAME_PAD_ANALOG_CHANGE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePadAnalogEvent(ClassTraits::fl_gfx::GamePadAnalogEvent& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_vftable;
        GAME_PAD_ANALOG_CHANGE = "gamePadAnalogChange";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15778 (TypeInfo "GamePadAnalogEvent", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::GamePadAnalogEvent> ClassTraits::fl_gfx::GamePadAnalogEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GamePadAnalogEvent> ctr(new (mh) GamePadAnalogEvent(vm, Scaleform_GFx_AS3_fl_gfx_GamePadAnalogEventCI));
    Pickable<InstanceTraits::fl_gfx::GamePadAnalogEvent> itr(new (mh) InstanceTraits::fl_gfx::GamePadAnalogEvent(vm, Scaleform_GFx_AS3_fl_gfx_GamePadAnalogEventCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::GamePadAnalogEvent> cl(new (mh) Classes::fl_gfx::GamePadAnalogEvent(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_MakeClassTraits

// @f4 0x14240a250  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_0_ulong {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_0(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->Flags;
        target->Flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_0_ulong

// @f4 0x14240a2c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_DisplayObjectEx_DisplayObject {
struct VU
{
    union {
        uint64_t result;    // 0x00
        bool b;
    };
    uint64_t extra;         // 0x08
};

struct Var
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    VU payload;     // 0x10

    bool IsHeap() const { return (type >> 9) & 1; }
    void SetBool(bool b)
    {
        type = (type & ~0x1eu) | 1;
        VU p;
        p.b = b;
        payload = p;
    }
};

struct VM
{
    char pad00[0xa8];
    bool failed;        // 0xa8
};

struct Context
{
    VM* vm;               // 0x00
    Var* result;          // 0x08
    bool flag;                      // 0x10
    uint64_t value;                 // 0x18
};

struct Value
{
    char pad00[0x10];
    char* object;                   // 0x10
};

extern char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject)(void* self, bool* flag, uint64_t value);

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, void* type, Var* out, const Var* source);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Classes_fl_gfx_DisplayObjectEx_1(void* unused, VM* vm, Value* obj, Var* result, uint32_t argc, const Var* argv)
{
    char* object = obj->object;
    Context args;
    args.vm = vm;
    args.result = result;
    args.flag = false;
    args.value = 0;
    if (argc > 0)
    {
        Var v;
        v.type = 0;
        v.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &v, argv);
        args.value = v.payload.result;
        if ((int)(v.type & 0x1f) > 9)
        {
            if (v.IsHeap()) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v); else Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
        }
    }
    if (!vm->failed)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject(object + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject_at_8, &args.flag, args.value);
    if (!args.vm->failed)
        args.result->SetBool(args.flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_DisplayObjectEx_DisplayObject

// @f4 0x14240a3b0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:195
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_SystemExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class SystemEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SystemEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_vftable;
    }
    static Pickable<SystemEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class SystemEx;
}}

namespace Classes { namespace fl_gfx {
class SystemEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t constant_50;
    uint32_t constant_54;
    uint32_t constant_58;
    uint32_t constant_5c;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SystemEx(ClassTraits::fl_gfx::SystemEx& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_vftable;
        constant_50 = 1;
        constant_54 = 2;
        constant_58 = 4;
        constant_5c = 8;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15df0 (TypeInfo "SystemEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::SystemEx> ClassTraits::fl_gfx::SystemEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SystemEx> ctr(new (mh) SystemEx(vm, Scaleform_GFx_AS3_fl_gfx_SystemExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::SystemEx> itr(static_cast<InstanceTraits::fl_gfx::SystemEx*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_gfx_SystemExCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::SystemEx> cl(new (mh) Classes::fl_gfx::SystemEx(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_MakeClassTraits

// @f4 0x14240a4b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_ulong {
struct ConvertResult
{
    bool ok;
    ConvertResult() {}
};

struct Value
{
    ConvertResult Scaleform_GFx_AS3_Value_Convert2UInt32(uint32_t* out) const;
};


struct GamePadAnalogEvent : public HandlerBaseA, public HandlerBaseB
{
};

typedef void (GamePadAnalogEvent::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_ulong;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    GamePadAnalogEvent* handler;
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
    bool disabled;
};

struct CallArgs
{
    VM* caller;
    void* data;
    uint32_t value;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_GamePadAnalogEvent_ulong(void* self, VM* vm, Owner* obj, void* result, uint32_t argc, const Value* argv)
{
    GamePadAnalogEvent* handler = obj->handler;
    CallArgs args = { vm, result, 0 };
    if (argc > 0)
    {
        argv->Scaleform_GFx_AS3_Value_Convert2UInt32(&args.value);
    }
    if (!vm->disabled)
    {
        (handler->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_ulong)(args.data, args.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_ulong

// @f4 0x14240a520  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectEx_2 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};


struct StringManager {
    uint8_t pad00[0x208];
    Container* container;
};

struct VM {
    uint8_t pad00[0x10];
    StringManager* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct Value {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectEx_2_at_8;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectEx_2;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_ASString(Args* args, VM* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectEx(void* formal, VM* vm, Value* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VM* vmCopy = vm;

    DefArgs def_ags;
    def_ags.pad00 = 0;
    def_ags.result = str;

    if (++str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_ASString(&args, vmCopy, arg, argc, (void*)argv, &def_ags);

      if (vmCopy->flag == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectEx_2_at_8;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectEx_2(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectEx_2

// @f4 0x14240a600  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.cpp:105
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMECandidateListStyle
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMECandidateListStyle(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_vftable;
    }
    static Pickable<IMECandidateListStyle> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMECandidateListStyle
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMECandidateListStyle(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_vftable;
    }
};
}}

namespace Classes { namespace fl_gfx {
class IMECandidateListStyle;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15c80 (TypeInfo "IMECandidateListStyle", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMECandidateListStyle> ClassTraits::fl_gfx::IMECandidateListStyle::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMECandidateListStyle> ctr(new (mh) IMECandidateListStyle(vm, Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleCI));
    Pickable<InstanceTraits::fl_gfx::IMECandidateListStyle> itr(new (mh) InstanceTraits::fl_gfx::IMECandidateListStyle(vm, Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_MakeClassTraits

// @f4 0x14240a6e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_2_ulong {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_2(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->Flags;
        target->Flags = (flags & 0xffffffe3) | 3;
        VU result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_2_ulong

// @f4 0x14240a750  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IMECandidateListStyle {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_IMECandidateListStyle(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_IMECandidateListStyle

// @f4 0x14240a8f0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:294
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_IMEExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMEEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_vftable;
    }
    static Pickable<IMEEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMEEx;
}}

namespace Classes { namespace fl_gfx {
class IMEEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEx(ClassTraits::fl_gfx::IMEEx& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16040 (TypeInfo "IMEEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMEEx> ClassTraits::fl_gfx::IMEEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMEEx> ctr(new (mh) IMEEx(vm, Scaleform_GFx_AS3_fl_gfx_IMEExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::IMEEx> itr(static_cast<InstanceTraits::fl_gfx::IMEEx*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_gfx_IMEExCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::IMEEx> cl(new (mh) Classes::fl_gfx::IMEEx(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_MakeClassTraits

// @f4 0x14240a9e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_3 {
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
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance GamePadAnalogEvent;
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
extern void (Instances::fl_gfx::GamePadAnalogEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_3)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_gfx::GamePadAnalogEvent, 3, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_gfx::GamePadAnalogEvent* object = static_cast<Instances::fl_gfx::GamePadAnalogEvent*>(obj.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_3)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_3

// @f4 0x14240ac10  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Extensions_0 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Extensions_0(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0(data + Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Extensions_0

// @f4 0x14240ac70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_4 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_4;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_4)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_4

// @f4 0x14240ace0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions_1 {
struct Extensions : NativeBaseA, NativeBaseB
{
};

extern void (Extensions::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_1)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    Extensions* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_Extensions_1(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_1)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions_1

// @f4 0x14240afe0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_5 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_5)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_5(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_5(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_5_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_5

// @f4 0x14240b070  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_IMEEx_3 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3_at_8;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_IMEEx(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_IMEEx_3

// @f4 0x14240b0e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Extensions_2 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Extensions_2(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2(data + Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Extensions_2

// @f4 0x14240b140  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_6 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_6;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_6)(&args.value);
    if (!args.vm->exceptionRaised)
        args.result->SetNumber(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_6

// @f4 0x14240b1b0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_IMEEx_4 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4_at_8;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_IMEEx_4(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_IMEEx_4

// @f4 0x14240b220  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions_3 {
struct Extensions : NativeBaseA, NativeBaseB
{
};

extern void (Extensions::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_3)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t unknown08;
    Extensions* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_3)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_Extensions_3

// @f4 0x14240b290  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_7 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_7)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_7(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_7(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_GamePadAnalogEvent_7_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_GamePadAnalogEvent_7

// @f4 0x14240b320  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.cpp:131
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_gfx_InteractiveObjectExCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class InteractiveObjectEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InteractiveObjectEx(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_vftable;
    }
    static Pickable<InteractiveObjectEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class InteractiveObjectEx;
}}

namespace Classes { namespace fl_gfx {
class InteractiveObjectEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InteractiveObjectEx(ClassTraits::fl_gfx::InteractiveObjectEx& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f161f0 (TypeInfo "InteractiveObjectEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::InteractiveObjectEx> ClassTraits::fl_gfx::InteractiveObjectEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<InteractiveObjectEx> ctr(new (mh) InteractiveObjectEx(vm, Scaleform_GFx_AS3_fl_gfx_InteractiveObjectExCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::InteractiveObjectEx> itr(static_cast<InstanceTraits::fl_gfx::InteractiveObjectEx*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_gfx_InteractiveObjectExCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::InteractiveObjectEx> cl(new (mh) Classes::fl_gfx::InteractiveObjectEx(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_MakeClassTraits

// @f4 0x14240b5b0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_Event {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_GamePadAnalogEvent_Event(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_gfx_GamePadAnalogEvent_Event

// @f4 0x14240b660  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_FocusEventEx {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_FocusEventEx(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_FocusEventEx

// @f4 0x14240b680  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_GamePadAnalogEvent {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_GamePadAnalogEvent(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_GamePadAnalogEvent

// @f4 0x14240b6a0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_IMECandidateListStyle {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_IMECandidateListStyle(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_IMECandidateListStyle

// @f4 0x14240b6c0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_IMEEventEx(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}

// @f4 0x14240b6e0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_KeyboardEventEx {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_KeyboardEventEx(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_KeyboardEventEx

// @f4 0x14240b700  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_MouseCursorEvent {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_MouseCursorEvent(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_MouseCursorEvent

// @f4 0x14240b720  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_MouseEventEx {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_MouseEventEx(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_MouseEventEx

// @f4 0x14240b740  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_TextEventEx(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}

// @f4 0x14240b780  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_DisplayObjectContainer {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI[];

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* a_value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* a_value);

void Scaleform_GFx_AS3_Convert_fl_display(void* vm, unsigned __int64* to, void* from)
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
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI, &value, from);
    *to = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value); else Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_DisplayObjectContainer

// @f4 0x14240b7e0  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_fl_gfx {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI[];

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* a_value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* a_value);

void Scaleform_GFx_AS3_Convert_fl_gfx(void* vm, unsigned __int64* to, void* from)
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
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI, &value, from);
    *to = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value); else Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_fl_gfx

// @f4 0x14240b840  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_TextField {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char Scaleform_GFx_AS3_fl_text_TextFieldTI[];

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* a_value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* a_value);

void Scaleform_GFx_AS3_Convert_TextField(void* vm, unsigned __int64* to, void* from)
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
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, &value, from);
    *to = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value); else Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_TextField

// @f4 0x14240b8a0  Scaleform/gfx/as3/as3_marshalling.h:1201
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_fl_gfx {
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* self, void* obj);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

extern "C" void Scaleform_GFx_AS3_ConvertUnsafe_fl_gfx(void* to, RefCounted** from)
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
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_fl_gfx

// @f4 0x14240b990  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_ImageDesc {
// src: PDB 1.10.155 0x14240b990

namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef __int64 SInt64;

class String
{
public:
    const char* ToCStr() const
    {
        UPInt base = reinterpret_cast<UPInt>(pData) & ~static_cast<UPInt>(3);
        return reinterpret_cast<const char*>(base + 12);
    }

    UPInt GetSize() const
    {
        UPInt base = reinterpret_cast<UPInt>(pData) & ~static_cast<UPInt>(3);
        return *reinterpret_cast<const UPInt*>(base) & 0x7FFFFFFFFFFFFFFFui64;
    }

    static UPInt BernsteinHashFunctionCIS(const void* pdata, UPInt size, UPInt seed);

    struct NoCaseHashFunctor
    {
        static UPInt GetHash(const String& str)
        {
            return String::BernsteinHashFunctionCIS(str.ToCStr(), str.GetSize(), 5381);
        }
    };

private:
    const char* pData;
};

namespace Render
{
namespace Text
{
struct ImageDesc;
}
}

template<class T>
class Ptr
{
public:
    T* pObject;
};

template<class Value, class HashF>
struct StringLH_HashNode
{
    typedef String KeyType;
    typedef Value ValueType;

    struct NodeHashF
    {
        static UPInt GetHash(const KeyType& key) { return HashF::GetHash(key); }
    };

    struct NodeAltHashF
    {
        static UPInt GetHash(const KeyType& key) { return HashF::GetHash(key); }
    };

    String Key;
};

template<class T, int Alignment>
struct AllocatorLH
{
    enum { Align = Alignment };
};

template<class HashNode, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashNode Node;
    UPInt Hash;
    UPInt Reserved0;
    UPInt Reserved1;
};

template<class HashNode, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    Entry* Entries;

private:
    template<class K>
    SInt64 findIndexCore(const K& key, UPInt hash) const;

public:
    template<class K>
    SInt64 FindIndexCore(const K& key, UPInt hash) const
    {
        return findIndexCore(key, hash);
    }
};

typedef Render::Text::ImageDesc ImageDescType;
typedef Ptr<ImageDescType> ImageDescPtr;
typedef StringLH_HashNode<ImageDescPtr, String::NoCaseHashFunctor> AltNode;
typedef AllocatorLH<ImageDescPtr, 2> AltAllocator;
typedef HashsetCachedNodeEntry<AltNode, AltNode::NodeHashF> AltEntry;
typedef HashSetBase<AltNode, AltNode::NodeHashF, AltNode::NodeAltHashF, AltAllocator, AltEntry> AltHashSet;

}

void* Scaleform_HashSetBase_GetAlt_ImageDesc(Scaleform::AltHashSet* self, const Scaleform::String& key)
{
    if (self->Entries)
    {
        Scaleform::UPInt hash = Scaleform::AltNode::NodeHashF::GetHash(key);
        Scaleform::AltEntry* entries = self->Entries;
        Scaleform::SInt64 index = self->FindIndexCore(key, hash & entries->Hash);

        if (index >= 0)
            return &entries[index + 1];
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ImageDesc

// @f4 0x14240be60  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_SystemEx {
struct StringManager {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const StringManager* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const StringManager* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const StringManager* entry);

// Copies the shared entry into the object, then dispatches on its flags.
StringManager* Scaleform_GFx_AS3_Impl_GetMethodDefArg_SystemEx(StringManager* object) {
    const StringManager* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_SystemEx

// @f4 0x14240bff0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_TextFieldEx {
struct StringManager {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const StringManager* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const StringManager* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const StringManager* entry);

// Copies the shared entry into the object, then dispatches on its flags.
StringManager* Scaleform_GFx_AS3_Impl_GetMethodDefArg_TextFieldEx(StringManager* object) {
    const StringManager* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_TextFieldEx

// @f4 0x14240c1f0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_FocusEventEx {
// Scaleform_GFx_AS3_Value_Pick_FocusEventEx: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_FocusEventEx(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_FocusEventEx

// @f4 0x14240c200  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_GamePadAnalogEvent {
// Scaleform_GFx_AS3_Value_Pick_GamePadAnalogEvent: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_GamePadAnalogEvent(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_GamePadAnalogEvent

// @f4 0x14240c210  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_IMECandidateListStyle {
// Scaleform_GFx_AS3_Value_Pick_IMECandidateListStyle: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_IMECandidateListStyle(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_IMECandidateListStyle

// @f4 0x14240c220  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_IMEEventEx {
// Scaleform_GFx_AS3_Value_Pick_IMEEventEx: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_IMEEventEx(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_IMEEventEx

// @f4 0x14240c230  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_KeyboardEventEx {
// Scaleform_GFx_AS3_Value_Pick_KeyboardEventEx: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_KeyboardEventEx(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_KeyboardEventEx

// @f4 0x14240c240  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_MouseCursorEvent {
// Scaleform_GFx_AS3_Value_Pick_MouseCursorEvent: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_MouseCursorEvent(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_MouseCursorEvent

// @f4 0x14240c250  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_MouseEventEx {
// Scaleform_GFx_AS3_Value_Pick_MouseEventEx: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_MouseEventEx(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_MouseEventEx

// @f4 0x14240c260  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_TextEventEx {
// Scaleform_GFx_AS3_Value_Pick_TextEventEx: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_TextEventEx(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_TextEventEx

// @f4 0x14240c270  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_DisplayObjectContainer {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* r);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* r);
extern char Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI;

void Scaleform_GFx_AS3_ReadArg_DisplayObjectContainer(void* vm, uint32_t n, void** c, uint32_t argc, uint64_t argv)
{
    if (argc <= n)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI, &result, argv + ((uint64_t)n << 5));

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
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_DisplayObjectContainer

// @f4 0x14240c2e0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_fl_gfx {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* r);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* r);
extern char Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI;

void Scaleform_GFx_AS3_ReadArg_fl_gfx(void* vm, uint32_t n, void** c, uint32_t argc, uint64_t argv)
{
    if (argc <= n)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI, &result, argv + ((uint64_t)n << 5));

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
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_fl_gfx

// @f4 0x14240c350  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_TextField {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* r);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* r);
extern char Scaleform_GFx_AS3_fl_text_TextFieldTI;

void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_TextField(void* vm, uint32_t n, void** c, uint32_t argc, uint64_t argv)
{
    if (argc <= n)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &result, argv + ((uint64_t)n << 5));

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
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_TextField

// @f4 0x14240c3c0  Scaleform/kernel/sf_hash.h:690
struct StringData
{
    size_t sizeAndFlags;
    int32_t references;
    char text[1];

    size_t Size() const
    {
        return sizeAndFlags & (static_cast<size_t>(-1) >> 1);
    }
};

struct StringKey
{
    uintptr_t dataAndFlags;

    const StringData* Data() const
    {
        return reinterpret_cast<const StringData*>(dataAndFlags & ~uintptr_t(3));
    }
};

struct HashTableData
{
    size_t entryCount;
    size_t indexMask;
};

struct StringHashTable
{
    HashTableData* table;

    ptrdiff_t Scaleform_HashSetBase_findIndexAlt_Text(const StringKey& key) const;
};

size_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, size_t length, size_t seed);
ptrdiff_t Scaleform_HashSetBase_findIndexCore_ImageDesc(const StringHashTable* table, const StringKey& key, size_t bucket);

ptrdiff_t StringHashTable::Scaleform_HashSetBase_findIndexAlt_Text(const StringKey& key) const
{
    if (!table)
        return -1;

    const StringData* data = key.Data();
    const size_t hash = Scaleform_String_BernsteinHashFunctionCIS(data->text, data->Size(), 5381);
    return Scaleform_HashSetBase_findIndexCore_ImageDesc(this, key, table->indexMask & hash);
}

// @f4 0x14240c430  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_Obj_Gfx_All {
namespace Scaleform
{

// A string holds a tagged pointer to its data block; characters start 0xc bytes in.
class String
{
public:
    const char* GetBuffer() const
    {
        return reinterpret_cast<const char*>((m_data & ~uintptr_t(3)) + 0xc);
    }

    bool operator==(const String& other) const { return strcmp(GetBuffer(), other.GetBuffer()) == 0; }

private:
    uintptr_t m_data;
};

class StringLH : public String
{
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash>
struct StringLH_HashNode
{
    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    StringLH First;
    Node Second;
};

struct NoCaseHashFunctor
{
    size_t operator()(const String& key) const { return 0; }
};

template <class T, int N>
struct AllocatorLH
{
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef StringLH_HashNode<void*, NoCaseHashFunctor> ImageDescNode;
typedef HashsetCachedNodeEntry<ImageDescNode, ImageDescNode::NodeHashF> ImageDescEntry;
typedef HashSetBase<ImageDescNode, ImageDescNode::NodeHashF, ImageDescNode::NodeAltHashF,
                    AllocatorLH<void*, 2>, ImageDescEntry> ImageDescHashSet;

// src: PC_PDB_2019 0x14240c430
template <>
template <>
intptr_t ImageDescHashSet::findIndexCore<String>(const String& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const ImageDescEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != ImageDescEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == ImageDescEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return ImageDescEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_Obj_Gfx_All

// @f4 0x14240c550  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_DisplayObjectContainer {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* v) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* v) throw();

struct Variant
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant() : type(0), data(0) {}
    ~Variant()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

extern const char Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI[];
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* source, const char* name, Variant* out) throw();

void* Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_display(void* self, void* vm, unsigned __int64* to)
{
    Variant r;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI, &r);
    *to = r.aux;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_DisplayObjectContainer

// @f4 0x14240c5d0  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_gfx {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* v) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* v) throw();

struct Variant
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant() : type(0), data(0) {}
    ~Variant()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

extern const char Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI[];
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* source, const char* name, Variant* out) throw();

void* Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_gfx(void* self, void* vm, unsigned __int64* to)
{
    Variant r;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI, &r);
    *to = r.aux;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_gfx

// @f4 0x14240c650  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_TextField {
extern const unsigned char Scaleform_GFx_AS3_fl_text_TextFieldTI[];

struct WeakProxy;
struct TextField;
struct Value;
struct CoerceTextField;

extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, Value* result, const Value* from);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);

struct Value
{
    int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        struct
        {
            void* VStr;
            void* VObj;
        } VS;
        double VNumber;
    } value;
};

// Scaleform::GFx::AS3::Impl::Coerce<Value, TextField*>::Coerce  // src: PDB 1.10.155
CoerceTextField* Scaleform_GFx_AS3_Impl_Coerce_ctor_TextField(CoerceTextField* self, void* vm, TextField** to, const Value* from)
{
    Value r;
    r.Flags = 0;
    r.pWeakProxy = nullptr;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, &r, from);
    *to = (TextField*)r.value.VS.VStr;
    int flags = r.Flags;
    if ((flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)flags >> 9)) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&r);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&r);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_TextField

// @f4 0x14240c6d0  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_gfx {
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<SPtr<Instances::fl_gfx::IMECandidateListStyle>, Value>:
// moves the object held by a smart pointer into an AS3 Value and drops the caller's reference.
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* to, void* pObject); // Scaleform::GFx::AS3::Value::AssignUnsafe
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(struct AS3RefCountBaseGC* object); // Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal

// Scaleform::GFx::AS3::RefCountBaseGC<328>  // src: PDB 1.10.155
struct AS3RefCountBaseGC
{
    void* vftable;
    unsigned char pad08[0x18];
    unsigned int refCount;
};

// SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle>  // src: PDB 1.10.155
struct IMECandidateListStyleSPtr
{
    AS3RefCountBaseGC* pObject;
};

void* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_gfx(void* self, void* to, IMECandidateListStyleSPtr& from)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(to, from.pObject);

    AS3RefCountBaseGC* object = from.pObject;
    if (object != nullptr)
    {
        if ((reinterpret_cast<uintptr_t>(object) & 1) != 0)
        {
            from.pObject = reinterpret_cast<AS3RefCountBaseGC*>(reinterpret_cast<uintptr_t>(object) - 1);
            return self;
        }

        unsigned int refCount = object->refCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            object->refCount = refCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_gfx

// @f4 0x14240c880  Scaleform/gfx/as3/as3_marshalling.h:1497
namespace ns_Scaleform_GFx_AS3_DefArgs2_ctor_Instances {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    enum KindType { kUndefined = 0, kNamespace = 9 };
    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;

public:
    uint32_t Flags;
    void* Bonus;
    struct V { void* p0; void* p1; } value;
};

namespace Instances { namespace fl_text { class TextField; } }

template <class T0, class T1> struct DefArgs2
{
    DefArgs2(T0 a0, T1 a1);
    T0 _0;
    Value _1;
};

// src: PC_PDB_2019 0x14240c880
template <class T0, class T1> DefArgs2<T0, T1>::DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1)
{
}

template DefArgs2<Instances::fl_text::TextField*, const Value&>::DefArgs2(Instances::fl_text::TextField*, const Value&);

}}}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs2_ctor_Instances

// @f4 0x14240cb30  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_gfx {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_gfx(Record* self, uint64_t vm, uint64_t second, int argc, uint64_t argv, uint64_t* da) {
    self->first = vm;
    self->second = second;
    self->third = *da;
    if (argc != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI, &result, argv);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
            }
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_gfx

// @f4 0x14240cbc0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_text_TextField {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char Scaleform_GFx_AS3_fl_text_TextFieldTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_text_TextField(Record* self, uint64_t vm, uint64_t second, int argc, uint64_t argv, uint64_t* da) {
    self->first = vm;
    self->second = second;
    self->third = *da;
    if (argc != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &result, argv);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
            }
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_text_TextField

// @f4 0x14240cc50  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_unsigned_long_ctor {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.Convert2UInt32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(0) {}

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
template UnboxArgV1<unsigned long, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_unsigned_long_ctor

// @f4 0x14240cca0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_DisplayObject {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* key, void* table, LookupRecord* record, void* context);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LookupRecord* record);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_DisplayObject(Holder* object, void* vm, void* result, int argc, void* argv, void** da) {
    object->field_00 = vm;
    object->field_08 = result;
    object->field_10 = 0;
    object->field_18 = *da;
    if (argc != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &record, argv);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&record);
                return object;
            }
            Scaleform_GFx_AS3_Value_ReleaseInternal(&record);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_DisplayObject

// @f4 0x14240cd30  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_InteractiveObject {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* key, void* table, LookupRecord* record, void* context);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LookupRecord* record);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_InteractiveObject(Holder* object, void* vm, void* result, int argc, void* argv, void** da) {
    object->field_00 = vm;
    object->field_08 = result;
    object->field_10 = 0;
    object->field_18 = *da;
    if (argc != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, &record, argv);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&record);
                return object;
            }
            Scaleform_GFx_AS3_Value_ReleaseInternal(&record);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_InteractiveObject

// @f4 0x14240cdc0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_TextField {
// Record written by the lookup call: a flags word and a value pointer.
struct LookupRecord {
    uint32_t flags;
    uint8_t gap_04[4];
    uint64_t field_08;
    void* value;
};

// Stand-in for the object being initialised: three pointer-sized fields and a flags word.
struct Holder {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint8_t gap_14[4];
    void* field_18;
};

extern char Scaleform_GFx_AS3_fl_text_TextFieldTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* key, void* table, LookupRecord* record, void* context);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LookupRecord* record);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LookupRecord* record);

// Stores the two pointers, loads the source value, and when enabled runs the lookup and its follow-up.
Holder* Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_TextField(Holder* object, void* vm, void* result, int argc, void* argv, void** da) {
    object->field_00 = vm;
    object->field_08 = result;
    object->field_10 = 0;
    object->field_18 = *da;
    if (argc != 0) {
        LookupRecord record;
        record.flags = 0;
        record.field_08 = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &record, argv);
        object->field_18 = record.value;
        if (static_cast<int32_t>(record.flags & 0x1f) > 9) {
            if ((static_cast<uint8_t>(record.flags >> 9) & 1) != 0) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&record);
                return object;
            }
            Scaleform_GFx_AS3_Value_ReleaseInternal(&record);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ulong_TextField

// @f4 0x14240cf00  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_DisplayObject_double {
struct Obj {
    void* first;        // 0x00
    void* second;       // 0x08
    void* third;        // 0x10
    int64_t value;      // 0x18
};

extern void Scaleform_GFx_AS3_Value_Convert2Number(void* ctx, uint32_t* count, int64_t* value);

Obj* Scaleform_GFx_AS3_UnboxArgV1_ctor_DisplayObject_double(Obj* self, void* vm, void* second, uint32_t count, void* argv, const int64_t* da) {
    self->second = second;
    self->first = vm;
    self->third = 0;
    self->value = *da;
    if (count != 0) {
        uint32_t result;    // out-param, unused here
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &result, &self->value);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_DisplayObject_double

// @f4 0x14240cf50  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_DisplayObject_bool {
extern "C" uint8_t Scaleform_GFx_AS3_Value_Convert2Boolean(void* self);

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18;
};

extern "C" Cls* Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_DisplayObject(Cls* self, void* vm, void* result, uint32_t argc, void* argv, uint8_t* da)
{
    self->unk00 = vm;
    self->unk08 = result;
    self->unk10 = nullptr;
    self->unk18 = *da;
    if (argc != 0) {
        self->unk18 = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_DisplayObject_bool

// @f4 0x14240cf90  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_InteractiveObject_ASString {
// src: reasoned name (attach/replace the referenced object of a data holder).

struct RefObject
{
    void* m_pVtable;       // 0x00
    void* m_pData;         // 0x08
    uint64_t m_uPad10;     // 0x10
    long m_lRefCount;      // 0x18
};

struct Value
{
    uint32_t m_uType;   // 0x00
    uint32_t m_uPad04;  // 0x04
    uint64_t m_uPad08;  // 0x08
    void* m_pExtra;     // 0x10
};

struct Holder
{
    void* m_pA;          // 0x00
    void* m_pB;          // 0x08
    void* m_pC;          // 0x10
    RefObject* m_pObj;   // 0x18
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject* obj);
extern "C" void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* entry, bool* result, RefObject** slot);

Holder* Scaleform_GFx_AS3_UnboxArgV1_ctor_ASString(Holder* self, void* vm, void* b, int32_t flag, Value* argv,
                      RefObject** da)
{
    self->m_pA = vm;
    self->m_pB = b;
    self->m_pC = 0;

    RefObject*& slot = self->m_pObj;
    RefObject* obj = *da;
    slot = obj;
    obj->m_lRefCount++;

    if (flag)
    {
        uint32_t type = argv->m_uType & 0x1f;
        if (((type - 0xc) <= 3 || type == 0xa) && argv->m_pExtra == 0)
        {
            RefObject* next = (RefObject*)((char*)slot->m_pData + 0x68);
            next->m_lRefCount++;

            RefObject* cur = slot;
            if (--cur->m_lRefCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(cur);
            slot = next;
        }
        else
        {
            bool result;
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &result, &self->m_pObj);
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_InteractiveObject_ASString

// @f4 0x14240d040  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_InteractiveObject_ulong {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(unsigned long& result) const;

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

namespace Instances {
namespace fl_display {
class InteractiveObject;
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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2UInt32(out);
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
template UnboxArgV1<SPtr<Instances::fl_display::InteractiveObject>, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_InteractiveObject_ulong

// @f4 0x14240d090  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Sprite_ulong {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(unsigned long& result) const;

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

namespace Instances {
namespace fl_display {
class Sprite;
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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2UInt32(out);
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
template UnboxArgV1<SPtr<Instances::fl_display::Sprite>, unsigned long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Sprite_ulong

// @f4 0x14240d220  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_unsigned_long_ctor {
extern "C" void Scaleform_GFx_AS3_Value_Convert2UInt32(void* context, void* scratch, uint32_t* value);

struct Result
{
    void* first;
    void* second;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t value;
};

Result* Scaleform_GFx_AS3_UnboxArgV1_bool_unsigned_long_ctor(Result* result, void* vm, void* second, uint32_t flag, void* argv, const uint32_t& da)
{
    result->second = second;
    result->first = vm;
    result->unknown010 = 0;
    uint32_t loadedValue = da;
    uint32_t* value = &result->value;
    *value = loadedValue;
    if (flag != 0)
    {
        uint32_t scratch;
        Scaleform_GFx_AS3_Value_Convert2UInt32(argv, &scratch, value);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_unsigned_long_ctor

// @f4 0x14240d260  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_InteractiveObject {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_InteractiveObject(ScriptResult* result, void* vm, void* name, int argc, void* argv, void** da)
{
    result->owner = vm;
    result->name = name;
    result->resolved = 0;
    result->handle = *da;
    if (argc != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, &value, argv);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_InteractiveObject

// @f4 0x14240d2f0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_fl_text_TextField {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char Scaleform_GFx_AS3_fl_text_TextFieldTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_fl_text_TextField(ScriptResult* result, void* vm, void* name, int argc, void* argv, void** da)
{
    result->owner = vm;
    result->name = name;
    result->resolved = 0;
    result->handle = *da;
    if (argc != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &value, argv);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_fl_text_TextField

// @f4 0x14240d380  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Gfx_All {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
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

template class UnboxArgV2<const Value, const ASString&, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x14240d380
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Gfx_All

// @f4 0x14240d460  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_ASString {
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
extern uint8_t Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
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

// src: PC_PDB_2019 0x14240d460
UnboxArgV2* Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_ASString(UnboxArgV2* self, VM& vm_, Value& r_, uint32_t argc, const Value* argv, const DefPair& da) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = da.d1;
    if (argc > 0) {
        Value conv;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm_, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &conv, &argv[0]);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_ASString

// @f4 0x14240d9b0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ASString {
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
extern uint8_t Scaleform_GFx_AS3_fl_display_SpriteTI;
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

// src: PC_PDB_2019 0x14240d9b0
UnboxArgV2* Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ASString(UnboxArgV2* self, VM& vm_, Value& r_, uint32_t argc, const Value* argv, const DefPair& da) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = da.d1;
    if (argc > 0) {
        Value conv;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm_, &Scaleform_GFx_AS3_fl_display_SpriteTI, &conv, &argv[0]);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ASString

// @f4 0x14240dad0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ulong {

// Scripting value: kind flags, a bonus pointer and the payload.
struct Value {
    uint32_t flags;   // 0x00
    uint32_t unk04;   // 0x04
    void* bonus;      // 0x08
    void* object;     // 0x10
    void* extra;      // 0x18

    Value() : flags(0), bonus(0) {}
    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(uint32_t& out) const;
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* traits, Value& result, const Value& source);

extern const char Scaleform_GFx_AS3_fl_display_SpriteTI[];

struct ScriptVM;
inline bool IsException(const ScriptVM& vm) { return *(reinterpret_cast<const uint8_t*>(&vm) + 0xa8) != 0; }

// Default values for the two unboxed arguments.
struct DefaultArgs {
    void* a0;      // 0x00
    uint32_t a1;   // 0x08
};

// Unboxed arguments of a two-argument native: an object and an unsigned int.
struct UnboxArgs {
    ScriptVM* vm;     // 0x00
    Value* result;    // 0x08
    void* a0;         // 0x10
    uint32_t a1;      // 0x18

    UnboxArgs* Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ulong(ScriptVM& vm, Value& result, unsigned argc, const Value* argv, const DefaultArgs& defaults);
};

UnboxArgs* UnboxArgs::Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ulong(ScriptVM& machine, Value& out, unsigned argc, const Value* argv, const DefaultArgs& da)
{
    vm = &machine;
    result = &out;
    a0 = da.a0;
    if (argc != 0) {
        Value converted;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&machine, Scaleform_GFx_AS3_fl_display_SpriteTI, converted, argv[0]);
        a0 = converted.object;
        if (converted.GetKind() > 9) {
            if (converted.IsWeakRef())
                converted.Scaleform_GFx_AS3_Value_ReleaseWeakRef();
            else
                converted.Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
    a1 = da.a1;
    if (!IsException(machine) && argc > 1)
        argv[1].Scaleform_GFx_AS3_Value_Convert2UInt32(a1);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ulong

// @f4 0x14240dba0  Scaleform/gfx/as3/as3_marshalling.h:2419
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Instances_fl_text_TextField {
extern char Scaleform_GFx_AS3_fl_text_TextFieldTI;

struct Variable
{
    uint32_t flags;             // 0x00 (low 5 bits: type, bit 9: kind)
    uint32_t pad04;
    void* data;                 // 0x08
    void* result;               // 0x10

    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Value
{
    char pad00[0x20];
    char member[1];             // 0x20
};

struct Settings
{
    void* value;                // 0x00
    char* option;               // 0x08
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* owner, void* name, Variable* out, Value* extra);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variable* variable);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variable* variable);

struct Binding
{
    void* owner;                // 0x00
    void* second;               // 0x08
    void* value;                // 0x10
    char* member;               // 0x18

    Binding* Scaleform_GFx_AS3_UnboxArgV2_ctor_Instances_fl_text_TextField(void* ownerIn, void* secondIn, uint32_t count, Value* extra, Settings* settings);
};

Binding* Binding::Scaleform_GFx_AS3_UnboxArgV2_ctor_Instances_fl_text_TextField(void* vm, void* secondIn, uint32_t argc, Value* argv, Settings* da)
{
    Value* e = argv;
    owner = vm;
    second = secondIn;
    value = da->value;
    if (argc)
    {
        Variable variable;
        variable.flags = 0;
        variable.data = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &variable, argv);
        value = variable.result;
        if ((int)(variable.flags & 0x1f) > 9)
        {
            if (variable.IsHeap())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&variable);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&variable);
        }
    }
    member = argc > 1 ? e->member : (char*)&da->option;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Instances_fl_text_TextField

// @f4 0x14240dc60  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString {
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
extern uint8_t Scaleform_GFx_AS3_fl_text_TextFieldTI;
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

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair {
    void* d1;
    ASString d2;
};

struct UnboxArgV2 {
    LocalVM* vm;
    Value* result;
    void* v1;
    ASString v2;

    UnboxArgV2() : v2(0) {}
};

// src: PC_PDB_2019 0x14240dc60
UnboxArgV2* Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(UnboxArgV2* self, LocalVM& vm_, Value& r_, uint32_t argc, const Value* argv, const DefPair& da) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = da.d1;
    if (argc > 0) {
        Value conv;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm_, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &conv, &argv[0]);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString

// @f4 0x14240df30  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_ulong {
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
    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Convert2Boolean() const;
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(unsigned long& result) const;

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

// A bool argument: Value::Convert2Boolean.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, bool& out)
{
    out = value.Convert2Boolean();
}

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2UInt32(out);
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
template UnboxArgV2<Value, bool, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<bool, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_ulong

// @f4 0x14240dfb0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_DisplayObject_double {
struct Value {
    uint8_t unk00[0x20];
};

struct Source {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Result {
    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;
};

uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Value* slot, uint32_t* scratch, uint64_t* value);

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_double(Result* result, uint64_t vm, uint64_t b, uint32_t count,
                                Value* argv, uint64_t* da)
{
    uint32_t scratch;
    result->value08 = b;
    result->value00 = vm;
    result->value10 = 0;
    result->value18 = da[0];
    if (count != 0)
        Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &scratch, &result->value18);
    result->value20 = da[1];
    if (*(uint8_t*)(vm + 0xa8) == 0 && count > 1)
        Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &scratch, &result->value20);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_DisplayObject_double

// @f4 0x14240e040  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_DisplayObject_bool {

// A 32-byte script value.
struct Value {
    bool Scaleform_GFx_AS3_Value_Convert2Boolean() const;
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(uint32_t& result) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct VM {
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
    bool hasPendingError;
};

// The values the two optional arguments take when they are left out.
struct ArgumentDefaults {
    bool flag;
    uint32_t number;
};

struct CallState {
    CallState* Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_bool(VM* vm, void* owner, uint32_t argCount, const Value* args,
                             const ArgumentDefaults* defaults);

    VM* vm;
    void* owner;
    void* unk10;
    bool flag;
    uint32_t unk1C;
    uint32_t number;
};

// Sets the state up from a script call: the first argument, when given, is read as a flag and the second as an
// unsigned number, unless the VM already has an error pending; missing arguments take the defaults.
CallState* CallState::Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_bool(VM* vm, void* result, uint32_t argc, const Value* argv,
                                    const ArgumentDefaults* da)
{
    this->vm = vm;
    this->owner = result;
    unk10 = 0;
    flag = da->flag;
    if (argc != 0) {
        flag = argv[0].Scaleform_GFx_AS3_Value_Convert2Boolean();
    }
    number = da->number;
    if (!vm->hasPendingError && argc > 1) {
        argv[1].Scaleform_GFx_AS3_Value_Convert2UInt32(number);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_DisplayObject_bool

// @f4 0x14240e0d0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObjectContainer {
extern const unsigned char Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI[];

struct DisplayObjectContainer;
struct ASStringManager;

// src: PDB 1.10.155
struct VM
{
    char pad_00[0xa8];
    bool HandleException;  // 0xa8
};

// src: PDB 1.10.155
struct ASStringNode
{
    char pad_00[8];
    ASStringManager* pManager;  // 0x8
    char pad_10[8];
    int RefCount;  // 0x18
};

// src: PDB 1.10.155
struct ASStringManager
{
    char pad_00[0x68];
    ASStringNode NullStringNode;  // 0x68
};

// src: PDB 1.10.155
struct ASString
{
    ASStringNode* pNode;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct Value
{
    int Flags;         // 0x0
    int pad_04;
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;
        } VS;
        double VNumber;
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs2
struct DefArgsGfx
{
    ASString _0;                // 0x0
    DisplayObjectContainer* _1;  // 0x18
};

struct UnboxArgInteractiveObject
{
    VM* Vm;                   // 0x0
    Value* Result;               // 0x8
    void* r;                     // 0x10
    ASString a0;                // 0x18
    DisplayObjectContainer* a1;  // 0x20
};

extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, Value* result, const Value* from);
extern "C" void Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* from, bool* ok, ASString* dst);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// Scaleform::GFx::AS3::UnboxArgV2<SPtr<InteractiveObject>, ASString const&, DisplayObjectContainer*>::UnboxArgV2  // src: PDB 1.10.155
UnboxArgInteractiveObject* Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObjectContainer(UnboxArgInteractiveObject* self, VM* vm, Value* result,
                                        unsigned int argc, const Value* argv, const DefArgsGfx* da)
{
    const Value* arg = argv;

    self->Vm = vm;
    self->Result = result;
    self->r = nullptr;

    const DefArgsGfx* args = da;
    ASStringNode* node = args->_0.pNode;
    self->a0.pNode = node;
    ++node->RefCount;

    if (argc != 0)
    {
        int type = arg->Flags & 0x1f;
        if (((unsigned int)(type - 12) <= 3 || type == 10) && arg->value.VS.VStr == nullptr)
        {
            ASStringNode* nullNode = &self->a0.pNode->pManager->NullStringNode;
            ++nullNode->RefCount;
            ASStringNode* old = self->a0.pNode;
            if (--old->RefCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(old);
            self->a0.pNode = nullNode;
        }
        else
        {
            int ok;
            Scaleform_GFx_AS3_Value_Convert2String_ASString(arg, (bool*)&ok, &self->a0);
        }
    }

    self->a1 = args->_1;

    if (!vm->HandleException && argc > 1)
    {
        Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI, &to, arg + 1);
        self->a1 = (DisplayObjectContainer*)to.value.VS.VStr;
        int flags = to.Flags;
        if ((flags & 0x1f) > 9)
        {
            if (((unsigned char)((unsigned int)flags >> 9)) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&to);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&to);
        }
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObjectContainer

// @f4 0x14240e210  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_InteractiveObject {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" char Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_Convert2String_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_display
{
class InteractiveObject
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::InteractiveObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::InteractiveObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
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
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::InteractiveObject*>;
}
}
}

// src: PC_PDB_2019 0x14240e210
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_InteractiveObject

// @f4 0x14240e350  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_unsigned_long_unsigned_long_ctor {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(unsigned long& result) const;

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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2UInt32(out);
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
template UnboxArgV2<bool, unsigned long, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<unsigned long, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_unsigned_long_unsigned_long_ctor

// @f4 0x14240e3e0  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_Sprite {

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* a_object);

// The object whose embedded counted part at +0x68 can replace the reference.
struct OwnerObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	ASStringNode m_counted;
};

// A counted object whose owner is at +8.
struct OwnedCounted
{
	uint64_t m_unk00;
	OwnerObject* m_owner;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

// The context the object is built in.
struct BuildContext
{
	uint64_t m_unk00;
	ASStringNode* m_counted;
};

// A context of the kind that carries a second counted object at +0x10, the one this build takes.
struct OuterBuildContext : BuildContext
{
	ASStringNode* m_outerCounted;
};

struct BuildSource;

// The typed descriptor inside the source.
struct SourceType
{
	uint32_t m_flags;
	uint32_t m_unk04;
	uint64_t m_unk08;
	uint64_t m_link;

	void Scaleform_GFx_AS3_Value_Convert2String_ASString(BuildContext** a_context, ASStringNode** a_target);
};

// What the object is built from.
struct BuildSource
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	SourceType m_type;
};

// The settings of the build.
struct VM
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
	uint64_t m_unk80;
	uint64_t m_unk88;
	uint64_t m_unk90;
	uint64_t m_unk98;
	uint64_t m_unka0;
	bool m_locked;
};

// The object being built.
struct BuiltObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	ASStringNode* m_counted;

	void Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ASString(VM* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject* Scaleform_GFx_AS3_UnboxArgV3_ctor_Sprite(VM* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject* BuiltObject::Scaleform_GFx_AS3_UnboxArgV3_ctor_Sprite(VM* vm, void* result, uint32_t argc, BuildSource* argv, BuildContext* da)
{
	BuildContext* context = da;
	Scaleform_GFx_AS3_UnboxArgV2_ctor_Sprite_ASString(vm, result, argc, argv, context);
	m_counted = static_cast<OuterBuildContext*>(context)->m_outerCounted;
	++m_counted->RefCount;
	if (!vm->m_locked && argc > 2)
	{
		SourceType& type = argv->m_type;
		uint32_t kind = type.m_flags & 0x1f;
		if ((kind - 12 <= 3 || kind == 10) && type.m_link == 0)
		{
			ASStringNode* replacement = &((OwnedCounted*)m_counted)->m_owner->m_counted;
			++replacement->RefCount;
			ASStringNode* previous = m_counted;
			if (--previous->RefCount == 0)
				Scaleform_GFx_ASStringNode_ReleaseNode(previous);
			m_counted = replacement;
		}
		else
		{
			type.Scaleform_GFx_AS3_Value_Convert2String_ASString(&da, &m_counted);
		}
	}
	return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_Sprite

// @f4 0x14240e4a0  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_TextField {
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
    uint8_t flag;   // 0xa8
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

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(Result* self, VM* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* context, const void* name, Variant* out, uint64_t* slot);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
extern char Scaleform_GFx_AS3_fl_display_BitmapDataTI;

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

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_TextField(Result* self, VM* vm, void* result, uint32_t argc, Frame* argv, Source* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ASString(self, vm, result, argc, argv, da);
    self->unk20 = da->unk10;
    if (vm->flag == 0 && argc > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &variant, &argv->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_TextField

// @f4 0x14240e570  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_ulong_ASString {
// A reference-counted object (count at +0x18).
struct ASStringNode
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* a_object);

// The object whose embedded counted part at +0x68 can replace the reference.
struct OwnerObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	ASStringNode m_counted;
};

// A counted object whose owner is at +8.
struct OwnedCounted
{
	uint64_t m_unk00;
	OwnerObject* m_owner;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

// The context the object is built in.
struct BuildContext
{
	uint64_t m_unk00;
	ASStringNode* m_counted;
};

struct BuildSource;

// The typed descriptor inside the source.
struct SourceType
{
	uint32_t m_flags;
	uint32_t m_unk04;
	uint64_t m_unk08;
	uint64_t m_link;

	void Scaleform_GFx_AS3_Value_Convert2String_ASString(BuildContext** a_context, ASStringNode** a_target);
};

// What the object is built from.
struct BuildSource
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	SourceType m_type;
};

// The settings of the build.
struct VM
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
	uint64_t m_unk80;
	uint64_t m_unk88;
	uint64_t m_unk90;
	uint64_t m_unk98;
	uint64_t m_unka0;
	bool m_locked;
};

// The object being built.
struct BuiltObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	ASStringNode* m_counted;

	void Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_ulong(VM* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject* Scaleform_GFx_AS3_UnboxArgV3_ctor_ulong_ASString(VM* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject* BuiltObject::Scaleform_GFx_AS3_UnboxArgV3_ctor_ulong_ASString(VM* vm, void* result, uint32_t argc, BuildSource* argv, BuildContext* da)
{
	BuildContext* context = da;
	Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_ulong(vm, result, argc, argv, context);
	m_counted = context->m_counted;
	++m_counted->m_refCount;
	if (!vm->m_locked && argc > 2)
	{
		SourceType& type = argv->m_type;
		uint32_t kind = type.m_flags & 0x1f;
		if ((kind - 12 <= 3 || kind == 10) && type.m_link == 0)
		{
			ASStringNode* replacement = &((OwnedCounted*)m_counted)->m_owner->m_counted;
			++replacement->m_refCount;
			ASStringNode* previous = m_counted;
			if (--previous->m_refCount == 0)
				Scaleform_GFx_ASStringNode_ReleaseNode(previous);
			m_counted = replacement;
		}
		else
		{
			type.Scaleform_GFx_AS3_Value_Convert2String_ASString(&da, &m_counted);
		}
	}
	return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_ulong_ASString

// @f4 0x14240e630  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_DisplayObject {
struct VM { char pad[0xa8]; uint8_t flag; };
struct LocalB { char pad[0x10]; uint8_t value; };
struct LocalC { char pad[0x40]; char sub[8]; };

struct Obj
{
    char pad00[0x28];
    uint8_t result;             // 0x28
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_double(Obj* self, VM* a, void* b, uint32_t c, LocalC* d, LocalB* e);
uint8_t Scaleform_GFx_AS3_Value_Convert2Boolean(void* sub);

Obj* Scaleform_GFx_AS3_UnboxArgV3_ctor_DisplayObject(Obj* self, VM* vm, void* b, uint32_t argc, LocalC* argv, LocalB* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_double(self, vm, b, argc, argv, da);
    self->result = da->value;
    if (!vm->flag && argc > 2)
        self->result = Scaleform_GFx_AS3_Value_Convert2Boolean(argv->sub);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_DisplayObject

// @f4 0x14240e6b0  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_DisplayObjectContainer {
extern "C" void Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObjectContainer(void* self, void* a2, void* a3, uint32_t a4, void* a5, void* a6);
extern "C" uint8_t Scaleform_GFx_AS3_Value_Convert2Boolean(void* self);

struct Obj {
    uint8_t unk00[0x28];
    uint8_t unk28;
};

struct Arg6 {
    uint8_t unk00[0x10];
    uint8_t unk10;
};

struct VM {
    uint8_t unk00[0xa8];
    uint8_t HandleException;
};

extern "C" Obj* Scaleform_GFx_AS3_UnboxArgV3_ctor_DisplayObjectContainer(Obj* self, VM* vm, void* result, uint32_t argc, uint8_t* argv, Arg6* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObjectContainer(self, vm, result, argc, argv, da);
    self->unk28 = da->unk10;
    if (vm->HandleException == 0 && argc > 2) {
        self->unk28 = Scaleform_GFx_AS3_Value_Convert2Boolean(argv + 0x40);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_DisplayObjectContainer

// @f4 0x14240e730  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_SPtr_InteractiveObject {
// Base setup shared by the object's constructor.  src: reasoned name
void Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_InteractiveObject(void* self, void* arg2, void* arg3, uint32_t mode, void* arg5, void* arg6);

// Recomputes the byte at +0x40.  src: reasoned name
uint8_t Scaleform_GFx_AS3_Value_Convert2Boolean(void* object);

// Object configured here.  src: reasoned name
struct Configured {
    char pad000[0x28];
    uint8_t state28;    // +0x28
};

// Copies the source flags into the object and optionally re-evaluates them.  src: reasoned name
Configured* Scaleform_GFx_AS3_UnboxArgV3_ctor_SPtr_InteractiveObject(Configured* self, void* vm, void* result, uint32_t argc,
                          void* argv, void* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_InteractiveObject(self, vm, result, argc, argv, da);

    self->state28 = *(uint8_t*)((char*)da + 0x10);
    if (*(uint8_t*)((char*)vm + 0xa8) == 0 && argc > 2)
        self->state28 = Scaleform_GFx_AS3_Value_Convert2Boolean((char*)argv + 0x40);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_SPtr_InteractiveObject

// @f4 0x14240e7b0  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_DisplayObjectContainer {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
namespace fl_display
{
class InteractiveObject
{
};
class DisplayObjectContainer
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
    typename StoredArg<W>::Type _3;         // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::InteractiveObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::InteractiveObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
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
    typedef typename StoredArg<T3>::Type A2;

    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x28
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
            UnboxValue(vm, argv[3], a3);
    }

    A3 a3;                                  // +0x30
};

template class UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::DisplayObjectContainer*, bool,
                          Instances::fl_display::InteractiveObject*>;
}
}
}

// src: PC_PDB_2019 0x14240e7b0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_DisplayObjectContainer

// @f4 0x14240e8a0  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_SPtr_InteractiveObject {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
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
namespace fl_display
{
class InteractiveObject
{
};
class DisplayObjectContainer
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
    typename StoredArg<W>::Type _3;         // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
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
    typedef typename StoredArg<T3>::Type A2;

    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x28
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

template class UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::InteractiveObject*, bool, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x14240e8a0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_SPtr_InteractiveObject

// @f4 0x14240e950  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_SPtr {
struct Result {
    uint8_t unk00[0x38];
    uint8_t flag;
};

struct VM {
    uint8_t unk00[0xa8];
    uint8_t blocked;
};

struct Arg6 {
    uint8_t unk00[0x20];
    uint8_t flag;
};

struct Arg5 {
    uint8_t unk00[0x80];
    uint8_t inner;
};

void Scaleform_GFx_AS3_UnboxArgV4_ctor_SPtr(Result* result, VM* arg2, void* arg3, uint32_t arg4, Arg5* arg5, Arg6* arg6);
uint8_t Scaleform_GFx_AS3_Value_Convert2Boolean(void* inner);

Result* Scaleform_GFx_AS3_UnboxArgV5_ctor_SPtr(Result* result, VM* vm, void* arg3, uint32_t argc, Arg5* argv, Arg6* da)
{
    Scaleform_GFx_AS3_UnboxArgV4_ctor_SPtr(result, vm, arg3, argc, argv, da);
    result->flag = da->flag;
    if (vm->blocked == 0 && argc > 4)
        result->flag = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->inner);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_SPtr

// @f4 0x14240e9d0  Scaleform/gfx/as3/as3_marshalling.h:2579
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_SPtr {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult
{
public:
    bool Result;
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2UInt32(unsigned long& v) const;
};

template <class T> class SPtr { public: T* pObject; };

namespace Instances {
namespace fl_display { class InteractiveObject; class DisplayObjectContainer; }
}

template <class T0, class T1, class T2, class T3, class T4> struct DefArgs5
{
    T0 _0;
    T1 _1;
    T2 _2;
    T3 _3;
    T4 _4;
};

template <class T0, class T1, class T2, class T3, class T4, class T5> struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
{
    T5 _5;
};

template <class T0, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);
    char pad[0x40];
};

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<T0, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da);
    T6 a5;
};

// src: PC_PDB_2019 0x14240e9d0
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV6<T0, T1, T2, T3, T4, T5, T6>::UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
    : UnboxArgV5<T0, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
{
    if (!vm.HandleException && argc > 5)
        argv[5].Convert2UInt32(a5);
}

template class UnboxArgV6<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_SPtr

// @f4 0x14240ea60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:152
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_ctor

// @f4 0x14240ea90  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:35
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_ctor

// @f4 0x14240eac0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:321
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_ctor

// @f4 0x14240eaf0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:41
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_ctor {
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* self);
extern "C" void* Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_vftable;

struct Extensions {
    void* vtable;
    uint8_t unk08[0x48];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" Extensions* Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_ctor(Extensions* self)
{
    Scaleform_GFx_AS3_Class_ctor(self);
    self->vtable = &Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_vftable;
    self->unk50 = 0;
    self->unk54 = 1;
    self->unk58 = 2;
    self->unk5c = 3;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_ctor

// @f4 0x14240eb30  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.cpp:96
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_ctor

// @f4 0x14240eb60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.cpp:74
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_ctor

// @f4 0x14240eb90  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.cpp:39
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_ctor {
struct FocusEventEx
{
	void** pVtable;
	char pad08[0x68];
	unsigned int controllerIdx;
};
extern void* Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_vftable[];
void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(FocusEventEx* apThis);

FocusEventEx* Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_ctor(FocusEventEx* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_vftable;
	apThis->controllerIdx = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_ctor

// @f4 0x14240ebc0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:540
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_ctor

// @f4 0x14240ebf0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:36
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_ctor

// @f4 0x14240ec20  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepad.cpp:134
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_ctor

// @f4 0x14240ec50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepad.cpp:35
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_ctor {
struct ScriptValue;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue*);
union ValuePayload {
    unsigned integer;
    double number;
    void* closure[2];
    ValuePayload() {}
    explicit ValuePayload(unsigned value) : integer(value) {}
};
struct ScriptValue {
    unsigned flags;
    void* weakReference;
    ValuePayload data;
    void Initialize() { flags = 0; weakReference = 0; }
    void SetUnsigned(unsigned value) {
        unsigned state = flags;
        if (static_cast<int>(state & 31) > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
        flags = (flags & ~31u) | 3;
        data = ValuePayload(value);
    }
};
struct GamePad {
    void** dispatch;
    ScriptValue& Key(unsigned index) {
        return *reinterpret_cast<ScriptValue*>(reinterpret_cast<char*>(this) + 0x50 + index * sizeof(ScriptValue));
    }
};
extern void* Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_vftable[];
void Scaleform_GFx_AS3_Class_ctor(GamePad*, void*);
GamePad* Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_ctor(GamePad* object, void* t)
{
    Scaleform_GFx_AS3_Class_ctor(object, t);
    object->dispatch = Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_vftable;
    object->Key(0).Initialize();
    object->Key(1).Initialize();
    object->Key(2).Initialize();
    object->Key(3).Initialize();
    object->Key(4).Initialize();
    object->Key(5).Initialize();
    object->Key(6).Initialize();
    object->Key(7).Initialize();
    object->Key(8).Initialize();
    object->Key(9).Initialize();
    object->Key(10).Initialize();
    object->Key(11).Initialize();
    object->Key(12).Initialize();
    object->Key(13).Initialize();
    object->Key(14).Initialize();
    object->Key(15).Initialize();
    object->Key(16).Initialize();
    object->Key(17).Initialize();
    object->Key(18).Initialize();
    object->Key(19).Initialize();
    object->Key(20).Initialize();
    object->Key(21).Initialize();
    object->Key(22).Initialize();
    object->Key(23).Initialize();
    object->Key(24).Initialize();
    object->Key(25).Initialize();
    object->Key(26).Initialize();
    object->Key(27).Initialize();
    object->Key(28).Initialize();
    object->Key(0).SetUnsigned(0);
    object->Key(1).SetUnsigned(0xff00);
    object->Key(3).SetUnsigned(0xff02);
    object->Key(4).SetUnsigned(0xff03);
    object->Key(5).SetUnsigned(0xff04);
    object->Key(6).SetUnsigned(0xff05);
    object->Key(7).SetUnsigned(0xff06);
    object->Key(8).SetUnsigned(0xff07);
    object->Key(9).SetUnsigned(0xff08);
    object->Key(10).SetUnsigned(0xff09);
    object->Key(11).SetUnsigned(0xff0a);
    object->Key(12).SetUnsigned(0xff0b);
    object->Key(13).SetUnsigned(0xff0c);
    object->Key(14).SetUnsigned(0xff0d);
    object->Key(15).SetUnsigned(0xff0e);
    object->Key(16).SetUnsigned(0xff0f);
    object->Key(17).SetUnsigned(0xff10);
    object->Key(18).SetUnsigned(0xff11);
    object->Key(19).SetUnsigned(0xff12);
    object->Key(20).SetUnsigned(0xff13);
    object->Key(21).SetUnsigned(0xff14);
    object->Key(22).SetUnsigned(0xff15);
    object->Key(23).SetUnsigned(0xff16);
    object->Key(24).SetUnsigned(0xff17);
    object->Key(25).SetUnsigned(0xff18);
    object->Key(26).SetUnsigned(0xff19);
    object->Key(27).SetUnsigned(0xff1a);
    object->Key(28).SetUnsigned(0xff1b);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_ctor

// @f4 0x14240f5a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:296
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_ctor

// @f4 0x14240f5d0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:277
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
};
extern void* Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* str_gamePadAnalogChange[];

Object* Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_vftable;
	apThis->pVtable50 = str_gamePadAnalogChange;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_ctor

// @f4 0x14240f600  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:256
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_ctor

// @f4 0x14240f630  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:59
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_ctor

// @f4 0x14240f660  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.cpp:98
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_ctor {
extern char Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_vftable;      // the games vtable for this class
extern void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class IMECandidateListStyle {
public:
    void* vtbl;                 // +0x00

    IMECandidateListStyle* Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_ctor();
};

IMECandidateListStyle* IMECandidateListStyle::Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_ctor

// @f4 0x14240f690  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.cpp:76
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_ctor

// @f4 0x14240f6c0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.cpp:47
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_ctor {
struct IMECandidateListStyle
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
};
extern void* Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(IMECandidateListStyle* apThis);

IMECandidateListStyle* Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_ctor(IMECandidateListStyle* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_vftable;
	apThis->u40 = 0xffffffffffffffff;
	apThis->u48 = 0xffffffffffffffff;
	apThis->u50 = 0xffffffffffffffff;
	apThis->u58 = 0xffffffffffffffff;
	apThis->u60 = 0xffffffffffffffff;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_ctor

// @f4 0x14240f710  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.cpp:112
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_ctor

// @f4 0x14240f740  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.cpp:86
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_ctor {
struct IMEEventEx
{
	void** pVtable;
	char pad08[0x48];
	void** SET_CURRENT_INPUT_LANGUAGE;
	void** SET_SUPPORTED_LANGUAGES;
	void** SET_SUPPORTED_IMENAMES;
	void** SET_IMENAME;
	void** SET_CURRENT_LANGUAGE;
	void** REMOVE_STATUS_WINDOW;
	void** DISPLAY_STATUS_WINDOW;
	void** SET_CONVERSION_STATUS;
};
extern void* Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_vftable[];
void Scaleform_GFx_AS3_Class_ctor(IMEEventEx* apThis);
extern void* str_SetCurrentInputLanguage[];
extern void* str_SetSupportedLanguages[];
extern void* str_SetSupportedIMENames[];
extern void* str_SetIMEName[];
extern void* str_SetCurrentLanguage[];
extern void* str_RemoveStatusWindow[];
extern void* str_DisplayStatusWindow[];
extern void* str_SetConversionStatus[];

IMEEventEx* Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_ctor(IMEEventEx* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_vftable;
	apThis->SET_CURRENT_INPUT_LANGUAGE = str_SetCurrentInputLanguage;
	apThis->SET_SUPPORTED_LANGUAGES = str_SetSupportedLanguages;
	apThis->SET_SUPPORTED_IMENAMES = str_SetSupportedIMENames;
	apThis->SET_IMENAME = str_SetIMEName;
	apThis->SET_CURRENT_LANGUAGE = str_SetCurrentLanguage;
	apThis->REMOVE_STATUS_WINDOW = str_RemoveStatusWindow;
	apThis->DISPLAY_STATUS_WINDOW = str_DisplayStatusWindow;
	apThis->SET_CONVERSION_STATUS = str_SetConversionStatus;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_ctor

// @f4 0x14240f7c0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.cpp:58
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_ctor

// @f4 0x14240f7f0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.cpp:38
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_ctor {
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(void* self);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_vftable;

struct IMEEventEx {
    void* vtable;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    void* pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t Type;
    uint64_t CurrentTarget;
    uint64_t Target;
    uint64_t unk58;
    void* message;
};

extern "C" void* Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_ctor(IMEEventEx* self)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(self);
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_vftable;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pTraits) + 0x80);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
    uint8_t* r = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x208)) + 0x40;
    self->message = r;
    ++*reinterpret_cast<uint32_t*>(r + 0x18);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_ctor

// @f4 0x14240f840  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:287
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_ctor

// @f4 0x14240f870  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:38
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_ctor

// @f4 0x14240f8a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.cpp:124
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_ctor

// @f4 0x14240f8d0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.cpp:36
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_ctor

// @f4 0x14240f900  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.cpp:95
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_ctor

// @f4 0x14240f930  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.cpp:73
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_ctor

// @f4 0x14240f960  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.cpp:39
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_ctor {
struct KeyboardEventEx
{
	void** pVtable;
	char pad08[0x70];
	unsigned int controllerIdx;
};
extern void* Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_vftable[];
void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(KeyboardEventEx* apThis);

KeyboardEventEx* Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_ctor(KeyboardEventEx* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_vftable;
	apThis->controllerIdx = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_ctor

// @f4 0x14240f990  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.cpp:102
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_ctor

// @f4 0x14240f9c0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.cpp:83
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
};
extern void* Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* str_mouseCursorChange[];

Object* Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_vftable;
	apThis->pVtable50 = str_mouseCursorChange;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_ctor

// @f4 0x14240f9f0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.cpp:62
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_ctor {
// Base-object initialiser for this record.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(void* self);

// Static description object this record points at.
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_vftable;

// Record whose first field is the static description it belongs to.
struct MouseCursorEvent
{
    void* unk00;   // 0x00
};

// Initialises the base part and points the record at its description.
MouseCursorEvent* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_ctor(MouseCursorEvent* self)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(self);
    self->unk00 = &Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_vftable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_ctor

// @f4 0x14240fa20  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.cpp:39
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_ctor {
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(void* self);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_vftable;

struct MouseCursorEvent {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    uint8_t unk30[0x2c];
    uint8_t flags5c;
    uint8_t unk5d[3];
    void* ptr60;
    uint32_t unk68;
};

extern "C" MouseCursorEvent* Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_ctor(MouseCursorEvent* self)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(self);
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_vftable;
    void* p = self->ptr28;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x80);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
    uint8_t* s = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x208)) + 0x40;
    self->ptr60 = s;
    ++*reinterpret_cast<uint32_t*>(s + 0x18);
    self->flags5c = (self->flags5c & 0xFE) | 2;
    self->unk68 = 0;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_ctor

// @f4 0x14240fa80  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.cpp:127
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_ctor

// @f4 0x14240fab0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.cpp:106
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_ctor {
struct MouseEventEx
{
	void** pVtable;
	char pad08[0x48];
	unsigned int LEFT_BUTTON;
	unsigned int RIGHT_BUTTON;
	unsigned int MIDDLE_BUTTON;
};
extern void* Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_vftable[];
void Scaleform_GFx_AS3_Class_ctor(MouseEventEx* apThis);

MouseEventEx* Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_ctor(MouseEventEx* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_vftable;
	apThis->LEFT_BUTTON = 0;
	apThis->RIGHT_BUTTON = 1;
	apThis->MIDDLE_BUTTON = 2;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_ctor

// @f4 0x14240faf0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.cpp:83
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_ctor

// @f4 0x14240fb20  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.cpp:41
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_ctor {
struct MouseEventEx
{
	void** pVtable;
	char pad08[0x80];
	unsigned __int64 u88;
	unsigned int nestingIdx;
};
extern void* Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_vftable[];
void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(MouseEventEx* apThis);

MouseEventEx* Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_ctor(MouseEventEx* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_vftable;
	apThis->u88 = 0;
	apThis->nestingIdx = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_ctor

// @f4 0x14240fb50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:188
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_ctor

// @f4 0x14240fb80  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:41
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_ctor {
struct SystemEx
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};
extern void* Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_vftable[];
void Scaleform_GFx_AS3_Class_ctor(SystemEx* apThis);

SystemEx* Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_ctor(SystemEx* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_vftable;
	apThis->u50 = 1;
	apThis->u54 = 2;
	apThis->u58 = 4;
	apThis->u5c = 8;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_ctor

// @f4 0x14240fbc0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.cpp:117
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_ctor

// @f4 0x14240fbf0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.cpp:97
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_ctor {
struct TextEventEx
{
	void** pVtable;
	char pad08[0x48];
	void** LINK_MOUSE_OVER;
	void** LINK_MOUSE_OUT;
};
extern void* Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_vftable[];
void Scaleform_GFx_AS3_Class_ctor(TextEventEx* apThis);
extern void* str_linkMouseOver[];
extern void* str_linkMouseOut[];

TextEventEx* Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_ctor(TextEventEx* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_vftable;
	apThis->LINK_MOUSE_OVER = str_linkMouseOver;
	apThis->LINK_MOUSE_OUT = str_linkMouseOut;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_ctor

// @f4 0x14240fc30  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.cpp:75
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_ctor

// @f4 0x14240fc60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.cpp:40
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_ctor {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};
extern "C" void* Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_vftable;
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void* entry);
struct TextEventEx {
    void* vtable;
    unsigned char reserved[0x60];
    PairOfUInt32 lock;
};
TextEventEx* Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_ctor(TextEventEx* self) {
    Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(self);
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_vftable;
    self->lock.first = 0;
    self->lock.second = 0;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_ctor

// @f4 0x14240fc90  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:697
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_ctor

// @f4 0x14240fcc0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:50
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_ctor {
struct LabelStyleBase {
    void* vtable;
    char pad[0x48];
};

struct TextFieldEx : LabelStyleBase {
    const char* vAlign0;
    const char* unitA0;
    const char* hAlign0;
    const char* vAlign1;
    const char* autoSize0;
    const char* fitMode;
    void* handler;
    const char* autoSize1;
    const char* unitA1;
    const char* hAlign1;
    const char* vAlign2;
};

extern void Scaleform_GFx_AS3_Class_ctor(TextFieldEx* self);
extern char Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_vftable[];
extern char str_fit[];
extern char str_top[];

TextFieldEx* Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_ctor(TextFieldEx* self)
{
    Scaleform_GFx_AS3_Class_ctor(self);
    self->vtable = Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_vftable;
    self->vAlign0 = "none";
    self->unitA0 = str_top;
    self->hAlign0 = "center";
    self->vAlign1 = "bottom";
    self->autoSize0 = "none";
    self->fitMode = "shrink";
    self->handler = str_fit;
    self->autoSize1 = "none";
    self->unitA1 = str_top;
    self->hAlign1 = "center";
    self->vAlign2 = "bottom";
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_ctor

// @f4 0x14240fd80  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_SPtr_VMAbcFile_AllocatorGH {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void** data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayDataBase_dtor_SPtr_VMAbcFile_AllocatorGH(Cls* self)
{
    uint64_t rdi = self->count;
    void** rbx = self->data + (rdi - 1);
    if (rdi != 0) {
        do {
            void* rcx = *rbx;
            if (rcx != nullptr) {
                if (reinterpret_cast<uintptr_t>(rcx) & 1) {
                    *rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(rcx) - 1);
                } else {
                    uint32_t eax = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
                    if ((eax & 0x3fffff) != 0) {
                        eax -= 1;
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x20) = eax;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(rcx);
                    }
                }
            }
            rbx -= 1;
            --rdi;
        } while (rdi != 0);
    }
    void* rdx = self->data;
    if (rdx != nullptr) {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void** rax = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(rax[0xc])(rcx, rdx);
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_SPtr_VMAbcFile_AllocatorGH

// @f4 0x14240feb0
namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_Instances {
// An object with a plain (not interlocked) reference count at +0x18.
struct ASStringNode
{
	void* m_00;        // 00
	void* m_08;        // 08
	void* m_10;        // 10
	int   m_refCount;  // 18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* a_object);

// Holds two counted objects at +8 and +0x10.
struct CountedPair
{
	void*                    m_00;      // 00
	ASStringNode* m_first;   // 08
	ASStringNode* m_second;  // 10

	void Scaleform_GFx_AS3_DefArgs3_dtor_Instances();
};

// Drops one reference on each object, the second first; an object whose count reaches zero goes to Scaleform_GFx_ASStringNode_ReleaseNode.
void CountedPair::Scaleform_GFx_AS3_DefArgs3_dtor_Instances()
{
	ASStringNode* second = m_second;
	if (--second->m_refCount == 0)
		Scaleform_GFx_ASStringNode_ReleaseNode(second);
	ASStringNode* first = m_first;
	if (--first->m_refCount == 0)
		Scaleform_GFx_ASStringNode_ReleaseNode(first);
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_dtor_Instances

// @f4 0x14240ff70  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_gfx {
struct VM
{
    char field_00[0xa8];
    uint8_t skip;
};

struct IMECandidateListStyle
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    VM* context;
    void* target;
    IMECandidateListStyle* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, IMECandidateListStyle* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(IMECandidateListStyle* object);

inline bool IsTagged(IMECandidateListStyle* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(IMECandidateListStyle* object)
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
void Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_gfx(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        IMECandidateListStyle* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, object);
        Release(object);
    }
    IMECandidateListStyle* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<IMECandidateListStyle*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_gfx

// @f4 0x142410030
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_unsigned_long_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, unsigned long>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_unsigned_long_dtor

// @f4 0x142410070
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ulong_DisplayObject {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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

namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ulong_DisplayObject

// @f4 0x1424100b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ulong_InteractiveObject {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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

namespace Instances {
namespace fl_display {
class InteractiveObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_display::InteractiveObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ulong_InteractiveObject

// @f4 0x1424100f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ulong_TextField {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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

namespace Instances {
namespace fl_text {
class TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_text::TextField*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ulong_TextField

// @f4 0x142410130
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_double_DisplayObject {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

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

namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<double, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_double_DisplayObject

// @f4 0x142410170
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_DisplayObject_double {
struct VM
{
    char field_00[0xa8];
    uint8_t skip;
};

struct DisplayObject
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    VM* context;
    void* target;
    DisplayObject* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, DisplayObject* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(DisplayObject* object);

inline bool IsTagged(DisplayObject* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(DisplayObject* object)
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
void Scaleform_GFx_AS3_UnboxArgV1_dtor_DisplayObject_double(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        DisplayObject* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, object);
        Release(object);
    }
    DisplayObject* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_DisplayObject_double

// @f4 0x142410210
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_DisplayObject_bool {
struct VM
{
    char field_00[0xa8];
    uint8_t skip;
};

struct DisplayObject
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    VM* context;
    void* target;
    DisplayObject* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, DisplayObject* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(DisplayObject* object);

inline bool IsTagged(DisplayObject* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(DisplayObject* object)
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
void Scaleform_GFx_AS3_UnboxArgV1_dtor_DisplayObject_bool(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        DisplayObject* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, object);
        Release(object);
    }
    DisplayObject* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_DisplayObject_bool

// @f4 0x1424102b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_InteractiveObject_ASString {
struct InteractiveObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

struct ASStringNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t count;
};

struct VM {
    uint8_t leadingBytes[0xa8];
    uint8_t flag_a8;
};

struct TargetObject {
    VM* vtableObject;
    uint64_t field_08;
    InteractiveObject* refObject;
    ASStringNode* counter;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* counter);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t arg1, InteractiveObject* refObject);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(InteractiveObject* refObject);

void Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_display_InteractiveObject(TargetObject* target) {
    ASStringNode* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }

    VM* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        InteractiveObject* refObject = target->refObject;
        if (refObject) {
            refObject->refCountAndFlags = (refObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(arg1, refObject);
        if (refObject) {
            if (!(reinterpret_cast<uintptr_t>(refObject) & 1)) {
                uint32_t count = refObject->refCountAndFlags;
                if (count & 0x3fffff) {
                    refObject->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(refObject);
                }
            }
        }
    }

    InteractiveObject* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<InteractiveObject*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(refObject);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_InteractiveObject_ASString

// @f4 0x142410360
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_InteractiveObject_ulong {
struct InteractiveObject
{
    uint8_t  unk00[0x20];
    uint32_t refCount; // 0x20, low 22 bits count references
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(InteractiveObject* resource) throw(); // notifies a released reference

// A counted reference held for the duration of a call.
struct ResourceRef
{
    ResourceRef(InteractiveObject* resource) : resource(resource)
    {
        if (resource)
        {
            resource->refCount = (resource->refCount + 1) & 0x8FBFFFFF;
        }
    }
    ~ResourceRef()
    {
        if (resource && !(reinterpret_cast<uintptr_t>(resource) & 1))
        {
            uint32_t count = resource->refCount;
            if (count & 0x3FFFFF)
            {
                resource->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(resource);
            }
        }
    }

    InteractiveObject* resource;
};

struct Target;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Target* target, InteractiveObject* resource) throw(); // hands the resource over

struct VM
{
    uint8_t unk00[0xA8];
    bool    disabled; // 0xA8
};

struct Binding
{
    void Scaleform_GFx_AS3_UnboxArgV1_dtor_InteractiveObject_ulong();

    VM* settings; // 0x00
    Target*   target;   // 0x08
    // 0x10: a resource pointer, or a tagged value when the low bit is set
    InteractiveObject* resource;
};

// Hands the resource to the target unless disabled, then lets go of it.
void Binding::Scaleform_GFx_AS3_UnboxArgV1_dtor_InteractiveObject_ulong()
{
    if (!settings->disabled)
    {
        Target* t = target;
        ResourceRef held(resource);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, held.resource);
    }
    InteractiveObject* r = resource;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            resource = reinterpret_cast<InteractiveObject*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->refCount;
            if (count & 0x3FFFFF)
            {
                r->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(r);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_InteractiveObject_ulong

// @f4 0x142410400
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Sprite {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, Object* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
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
void Scaleform_GFx_AS3_UnboxArgV1_dtor_Sprite(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Sprite

// @f4 0x1424104a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_DisplayObject {
struct VM
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    VM* unknown000;
    void* unknown008;
    ASStringNode* unknown010;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* object, ASStringNode** counter);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* counter);

void Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_DisplayObject(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(object->unknown008, &object->unknown010);
    }
    ASStringNode* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_DisplayObject

// @f4 0x1424104e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_fl_text_TextField {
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

void Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_fl_text_TextField(Object* object)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_fl_text_TextField

// @f4 0x142410520
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_unsigned_long_dtor {
struct VU
{
    explicit VU(uint8_t v) { VS__1_VBool = v; }
    uint8_t VS__1_VBool;
    uint8_t rest[15];
};

struct Value
{
    uint32_t flags;             // 0x00
    char pad04[0x0c];
    VU payload;  // 0x10
};

struct VM
{
    char pad00[0xa8];
    bool disabled;              // 0xa8
};

struct Functor
{
    void Scaleform_GFx_AS3_UnboxArgV1_bool_unsigned_long_dtor() const;

    VM* owner;     // 0x00
    Value* target;   // 0x08
    uint8_t value;              // 0x10
};

void Functor::Scaleform_GFx_AS3_UnboxArgV1_bool_unsigned_long_dtor() const
{
    if (!owner->disabled)
    {
        Value* t = target;
        uint8_t v = value;
        uint32_t f = t->flags;
        t->flags = (f & ~0x1eu) | 1;
        VU data(v);
        t->payload = data;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_unsigned_long_dtor

// @f4 0x142410560
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_InteractiveObject {
struct VM
{
    uint8_t state[0xa8];
    bool callbackSuppressed;
};

union VU
{
    bool boolean;
    uint64_t words[2];

    explicit VU(bool value) : boolean(value) {}
};

struct Value
{
    uint32_t type;
    void* objectInterface;
    VU payload;

};

inline void SetBoolean(bool value, Value* result)
{
    result->type = (result->type & ~0x1fu) | 1u;
    result->payload = VU(value);
}

struct CallbackContext
{
    const VM* movie;
    Value* result;
    bool value;
};

void Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_InteractiveObject(const CallbackContext* context)
{
    if (!context->movie->callbackSuppressed)
    {
        SetBoolean(context->value, context->result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_InteractiveObject

// @f4 0x1424105a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_fl_text_TextField {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct VM
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct VU
{
    union
    {
        bool VS__1_VBool;
        long long i;
    };
    long long extra;
};

struct Value
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    VU payload;
};

struct SetBoolContext
{
    VM* owner;
    Value* slot;
    bool value;
};

inline void StoreBool(Value* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    VU p;
    p.VS__1_VBool = value;
    slot->payload = p;
}

void Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_fl_text_TextField(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        Value* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_fl_text_TextField

// @f4 0x142410700
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_unsigned_long_unsigned_long_dtor {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct VM
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct VU
{
    union
    {
        bool VS__1_VBool;
        long long i;
    };
    long long extra;
};

struct Value
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    VU payload;
};

struct SetBoolContext
{
    VM* owner;
    Value* slot;
    bool value;
};

inline void StoreBool(Value* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    VU p;
    p.VS__1_VBool = value;
    slot->payload = p;
}

void Scaleform_GFx_AS3_UnboxArgV2_bool_unsigned_long_unsigned_long_dtor(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        Value* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_unsigned_long_unsigned_long_dtor

// @f4 0x142410740
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_Sprite {

struct Pair
{
    char pad[0x18];
    ASStringNode* first;
    ASStringNode* second;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* obj);

void Scaleform_GFx_AS3_UnboxArgV3_dtor_fl_display(Pair* self)
{
    ASStringNode* b = self->second;
    if (--b->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(b);
    ASStringNode* a = self->first;
    if (--a->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(a);
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_Sprite

// @f4 0x142410800
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct DisplayObjectEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(DisplayObjectEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_dtor(DisplayObjectEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_dtor

// @f4 0x142410870
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct Extensions {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(Extensions* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_dtor(Extensions* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_dtor

// @f4 0x1424108e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_dtor {
// Shared node whose low 22 bits of flags count references.
struct SharedNode
{
    uint8_t headerData[0x20];
    uint32_t flags;  // 0x20
};

// Owner of a tagged reference: an odd value is an inline count, an even one points at a SharedNode.
struct FocusEventEx
{
    uint8_t headerData[0xc8];
    uintptr_t reference;  // 0xc8
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(SharedNode* node);
void Scaleform_GFx_AS3_Traits_dtor(FocusEventEx* owner);

// Drops one reference (inline count or shared node), then finishes the release of the owner.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_dtor(FocusEventEx* owner)
{
    uintptr_t reference = owner->reference;
    if (reference)
    {
        if (reference & 1)
        {
            owner->reference = reference - 1;
        }
        else
        {
            SharedNode* node = reinterpret_cast<SharedNode*>(reference);
            if (node->flags & 0x3fffff)
            {
                --node->flags;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(node);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(owner);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_dtor

// @f4 0x142410950
uint64_t Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_dtor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x68);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(self + 0x68) = value1 - 0x1;
            return Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value1);
            return Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
        }
        return Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
    }
    return Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
}

// @f4 0x1424109a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct FocusManager {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(FocusManager* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_dtor(FocusManager* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_dtor

// @f4 0x142410a10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct GamePad {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(GamePad* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_dtor(GamePad* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_dtor

// @f4 0x142410a70
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_dtor {
struct ScriptValue {
    uint32_t flags;
    void* weakReference;
    uint64_t payload;
    uint64_t extra;
};

struct ScriptObject;
extern void Scaleform_GFx_AS3_Class_dtor(ScriptObject*);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue*);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue*);

inline void ReleaseValue(ScriptValue& value)
{
    const uint32_t flags = value.flags;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if ((static_cast<uint8_t>(flags >> 9) & 1) ? true : false)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
}

static inline ScriptValue& Property(ScriptObject* object, size_t index)
{
    return *reinterpret_cast<ScriptValue*>(reinterpret_cast<char*>(object) + 0x50 + index * sizeof(ScriptValue));
}
void Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_dtor(ScriptObject* object)
{

    ReleaseValue(Property(object, 28));
    ReleaseValue(Property(object, 27));
    ReleaseValue(Property(object, 26));
    ReleaseValue(Property(object, 25));
    ReleaseValue(Property(object, 24));
    ReleaseValue(Property(object, 23));
    ReleaseValue(Property(object, 22));
    ReleaseValue(Property(object, 21));
    ReleaseValue(Property(object, 20));
    ReleaseValue(Property(object, 19));
    ReleaseValue(Property(object, 18));
    ReleaseValue(Property(object, 17));
    ReleaseValue(Property(object, 16));
    ReleaseValue(Property(object, 15));
    ReleaseValue(Property(object, 14));
    ReleaseValue(Property(object, 13));
    ReleaseValue(Property(object, 12));
    ReleaseValue(Property(object, 11));
    ReleaseValue(Property(object, 10));
    ReleaseValue(Property(object, 9));
    ReleaseValue(Property(object, 8));
    ReleaseValue(Property(object, 7));
    ReleaseValue(Property(object, 6));
    ReleaseValue(Property(object, 5));
    ReleaseValue(Property(object, 4));
    ReleaseValue(Property(object, 3));
    ReleaseValue(Property(object, 2));
    ReleaseValue(Property(object, 1));
    ReleaseValue(Property(object, 0));
    Scaleform_GFx_AS3_Class_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_dtor

// @f4 0x142410ee0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct GamePadAnalogEvent {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(GamePadAnalogEvent* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_dtor(GamePadAnalogEvent* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_dtor

// @f4 0x142410f70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct IMECandidateListStyle {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(IMECandidateListStyle* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_dtor(IMECandidateListStyle* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_dtor

// @f4 0x142410ff0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct IMEEventEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(IMEEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_dtor(IMEEventEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_dtor

// @f4 0x142411070
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_dtor {
struct Shared18 { char pad[0x18]; int refCount; };
struct Holder60 { char pad[0x60]; Shared18* shared; };
void Scaleform_GFx_ASStringNode_ReleaseNode(Shared18* p); void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder60* h);
void ReleaseSharedAndDestroy(Holder60* h) { Shared18* s = h->shared; if (--s->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(s); Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(h); }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_dtor

// @f4 0x1424110a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct IMEEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(IMEEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_dtor(IMEEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_dtor

// @f4 0x142411110
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct InteractiveObjectEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(InteractiveObjectEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_dtor(InteractiveObjectEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_dtor

// @f4 0x142411180
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct KeyboardEventEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(KeyboardEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_dtor(KeyboardEventEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_dtor

// @f4 0x142411200
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct MouseCursorEvent {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(MouseCursorEvent* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_dtor(MouseCursorEvent* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_dtor

// @f4 0x142411280
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_dtor {
struct Shared18 { char pad[0x18]; int refCount; };
struct Holder60 { char pad[0x60]; Shared18* shared; };
void Scaleform_GFx_ASStringNode_ReleaseNode(Shared18* p); void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder60* h);
void ReleaseSharedAndDestroy(Holder60* h) { Shared18* s = h->shared; if (--s->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(s); Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(h); }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_dtor

// @f4 0x1424112b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct MouseEventEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(MouseEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_dtor(MouseEventEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_dtor

// @f4 0x142411330
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_dtor {
uint64_t Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_dtor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x68);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(self + 0x68) = value1 - 0x1;
            return Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value1);
            return Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
        }
        return Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
    }
    return Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_dtor

// @f4 0x142411380
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct SystemEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(SystemEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_dtor(SystemEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_dtor

// @f4 0x1424113f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct TextEventEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(TextEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_dtor(TextEventEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_dtor

// @f4 0x142411470
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_dtor {
struct Shared18 { char pad[0x18]; int refCount; };
struct Holder60 { char pad[0x60]; Shared18* shared; };
void Scaleform_GFx_ASStringNode_ReleaseNode(Shared18* p); void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder60* h);
void ReleaseSharedAndDestroy(Holder60* h) { Shared18* s = h->shared; if (--s->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(s); Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(h); }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_dtor

// @f4 0x1424114a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct TextFieldEx {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(TextFieldEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_dtor(TextFieldEx* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_dtor

// @f4 0x142411510  Scaleform/kernel/SF_RefCount.h:704
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_Ptr {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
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
    void (*unk60)(MemoryManager* self, void* block);
};

struct RefCountedBlock
{
    int32_t refCount;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

RefCountedBlock* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(RefCountedBlock* block);

void Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_Ptr(RefCountedBlock** target, RefCountedBlock** ptr)
{
    RefCountedBlock* incoming = *ptr;

    if (incoming != 0)
    {
        RefCountedBlock* result = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(incoming);

        RefCountedBlock* previous = *target;
        if (previous != 0 && --previous->refCount == 0)
            Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, previous);

        *target = result;
    }
    else
    {
        RefCountedBlock* previous = *target;
        if (previous != 0 && --previous->refCount == 0)
            Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, previous);

        *target = 0;
    }
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_operator_assign_Ptr

// @f4 0x1424115a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_scalar_deleting_dtor {
struct DisplayObjectEx {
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

void Scaleform_GFx_AS3_Traits_dtor(DisplayObjectEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
DisplayObjectEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_scalar_deleting_dtor(DisplayObjectEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_DisplayObjectEx_scalar_deleting_dtor

// @f4 0x142411610
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_scalar_deleting_dtor

// @f4 0x142411650
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_scalar_deleting_dtor {
struct Extensions {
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

void Scaleform_GFx_AS3_Traits_dtor(Extensions* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Extensions* Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_scalar_deleting_dtor(Extensions* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_Extensions_scalar_deleting_dtor

// @f4 0x1424116c0
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_scalar_deleting_dtor

// @f4 0x142411700
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_scalar_deleting_dtor {
struct FocusEventEx {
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

void Scaleform_GFx_AS3_Traits_dtor(FocusEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
FocusEventEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_scalar_deleting_dtor(FocusEventEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusEventEx_scalar_deleting_dtor

// @f4 0x142411770
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_scalar_deleting_dtor

// @f4 0x1424117b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_scalar_deleting_dtor {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

// The allocator; slot 12 frees an object.
struct MemoryHeap {
    virtual void Slot0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Realloc();
    virtual void Free(void* object);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct FocusEventEx {
    char pad00[0x68];
    uintptr_t gcObject;  // 68 (bit 0 set: tagged, not owned)

    FocusEventEx* Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_scalar_deleting_dtor(uint32_t flags);
};
// Base class destructor.
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(FocusEventEx* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
FocusEventEx* FocusEventEx::Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_scalar_deleting_dtor(uint32_t flags)
{
    uintptr_t held = gcObject;
    if (held != 0)
    {
        if (held & 1)
        {
            gcObject = held - 1;
        }
        else
        {
            GcObject* object = reinterpret_cast<GcObject*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_scalar_deleting_dtor

// @f4 0x142411820
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_scalar_deleting_dtor {
struct FocusManager {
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

void Scaleform_GFx_AS3_Traits_dtor(FocusManager* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
FocusManager* Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_scalar_deleting_dtor(FocusManager* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_FocusManager_scalar_deleting_dtor

// @f4 0x142411890
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_scalar_deleting_dtor

// @f4 0x1424118d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_scalar_deleting_dtor {
struct GamePad {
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

void Scaleform_GFx_AS3_Traits_dtor(GamePad* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
GamePad* Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_scalar_deleting_dtor(GamePad* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePad_scalar_deleting_dtor

// @f4 0x142411940
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_scalar_deleting_dtor

// @f4 0x142411980
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor {
struct GamePadAnalogEvent {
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

void Scaleform_GFx_AS3_Traits_dtor(GamePadAnalogEvent* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
GamePadAnalogEvent* Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor(GamePadAnalogEvent* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor

// @f4 0x1424119f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor

// @f4 0x142411a30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor {
struct ManagedObject;

struct StorageAllocator
{
    typedef void (*ReleaseStorage)(StorageAllocator* allocator, void* storage);

    const void* const* operations;

    void Free(void* storage)
    {
        const size_t freeSlot = 12;
        reinterpret_cast<ReleaseStorage>(operations[freeSlot])(this, storage);
    }
};

extern StorageAllocator* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(ManagedObject* object);

ManagedObject* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(object);
    const uint32_t releaseStorage = 1;
    if (flags & releaseStorage)
    {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor

// @f4 0x142411a70
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor {
struct MemoryHeap {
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
    virtual void Unknown10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

struct Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor_Object;

void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor_Object* object);

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scalar deleting destructor: runs the destructor body and frees the object on request.
Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor_Object* Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor(Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor_Object* object, uint32_t flags)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Deallocate(object);
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_scalar_deleting_dtor

// @f4 0x142411ab0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_scalar_deleting_dtor {
struct IMECandidateListStyle {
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

void Scaleform_GFx_AS3_Traits_dtor(IMECandidateListStyle* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
IMECandidateListStyle* Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_scalar_deleting_dtor(IMECandidateListStyle* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMECandidateListStyle_scalar_deleting_dtor

// @f4 0x142411b20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_scalar_deleting_dtor

// @f4 0x142411b60
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_scalar_deleting_dtor

// @f4 0x142411ba0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_scalar_deleting_dtor {
struct IMEEventEx {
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

void Scaleform_GFx_AS3_Traits_dtor(IMEEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
IMEEventEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_scalar_deleting_dtor(IMEEventEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEventEx_scalar_deleting_dtor

// @f4 0x142411c10
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEventEx_scalar_deleting_dtor

// @f4 0x142411c50
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_scalar_deleting_dtor

// @f4 0x142411c90
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_scalar_deleting_dtor {
// Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_scalar_deleting_dtor: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (Scaleform_GFx_ASStringNode_ReleaseNode = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct IMEEventEx {
    uint8_t gap_00[0x60];
    ASStringNode* message;    // +0x60
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;          // Memory::GetGlobalHeap::heap
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(IMEEventEx* object);

void* Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_scalar_deleting_dtor(IMEEventEx* object, uint32_t flags)
{
    ASStringNode* node = object->message;
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_scalar_deleting_dtor

// @f4 0x142411ce0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_scalar_deleting_dtor {
struct IMEEx {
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

void Scaleform_GFx_AS3_Traits_dtor(IMEEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
IMEEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_scalar_deleting_dtor(IMEEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_IMEEx_scalar_deleting_dtor

// @f4 0x142411d50
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_scalar_deleting_dtor

// @f4 0x142411d90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_scalar_deleting_dtor {
struct InteractiveObjectEx {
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

void Scaleform_GFx_AS3_Traits_dtor(InteractiveObjectEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
InteractiveObjectEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_scalar_deleting_dtor(InteractiveObjectEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_InteractiveObjectEx_scalar_deleting_dtor

// @f4 0x142411e00
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_scalar_deleting_dtor

// @f4 0x142411e40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_scalar_deleting_dtor {
struct KeyboardEventEx {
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

void Scaleform_GFx_AS3_Traits_dtor(KeyboardEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
KeyboardEventEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_scalar_deleting_dtor(KeyboardEventEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_KeyboardEventEx_scalar_deleting_dtor

// @f4 0x142411eb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_scalar_deleting_dtor

// @f4 0x142411ef0
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_scalar_deleting_dtor {
// Memory allocator interface; only the free entry (slot 12) is used here.
struct MemoryHeap
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual void Function07();
    virtual void Function08();
    virtual void Function09();
    virtual void Function10();
    virtual void Function11();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct KeyboardEventEx;

void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(KeyboardEventEx* object);

struct KeyboardEventEx
{
    KeyboardEventEx* Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the object and returns its memory to the allocator when asked to.
KeyboardEventEx* KeyboardEventEx::Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_scalar_deleting_dtor(uint32_t flags)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_scalar_deleting_dtor

// @f4 0x142411f30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_scalar_deleting_dtor {
struct MouseCursorEvent {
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

void Scaleform_GFx_AS3_Traits_dtor(MouseCursorEvent* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
MouseCursorEvent* Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_scalar_deleting_dtor(MouseCursorEvent* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseCursorEvent_scalar_deleting_dtor

// @f4 0x142411fa0
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_MouseCursorEvent_scalar_deleting_dtor

// @f4 0x142411fe0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_scalar_deleting_dtor

// @f4 0x142412020
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_scalar_deleting_dtor {
// Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_scalar_deleting_dtor: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (Scaleform_GFx_ASStringNode_ReleaseNode = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct MouseCursorEvent {
    uint8_t gap_00[0x60];
    ASStringNode* node;    // +0x60
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;          // Memory::GetGlobalHeap::heap
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(MouseCursorEvent* object);

void* Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_scalar_deleting_dtor(MouseCursorEvent* object, uint32_t flags)
{
    ASStringNode* node = object->node;
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_scalar_deleting_dtor

// @f4 0x142412070
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_scalar_deleting_dtor {
struct MouseEventEx {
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

void Scaleform_GFx_AS3_Traits_dtor(MouseEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
MouseEventEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_scalar_deleting_dtor(MouseEventEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_MouseEventEx_scalar_deleting_dtor

// @f4 0x1424120e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_scalar_deleting_dtor {
// Heap interface with the release entry at slot 12.
struct MemoryHeap
{
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Realloc();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Object kept on the shared allocator.
struct MouseEventEx
{
    MouseEventEx* Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_scalar_deleting_dtor(uint32_t flags);
};

void Scaleform_GFx_AS3_Class_dtor(MouseEventEx* object);

// Deleting destructor: runs the destructor and returns the memory to the allocator when asked to.
MouseEventEx* MouseEventEx::Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_scalar_deleting_dtor(uint32_t flags)
{
    Scaleform_GFx_AS3_Class_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_MouseEventEx_scalar_deleting_dtor

// @f4 0x142412120
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_scalar_deleting_dtor

// @f4 0x142412160
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_scalar_deleting_dtor {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

// The allocator; slot 12 frees an object.
struct MemoryHeap {
    virtual void Slot0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Realloc();
    virtual void Free(void* object);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Object {
    char pad00[0x68];
    uintptr_t gcObject;  // 68 (bit 0 set: tagged, not owned)

    Object* Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_scalar_deleting_dtor(uint32_t flags);
};
// Base class destructor.
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Object* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object* Object::Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_scalar_deleting_dtor(uint32_t flags)
{
    uintptr_t held = gcObject;
    if (held != 0)
    {
        if (held & 1)
        {
            gcObject = held - 1;
        }
        else
        {
            GcObject* object = reinterpret_cast<GcObject*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_scalar_deleting_dtor

// @f4 0x1424121d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_scalar_deleting_dtor {
struct SystemEx {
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

void Scaleform_GFx_AS3_Traits_dtor(SystemEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
SystemEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_scalar_deleting_dtor(SystemEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_SystemEx_scalar_deleting_dtor

// @f4 0x142412240
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_scalar_deleting_dtor

// @f4 0x142412280
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_scalar_deleting_dtor {
struct TextEventEx {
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

void Scaleform_GFx_AS3_Traits_dtor(TextEventEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
TextEventEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_scalar_deleting_dtor(TextEventEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextEventEx_scalar_deleting_dtor

// @f4 0x1424122f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextEventEx_scalar_deleting_dtor

// @f4 0x142412330
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_scalar_deleting_dtor

// @f4 0x142412370
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_scalar_deleting_dtor {
// Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_scalar_deleting_dtor: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (Scaleform_GFx_ASStringNode_ReleaseNode = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct TextEventEx {
    uint8_t gap_00[0x60];
    ASStringNode* Text;    // +0x60
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;          // Memory::GetGlobalHeap::heap
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(TextEventEx* object);

void* Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_scalar_deleting_dtor(TextEventEx* object, uint32_t flags)
{
    ASStringNode* node = object->Text;
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_scalar_deleting_dtor

// @f4 0x1424123c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_scalar_deleting_dtor {
struct TextFieldEx {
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

void Scaleform_GFx_AS3_Traits_dtor(TextFieldEx* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
TextFieldEx* Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_scalar_deleting_dtor(TextFieldEx* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_gfx_TextFieldEx_scalar_deleting_dtor

// @f4 0x142412430
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_scalar_deleting_dtor

// @f4 0x142412470  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_AS3Constructor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct GamePadAnalogEvent;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x1f];
    unsigned char mc0; // +0xc0
};

struct GamePadAnalogEvent
{
    void AS3Constructor(unsigned int argc, Object* argv);
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    double m68; // +0x68
    double m70; // +0x70
};

void* Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);
void* Scaleform_GFx_AS3_Value_Convert2UInt32(void*, void*, void*);
void* Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(void*, int, void*);

// src: PC_PDB_2019 0x142412470
void GamePadAnalogEvent::AS3Constructor(unsigned int argc, Object* argv)
{
    int v;
    int tmp2;
    Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(this, argc, argv);
    if ((unsigned int)argc >= 4)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32(&argv->m60, &tmp2, &v);
        this->m60 = v;
    }
    if ((unsigned int)argc >= 5)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32(&argv->m80, &tmp2, &v);
        this->m64 = v;
    }
    if ((unsigned int)argc >= 6)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->ma0, &tmp2, &v);
        this->m68 = (*(double*)&v);
    }
    if ((unsigned int)argc >= 7)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->mc0, &tmp2, &v);
        this->m70 = (*(double*)&v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_AS3Constructor

// @f4 0x142412550  Scaleform/gfx/GFx_TextField.h:369
namespace ns_Scaleform_GFx_TextField_AppendHtml {
struct TextField;

struct TextField
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x14];
	unsigned int ufc;
    void AppendHtml(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4);
};

unsigned __int64 Scaleform_Render_Text_DocView_AppendHtml_char(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void TextField::AppendHtml(unsigned __int64 putf8Str, unsigned __int64 utf8Len, unsigned __int64 condenseWhite, unsigned __int64 pimgInfoArr)
{
	unsigned __int64 r0 = Scaleform_Render_Text_DocView_AppendHtml_char(ue0, putf8Str, utf8Len, condenseWhite, pimgInfoArr);
	unsigned __int64 v0 = r0;
	ufc = ufc | 0x10000;
}
}   // namespace ns_Scaleform_GFx_TextField_AppendHtml

// @f4 0x142412580  Scaleform/gfx/GFx_TextField.h:381
namespace ns_Scaleform_GFx_TextField_ClearImageSubstitutor {
uint64_t Scaleform_ArrayDataBase_dtor_DocView(uint64_t);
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

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_TextField_ClearImageSubstitutor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    if (value2 == 0) {
        *reinterpret_cast<uint64_t*>(value1 + 0x30) = 0;
        return;
    }
    Scaleform_ArrayDataBase_dtor_DocView(value2);
    const uint64_t value4 = Scaleform_Memory_pGlobalHeap;
    reinterpret_cast<MemoryHeap*>(value4)->Free(value2);
    *reinterpret_cast<uint64_t*>(value1 + 0x30) = 0;
    return;
}
}   // namespace ns_Scaleform_GFx_TextField_ClearImageSubstitutor

// @f4 0x1424125d0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.cpp:52
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_Clone {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(uint64_t, uint64_t);

int64_t * Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_Clone(int64_t arg1,int64_t *arg2)
{
  uint64_t *value1;
  uint64_t *value2;
  int64_t value3;
  uint64_t value4;

  Scaleform_GFx_AS3_Instances_fl_events_Event_Clone((uint64_t)(arg1), (uint64_t)(arg2));
  value3 = *arg2;
  value1 = (uint64_t *)(arg1 + 0x68);
  value2 = (uint64_t *)(value3 + 0x68);
  if (value1 != value2) {
    value4 = *value1;
    if (value4 != 0) {
      *(uint32_t *)(value4 + 0x20) = *(int *)(value4 + 0x20) + 1U & 0x8fbfffff;
    }
    value4 = *value2;
    if (value4 != 0) {
      if (value4 & 1) {
        *value2 = value4 - 1;
      }
      else {
        if ((*(uint32_t *)(value4 + 0x20) & 0x3fffff) != 0) {
          *(uint32_t *)(value4 + 0x20) = *(uint32_t *)(value4 + 0x20) - 1;
          Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value4);
        }
      }
    }
    *value2 = *value1;
  }
  *(uint8_t *)(value3 + 0x60) = *(uint8_t *)(arg1 + 0x60);
  *(uint32_t *)(value3 + 100) = *(uint32_t *)(arg1 + 100);
  *(uint32_t *)(value3 + 0x70) = *(uint32_t *)(arg1 + 0x70);
  return arg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_Clone

// @f4 0x142412680  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:212
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_Clone {
uint64_t Scaleform_GFx_AS3_Instances_fl_events_Event_Clone();

uint64_t Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_Clone(uint64_t arg1, uint64_t arg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value3 + 0x64) = value2;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(value3 + 0x68) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(value3 + 0x70) = value7;
    return arg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_Clone

// @f4 0x1424126c0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.cpp:52
uint64_t Scaleform_GFx_AS3_Instances_fl_events_Event_Clone();

uint64_t Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_Clone(uint64_t arg1, uint64_t arg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value3 + 0x60) = value2;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    *reinterpret_cast<uint32_t*>(value3 + 0x64) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
    *reinterpret_cast<uint32_t*>(value3 + 0x68) = value7;
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6c);
    *reinterpret_cast<uint8_t*>(value3 + 0x6c) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>(arg1 + 0x70);
    *reinterpret_cast<uint8_t*>(value3 + 0x70) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    const uint8_t value13 = *reinterpret_cast<const uint8_t*>(arg1 + 0x71);
    *reinterpret_cast<uint8_t*>(value3 + 0x71) = static_cast<uint8_t>(static_cast<uint32_t>(value13));
    const uint8_t value15 = *reinterpret_cast<const uint8_t*>(arg1 + 0x72);
    *reinterpret_cast<uint8_t*>(value3 + 0x72) = static_cast<uint8_t>(static_cast<uint32_t>(value15));
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arg1 + 0x73);
    *reinterpret_cast<uint8_t*>(value3 + 0x73) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg1 + 0x74);
    *reinterpret_cast<uint32_t*>(value3 + 0x74) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
    *reinterpret_cast<uint32_t*>(value3 + 0x78) = value21;
    return arg2;
}

// @f4 0x142412740  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.cpp:54
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_Clone {
struct InteractiveObject
{
    char pad00[0x20];
    uint32_t refBits;       // 0x20: low 22 bits count
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(InteractiveObject* object);

struct MouseEventEx;
void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(MouseEventEx* self, MouseEventEx** out);

struct MouseEventEx
{
    char pad00[0x60];
    uint32_t Delta;                   // 0x60
    char pad64[4];
    InteractiveObject* RelatedObj;           // 0x68
    uint64_t LocalX;                   // 0x70
    uint64_t LocalY;                   // 0x78
    uint32_t ButtonsMask;                   // 0x80
    uint8_t AltKey;                     // 0x84
    uint8_t CtrlKey;                     // 0x85
    uint8_t ShiftKey;                     // 0x86
    char pad87;
    uint32_t mouseIdx;                   // 0x88

    MouseEventEx** Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_Clone(MouseEventEx** out);
};

MouseEventEx** MouseEventEx::Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_Clone(MouseEventEx** out)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(this, out);
    MouseEventEx* dst = *out;
    dst->AltKey = AltKey;
    dst->CtrlKey = CtrlKey;
    dst->ShiftKey = ShiftKey;
    dst->Delta = Delta;
    InteractiveObject** srcRef = &RelatedObj;
    InteractiveObject** dstRef = &dst->RelatedObj;
    if (srcRef != dstRef)
    {
        InteractiveObject* n = *srcRef;
        if (n)
        {
            n->refBits++;
            n->refBits &= 0x8fbfffff;
        }
        InteractiveObject* old = *dstRef;
        if (old)
        {
            if ((uintptr_t)old & 1)
                *dstRef = (InteractiveObject*)((uintptr_t)old - 1);
            else
            {
                uint32_t bits = old->refBits;
                if (bits & 0x3fffff)
                {
                    old->refBits = bits - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
                }
            }
        }
        *dstRef = *srcRef;
    }
    dst->LocalX = LocalX;
    dst->LocalY = LocalY;
    dst->ButtonsMask = ButtonsMask;
    dst->mouseIdx = mouseIdx;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_Clone

// @f4 0x142412830  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.cpp:53
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_Clone {
struct Shared {
    char pad[0x18];
    int refs;
};

struct Dst {
    char pad[0x60];
    Shared* shared;
    uint32_t a;
    uint32_t b;
};

struct Src {
    char pad[0x60];
    Shared* shared;
    uint32_t a;
    uint32_t b;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(Shared* s);
void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(Src* src, Dst** dst);

Dst** Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_Clone(Src* src, Dst** out)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(src, out);
    Dst* dst = *out;
    Shared* s = src->shared;
    ++s->refs;
    Shared* old = dst->shared;
    if (--old->refs == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    dst->shared = s;
    dst->a = src->a;
    dst->b = src->b;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_Clone

// @f4 0x1424128c0  Scaleform/kernel/sf_stringhash.h:261
namespace ns_Scaleform_StringHashLH_Get {
void* Scaleform_HashSetBase_GetAlt_ImageDesc(void* first, void* second, void* third, void* fourth);

void* Scaleform_StringHashLH_Get(void* first, void* key, void* third, void* fourth)
{
    void* result = Scaleform_HashSetBase_GetAlt_ImageDesc(first, key, third, fourth);
    if (result != 0)
        return (char*)result + 8;
    return 0;
}
}   // namespace ns_Scaleform_StringHashLH_Get

// @f4 0x1424129f0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.cpp:47
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_GetEventClass {
struct FocusEventEx;
struct Traits;
struct Type2_80;

struct FocusEventEx
{
	char pad00[0x28];
	Traits* pTraits;
};

struct Traits
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x340];
	unsigned __int64 u340;
};

unsigned __int64 Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_GetEventClass(FocusEventEx* apThis)
{

	return apThis->pTraits->p80->u340;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_GetEventClass

// @f4 0x142412a10  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:203
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_GetEventClass {
struct GamePadAnalogEvent;
struct Traits;
struct Type2_80;

struct GamePadAnalogEvent
{
	char pad00[0x28];
	Traits* pTraits;
};

struct Traits
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x330];
	unsigned __int64 u330;
};

unsigned __int64 Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_GetEventClass(GamePadAnalogEvent* apThis)
{

	return apThis->pTraits->p80->u330;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_GetEventClass

// @f4 0x142412a30  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.cpp:47
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_GetEventClass {
struct KeyboardEventEx;
struct Type1_28;
struct Type2_80;

struct KeyboardEventEx
{
	char pad00[0x28];
	Type1_28* pTraits;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x328];
	unsigned __int64 u328;
};

unsigned __int64 Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_GetEventClass(KeyboardEventEx* apThis)
{

	return apThis->pTraits->p80->u328;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_GetEventClass

// @f4 0x142412a50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.cpp:49
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_GetEventClass {
struct Inner
{
    char pad[0x318];
    void* value;
};

struct Traits
{
    char pad[0x80];
    Inner* inner;
};

class MouseEventEx
{
public:
    void* Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_GetEventClass() const;

    char pad[0x28];
    Traits* middle;
};

void* MouseEventEx::Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_GetEventClass() const
{
    return middle->inner->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_GetEventClass

// @f4 0x142412a70  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.cpp:48
void *Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_GetEventClass(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *first = *reinterpret_cast<void *const *>(bytes + 0x28);
  void *second =
      *reinterpret_cast<void *const *>(static_cast<const char *>(first) + 0x80);
  return *reinterpret_cast<void *const *>(static_cast<const char *>(second) +
                                          0x350);
}

// @f4 0x142412a90  Scaleform/gfx/GFx_PlayerImpl.h:1134
uint32_t Scaleform_GFx_MovieImpl_GetFocusGroupCount(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x2f50);
}

// @f4 0x142412aa0  Scaleform/gfx/ime/GFx_IMEManager.h:124
namespace ns_Scaleform_GFx_IMECandidateListStyle_GetFontSize {
// src: PC_PDB_2019 0x142412aa0

namespace Scaleform
{

namespace GFx
{

class IMECandidateListStyle
{
public:
    unsigned long TextColor;
    unsigned long BackgroundColor;
    unsigned long IndexBackgroundColor;
    unsigned long SelectedTextColor;
    unsigned long SelectedBackgroundColor;
    unsigned long SelectedIndexBackgroundColor;
    unsigned long ReadingWindowTextColor;
    unsigned long ReadingWindowBackgroundColor;
    unsigned int FontSize;
    unsigned int ReadingWindowFontSize;
    unsigned short Flags;

    unsigned int GetFontSize() const;
};

}

}

unsigned int Scaleform::GFx::IMECandidateListStyle::GetFontSize() const
{
    unsigned char b = Flags >> 6;
    if (b & 1)
        return FontSize;
    return 0;
}
}   // namespace ns_Scaleform_GFx_IMECandidateListStyle_GetFontSize

// @f4 0x142412ac0  Scaleform/gfx/as3/as3_movieroot.h:1140
namespace ns_Scaleform_GFx_AS3_ASVM_GetHeap {
struct ASVM;
struct MovieRoot;
struct MovieImpl;

struct ASVM
{
	char pad00[0x2d0];
	MovieRoot* pMovieRoot;
    unsigned __int64 GetHeap();
};

struct MovieRoot
{
	char pad00[0x10];
	MovieImpl* p10;
};

struct MovieImpl
{
	char pad00[0x40];
	unsigned __int64 u40;
};

unsigned __int64 ASVM::GetHeap()
{

	return pMovieRoot->p10->u40;
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_GetHeap

// @f4 0x142412ad0  Scaleform/gfx/GFx_TextField.h:432
namespace ns_Scaleform_GFx_TextField_GetImageDescAssoc {
struct TextField {
    char m_pad_0x0[0x120];
    void* m_value;
    void* GetImageDescAssoc();
};

void* TextField::GetImageDescAssoc() { return m_value; }
}   // namespace ns_Scaleform_GFx_TextField_GetImageDescAssoc

// @f4 0x142412ae0  Scaleform/gfx/text/Text_EditorKit.h:320
namespace ns_Scaleform_GFx_Text_EditorKit_GetInactiveSelectionBackgroundColor {
struct EditorKit {
    char m_pad[0x98];
    int InactiveSelectionBkColor;
    int GetInactiveSelectionBackgroundColor();
};

int EditorKit::GetInactiveSelectionBackgroundColor() { return InactiveSelectionBkColor; }
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetInactiveSelectionBackgroundColor

// @f4 0x142412af0  Scaleform/gfx/text/Text_EditorKit.h:319
namespace ns_Scaleform_GFx_Text_EditorKit_GetInactiveSelectionTextColor {
struct EditorKit {
    char m_pad[0x9c];
    int InactiveSelectionTextColor;
    int GetInactiveSelectionTextColor();
};

int EditorKit::GetInactiveSelectionTextColor() { return InactiveSelectionTextColor; }
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetInactiveSelectionTextColor

// @f4 0x142412b00  Scaleform/gfx/ime/GFx_IMEManager.h:104
namespace ns_Scaleform_GFx_IMECandidateListStyle_GetIndexBackgroundColor {
namespace Scaleform
{

// Empty override-hook base: it holds no data, so the derived class keeps
// its first member at offset zero.
template <int>
class NewOverrideBase
{
};

namespace GFx
{

// Style attributes of an IME candidate list window: the color of each
// state, the font sizes, and a small bitmap of per-window options.
class IMECandidateListStyle : public NewOverrideBase<327>
{
private:
    unsigned long TextColor;
    unsigned long BackgroundColor;
    unsigned long IndexBackgroundColor;
    unsigned long SelectedTextColor;
    unsigned long SelectedBackgroundColor;
    unsigned long SelectedIndexBackgroundColor;
    unsigned long ReadingWindowTextColor;
    unsigned long ReadingWindowBackgroundColor;
    unsigned int FontSize;
    unsigned int ReadingWindowFontSize;
    unsigned short Flags;

public:
    unsigned long GetIndexBackgroundColor() const;
};

} // namespace GFx

} // namespace Scaleform

// src: PC_PDB_2019 0x142412b00
unsigned long Scaleform::GFx::IMECandidateListStyle::GetIndexBackgroundColor() const
{
    // The window option bits live in the low byte of Flags; bit 2 selects
    // whether the index column uses its own background color.
    if ((unsigned char)((Flags >> 2) & 1))
        return IndexBackgroundColor;
    return 0;
}
}   // namespace ns_Scaleform_GFx_IMECandidateListStyle_GetIndexBackgroundColor

// @f4 0x142412b20  Scaleform/gfx/as3/as3_movieroot.h:1149
namespace ns_Scaleform_GFx_AS3_ASVM_GetLog {
struct ASVM;
struct Local8;
struct Type2_2d0;
struct Type3_10;
struct Result0;

struct ASVM
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
    unsigned __int64 GetLog();
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type2_2d0
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Member10_Type3_10
{
	char data[0x8];
};

struct Type3_10
{
	char pad00[0x10];
	Member10_Type3_10 k10;
};

struct Result0
{
	unsigned __int64 u0;
};

Result0* Scaleform_GFx_StateBag_GetLog(void*, void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);

unsigned __int64 ASVM::GetLog()
{
	Local8 kLocal8;
	Result0* log = Scaleform_GFx_StateBag_GetLog(&p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	unsigned __int64 v1 = log->u0;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	return v1;
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_GetLog

// @f4 0x142412f50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.h:114
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_MakeInstance {
struct Obj {
    void* vtable;
    uint8_t unknown8[0x68];
    uint32_t f70;
};
extern void* Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_vftable;
void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(Obj* obj, void* arg);
// Allocates and initializes an object, storing it through out (null on failure).
Obj** Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_MakeInstance(Obj** out, void* t)
{
    Obj* obj = (Obj*)Scaleform_GFx_AS3_Traits_Alloc(t);
    if (obj) {
        Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(obj, t);
        obj->f70 = 0;
        obj->vtable = &Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_vftable;
        *out = obj;
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_MakeInstance

// @f4 0x142412fd0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.h:201
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_MakeInstance {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_vftable[];

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(CreatedObject* object, void* source);

ObjectOutput* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_MakeInstance(ObjectOutput* output, void* t)
{
    CreatedObject* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(object, t);
        output->object = object;
        object->unknown000 = Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_vftable;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_MakeInstance

// @f4 0x142413040  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.h:131
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    char pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_MakeInstance(Object2* __restrict apArg1, void* t)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m40 = -1;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_vftable;
        result->m48 = -1;
        result->m50 = -1;
        result->m58 = -1;
        result->m60 = -1;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_MakeInstance

// @f4 0x1424130e0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.h:116
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_MakeInstance {
// Stand-in layouts: named fields at the offsets the engine object uses.
struct N {
    void* vtable;   // 0x00
    void* n08;
    void* n10;
    void* n18;
    void* n20;
    void* n28;      // 0x28
    void* n30;
    void* n38;
    void* n40;
    void* n48;
    void* n50;
    void* n58;
    void* n60;      // 0x60
};

struct T {
    void* t00; void* t08; void* t10; void* t18; void* t20;
    void* t28; void* t30; void* t38; void* t40; void* t48;
    void* t50; void* t58; void* t60; void* t68; void* t70;
    void* t78;
    void* t80;      // 0x80
};

struct A {
    void* a00;
    void* a08;
    void* a10;      // 0x10
};

struct B {
    void* b000; void* b008; void* b010; void* b018; void* b020;
    void* b028; void* b030; void* b038; void* b040; void* b048;
    void* b050; void* b058; void* b060; void* b068; void* b070;
    void* b078; void* b080; void* b088; void* b090; void* b098;
    void* b0a0; void* b0a8; void* b0b0; void* b0b8; void* b0c0;
    void* b0c8; void* b0d0; void* b0d8; void* b0e0; void* b0e8;
    void* b0f0; void* b0f8; void* b100; void* b108; void* b110;
    void* b118; void* b120; void* b128; void* b130; void* b138;
    void* b140; void* b148; void* b150; void* b158; void* b160;
    void* b168; void* b170; void* b178; void* b180; void* b188;
    void* b190; void* b198; void* b1a0; void* b1a8; void* b1b0;
    void* b1b8; void* b1c0; void* b1c8; void* b1d0; void* b1d8;
    void* b1e0; void* b1e8; void* b1f0; void* b1f8;
    void* b200;
    void* b208;      // 0x208
};

struct C {
    uint32_t c00; uint32_t c04; uint32_t c08; uint32_t c0c;
    uint32_t c10; uint32_t c14;
    uint32_t c18;    // 0x18
};

extern "C" char Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_vftable;
extern "C" N* Scaleform_GFx_AS3_Traits_Alloc(void* input);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(N* object, void* input);

// Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_MakeInstance: 139 bytes.
N** Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_MakeInstance(N** __restrict out, void* __restrict t)
{
    N* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object) {
        Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(object, t);

        T* holder = (T*)object->n28;
        object->vtable = &Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_vftable;
        A* a = (A*)holder->t80;
        *out = object;
        B* b = (B*)a->a10;
        void* raw = b->b208;
        void* slot = (char*)raw + 0x40;
        object->n60 = slot;
        ++((C*)slot)->c18;
    } else {
        *out = 0;
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_MakeInstance

// @f4 0x142413170  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.h:114
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(uint64_t, uint64_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_vftable[];

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(callResult1, arg2);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x78) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_vftable);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}

// @f4 0x1424131f0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.h:114
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_vftable[];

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
    volatile int RefCount;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;

    ASStringNodeHolder& operator=(ASStringNode* node)
    {
        pNode = node;
        ASStringNode* n = pNode;
        ++n->RefCount;
        return *this;
    }
};

class ASStringManager
{
public:
    char mgrState[0x40];
    ASStringNode Builtin;
};

namespace AS3
{
class MovieRoot
{
public:
    char rootState[0x208];
    ASStringManager* pStringMgr;
};

class VM
{
public:
    char vmState[0x10];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_gfx { class MouseCursorEvent; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl_events
{
class Event : public Traits {};
}
namespace fl_gfx
{
class MouseCursorEvent : public fl_events::Event
{
public:
    static Pickable<Instances::fl_gfx::MouseCursorEvent> MakeInstance(MouseCursorEvent& t);
};
}
}

namespace Instances
{
namespace fl_events
{
class Event
{
protected:
    __declspec(nothrow) Event(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char eventState[0x20];
    AS3::Traits* pTraits;
    char eventTail[0x2c];
    unsigned char field5c;
    char field5dPad[3];
};
}

namespace fl_gfx
{
class MouseCursorEvent : public fl_events::Event
{
public:
    __forceinline __declspec(nothrow) explicit MouseCursorEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_vftable;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        field60 = &mgr->Builtin;
        field5c &= 0xfe;
        field5c |= 2;
        field68 = 0;
    }

private:
    ASStringNodeHolder field60;
    int field68;
};
}
}

namespace InstanceTraits
{
namespace fl_gfx
{
// src: PC_PDB_2019 0x1424131f0
Pickable<Instances::fl_gfx::MouseCursorEvent> MouseCursorEvent::MakeInstance(MouseCursorEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_gfx::MouseCursorEvent>(
        storage ? new (storage) Instances::fl_gfx::MouseCursorEvent(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_MakeInstance

// @f4 0x142413310  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.h:116
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_MakeInstance {
// src: PC_PDB_2019 0x142413310 (declaration types; members are read and written at byte offsets)

extern const void* const Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void*, uint8_t*) throw();

struct Base {
    const void* vt;
    uint8_t pad08[0x60];
    Base(uint8_t* t) { Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(this, t); }
};
struct Obj : Base {
    uint32_t m68;
    uint32_t m6c;
    Obj(uint8_t* t) : Base(t) {
        vt = Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_vftable;
        m68 = 0;
        m6c = 0;
    }
};

struct Pickable {
    Obj* pV;
    explicit Pickable(Obj* p) : pV(p) {}
};

Pickable Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_MakeInstance(uint8_t* t)
{
    return Pickable(new (Scaleform_GFx_AS3_Traits_Alloc(t)) Obj(t));
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_MakeInstance

// @f4 0x142413380  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focuseventex.cpp:81
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_MakeObject {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x68];
	unsigned int u70;
};

extern char Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_Value_Pick_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_MakeObject(void*, unsigned __int64 result, unsigned __int64 t)
{
	Result0* alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
	Result0* v0;
	if (alloc)
	{
	Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(alloc, t);
	alloc->u70 = 0;
	alloc->p0 = Scaleform_GFx_AS3_Instances_fl_gfx_FocusEventEx_vftable;
	v0 = alloc;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Object(result, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_FocusEventEx_MakeObject

// @f4 0x1424133e0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:263
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_GamePadAnalogEvent_MakeObject

// @f4 0x142413440  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imecandidateliststyle.cpp:83
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_MakeObject {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
};

extern char Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_Value_Pick_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_MakeObject(void*, unsigned __int64 result, unsigned __int64 t)
{
	Result0* alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
	Result0* v0;
	if (alloc)
	{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(alloc, t);
	alloc->u40 = 0xffffffffffffffff;
	alloc->p0 = Scaleform_GFx_AS3_Instances_fl_gfx_IMECandidateListStyle_vftable;
	alloc->u48 = 0xffffffffffffffff;
	alloc->u50 = 0xffffffffffffffff;
	alloc->u58 = 0xffffffffffffffff;
	alloc->u60 = 0xffffffffffffffff;
	v0 = alloc;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Object(result, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMECandidateListStyle_MakeObject

// @f4 0x1424134c0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.cpp:65
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_MakeObject {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* t);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(void* obj, void* t);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Object(void* result, void* obj);

extern const uint8_t Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_vftable[];

// src: PC_PDB_2019 0x1424134c0
void Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_MakeObject(void* self, void* result, void* t)
{
    void* rdi = t;
    void* rsi = result;
    void* storage = Scaleform_GFx_AS3_Traits_Alloc(t);
    void* rbx = storage;
    if (storage) {
        Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(storage, rdi);
        *(const void**)storage = Scaleform_GFx_AS3_Instances_fl_gfx_IMEEventEx_vftable;
        void* rax = *(void**)((uint8_t*)storage + 0x28);
        void* rcx = *(void**)((uint8_t*)rax + 0x80);
        rax = *(void**)((uint8_t*)rcx + 0x10);
        rcx = *(void**)((uint8_t*)rax + 0x208);
        rcx = (uint8_t*)rcx + 0x40;
        *(void**)((uint8_t*)storage + 0x60) = rcx;
        ++*(uint32_t*)((uint8_t*)rcx + 0x18);
    } else {
        rbx = nullptr;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(rsi, rbx);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_IMEEventEx_MakeObject

// @f4 0x142413540  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_keyboardeventex.cpp:80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_MakeObject {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x70];
	unsigned int u78;
};

extern char Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_Value_Pick_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_MakeObject(void*, unsigned __int64 result, unsigned __int64 t)
{
	Result0* alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
	Result0* v0;
	if (alloc)
	{
	Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(alloc, t);
	alloc->u78 = 0;
	alloc->p0 = Scaleform_GFx_AS3_Instances_fl_gfx_KeyboardEventEx_vftable;
	v0 = alloc;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Object(result, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_KeyboardEventEx_MakeObject

// @f4 0x1424135a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.cpp:69
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_MakeObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x2c];
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    void* m60; // +0x60
    int m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value6;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_vftable;
        unsigned char* hoist0 = &result->m28->m80->m10->m208->m40;
        result->m60 = hoist0;
        Object6* sub = (Object6*)hoist0;
        ++sub->m18;
        result->m5c &= -2;
        result->m5c |= 2;
        result->m68 = 0;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value6);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseCursorEvent_MakeObject

// @f4 0x142413630  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.cpp:90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_MakeObject {
// src: PC_PDB_2019 0x142413630 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Object(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_MakeObject(uint8_t* self, uint8_t* result, uint8_t* t)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* alloc;
    alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(alloc, t);
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_vftable;
        *(uint32_t*)((uint8_t*)(alloc + 0x88) + 4) = (uint32_t)0x0; *(uint32_t*)(alloc + 0x88) = (uint32_t)0x0;
        *(uint32_t*)(alloc + 0x90) = 0;
        v0 = 0;
        v1 = alloc;
    } else {
        v0 = 0;
        v1 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_MakeObject

// @f4 0x1424136a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_texteventex.cpp:82
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_MakeObject {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x60];
	unsigned __int64 u68;
};

extern char Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_Value_Pick_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_MakeObject(void*, unsigned __int64 result, unsigned __int64 t)
{
	Result0* alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
	Result0* v0;
	if (alloc)
	{
	Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(alloc, t);
	alloc->u68 = 0;
	alloc->p0 = Scaleform_GFx_AS3_Instances_fl_gfx_TextEventEx_vftable;
	v0 = alloc;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Object(result, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_TextEventEx_MakeObject

// @f4 0x142413730  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:185
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_SendLangBarMessage {
namespace Scaleform {
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Scaleform_RefCountImpl_Release();       // RefCountVImpl::Release
    int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr(C* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    operator C*() const { return pObject; }
    C* pObject;
};
}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class ASString;

class Item : public RefCountVImpl {
public:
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void SendMessage(void* target, const void* command, const void* message);   // slot 20
};

class Provider {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual Item* GetItem(unsigned int id);   // slot 3
};

struct Holder {
    char pad00[0x10];
    Provider provider;        // 0x10
};

struct Registry {
    char pad00[0x10];
    Holder* pHolder;          // 0x10
};

struct Owner {
    char pad00[0x2d0];
    Registry* pRegistry;      // 0x2d0
};

struct VM {
    char pad00[0x80];
    Owner* pOwner;            // 0x80
};

class Class {
public:
    char pad00[0x28];
    VM* pVM;                  // 0x28
};

namespace Instances { namespace fl_display {
class Sprite {
public:
    char pad00[0x60];
    void* pTarget;            // 0x60
};
}}

namespace Classes { namespace fl_gfx {

class IMEEx : public Class {
public:
    void SendLangBarMessage(const Value& result, Instances::fl_display::Sprite* mc, const ASString& command, const ASString& message);
};

// src: PC_PDB_2019 0x142413730
void IMEEx::SendLangBarMessage(const Value& result, Instances::fl_display::Sprite* mc, const ASString& command, const ASString& message)
{
    Holder* holder = pVM->pOwner->pRegistry->pHolder;
    if (!holder)
        return;
    Item* item = Ptr<Item>(holder->provider.GetItem(0x1b));
    if (item)
        item->SendMessage(mc->pTarget, &command, &message);
}

}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_SendLangBarMessage

// @f4 0x1424139d0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:57
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_actionVerboseGet {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Flag_VerboseAction = 0x04 };
    bool IsVerboseAction() const { return (flags & Flag_VerboseAction) != 0; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void actionVerboseGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "actionVerbose" (property getter of the ActionScript class SystemEx)
void SystemEx::actionVerboseGet(bool& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->IsVerboseAction();
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_actionVerboseGet

// @f4 0x142413a00  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:46
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_actionVerboseSet {
struct E
{
    uint8_t unknown000[0xc];
    uint8_t unknown00c;
};

struct MovieImpl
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
    virtual void unknown220(uint8_t value);
};

struct C
{
    uint8_t unknown000[0x10];
    MovieImpl* unknown010;
};

struct B
{
    uint8_t unknown000[0x20];
    E* unknown020;
    uint8_t unknown028[0x2a8];
    C* unknown2d0;
};

struct A
{
    uint8_t unknown000[0x80];
    B* unknown080;
};

struct SystemEx
{
    uint8_t unknown000[0x28];
    A* unknown028;
    void actionVerboseSet(uint32_t index, bool value);
};

void SystemEx::actionVerboseSet(uint32_t result, bool verbose)
{
    unknown028->unknown080->unknown2d0->unknown010->unknown220(verbose);
    unknown028->unknown080->unknown020->unknown00c = verbose;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_actionVerboseSet

// @f4 0x142413a60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:52
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_alwaysEnableArrowKeysGet {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_AlwaysEnableArrowKeys = 24, Mask_AlwaysEnableArrowKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetAlwaysEnableArrowKeys() const
    {
        unsigned state = (flags >> Shift_AlwaysEnableArrowKeys) & Mask_AlwaysEnableArrowKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetAlwaysEnableArrowKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_AlwaysEnableArrowKeys) << Shift_AlwaysEnableArrowKeys)) | ((state & Mask_AlwaysEnableArrowKeys) << Shift_AlwaysEnableArrowKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void alwaysEnableArrowKeysGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "alwaysEnableArrowKeys" (property getter of the ActionScript class FocusManager)
void FocusManager::alwaysEnableArrowKeysGet(bool& result)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        const MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (movie->GetAlwaysEnableArrowKeys() != 0)
            result = movie->GetAlwaysEnableArrowKeys() == 1;
        else
            result = false;
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_alwaysEnableArrowKeysGet

// @f4 0x142413ac0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:41
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_alwaysEnableArrowKeysSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct FocusManager;
struct Traits;
struct Object3;
struct Object4;
struct Object5;

struct FocusManager
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
    void alwaysEnableArrowKeysSet(void* apArg2, bool apArg3);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void FocusManager::alwaysEnableArrowKeysSet(void* result, bool enable)
{
    if (m28->m80->m3c0 != 0)
    {
        Object5* value = m28->m80->m2d0->m10;
        m28->m80->m2d0->m10->m2f80 &= -0x3000001;
        value->m2f80 |= (enable & 3) * 0x1000000;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_alwaysEnableArrowKeysSet

// @f4 0x142413b00  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:55
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_appendHtml {
struct TextFieldEx;
struct Object2;
struct Object3;
struct Object4;
struct TextField;
struct MemoryHeap;
struct ASString;
struct ASStringNode;
struct Object9;

struct TextFieldEx
{
    uint8_t pad0[0x28];
    Object2* m28;
    void appendHtml(void* apArg2, TextField* apArg3, ASString* apArg4);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct TextField
{
    uint8_t pad0[0x60];
    Object9* m60;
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
    virtual void* Free(void*);
    virtual void vf13();
    virtual void vf14();
    virtual void* GetAllocHeap(void*);
};

struct ASString
{
    ASStringNode* m0;
};

struct ASStringNode
{
    void* m0;
};

struct Object9
{
    uint8_t pad0[0xe0];
    void* me0;
    uint8_t pade8[0x14];
    int mfc;
};

struct StackObj30
{
    void* m0;
    Object3* m8;
    void* m10;
    void* m18;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void* Scaleform_GFx_AS3_VM_ThrowArgumentError(void*, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
extern "C" void Scaleform_Render_Text_DocView_AppendHtml_char(void*, void*, __int64, int, void*);
extern "C" void Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(void*, unsigned __int64);
extern "C" unsigned char Scaleform_GFx_TextField_HasStyleSheet(void*);
extern "C" void Scaleform_GFx_TextField_ProcessImageTags(void*, void*);
extern "C" void Scaleform_GFx_TextField_SetDirtyFlag(void*);

void TextFieldEx::appendHtml(void* apArg2, TextField* textField, ASString* newHtml)
{
    StackObj30 imageInfoArray;
    if (textField == 0)
    {
        void* value = m28->m80;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&imageInfoArray, 0x5e3, m28->m80);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(value, result);
        Object3* node = imageInfoArray.m8;
        if (--node->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (m28->m80->m3c0 != 0)
    {
        Object9* value5 = textField->m60;
        unsigned char result4 = Scaleform_GFx_TextField_HasStyleSheet(value5);
        if (result4 == 0)
        {
            void* result5 = Scaleform_Memory_pGlobalHeap->GetAllocHeap(value5);
            ASStringNode* value8 = newHtml->m0;
            void* zero = 0;
            imageInfoArray.m0 = zero;
            imageInfoArray.m18 = result5;
            imageInfoArray.m8 = (Object3 *)(zero);
            imageInfoArray.m10 = zero;
            Scaleform_Render_Text_DocView_AppendHtml_char(value5->me0, value8->m0, -1, 0, &imageInfoArray);
            value5->mfc |= 0x10000;
            if (imageInfoArray.m8 > 0)
            {
                Scaleform_GFx_TextField_ProcessImageTags(value5, &imageInfoArray);
            }
            Scaleform_GFx_TextField_SetDirtyFlag(value5);
            Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(imageInfoArray.m0, (unsigned __int64)(imageInfoArray.m8));
            Scaleform_Memory_pGlobalHeap->Free(imageInfoArray.m0);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_appendHtml

// @f4 0x142413c20  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:168
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_clone_AS3_Obj_Gfx_All {
class GamePadAnalogEvent {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Clone(uint64_t) = 0;
};
uint64_t Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_clone_AS3_Obj_Gfx_All(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = 0;
    const uint64_t callResult1 = reinterpret_cast<GamePadAnalogEvent*>(arg1)->Clone(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1);
    Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(arg2, value4);
    const uint64_t value6 = outputValue1;
    if (value6 == 0) {
        return arg2;
    }
    if ((static_cast<uint8_t>(value6) & 1) != 0) {
        return arg2;
    }
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6 + 0x20);
    if ((value7 & 0x3fffff) == 0) {
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(value6 + 0x20) = (value7 - 1);
    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value6);
    return arg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_clone_AS3_Obj_Gfx_All

// @f4 0x142413c80  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:133
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_clone_SPtr {
class GamePadAnalogEvent {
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
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Clone(uint64_t) = 0;
};
uint64_t Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_clone_SPtr(uint64_t self, uint64_t result)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<GamePadAnalogEvent*>(self)->Clone(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1);
    const uint64_t callResult2 = Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(result, value3);
    const uint64_t value5 = outputValue1;
    if (value5 == 0) {
        return callResult2;
    }
    if ((static_cast<uint8_t>(value5) & 1) != 0) {
        return callResult2;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x20);
    if ((value6 & 0x3fffff) == 0) {
        return static_cast<uint64_t>(value6);
    }
    *reinterpret_cast<uint32_t*>(value5 + 0x20) = (value6 - 1);
    const uint64_t callResult3 = Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value5);
    return callResult3;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_clone_SPtr

// @f4 0x142413cd0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:65
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeGet {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeGet(unsigned long& result);
};

void Vector_uint::Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeGet

// @f4 0x142413ce0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:73
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeSet {
struct Record
{
    unsigned char unknown[0x60];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeSet(Record* self, void*, unsigned long value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeSet

// @f4 0x142413cf0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:82
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_controllerIdxGet {
struct GamePadAnalogEvent
{
    unsigned char unknown[0x64];
    unsigned ControllerIdx;
    void controllerIdxGet(unsigned* result) const;
};

void GamePadAnalogEvent::controllerIdxGet(unsigned* result) const
{
    *result = ControllerIdx;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_controllerIdxGet

// @f4 0x142413d00  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:90
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_controllerIdxSet {
struct Record
{
    unsigned char unknown[0x64];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_controllerIdxSet(Record* self, void*, unsigned long value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_controllerIdxSet

// @f4 0x142413d10  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:110
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_describeType {
// A reference-counted object whose count sits at +0x18.  src: reasoned name
struct RefObject {
    char pad00[0x18];
    uint32_t refCount;  // +0x18
};

// The table the object is looked up in.  src: reasoned name
struct Traits {
    char pad00[0x80];
    void* head;         // +0x80
};

// The owner of the table.  src: reasoned name
struct SystemEx {
    char pad00[0x28];
    Traits* table;  // +0x28
    void describeType(RefObject** dest);
};

RefObject** Scaleform_GFx_AS3_VM_describeTypeEx(void* table, RefObject** out);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject* object);

// Drops one reference and frees the object on the last one.  src: reasoned name
static inline void Release(RefObject* object)
{
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

// Points the destination at the first object of the owner's table.  src: reasoned name
void SystemEx::describeType(RefObject** result)
{
    RefObject* temp;
    void* head = table->head;
    RefObject** slot = Scaleform_GFx_AS3_VM_describeTypeEx(head, &temp);
    RefObject* value = *slot;
    ++value->refCount;

    Release(*result);
    *result = value;
    Release(temp);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_describeType

// @f4 0x142413d70  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:40
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_disableBatching {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void DisableBatching(bool disable);
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void disableBatching(const Value& result, Instances::fl_display::DisplayObject* object, bool disable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "disableBatching" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::disableBatching(const Value& result, Instances::fl_display::DisplayObject* o, bool b)
{
    if (o)
        o->pDispObj->DisableBatching(b);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_disableBatching

// @f4 0x142413d90  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:77
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_disableFocusKeysGet {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_DisableFocusKeys = 30, Mask_DisableFocusKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetDisableFocusKeys() const
    {
        unsigned state = (flags >> Shift_DisableFocusKeys) & Mask_DisableFocusKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetDisableFocusKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_DisableFocusKeys) << Shift_DisableFocusKeys)) | ((state & Mask_DisableFocusKeys) << Shift_DisableFocusKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void disableFocusKeysGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "disableFocusKeys" (property getter of the ActionScript class FocusManager)
void FocusManager::disableFocusKeysGet(bool& result)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        const MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (movie->GetDisableFocusKeys() != 0)
            result = movie->GetDisableFocusKeys() == 1;
        else
            result = false;
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_disableFocusKeysGet

// @f4 0x142413df0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:66
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_disableFocusKeysSet {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    enum { Shift_DisableFocusKeys = 30, Mask_DisableFocusKeys = 3 };   // two bits: 0 not set, 1 on, 3 stands for -1
    int GetDisableFocusKeys() const
    {
        unsigned state = (flags >> Shift_DisableFocusKeys) & Mask_DisableFocusKeys;
        return state == 3 ? -1 : static_cast<int>(state);
    }
    void SetDisableFocusKeys(int state)
    {
        flags = (flags & ~(static_cast<unsigned>(Mask_DisableFocusKeys) << Shift_DisableFocusKeys)) | ((state & Mask_DisableFocusKeys) << Shift_DisableFocusKeys);
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t flags;   // +0x2F80
};

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void disableFocusKeysSet(const Value& result, bool enable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "disableFocusKeys" (property setter of the ActionScript class FocusManager)
void FocusManager::disableFocusKeysSet(const Value& result, bool disable)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        vm.GetMovieRoot().GetMovieImpl()->SetDisableFocusKeys(disable);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_disableFocusKeysSet

// @f4 0x142413e30  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:56
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_enabledGet {
namespace Scaleform { namespace GFx {

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "enabled" (property getter of the ActionScript class Extensions)
void Extensions::enabledGet(bool& result)
{
    result = traits->GetVM().extensionsEnabled;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_enabledGet

// @f4 0x142413e50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:46
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_enabledSet {
namespace Scaleform { namespace GFx {

namespace AS3 {

class Value;
class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void enabledSet(const Value& result, bool enable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "enabled" (property setter of the ActionScript class Extensions)
void Extensions::enabledSet(const Value& result, bool value)
{
    traits->GetVM().extensionsEnabled = value;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_enabledSet

// @f4 0x142414570  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:415
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getBidirectionalTextEnabled {
struct StringNode;
void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode* node) throw();

// A reference-counted string node of the script VM.
struct StringNode {
    void Release()
    {
        if (--refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct VM;

// A script error: its id and message.  src: reasoned name (built from an error id and the VM, then thrown)
struct Error {
    ~Error() { message->Release(); }

    int32_t id;
    StringNode* message;
};

Error* Scaleform_GFx_AS3_VM_Error_ctor(Error* error, int32_t id, VM* vm) throw();
void Scaleform_GFx_AS3_VM_ThrowArgumentError(VM* vm, const Error& error) throw();

struct Traits {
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
    VM* vm;
};

struct RenderState {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flags;
};

struct DisplayData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RenderState* state;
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
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint16_t unk148;
    uint8_t flags;
};

struct DisplayNode {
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
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    DisplayData* data;
};

struct TextField {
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
    DisplayNode* node;
};

struct TextFieldEx {
    void Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getBidirectionalTextEnabled(bool& result, TextField* instance);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* traits;
};

// Script method: reports whether the given display object has both of its state bits set; a null argument throws
// error 1507 (null argument).
void TextFieldEx::Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getBidirectionalTextEnabled(bool& result, TextField* textField)
{
    if (!textField) {
        VM* vm = traits->vm;
        Error error;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, *Scaleform_GFx_AS3_VM_Error_ctor(&error, 1507, vm));
        return;
    }

    DisplayData* data = textField->node->data;
    result = (data->flags & 4) && data->state && (data->state->flags & 0x10);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getBidirectionalTextEnabled

// @f4 0x142414600  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:82
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getCodeFileName {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    void GetCodeFileName(ASString& fileName) const;
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void getCodeFileName(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getCodeFileName" (method of the ActionScript class SystemEx)
void SystemEx::getCodeFileName(ASString& result)
{
    traits->GetVM().GetCodeFileName(result);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getCodeFileName

// @f4 0x142414830  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:386
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getControllerFocusGroup {
struct FocusManager;
struct Traits;
struct Type2_80;
struct Type3_2d0;
class MovieImpl;
struct Arg1;

struct FocusManager
{
	char pad00[0x28];
	Traits* pTraits;
    void getControllerFocusGroup(Arg1* apArg1, unsigned long auiArg2);
};

struct Traits
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	MovieImpl* p10;
};

class MovieImpl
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
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual unsigned int V57(unsigned int);
};

struct Arg1
{
	unsigned int u0;
};

void FocusManager::getControllerFocusGroup(Arg1* result, unsigned long controllerIdx)
{
	Type2_80* p802 = pTraits->p80;
	if (p802->u3c0)
	{
	unsigned int r0 = p802->p2d0->p10->V57((unsigned int)controllerIdx);
	unsigned __int64 v1 = r0;
	result->u0 = (unsigned int)v1;
	return;
	}
	result->u0 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getControllerFocusGroup

// @f4 0x142414880  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:401
uint64_t Scaleform_GFx_MovieImpl_GetControllerMaskByFocusGroup(uint64_t, uint32_t);

uint64_t Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getControllerMaskByFocusGroup(uint64_t self, uint64_t result, uint64_t focusGroupIdx)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x3c0);
    if (!(value3 == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
        const uint64_t callResult1 = Scaleform_GFx_MovieImpl_GetControllerMaskByFocusGroup(value5, static_cast<uint32_t>(focusGroupIdx));
        *reinterpret_cast<uint32_t*>(result) = static_cast<uint32_t>(callResult1);
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(result) = 0;
    return value2;
}

// @f4 0x1424148d0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:169
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getEdgeAAMode {
// src: PC_PDB_2019 0x1424148d0
namespace Scaleform {
namespace Render {

enum EdgeAAMode { EdgeAA_Inherit = 0, EdgeAA_On = 4, EdgeAA_Off = 8, EdgeAA_Disable = 0xc, EdgeAA_Mask = 0xc };

struct NodeData
{
    char pad00[0xa];
    unsigned short Flags; // +0x0a
    EdgeAAMode GetEdgeAAMode() const { return (EdgeAAMode)(Flags & EdgeAA_Mask); }
};

struct EntryTable
{
    char pad00[0x28];
    NodeData* pData[1]; // +0x28
};

struct EntryPage
{
    char pad00[0x20];
    EntryTable* pTable; // +0x20
    char pad28[0x10];
    // entries start at +0x38
};

class TreeNode
{
public:
    char data[0x38];
    const NodeData* GetReadOnlyData() const
    {
        EntryPage* pPage = (EntryPage*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int uiIndex = (unsigned int)(((const char*)this - ((const char*)pPage + 0x38)) / (__int64)sizeof(TreeNode));
        return pPage->pTable->pData[uiIndex];
    }
};

}

namespace GFx {
class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
};
class DisplayObject : public DisplayObjectBase {};

namespace AS3 {
namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    char pad00[0x60];
    GFx::DisplayObject* pDispObj; // +0x60
};
} }

namespace Classes { namespace fl_gfx {
class Extensions
{
public:
    void getEdgeAAMode(unsigned long& result, Instances::fl_display::DisplayObject* dispObj);
    char pad00[0x50];
    const unsigned long EDGEAA_INHERIT;  // +0x50
    const unsigned long EDGEAA_ON;       // +0x54
    const unsigned long EDGEAA_OFF;      // +0x58
    const unsigned long EDGEAA_DISABLE;  // +0x5c
};

void Extensions::getEdgeAAMode(unsigned long& result, Instances::fl_display::DisplayObject* dispObj)
{
    switch (dispObj->pDispObj->GetRenderNode()->GetReadOnlyData()->GetEdgeAAMode())
    {
    case Render::EdgeAA_On:
        result = EDGEAA_ON;
        break;
    case Render::EdgeAA_Off:
        result = EDGEAA_OFF;
        break;
    case Render::EdgeAA_Disable:
        result = EDGEAA_DISABLE;
        break;
    default:
        result = EDGEAA_INHERIT;
        break;
    }
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getEdgeAAMode

// @f4 0x142414b20  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:359
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getFocusGroupMask {
struct FocusManager;
struct Traits;
struct Type2_80;
struct InteractiveObject;
struct Arg1;

struct FocusManager
{
	char pad00[0x28];
	Traits* p28;
    void getFocusGroupMask(Arg1* apArg1, InteractiveObject* apArg2);
};

struct Traits
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x3c0];
	unsigned char u3c0;
};

struct InteractiveObject
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	unsigned int u0;
};

unsigned short Scaleform_GFx_InteractiveObject_GetFocusGroupMask(unsigned __int64);

void FocusManager::getFocusGroupMask(Arg1* result, InteractiveObject* obj)
{
	if (p28->p80->u3c0)
	{
	Traits* p282 = p28;
	unsigned short u602 = Scaleform_GFx_InteractiveObject_GetFocusGroupMask(obj->u60);
	unsigned int v1 = (unsigned short)u602;
	result->u0 = v1;
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getFocusGroupMask

// @f4 0x142414b60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.cpp:51
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_getHitTestDisable {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void getHitTestDisable(bool& result, Instances::fl_display::InteractiveObject* object);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "getHitTestDisable" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::getHitTestDisable(bool& result, Instances::fl_display::InteractiveObject* o)
{
    if (o && o->pDispObj && o->pDispObj->IsInteractiveObject())
        result = static_cast<GFx::InteractiveObject*>(o->pDispObj)->IsHitTestDisabled();
    else
        result = false;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_getHitTestDisable

// @f4 0x142414b90  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:43
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_getIMECandidateListStyle {
// Scaleform IME candidate list style (layout from the Scaleform GFx SDK).
class IMECandidateListStyle {
public:
    IMECandidateListStyle() : flags(0) {}
    bool HasTextColor() const { return (flags >> 0) & 1; }
    bool HasBackgroundColor() const { return (flags >> 1) & 1; }
    bool HasIndexBackgroundColor() const { return (flags >> 2) & 1; }
    bool HasSelectedTextColor() const { return (flags >> 3) & 1; }
    bool HasSelectedTextBackgroundColor() const { return (flags >> 4) & 1; }
    bool HasSelectedIndexBackgroundColor() const { return (flags >> 5) & 1; }
    bool HasFontSize() const { return (flags >> 6) & 1; }
    bool HasReadingWindowTextColor() const { return (flags >> 7) & 1; }
    bool HasReadingWindowBackgroundColor() const { return (flags >> 8) & 1; }
    bool HasReadingWindowFontSize() const { return (flags >> 9) & 1; }

    uint32_t textColor;
    uint32_t backgroundColor;
    uint32_t indexBackgroundColor;
    uint32_t selectedTextColor;
    uint32_t selectedTextBackgroundColor;
    uint32_t selectedIndexBackgroundColor;
    uint32_t readingWindowTextColor;
    uint32_t readingWindowBackgroundColor;
    uint32_t fontSize;
    uint32_t readingWindowFontSize;
    uint16_t flags;
};

struct StringDataPtr {
    StringDataPtr(const char* str, size_t size) : pStr(str), size(size) {}
    const char* pStr;
    size_t size;
};

// AS3 instance of scaleform.gfx.IMECandidateListStyle
struct IMECandidateListStyleObject {
    char pad00[0x40];
    uint32_t textColor;                     // 0x40
    uint32_t selectedTextColor;             // 0x44
    uint32_t fontSize;                      // 0x48
    uint32_t backgroundColor;               // 0x4c
    uint32_t selectedTextBackgroundColor;   // 0x50
    uint32_t indexBackgroundColor;          // 0x54
    uint32_t selectedIndexBackgroundColor;  // 0x58
    uint32_t readingWindowTextColor;        // 0x5c
    uint32_t readingWindowBackgroundColor;  // 0x60
    uint32_t readingWindowFontSize;         // 0x64
};

struct MovieImpl;
struct ClassTraits;
struct Value;

struct MovieRoot {
    char pad00[0x10];
    MovieImpl* movieImpl;                   // 0x10
};

struct VM {
    char pad000[0x1a0];
    void* appDomain;                        // 0x1a0
    char pad1a8[0x2d0 - 0x1a8];
    MovieRoot* movieRoot;                   // 0x2d0
};

struct Traits {
    char pad00[0x80];
    VM* vm;                                 // 0x80
};

void Scaleform_GFx_MovieImpl_GetIMECandidateListStyle(MovieImpl* movie, IMECandidateListStyle* style);
ClassTraits* Scaleform_GFx_AS3_VM_GetClass(VM* vm, const StringDataPtr* name, void* appDomain);
bool Scaleform_GFx_AS3_ASVM_constructInstance(VM* vm, IMECandidateListStyleObject** result, ClassTraits* traits, uint32_t argc, const Value* argv);

class IMEEx {
public:
    void Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_getIMECandidateListStyle(IMECandidateListStyleObject** result);

    char pad00[0x28];
    Traits* traits;                         // 0x28
};

void IMEEx::Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_getIMECandidateListStyle(IMECandidateListStyleObject** result) {
    IMECandidateListStyle st;
    VM* vm = traits->vm;
    MovieImpl* movie = vm->movieRoot->movieImpl;
    if (!movie)
        return;
    Scaleform_GFx_MovieImpl_GetIMECandidateListStyle(movie, &st);
    StringDataPtr name("scaleform.gfx.IMECandidateListStyle", 0x23);
    ClassTraits* ctraits = Scaleform_GFx_AS3_VM_GetClass(traits->vm, &name, traits->vm->appDomain);
    if (!Scaleform_GFx_AS3_ASVM_constructInstance(vm, result, ctraits, 0, 0))
        return;
    if (st.HasTextColor())
        (*result)->textColor = st.textColor & 0xffffff;
    if (st.HasBackgroundColor())
        (*result)->backgroundColor = st.backgroundColor & 0xffffff;
    if (st.HasIndexBackgroundColor())
        (*result)->indexBackgroundColor = st.indexBackgroundColor & 0xffffff;
    if (st.HasSelectedTextColor())
        (*result)->selectedTextColor = st.selectedTextColor & 0xffffff;
    if (st.HasSelectedTextBackgroundColor())
        (*result)->selectedTextBackgroundColor = st.selectedTextBackgroundColor & 0xffffff;
    if (st.HasSelectedIndexBackgroundColor())
        (*result)->selectedIndexBackgroundColor = st.selectedIndexBackgroundColor & 0xffffff;
    if (st.HasFontSize())
        (*result)->fontSize = st.fontSize;
    if (st.HasReadingWindowTextColor())
        (*result)->readingWindowTextColor = st.readingWindowTextColor;
    if (st.HasReadingWindowBackgroundColor())
        (*result)->readingWindowBackgroundColor = st.readingWindowBackgroundColor;
    if (st.HasReadingWindowFontSize())
        (*result)->readingWindowFontSize = st.readingWindowFontSize;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_getIMECandidateListStyle

// @f4 0x142414d50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:559
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getInactiveSelectionBkgColor {
struct TextFieldEx;
struct Traits;
struct Object3;
struct Object4;
struct TextField;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct TextFieldEx
{
    uint8_t pad0[0x28];
    Traits* m28;
    void getInactiveSelectionBkgColor(Object9* apArg2, TextField* apArg3);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct TextField
{
    uint8_t pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x98];
    int m98;
};

struct Object9
{
    unsigned int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
void* Scaleform_GFx_AS3_VM_ThrowArgumentError(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(Object3*);

void TextFieldEx::getInactiveSelectionBkgColor(Object9* result, TextField* textField)
{
    StackObj20 tmp;
    if (textField == 0)
    {
        Object4* vm = m28->m80;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x5e3, vm));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (m28->m80->m3c0 && textField->m60->me0->md8)
    {
        result->m0 = textField->m60->me0->md8->m98;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getInactiveSelectionBkgColor

// @f4 0x142414e70  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:417
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getModalClip {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display {
class Sprite
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
    uint8_t pad24[0x48];
    unsigned int Type;
};
}
}

template <class T>
class SPtr
{
public:
    void SetPtr(T* p);
    T* pObject;
};

namespace Classes {
namespace fl_gfx {

class FocusManager
{
public:
    void getModalClip(SPtr<Instances::fl_display::Sprite>& result, unsigned long controllerIdx);
    uint8_t pad0[0x28];
    void* pMovieView;
};

}
}
}

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
extern "C" void* Scaleform_GFx_MovieImpl_GetModalClip(void*, unsigned long);
extern "C" void Scaleform_GFx_AS3_SPtr_SetPtr_Sprite(void*, void*);

// src: PC_PDB_2019 0x142414e70
struct MovieRoot { uint8_t pad0[0x10]; void* pMovieImpl; void* GetMovieImpl() const { return pMovieImpl; } };
struct LocalVM { uint8_t pad0[0x2d0]; MovieRoot* pMovieRoot; uint8_t pad2d8[0x3c0 - 0x2d8]; bool ExtensionsEnabled;
    MovieRoot* GetMovieRoot() const { return pMovieRoot; } void* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); } };
struct Traits { uint8_t pad0[0x80]; LocalVM* pVM; LocalVM& GetVM() const { return *pVM; } };
static inline Traits& GetTraits(void* p) { return *(Traits*)p; }
void Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getModalClip(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>& result, unsigned long controllerIdx)
{
    LocalVM& vm = GetTraits(pMovieView).GetVM();
    if (!vm.ExtensionsEnabled)
        return;
    Instances::fl_display::Sprite* modal = (Instances::fl_display::Sprite*)Scaleform_GFx_MovieImpl_GetModalClip(vm.GetMovieImpl(), controllerIdx);
    if (modal == 0)
        return;

    uintptr_t index = *(uint8_t*)((uint8_t*)modal + 0x6d);
    uintptr_t sprite = *(uintptr_t*)((uint8_t*)modal + index * 4 + 0x10);
    if (sprite == 0)
        sprite = *(uintptr_t*)((uint8_t*)modal + index * 4 + 8);
    if ((sprite & 1) != 0)
        --sprite;

    if (sprite != 0)
    {
        void* desc = *(void**)(sprite + 0x28);
        unsigned int type = *(unsigned int*)((uint8_t*)desc + 0x78);
        if (type == 25 || type == 26)
        {
            Scaleform_GFx_AS3_SPtr_SetPtr_Sprite(&result, (void*)sprite);
            return;
        }
    }

    Instances::fl_display::Sprite* old = result.pObject;
    if (old != 0)
    {
        if (((uintptr_t)old & 1) != 0)
        {
            result.pObject = (Instances::fl_display::Sprite*)((uintptr_t)old - 1);
        }
        else
        {
            unsigned int refCount = old->RefCount;
            if ((refCount & 0x3fffff) != 0)
            {
                old->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        result.pObject = 0;
    }
}

}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getModalClip

// @f4 0x142414f30  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:161
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getMouseCursorType {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class MovieRoot
{
public:
    void GetMouseCursorType(ASString& cursorType, unsigned long mouseIndex);
};


class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class Extensions
{
public:
    void getMouseCursorType(ASString& result, unsigned long mouseIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getMouseCursorType" (method of the ActionScript class Extensions)
void Extensions::getMouseCursorType(ASString& result, unsigned long mouseIndex)
{
    traits->GetVM().GetMovieRoot().GetMouseCursorType(result, mouseIndex);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getMouseCursorType

// @f4 0x142414f50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:129
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getMouseTopMostEntity {
// src: PC_PDB_2019 0x142414f50
// Scaleform::GFx::AS3::Classes::fl_gfx::Extensions::getMouseTopMostEntity

namespace Scaleform
{
namespace Render
{
struct PointF
{
    float x;
    float y;

    PointF(float ax, float ay) : x(ax), y(ay) {}
    PointF(const PointF& p) : x(p.x), y(p.y) {}
};
}

namespace GFx
{
class InteractiveObject;

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
    uint8_t objectData[0x20];
    uint32_t RefCount; // +0x20, low 22 bits are the count

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal() const; // RefCountBaseGC<328>::ReleaseInternal

    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
    }
};
}
}

typedef Instances::fl_display::DisplayObject DisplayObject;

class SPtrDisplayObject
{
public:
    DisplayObject* pObject;

    SPtrDisplayObject& Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(DisplayObject* p); // SPtr::SetPtr

    // A set low bit marks a pointer that holds no reference.
    void SetNull()
    {
        if (pObject)
        {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
};

class AvmDisplayObj
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void CreateASInstance(bool execute); // +0x70

    DisplayObject* AS3RawPtr;      // +0x08
    DisplayObject* AS3Obj;         // +0x10, tagged like SPtr
    uint8_t avmData[0x20];
    // +0x38: the AvmDisplayObjBase interface

    DisplayObject* GetAS3Obj() const
    {
        DisplayObject* object = AS3Obj ? AS3Obj : AS3RawPtr;
        if (reinterpret_cast<uintptr_t>(object) & 1)
            object = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(object) - 1);
        return object;
    }
};

class AvmInteractiveObjBase
{
public:
    virtual void v0();
    virtual void* ToAvmDisplayObjBase(); // +0x08, returns the interface 0x38 into an AvmDisplayObj
};

inline AvmDisplayObj* ToAvmDisplayObj(void* interfacePointer)
{
    return interfacePointer ? reinterpret_cast<AvmDisplayObj*>(static_cast<char*>(interfacePointer) - 0x38) : 0;
}
}

class InteractiveObject
{
public:
    uint8_t objectData[0x6d];
    uint8_t AvmObjOffset; // +0x6d, in 4-byte units

    AS3::AvmInteractiveObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AS3::AvmInteractiveObjBase*>(reinterpret_cast<char*>(this) +
                                                             (static_cast<size_t>(AvmObjOffset) << 2));
    }
};

class MouseState
{
public:
    uint8_t stateData[0x38];
    Render::PointF LastPosition; // +0x38
    uint8_t buttonData[0x10];

    Render::PointF GetLastPosition() const { return Render::PointF(LastPosition.x, LastPosition.y); }
};

class MovieImpl
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual unsigned GetMouseCursorCount() const; // +0x160

    uint8_t movieData[0x21c8];
    MouseState mMouseState[1]; // +0x21d0

    const MouseState* GetMouseState(unsigned mouseIndex) const
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }

    InteractiveObject* GetTopMostEntity(const Render::PointF& mousePos, unsigned controllerIdx, bool testAll,
                                     const InteractiveObject* ignoreMC); // GetTopMostEntity
};

struct MovieRoot
{
    void* vtable;
    void* refCount;
    MovieImpl* pMovieImpl; // +0x10
};

namespace AS3
{
struct ASVM
{
    uint8_t vmData[0x2d0];
    MovieRoot* pMovieRoot; // +0x2d0
};

struct Traits
{
    uint8_t traitsData[0x80];
    ASVM* pVM; // +0x80
};

class Extensions
{
public:
    uint8_t classData[0x28];
    Traits* pTraits; // +0x28

    void getMouseTopMostEntity(SPtrDisplayObject& result, bool testAll, unsigned long mouseIndex);
};

void Extensions::getMouseTopMostEntity(SPtrDisplayObject& result, bool testAll, unsigned long mouseIndex)
{
    MovieImpl* proot = pTraits->pVM->pMovieRoot->pMovieImpl;
    if (mouseIndex >= proot->GetMouseCursorCount())
        return;
    const MouseState* ms = proot->GetMouseState(mouseIndex);
    Render::PointF mousePos = ms->GetLastPosition();
    InteractiveObject* ptopMost = proot->GetTopMostEntity(mousePos, mouseIndex, testAll, 0);
    if (ptopMost)
    {
        AvmDisplayObj* avm = ToAvmDisplayObj(ptopMost->GetAvmObjImpl()->ToAvmDisplayObjBase());
        avm->CreateASInstance(true);
        result.Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(avm->GetAS3Obj());
    }
    else
        result.SetNull();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getMouseTopMostEntity

// @f4 0x142415070  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:387
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getNoTranslate {
struct Shared {
    char pad[0x18];
    int refCount;
};

// Temporary holding a shared block (released after use).
struct Temp {
    void* pad0;
    Shared* shared;
};

struct Info {
    char pad[0xfc];
    uint32_t flags;
};

struct TextField {
    char pad[0x60];
    Info* info;
};

struct Traits {
    char pad[0x80];
    void* settings;
};

struct TextFieldEx {
    char pad[0x28];
    Traits* services;
    void getNoTranslate(uint8_t* out, TextField* source);
};

Temp* Scaleform_GFx_AS3_VM_Error_ctor(Temp* out, int id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* arg, Temp* text);
void Scaleform_GFx_ASStringNode_ReleaseNode(Shared* shared);

void TextFieldEx::getNoTranslate(uint8_t* result, TextField* textField)
{
    if (!textField) {
        void* settings = services->settings;
        Temp temp;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(settings, Scaleform_GFx_AS3_VM_Error_ctor(&temp, 0x5e3, settings));
        Shared* shared = temp.shared;
        if (--shared->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    *result = (textField->info->flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getNoTranslate

// @f4 0x1424150e0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:99
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererFloat {
// The object holding the value source.  src: reasoned name
struct DisplayObject
{
    uint8_t pad000[0x60];
    void*   field60;   // +0x60
};

// Returns the value as a float.  src: reasoned name
extern "C" float Scaleform_GFx_DisplayObjectBase_GetRendererFloat(void* p);

// Reads the value and stores it as a double.  src: reasoned name
void Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererFloat(void* unused, double* result, DisplayObject* o)
{
    if (o == NULL)
        return;
    *result = (double)Scaleform_GFx_DisplayObjectBase_GetRendererFloat(o->field60);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererFloat

// @f4 0x142415110  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:73
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererString {
// One reference-counted string-pool entry; the count sits at +0x18.
// src: reasoned name
struct StringEntry
{
    unsigned char unknown00[0x18];
    long refCount;  // +0x18
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(StringEntry* apEntry);

// An 8-byte handle to a string-pool entry.  src: reasoned name
struct StringHandle
{
    StringEntry* m_pEntry;  // +0x00

    StringHandle(StringEntry* apEntry)
        : m_pEntry(apEntry)
    {
        ++m_pEntry->refCount;
    }

    StringHandle(const StringHandle& aOther)
        : m_pEntry(aOther.m_pEntry)
    {
        ++m_pEntry->refCount;
    }

    ~StringHandle()
    {
        StringEntry* pEntry = m_pEntry;
        if (--pEntry->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(pEntry);
    }

    StringHandle& operator=(const StringHandle& aOther)
    {
        ++aOther.m_pEntry->refCount;
        StringEntry* pOld = m_pEntry;
        if (--pOld->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(pOld);
        m_pEntry = aOther.m_pEntry;
        return *this;
    }
};

// The block that carries the shared empty-string entry at +0x40.
// src: reasoned name
struct StringBlock
{
    unsigned char unknown00[0x40];
    StringEntry entry;  // +0x40
};

// The manager chain that reaches the block.  src: reasoned name
struct StringBlockTable
{
    unsigned char unknown00[0x208];
    StringBlock* m_pBlock;  // +0x208
};

struct StringManager10
{
    unsigned char unknown00[0x10];
    StringBlockTable* m_pTable;  // +0x10
};

struct StringManager80
{
    unsigned char unknown00[0x80];
    StringManager10* m_pManager;  // +0x80
};

// The object the string is taken from.  src: reasoned name
struct StringSource
{
    unsigned char unknown00[0x60];
    void* m_pField60;  // +0x60
};

// The object owning the manager.  src: reasoned name
struct StringOwner
{
    unsigned char unknown00[0x28];
    StringManager80* m_pManager;  // +0x28
};

extern "C" void* Scaleform_GFx_DisplayObjectBase_GetRendererString(void* apField);
extern "C" void* Scaleform_GFx_ASString_operator_assign_char(StringHandle* apDest, const char* apFound);

// Assigns the source object's string, or the shared empty string when the
// source has none.  src: reasoned name
void StringOwner_Assign(StringOwner* self, StringHandle* result, StringSource* o)
{
    if (!o)
        return;

    const char* found = (const char*)Scaleform_GFx_DisplayObjectBase_GetRendererString(o->m_pField60);
    if (found)
    {
        Scaleform_GFx_ASString_operator_assign_char(result, found);
        return;
    }

    StringEntry* pEntry = (StringEntry*)((char*)self->m_pManager->m_pManager->m_pTable->m_pBlock + 0x40);
    StringHandle temp(pEntry);
    *result = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererString

// @f4 0x142415190  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:485
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getSelectionBkgColor {
struct TextFieldEx;
struct Traits;
struct Object3;
struct Object4;
struct TextField;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct TextFieldEx
{
    uint8_t pad0[0x28];
    Traits* pTraits;
    void Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getSelectionBkgColor(Object9* apArg2, TextField* apArg3);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object4* pVM;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct TextField
{
    uint8_t pad0[0x60];
    Object6* pDispObj;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x90];
    int m90;
};

struct Object9
{
    int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int32_t, void*);
void* Scaleform_GFx_AS3_VM_ThrowArgumentError(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(Object3*);

void TextFieldEx::Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getSelectionBkgColor(Object9* apArg2, TextField* textField)
{
    StackObj20 tmp;
    if (!textField)
    {
        auto t1 = (&this->pTraits->pVM)[0];
        void* value = this->pTraits->pVM;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x5e3, t1);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(value, result);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (this->pTraits->pVM->m3c0 != 0 && textField->pDispObj->me0->md8)
    {
        (&apArg2->m0)[0] = textField->pDispObj->me0->md8->m90;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getSelectionBkgColor

// @f4 0x142415220  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:448
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getSelectionTextColor {
struct TextFieldEx;
struct Traits;
struct Object3;
struct Object4;
struct TextField;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct TextFieldEx
{
    uint8_t pad0[0x28];
    Traits* m28;
    void getSelectionTextColor(Object9* apArg2, TextField* apArg3);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object4* pVM;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    bool pad0[0x3c0];
    uint8_t m3c0;
};

struct TextField
{
    bool pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x94];
    uint32_t m94;
};

struct Object9
{
    int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
void* Scaleform_GFx_AS3_VM_ThrowArgumentError(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void TextFieldEx::getSelectionTextColor(Object9* result, TextField* textField)
{
    StackObj20 tmp;
    if (textField == nullptr)
    {
        Object4* t2 = m28->pVM;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(t2, Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x5e3, t2));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    if (m28->pVM->m3c0 && textField->m60->me0->md8)
    {
        result->m0 = textField->m60->me0->md8->m94;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getSelectionTextColor

// @f4 0x1424152b0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:74
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getStackTrace {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    void GetStackTraceASString(ASString& stackTrace, const char* linePrefix) const;
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void getStackTrace(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getStackTrace" (method of the ActionScript class SystemEx)
void SystemEx::getStackTrace(ASString& result)
{
    traits->GetVM().GetStackTraceASString(result, "\t");
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getStackTrace

// @f4 0x142415550  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.cpp:78
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_getTopmostLevel {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void getTopmostLevel(bool& result, Instances::fl_display::InteractiveObject* object);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "getTopmostLevel" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::getTopmostLevel(bool& result, Instances::fl_display::InteractiveObject* o)
{
    if (o && o->pDispObj && o->pDispObj->IsInteractiveObject())
        result = o->pDispObj->IsTopmostLevelFlagSet();
    else
        result = false;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_getTopmostLevel

// @f4 0x142415580  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:114
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getVerticalAlign {
struct StringNode
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode* node);

struct StringHolder
{
    void* unknown00;
    StringNode* node;     // 0x08

};

struct Format
{
    char pad00[0x149];
    uint8_t flags;                  // 0x149
};

struct Style
{
    char pad00[0xe0];
    Format* format;       // 0xe0
};

struct TextField
{
    char pad00[0x60];
    Style* pDispObj;         // 0x60
};

struct Traits
{
    char pad00[0x80];
    void* handler;                  // 0x80
};

struct TextFieldEx
{
    char pad00[0x28];
    Traits* pTraits;               // 0x28
    void getVerticalAlign(void* result, TextField* source);
};

StringHolder* Scaleform_GFx_AS3_VM_Error_ctor(StringHolder* out, uint32_t code, void* handler);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* handler, StringHolder* message);
void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode* node);
void Scaleform_GFx_ASString_operator_assign_char(void* result, const char* name);

extern const char str_top[];
extern const char str_none[];
extern const char str_center[];
extern const char str_bottom[];

void TextFieldEx::getVerticalAlign(void* result, TextField* textField)
{
    if (!textField)
    {
        void* handler = pTraits->handler;
        StringHolder text;
        StringHolder* t = Scaleform_GFx_AS3_VM_Error_ctor(&text, 0x5e3, handler);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(handler, t);
        StringNode* node = text.node;
        if (--node->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    switch ((textField->pDispObj->format->flags >> 2) & 3)
    {
    case 1:
        Scaleform_GFx_ASString_operator_assign_char(result, str_top);
        break;
    case 2:
        Scaleform_GFx_ASString_operator_assign_char(result, str_bottom);
        break;
    case 3:
        Scaleform_GFx_ASString_operator_assign_char(result, str_center);
        break;
    default:
        Scaleform_GFx_ASString_operator_assign_char(result, str_none);
        break;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getVerticalAlign

// @f4 0x142415650  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:168
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getVerticalAutoSize {
struct StringNode
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode* node);

struct StringHolder
{
    void* unknown00;
    StringNode* node;     // 0x08

};

struct Format
{
    char pad00[0x148];
    uint8_t flags148;               // 0x148
    uint8_t flags;                  // 0x149
};

struct Style
{
    char pad00[0xe0];
    Format* format;       // 0xe0
};

struct TextField
{
    char pad00[0x60];
    Style* style;         // 0x60
};

struct Traits
{
    char pad00[0x80];
    void* handler;                  // 0x80
};

struct TextFieldEx
{
    char pad00[0x28];
    Traits* vm;               // 0x28
    void getVerticalAutoSize(void* result, TextField* source);
};

StringHolder* Scaleform_GFx_AS3_VM_Error_ctor(StringHolder* out, uint32_t code, void* handler);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* handler, StringHolder* message);
void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode* node);
void Scaleform_GFx_ASString_operator_assign_char(void* result, const char* name);

extern const char str_top[];

void TextFieldEx::getVerticalAutoSize(void* result, TextField* textField)
{
    if (!textField)
    {
        void* handler = vm->handler;
        StringHolder text;
        StringHolder* t = Scaleform_GFx_AS3_VM_Error_ctor(&text, 0x5e3, handler);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(handler, t);
        StringNode* node = text.node;
        if (--node->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    Format* format = textField->style->format;
    if (!(format->flags148 & 2))
    {
        Scaleform_GFx_ASString_operator_assign_char(result, "none");
        return;
    }
    switch ((format->flags >> 2) & 3)
    {
    case 1:
        Scaleform_GFx_ASString_operator_assign_char(result, str_top);
        break;
    case 2:
        Scaleform_GFx_ASString_operator_assign_char(result, "bottom");
        break;
    case 3:
        Scaleform_GFx_ASString_operator_assign_char(result, "center");
        break;
    default:
        Scaleform_GFx_ASString_operator_assign_char(result, "none");
        break;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getVerticalAutoSize

// @f4 0x142415740  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:51
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_isBatchingDisabled {
// The object reached through the extra field.
struct DisplayObject
{
    unsigned char pad60[0x60];
    void* value;              // 0x60
};

extern "C" uint8_t Scaleform_GFx_DisplayObjectBase_IsBatchingDisabled(void* value);

// Writes the holder's value byte into the output slot when a holder is present.
extern "C" void Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_isBatchingDisabled(void* unused, uint8_t* result, DisplayObject* o)
{
    if (o != 0)
        *result = Scaleform_GFx_DisplayObjectBase_IsBatchingDisabled(o->value);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_isBatchingDisabled

// @f4 0x142415760  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:234
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_isScaleformGet {
void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_isScaleformGet(void*, unsigned char* result)
{
    *result = 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_isScaleformGet

// @f4 0x142415ac0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:79
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_noInvisibleAdvanceGet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Extensions;
struct Traits;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Extensions
{
    uint8_t pad0[0x28];
    Traits* pTraits; // +0x28
    void noInvisibleAdvanceGet(Object6* apArg2);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};

struct Object6
{
    unsigned char m0; // +0x0
};


void Extensions::noInvisibleAdvanceGet(Object6* result)
{
    if (pTraits->m80->m3c0 != 0)
    {
        result->m0 = ((unsigned int)pTraits->m80->m2d0->m10->m2f80 >> 0xb) & 1;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_noInvisibleAdvanceGet

// @f4 0x142415af0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:65
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_noInvisibleAdvanceSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Extensions;
struct Traits;
struct Object3;
struct Object4;
struct Object5;

struct Extensions
{
    uint8_t pad0[0x28];
    Traits* pTraits; // +0x28
    void noInvisibleAdvanceSet(void* apArg2, bool apArg3);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* pVM; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void Extensions::noInvisibleAdvanceSet(void* result, bool value)
{
    if (pTraits->pVM->m3c0 != 0)
    {
        if (value != 0)
        {
            pTraits->pVM->m2d0->m10->m2f80 |= 0x800;
            return;
        }
        pTraits->pVM->m2d0->m10->m2f80 &= -0x801;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_noInvisibleAdvanceSet

// @f4 0x142415b30  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:204
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_numControllersGet {
struct Extensions;
struct Traits;
struct Type2_80;
struct Type3_2d0;
class MovieImpl;
struct Arg1;

struct Extensions
{
	char pad00[0x28];
	Traits* pTraits;
    void numControllersGet(Arg1* apArg1);
};

struct Traits
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	MovieImpl* p10;
};

class MovieImpl
{

public:
	virtual void V0();
	virtual void GetMovieDef();
	virtual void GetCurrentFrame();
	virtual void HasLooped();
	virtual void GotoFrame();
	virtual void GotoLabeledFrame();
	virtual void SetPlayState();
	virtual void GetPlayState();
	virtual void IsValid();
	virtual void SetVisible();
	virtual void GetVisible();
	virtual void GetASTimerMs();
	virtual void SetViewport();
	virtual void GetViewport();
	virtual void SetViewScaleMode();
	virtual void GetViewScaleMode();
	virtual void SetViewAlignment();
	virtual void GetViewAlignment();
	virtual void GetVisibleFrameRect();
	virtual void GetSafeRect();
	virtual void SetSafeRect();
	virtual void SetEdgeAAMode();
	virtual void GetEdgeAAMode();
	virtual void Restart();
	virtual void Advance();
	virtual void Capture();
	virtual void GetDisplayHandle();
	virtual void SetCaptureThread();
	virtual void ShutdownRendering();
	virtual void IsShutdownRenderingComplete();
	virtual void SetPause();
	virtual void IsPaused();
	virtual void SetBackgroundColor();
	virtual void SetBackgroundAlpha();
	virtual void GetBackgroundAlpha();
	virtual void HandleEvent();
	virtual void GetMouseState();
	virtual void NotifyMouseState();
	virtual void HitTest();
	virtual void GetUserData();
	virtual void SetUserData();
	virtual void IsMovieFocused();
	virtual void GetDirtyFlag();
	virtual void SetMouseCursorCount();
	virtual void GetMouseCursorCount();
	virtual void SetControllerCount();
	virtual unsigned int GetControllerCount();
};

struct Arg1
{
	unsigned int u0;
};

void Extensions::numControllersGet(Arg1* result)
{
	Type2_80* p802 = pTraits->p80;
	if (p802->u3c0)
	{
	unsigned int r0 = p802->p2d0->p10->GetControllerCount();
	unsigned __int64 v1 = r0;
	result->u0 = (unsigned int)v1;
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_numControllersGet

// @f4 0x142415b70  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:335
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_numFocusGroupsGet {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    unsigned GetFocusGroupCount() const { return focusGroupCount; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48;
    unsigned focusGroupCount;   // +0x2F50
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void numFocusGroupsGet(unsigned long& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "numFocusGroups" (property getter of the ActionScript class FocusManager)
void FocusManager::numFocusGroupsGet(unsigned long& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->GetFocusGroupCount();
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_numFocusGroupsGet

// @f4 0x142415b90  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:116
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_printObjectsReport {
class MovieImpl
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void Call188(uint32_t mode);
    virtual void v50();
    virtual void v51();
    virtual void Call1a0(uint32_t a, uint32_t b, void* c, void* d, void* e);
};

struct Level3 { char pad[0x10]; MovieImpl* target; };
struct Level2 { char pad[0x2d0]; Level3* next; };
struct Traits { char pad[0x80]; Level2* next; };

struct SystemEx
{
    char pad[0x28];
    Traits* pTraits;
    void printObjectsReport(uint32_t unused, bool flag, unsigned long value, void*** ptr);
};

void SystemEx::printObjectsReport(uint32_t result, bool runGarbageCollector, unsigned long reportFlags, void*** swfFilter)
{
    MovieImpl* target = pTraits->next->next->target;
    if (runGarbageCollector)
        target->Call188(2);
    target->Call1a0(reportFlags, 0, **swfFilter, 0, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_printObjectsReport

// @f4 0x142415c00  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:65
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_setBackgroundAlpha {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct SystemEx;
struct Traits;
struct Object3;
struct Object4;
struct MovieImpl;

struct SystemEx
{
    uint8_t pad0[0x28];
    Traits* pTraits; // +0x28
    void setBackgroundAlpha(void* apArg2, double apArg3);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x10];
    MovieImpl* m10; // +0x10
};

struct MovieImpl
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33(float);
};


void SystemEx::setBackgroundAlpha(void* result, double value)
{
    pTraits->m80->m2d0->m10->vf33((float)value);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_setBackgroundAlpha

// @f4 0x142415c30  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:401
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setBidirectionalTextEnabled {
struct RefCounted {
    uint8_t pad00[0x18];
    int32_t refCount; // 0x18
};

struct ErrorOut {
    int32_t code;                 // 0x00
    uint32_t pad04;               // 0x04
    RefCounted* object; // 0x08
};

struct Traits {
    uint8_t pad00[0x80];
    void* field80; // 0x80
};

struct TextFieldEx {
    uint8_t pad00[0x28];
    Traits* field28; // 0x28
};

struct FlagsTarget {
    uint8_t pad00[0x14a];
    uint8_t flags14a; // 0x14a
};

struct Middle {
    uint8_t pad00[0xe0];
    FlagsTarget* fieldE0; // 0xe0
};

struct TextField {
    uint8_t pad00[0x60];
    Middle* field60; // 0x60
};

extern "C" ErrorOut* Scaleform_GFx_AS3_VM_Error_ctor(ErrorOut* out, uint32_t code, void* owner);
extern "C" void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* owner, ErrorOut* err);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

void Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setBidirectionalTextEnabled(TextFieldEx* self, void* result, TextField* textField, bool en)
{
    if (textField == 0) {
        void* owner = self->field28->field80;
        ErrorOut err;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(owner, Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x5e3, owner));
        RefCounted* object = err.object;
        if (--object->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
        }
        return;
    }

    Middle* mid = textField->field60;
    if (en) {
        mid->fieldE0->flags14a |= 4;
    } else {
        mid->fieldE0->flags14a &= 0xfb;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setBidirectionalTextEnabled

// @f4 0x142415cb0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:371
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_setControllerFocusGroup {
struct FocusManager;
struct Traits;
struct Type2_80;
struct Type3_2d0;
class MovieImpl;
struct Arg1;

struct FocusManager
{
	char pad00[0x28];
	Traits* p28;
    void setControllerFocusGroup(Arg1* apArg1, unsigned long auiArg2, unsigned long auiArg3);
};

struct Traits
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	MovieImpl* p10;
};

class MovieImpl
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
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual unsigned char V56(unsigned int, unsigned int);
};

struct Arg1
{
	unsigned char u0;
};

void FocusManager::setControllerFocusGroup(Arg1* result, unsigned long controllerIdx, unsigned long focusGroupIdx)
{
	Type2_80* p802 = p28->p80;
	if (p802->u3c0)
	{
	unsigned char r0 = p802->p2d0->p10->V56((unsigned int)controllerIdx, (unsigned int)focusGroupIdx);
	unsigned __int64 v1 = r0;
	result->u0 = (unsigned char)v1;
	return;
	}
	result->u0 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_setControllerFocusGroup

// @f4 0x142415d00  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:185
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_setEdgeAAMode {
struct DisplayObject {
    char pad[0x60];
    void* handle;
};

struct Extensions {
    char pad[0x54];
    int EDGEAA_ON;
    int EDGEAA_OFF;
    int EDGEAA_DISABLE;
    void setEdgeAAMode(void* unused, DisplayObject* src, unsigned long id);
};

void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(void* handle);
void Scaleform_Render_TreeNode_SetEdgeAAMode(void* object, int offset);

void Extensions::setEdgeAAMode(void* result, DisplayObject* dispObj, unsigned long mode)
{
    int offset = 0;
    if (mode == EDGEAA_DISABLE)
        offset = 12;
    else if (mode == EDGEAA_ON)
        offset = 4;
    else if (mode == EDGEAA_OFF)
        offset = 8;
    Scaleform_Render_TreeNode_SetEdgeAAMode(Scaleform_GFx_DisplayObjectBase_GetRenderNode(dispObj->handle), offset);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_setEdgeAAMode

// @f4 0x142415e50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:345
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_setFocusGroupMask {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03();
    virtual void unk04(); virtual void unk05(); virtual void unk06(); virtual void unk07();
    virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F();
    virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13();
    virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17();
    virtual void unk18(); virtual void unk19(); virtual void unk1A(); virtual void unk1B();
    virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23();
    virtual void unk24(); virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void unk28(); virtual void unk29(); virtual void unk2A(); virtual void unk2B();
    virtual void unk2C(); virtual void unk2D(); virtual void unk2E(); virtual void unk2F();
    virtual void unk30(); virtual void unk31(); virtual void unk32(); virtual void unk33();
    virtual void unk34(); virtual void unk35(); virtual void unk36(); virtual void unk37();
    virtual void unk38(); virtual void unk39(); virtual void unk3A(); virtual void unk3B();
    virtual void unk3C(); virtual void unk3D(); virtual void unk3E(); virtual void unk3F();
    virtual void unk40(); virtual void unk41(); virtual void unk42(); virtual void unk43();
    virtual void unk44(); virtual void unk45(); virtual void unk46(); virtual void unk47();
    virtual void unk48(); virtual void unk49(); virtual void unk4A(); virtual void unk4B();
    virtual void unk4C(); virtual void unk4D(); virtual void unk4E(); virtual void unk4F();
    virtual void unk50(); virtual void unk51(); virtual void unk52(); virtual void unk53();
    virtual void unk54(); virtual void unk55(); virtual void unk56(); virtual void unk57();
    virtual void unk58(); virtual void unk59(); virtual void unk5A(); virtual void unk5B();
    virtual void unk5C(); virtual void unk5D(); virtual void unk5E(); virtual void unk5F();
    virtual void unk60(); virtual void unk61(); virtual void unk62(); virtual void unk63();
    virtual void unk64(); virtual void unk65(); virtual void unk66(); virtual void unk67();
    virtual void unk68(); virtual void unk69();
    virtual void SetFocusGroupMask(unsigned focusGroupMask);   // vtable +0x350
};

class MovieImpl;

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void setFocusGroupMask(const Value& result, Instances::fl_display::InteractiveObject* object, unsigned long focusGroupMask);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setFocusGroupMask" (method of the ActionScript class FocusManager)
void FocusManager::setFocusGroupMask(const Value& result, Instances::fl_display::InteractiveObject* obj, unsigned long mask)
{
    if (traits->GetVM().AreExtensionsEnabled() && obj)
        obj->pDispObj->SetFocusGroupMask(mask);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_setFocusGroupMask

// @f4 0x142415e80  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.cpp:41
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_setHitTestDisable {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void setHitTestDisable(const Value& result, Instances::fl_display::InteractiveObject* object, bool disable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setHitTestDisable" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::setHitTestDisable(const Value& result, Instances::fl_display::InteractiveObject* o, bool f)
{
    if (o && o->pDispObj && o->pDispObj->IsInteractiveObject())
        static_cast<GFx::InteractiveObject*>(o->pDispObj)->SetHitTestDisable(f);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_setHitTestDisable

// @f4 0x142415ec0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:121
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_setIMECandidateListStyle {
// src: PC_PDB_2019 0x142415ec0

namespace Scaleform {
namespace GFx {

class IMECandidateListStyle {
public:
    int32_t TextColor;
    int32_t BackgroundColor;
    int32_t IndexBackgroundColor;
    int32_t SelectedTextColor;
    int32_t SelectedBackgroundColor;
    int32_t SelectedIndexBackgroundColor;
    int32_t ReadingWindowTextColor;
    int32_t ReadingWindowBackgroundColor;
    int32_t FontSize;
    int32_t ReadingWindowFontSize;
    uint16_t Flags;

    IMECandidateListStyle() : Flags(0) {}
};

class MovieImpl {
public:
    void SetIMECandidateListStyle(const IMECandidateListStyle& style);
};

namespace AS3 {

class Value {
public:
    uint64_t unk00[4];
};

namespace Instances {
namespace fl_gfx {

class IMECandidateListStyle {
public:
    uint64_t unk00[8];
    int32_t textColor;
    int32_t backgroundColor;
    int32_t indexBackgroundColor;
    int32_t selectedTextColor;
    int32_t selectedBackgroundColor;
    int32_t selectedIndexBackgroundColor;
    int32_t readingWindowTextColor;
    int32_t readingWindowBackgroundColor;
    int32_t fontSize;
    int32_t readingWindowFontSize;
};

} // namespace fl_gfx
} // namespace Instances

namespace Classes {
namespace fl_gfx {

struct IMEManagerHolder {
    uint64_t unk00[2];
    MovieImpl* pMovie;
};

struct AS3MovieRoot {
    uint64_t unk00[90];
    IMEManagerHolder* pIMEManager;
};

struct AS3VM {
    uint64_t unk00[16];
    AS3MovieRoot* pMovieRoot;
};

class IMEEx {
public:
    uint64_t unk00[5];
    AS3VM* pVM;

    void setIMECandidateListStyle(const Value& result, Instances::fl_gfx::IMECandidateListStyle* pstyle);
};

void IMEEx::setIMECandidateListStyle(const Value& result, Instances::fl_gfx::IMECandidateListStyle* style) {
    IMECandidateListStyle st;
    MovieImpl* pmovie = pVM->pMovieRoot->pIMEManager->pMovie;
    if (!pmovie) {
        return;
    }
    if (style->textColor != -1) {
        st.Flags |= 1;
        st.TextColor = style->textColor;
    }
    if (style->backgroundColor != -1) {
        st.Flags |= 8;
        st.SelectedTextColor = style->backgroundColor;
    }
    if (style->backgroundColor != -1) {
        st.Flags |= 8;
        st.SelectedTextColor = style->backgroundColor;
    }
    if (style->indexBackgroundColor != -1) {
        st.Flags |= 0x40;
        st.FontSize = style->indexBackgroundColor;
    }
    if (style->selectedTextColor != -1) {
        st.Flags |= 2;
        st.BackgroundColor = style->selectedTextColor;
    }
    if (style->selectedBackgroundColor != -1) {
        st.Flags |= 0x10;
        st.SelectedBackgroundColor = style->selectedBackgroundColor;
    }
    if (style->selectedIndexBackgroundColor != -1) {
        st.Flags |= 4;
        st.IndexBackgroundColor = style->selectedIndexBackgroundColor;
    }
    if (style->readingWindowTextColor != -1) {
        st.Flags |= 0x20;
        st.SelectedIndexBackgroundColor = style->readingWindowTextColor;
    }
    if (style->readingWindowBackgroundColor != -1) {
        st.Flags |= 0x80;
        st.ReadingWindowTextColor = style->readingWindowBackgroundColor;
    }
    if (style->fontSize != -1) {
        st.Flags |= 0x100;
        st.ReadingWindowBackgroundColor = style->fontSize;
    }
    if (style->readingWindowFontSize != -1) {
        st.Flags |= 0x200;
        st.ReadingWindowFontSize = style->readingWindowFontSize;
    }
    pmovie->SetIMECandidateListStyle(st);
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_setIMECandidateListStyle

// @f4 0x142415ff0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:241
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setIMEEnabled {
// src: PC_PDB_2019 0x142415ff0

struct ASStringNode
{
    char pad[0x18];
    int32_t refCount;
};

struct VMError
{
    int32_t id;
    ASStringNode* message;
};

struct VMHandle
{
    char pad[0x80];
    void* vm;
};

struct AS3Object
{
    char pad[0x28];
    VMHandle* handle;
};

VMError* Scaleform_GFx_AS3_VM_Error_ctor(VMError* error, int32_t id, void* vm);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* vm, const VMError* error);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    uint32_t Flags;
    char pad1[4];
    char Bonus[8];
    char value[16];
};

class Class : public AS3Object
{
};

namespace Instances { namespace fl_text {

struct TextFieldImpl
{
    char pad[0xfc];
    uint32_t flags;
};

class TextField : public Class
{
public:
    char pad[0x30];
    TextFieldImpl* pImpl;  // 0x60
};

}}

namespace Classes { namespace fl_gfx {

class TextFieldEx : public Class
{
public:
    void setIMEEnabled(const AS3::Value& result, AS3::Instances::fl_text::TextField* textField, bool isEnabled);
};

}}

}}}

void Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setIMEEnabled(
    const Scaleform::GFx::AS3::Value& result,
    Scaleform::GFx::AS3::Instances::fl_text::TextField* textField,
    bool isEnabled)
{
    if (!textField)
    {
        void* vm = handle->vm;
        VMError error;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&error, 0x5e3, vm));
        ASStringNode* node = error.message;
        if (--node->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }

    if (!isEnabled)
        textField->pImpl->flags |= 0x800;
    else
        textField->pImpl->flags &= ~0x800;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setIMEEnabled

// @f4 0x142416290  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:540
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setInactiveSelectionBkgColor {
struct Counted
{
	char pad[0x18];
	int refCount;
};

struct Handle
{
	char pad[8];
	Counted* obj;
};

struct Ctx
{
	char pad[0x3c0];
	char flag;
};

struct Traits
{
	char pad[0x80];
	Ctx* ctx;
};

struct TextFieldEx
{
	char pad[0x28];
	Traits* pTraits;
};

struct Target
{
	char pad[0x98];
	int value;
};

struct Sub
{
	char pad[0xd8];
	Target* target;
};

struct Mid
{
	char pad[0xe0];
	Sub* sub;
};

struct TextField
{
	char pad[0x60];
	Mid* pDispObj;
};

Handle* Scaleform_GFx_AS3_VM_Error_ctor(Handle* out, int id, void* ctx);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* ctx, Handle* h);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counted* obj);
void Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors(Target* t, void* a, TextField* b, int value);

void Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setInactiveSelectionBkgColor(TextFieldEx* self, void* result, TextField* textField, unsigned long selColor)
{
	if (!textField) {
		Ctx* ctx = self->pTraits->ctx;
		Handle tmp;
		Scaleform_GFx_AS3_VM_ThrowArgumentError(ctx, Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x5e3, ctx));
		Counted* c = tmp.obj;
		if (--c->refCount == 0)
			Scaleform_GFx_ASStringNode_ReleaseNode(c);
		return;
	}
	if (self->pTraits->ctx->flag) {
		Target* t = textField->pDispObj->sub->target;
		if (t) {
			t->value = selColor;
			Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors(t, result, textField, selColor);
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setInactiveSelectionBkgColor

// @f4 0x1424163b0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:439
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_setModalClip {
namespace Scaleform { namespace GFx {

class Sprite;

class MovieImpl
{
public:
    void SetModalClip(Sprite* clip, unsigned controllerIdx);   // sets the modal clip of the focus group of a controller
};

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class Sprite
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    GFx::Sprite* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void setModalClip(const Value& result, Instances::fl_display::Sprite* clip, unsigned long controllerIdx);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setModalClip" (method of the ActionScript class FocusManager)
void FocusManager::setModalClip(const Value& result, Instances::fl_display::Sprite* mc, unsigned long controllerIdx)
{
    VM& vm = traits->GetVM();
    if (vm.AreExtensionsEnabled()) {
        MovieImpl* movie = vm.GetMovieRoot().GetMovieImpl();
        if (mc)
            movie->SetModalClip(mc->pDispObj, controllerIdx);
        else
            movie->SetModalClip(NULL, controllerIdx);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_setModalClip

// @f4 0x1424163f0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:153
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_setMouseCursorType {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Extensions;
struct Traits;
struct Object3;

struct Extensions
{
    uint8_t pad0[0x28];
    Traits* pTraits; // +0x28
    void setMouseCursorType(void* apArg2, void* apArg3, unsigned long apArg4);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void Scaleform_GFx_AS3_MovieRoot_SetMouseCursorType(void*, void*, int);

void Extensions::setMouseCursorType(void* result, void* cursor, unsigned long mouseIndex)
{
    Scaleform_GFx_AS3_MovieRoot_SetMouseCursorType(pTraits->m80->m2d0, cursor, mouseIndex);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_setMouseCursorType

// @f4 0x142416410  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:371
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setNoTranslate {
struct Shared {
    char pad[0x18];
    int refCount;
};

struct Temp {
    void* pad0;
    Shared* shared;
};

struct Traits {
    char pad[0x80];
    void* settings;
};

struct TextFieldEx {
    char pad[0x28];
    Traits* pTraits;
};

struct Flags {
    char pad[0xfc];
    uint32_t flags;
};

struct TextField {
    char pad[0x60];
    Flags* pDispObj;
};

Temp* Scaleform_GFx_AS3_VM_Error_ctor(Temp* out, int id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* arg, Temp* text);
void Scaleform_GFx_ASStringNode_ReleaseNode(Shared* shared);

void Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setNoTranslate(TextFieldEx* self, void* result, TextField* textField, bool noTranslate)
{
    if (!textField) {
        void* settings = self->pTraits->settings;
        Temp temp;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(settings, Scaleform_GFx_AS3_VM_Error_ctor(&temp, 0x5e3, settings));
        Shared* shared = temp.shared;
        if (--shared->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    Flags* state = textField->pDispObj;
    if (noTranslate)
        state->flags |= 8;
    else
        state->flags &= ~8u;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setNoTranslate

// @f4 0x142416480  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:88
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_setRendererFloat {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void SetRendererFloat(float number);
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void setRendererFloat(const Value& result, Instances::fl_display::DisplayObject* object, double number);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setRendererFloat" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::setRendererFloat(const Value& result, Instances::fl_display::DisplayObject* o, double f)
{
    if (o)
        o->pDispObj->SetRendererFloat(static_cast<float>(f));
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_setRendererFloat

// @f4 0x1424164a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:62
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_setRendererString {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void SetRendererString(const char* text);
};

struct ASStringNode
{
    const char* data;
};

class ASString
{
public:
    const char* ToCStr() const { return node->data; }

    ASStringNode* node;
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class DisplayObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class DisplayObjectEx
{
public:
    void setRendererString(const Value& result, Instances::fl_display::DisplayObject* object, const ASString& text);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setRendererString" (method of the ActionScript class DisplayObjectEx)
void DisplayObjectEx::setRendererString(const Value& result, Instances::fl_display::DisplayObject* o, const ASString& s)
{
    if (o)
        o->pDispObj->SetRendererString(s.ToCStr());
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_setRendererString

// @f4 0x1424164c0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:466
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setSelectionBkgColor {
struct Shared {
    char pad[0x18];
    int refCount;
};

struct Temp {
    void* pad0;
    Shared* shared;
};

struct EditorKit {
    char pad[0x90];
    uint32_t selectionBkgColor;
    void Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors() throw();
};

struct Obj3 { char pad[0xd8]; EditorKit* kit; };
struct Obj2 { char pad[0xe0]; Obj3* inner; };
struct TextField { char pad[0x60]; Obj2* info; };

struct LocalVM {
    char pad[0x3c0];
    char isAvailable;
};

struct Traits {
    char pad[0x80];
    LocalVM* vm;
};

struct TextFieldEx {
    char pad[0x28];
    Traits* services;
    void Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setSelectionBkgColor(void* result, TextField* textField, unsigned long selColor);
};

Temp* Scaleform_GFx_AS3_VM_Error_ctor(Temp* out, int id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* arg, Temp* text);
void Scaleform_GFx_ASStringNode_ReleaseNode(Shared* shared);

void TextFieldEx::Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setSelectionBkgColor(void* result, TextField* textField, unsigned long selColor)
{
    if (!textField) {
        LocalVM* vm = services->vm;
        Temp temp;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&temp, 0x5e3, vm));
        Shared* shared = temp.shared;
        if (--shared->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    if (services->vm->isAvailable) {
        EditorKit* kit = textField->info->inner->kit;
        if (kit) {
            kit->selectionBkgColor = selColor;
            kit->Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setSelectionBkgColor

// @f4 0x142416550  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:429
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setSelectionTextColor {
struct RefObj
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct LocalHandle
{
    void* unk00;
    RefObj* refObj;
};

struct Service
{
    uint8_t unk00[0x3c0];
    uint8_t flag;
};

struct Traits
{
    uint8_t unk00[0x80];
    Service* service;
};

struct TextFieldEx
{
    uint8_t unk00[0x28];
    Traits* pTraits;
};

struct Target
{
    uint8_t unk00[0x94];
    uint32_t field94;
};

struct Holder
{
    uint8_t unk00[0xd8];
    Target* target;
};

struct MidObject
{
    uint8_t unk00[0xe0];
    Holder* holder;
};

struct TextField
{
    uint8_t unk00[0x60];
    MidObject* pDispObj;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(LocalHandle* local, uint32_t id, Service* service);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(Service* service, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj* obj);
void Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors(Target* target, void* arg2, TextField* arg3, uint32_t value);

void Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setSelectionTextColor(TextFieldEx* context, void* arg2, TextField* textField, unsigned long selColor)
{
    if (textField == 0)
    {
        Service* service = context->pTraits->service;
        LocalHandle local;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&local, 0x5e3, service);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(service, result);
        RefObj* refObj = local.refObj;
        if (--refObj->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(refObj);
    }
    else
    {
        if (context->pTraits->service->flag == 0)
            return;
        Target* target = textField->pDispObj->holder->target;
        if (target == 0)
            return;
        target->field94 = selColor;
        return Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors(target, arg2, textField, selColor);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setSelectionTextColor

// @f4 0x142416740  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_interactiveobjectex.cpp:63
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_setTopmostLevel {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

class MovieImpl
{
public:
    void AddTopmostLevelCharacter(InteractiveObject* character);
    void RemoveTopmostLevelCharacter(DisplayObjectBase* character);
};

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void setTopmostLevel(const Value& result, Instances::fl_display::InteractiveObject* object, bool topmost);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setTopmostLevel" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::setTopmostLevel(const Value& result, Instances::fl_display::InteractiveObject* o, bool f)
{
    if (o && o->pDispObj && o->pDispObj->IsInteractiveObject()) {
        GFx::InteractiveObject* character = static_cast<GFx::InteractiveObject*>(o->pDispObj);
        character->SetTopmostLevelFlag(f);
        if (character->IsTopmostLevelFlagSet())
            traits->GetVM().GetMovieRoot().GetMovieImpl()->AddTopmostLevelCharacter(character);
        else
            traits->GetVM().GetMovieRoot().GetMovieImpl()->RemoveTopmostLevelCharacter(character);
    }
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_InteractiveObjectEx_setTopmostLevel

// @f4 0x142416b80  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepad.cpp:68
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_supportsAnalogEvents {
void Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_supportsAnalogEvents(void*, unsigned char* result)
{
    *result = 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_supportsAnalogEvents

// @f4 0x1424173b0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_xvalueGet {
struct GamePadAnalogEvent
{
    unsigned char unknown[0x68];
    unsigned __int64 XValue;
    void xvalueGet(unsigned __int64* result) const;
};

void GamePadAnalogEvent::xvalueGet(unsigned __int64* result) const
{
    *result = XValue;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_xvalueGet

// @f4 0x1424173c0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:107
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_xvalueSet {
struct Record
{
    unsigned char unknown[0x68];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_xvalueSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_xvalueSet

// @f4 0x1424173d0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:116
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_yvalueGet {
struct GamePadAnalogEvent
{
    unsigned char unknown[0x70];
    unsigned __int64 YValue;
    void yvalueGet(unsigned __int64* result) const;
};

void GamePadAnalogEvent::yvalueGet(unsigned __int64* result) const
{
    *result = YValue;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_yvalueGet

// @f4 0x1424173e0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:124
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_yvalueSet {
struct Record
{
    unsigned char unknown[0x70];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_yvalueSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_yvalueSet

// @f4 0x142b36c80  Scaleform/kernel/sf_hash.h:1209
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142b36cc0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:259
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_enabledGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_1()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_1 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_enabledGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_1

// @f4 0x142b36cf0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:261
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_noInvisibleAdvanceGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_3()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_noInvisibleAdvanceGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_3

// @f4 0x142b36d20  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:268
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_numControllersGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_numControllersGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_10

// @f4 0x142b36d50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:269
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_visibleRectGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_visibleRectGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Extensions_11

// @f4 0x142b36d80  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:270
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_12 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_isScaleformGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_12()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_12 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_isScaleformGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_Extensions_12

// @f4 0x142b36db0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:480
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_alwaysEnableArrowKeysGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_1()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_1 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_alwaysEnableArrowKeysGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_1

// @f4 0x142b36de0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:482
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_disableFocusKeysGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_3()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_disableFocusKeysGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_3

// @f4 0x142b36e10  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:487
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_numFocusGroupsGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_numFocusGroupsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_FocusManager_8

// @f4 0x142b36e40  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepad.cpp:86
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GamePad {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_supportsAnalogEvents();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GamePad)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GamePad()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GamePad = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_GamePad_supportsAnalogEvents;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GamePad

// @f4 0x142b36e70  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:44
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_controllerIdxGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_controllerIdxGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_2_ulong

// @f4 0x142b36ea0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:46
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_xvalueGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_4 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_xvalueGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_4

// @f4 0x142b36ed0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:48
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_6 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_yvalueGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_6()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_6 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_yvalueGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_6

// @f4 0x142b36f00  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_clone_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_Event

// @f4 0x142b36f30  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:51
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_toString();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GamePadAnalogEvent_9

// @f4 0x142b36f60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_gamepadanalogevent.cpp:42
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_gfx_GamePadAnalogEvent_codeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_GamePadAnalogEvent_0_ulong

// @f4 0x142b36f90  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:262
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_GetOSVersion();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_GetOSVersion;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_3

// @f4 0x142b36fc0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:263
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_GetCompositionString();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_GetCompositionString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_IMEEx_4

// @f4 0x142b36ff0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:259
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_getIMECandidateListStyle();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_getIMECandidateListStyle;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMECandidateListStyle

// @f4 0x142b37020  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:142
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_actionVerboseGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_1()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_1 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_actionVerboseGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_1

// @f4 0x142b37050  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:144
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getStackTrace();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getStackTrace;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_3

// @f4 0x142b37080  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:145
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getCodeFileName();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getCodeFileName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_gfx_SystemEx_4

// @f4 0x142b370b0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:146
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getCodeFileNames();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getCodeFileNames;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SystemEx_Array

// @f4 0x142b370e0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:122
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_isBatchingDisabled();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_isBatchingDisabled;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_DisplayObject

// @f4 0x142b37110  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:124
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererString();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_3()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_3

// @f4 0x142b37140  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_displayobjectex.cpp:126
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_5 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererFloat();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_5()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_5 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_DisplayObjectEx_getRendererFloat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_5

// @f4 0x142b37170  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:260
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_noInvisibleAdvanceSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_noInvisibleAdvanceSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_2

// @f4 0x142b371a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:265
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getMouseCursorType();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getMouseCursorType;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions

// @f4 0x142b371d0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:266
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_8 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getEdgeAAMode();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_8()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_8 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_getEdgeAAMode;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_8

// @f4 0x142b37200  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:258
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_enabledSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_Extensions_enabledSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_0

// @f4 0x142b37230  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:481
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_disableFocusKeysSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_disableFocusKeysSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_2

// @f4 0x142b37260  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:486
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_InteractiveObject {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getFocus();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_InteractiveObject)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_InteractiveObject()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_InteractiveObject = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getFocus;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_InteractiveObject

// @f4 0x142b37290  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:489
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getFocusGroupMask();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_10()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_10 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getFocusGroupMask;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_10

// @f4 0x142b372c0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:479
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_alwaysEnableArrowKeysSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_alwaysEnableArrowKeysSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_0

// @f4 0x142b372f0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:491
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_12 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getControllerFocusGroup();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_12()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_12 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getControllerFocusGroup;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_12

// @f4 0x142b37320  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:492
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_13 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getControllerMaskByFocusGroup();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_13()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_13 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getControllerMaskByFocusGroup;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_13
