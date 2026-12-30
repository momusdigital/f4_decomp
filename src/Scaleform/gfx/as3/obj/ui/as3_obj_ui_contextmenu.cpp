// Functions of Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/AnimationContext.h"
#include "shared/CallContext.h"
#include "shared/CallState.h"
#include "shared/Counted.h"
#include "shared/CreatedObject.h"
#include "shared/Less.h"
#include "shared/Matrix3x4.h"
#include "shared/NativeBaseA.h"
#include "shared/NativeBaseB.h"
#include "shared/ResultSlot.h"
#include "shared/ResultValue.h"

// @f4 0x142402180  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keylocation.cpp:68
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_KeyLocationCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class KeyLocation
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyLocation(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_vftable;
    }
    static Pickable<KeyLocation> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class KeyLocation;
}}

namespace Classes { namespace fl_ui {
class KeyLocation
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t LEFT;
    uint32_t NUM_PAD;
    uint32_t RIGHT;
    uint32_t STANDARD;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    KeyLocation(ClassTraits::fl_ui::KeyLocation& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_vftable;
        LEFT = 1;
        NUM_PAD = 3;
        RIGHT = 2;
        STANDARD = 0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10450 (TypeInfo "KeyLocation", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::KeyLocation> ClassTraits::fl_ui::KeyLocation::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<KeyLocation> ctr(new (mh) KeyLocation(vm, Scaleform_GFx_AS3_fl_ui_KeyLocationCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::KeyLocation> itr(static_cast<InstanceTraits::fl_ui::KeyLocation*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_ui_KeyLocationCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::KeyLocation> cl(new (mh) Classes::fl_ui::KeyLocation(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_MakeClassTraits

// @f4 0x142402270  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:177
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_ContextMenuCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenu
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenu(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_vftable;
    }
    static Pickable<ContextMenu> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenu
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenu(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_vftable;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenu;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12308 (TypeInfo "ContextMenu", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenu> ClassTraits::fl_ui::ContextMenu::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenu> ctr(new (mh) ContextMenu(vm, Scaleform_GFx_AS3_fl_ui_ContextMenuCI));
    Pickable<InstanceTraits::fl_ui::ContextMenu> itr(new (mh) InstanceTraits::fl_ui::ContextMenu(vm, Scaleform_GFx_AS3_fl_ui_ContextMenuCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_MakeClassTraits

// @f4 0x142402350  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:136
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_MouseCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_ui_Mouse_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Mouse
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Mouse(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_vftable;
    }
    static Pickable<Mouse> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Mouse;
}}

namespace Classes { namespace fl_ui {
class Mouse
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Mouse(ClassTraits::fl_ui::Mouse& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_ui_Mouse_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10510 (TypeInfo "Mouse", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Mouse> ClassTraits::fl_ui::Mouse::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Mouse> ctr(new (mh) Mouse(vm, Scaleform_GFx_AS3_fl_ui_MouseCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Mouse> itr(static_cast<InstanceTraits::fl_ui::Mouse*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_ui_MouseCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::Mouse> cl(new (mh) Classes::fl_ui::Mouse(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_MakeClassTraits

// @f4 0x142402440  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ContextMenuBuiltInItems {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_ContextMenuBuiltInItems(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems(holder->value_VNumber + Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ContextMenuBuiltInItems

// @f4 0x1424024f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_ui_Keyboard {
struct Keyboard : NativeBaseA, NativeBaseB
{
};

extern void (Keyboard::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Keyboard)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t Bonus;
    Keyboard* value_VNumber;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Keyboard_0(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->value_VNumber->*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Keyboard)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_ui_Keyboard

// @f4 0x142402610  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Keyboard_1 {
struct Keyboard : NativeBaseA, NativeBaseB
{
};

extern void (Keyboard::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_1)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t Bonus;
    Keyboard* value_VNumber;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Keyboard_1(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->value_VNumber->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_1)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Keyboard_1

// @f4 0x142402680  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_ContextMenu_Array {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_ContextMenu_Array(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array(holder->value_VNumber + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_ContextMenu_Array

// @f4 0x142402730  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Keyboard_2 {
struct Keyboard : NativeBaseA, NativeBaseB
{
};

extern void (Keyboard::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_2)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t Bonus;
    Keyboard* value_VNumber;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Keyboard_2(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->value_VNumber->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_2)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Keyboard_2

// @f4 0x142402950  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Mouse_1 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1_at_8;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Mouse_1(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->RefCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Mouse_1

// @f4 0x1424029c0  Scaleform/gfx/as3/as3_marshalling.h:2626
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_ContextMenu_5(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5_at_8, apD);
}

// @f4 0x1424029e0  Scaleform/gfx/as3/as3_marshalling.h:2626
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Mouse_2(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2_at_8, apD);
}

// @f4 0x142402a00  Scaleform/gfx/as3/as3_marshalling.h:2626
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Mouse_3(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3_at_8, apD);
}

// @f4 0x142402a20  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mousecursor.cpp:70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_MouseCursorCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class MouseCursor
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursor(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_vftable;
    }
    static Pickable<MouseCursor> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class MouseCursor;
}}

namespace Classes { namespace fl_ui {
class MouseCursor
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* ARROW;
    const char* AUTO;
    const char* BUTTON;
    const char* HAND;
    const char* IBEAM;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursor(ClassTraits::fl_ui::MouseCursor& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_vftable;
        ARROW = "arrow";
        AUTO = "auto";
        BUTTON = "button";
        HAND = "hand";
        IBEAM = "ibeam";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10630 (TypeInfo "MouseCursor", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::MouseCursor> ClassTraits::fl_ui::MouseCursor::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseCursor> ctr(new (mh) MouseCursor(vm, Scaleform_GFx_AS3_fl_ui_MouseCursorCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::MouseCursor> itr(static_cast<InstanceTraits::fl_ui::MouseCursor*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_ui_MouseCursorCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::MouseCursor> cl(new (mh) Classes::fl_ui::MouseCursor(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_MakeClassTraits

// @f4 0x142402b40  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:607
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_KeyboardCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Keyboard
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Keyboard(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_vftable;
    }
    static Pickable<Keyboard> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Keyboard;
}}

namespace Classes { namespace fl_ui {
class Keyboard;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f10708 (TypeInfo "Keyboard", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Keyboard> ClassTraits::fl_ui::Keyboard::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Keyboard> ctr(new (mh) Keyboard(vm, Scaleform_GFx_AS3_fl_ui_KeyboardCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Keyboard> itr(static_cast<InstanceTraits::fl_ui::Keyboard*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_ui_KeyboardCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x668, 0);
    if (cl)
        Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_MakeClassTraits

// @f4 0x142402c20  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:175
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_MultitouchCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class Multitouch
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Multitouch(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_vftable;
    }
    static Pickable<Multitouch> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class Multitouch;
}}

namespace Classes { namespace fl_ui {
class Multitouch
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Multitouch(ClassTraits::fl_ui::Multitouch& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f11ee0 (TypeInfo "Multitouch", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::Multitouch> ClassTraits::fl_ui::Multitouch::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Multitouch> ctr(new (mh) Multitouch(vm, Scaleform_GFx_AS3_fl_ui_MultitouchCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::Multitouch> itr(static_cast<InstanceTraits::fl_ui::Multitouch*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_ui_MultitouchCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::Multitouch> cl(new (mh) Classes::fl_ui::Multitouch(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_MakeClassTraits

// @f4 0x142402d10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_ui_Multitouch {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch_at_8;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Multitouch_ASString(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->RefCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_ui_Multitouch

// @f4 0x142402e80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Multitouch_long {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Multitouch_2(void* unused, VM* vm, Source* obj, Value* record)
{
    Lookup args;
    args.context = vm;
    args.record = record;
    args.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long_at_8) + obj->offset, &args.code);
    if (args.context->disabled == 0) {
        Value* target = args.record;
        unsigned int code = args.code;
        unsigned int flags = target->Flags;
        target->Flags = (flags & 0xffffffe2) | 2;
        VU result;
        result.VS__1_VInt = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Multitouch_long

// @f4 0x142402ef0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Multitouch_Vector_String {
struct ScriptObject
{
    const void* dispatch;
    uintptr_t collector;
    ScriptObject* next;
    ScriptObject* previous;
    volatile uint32_t referenceState;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ScriptObject* object);

struct ScriptReference
{
    ScriptObject* object;

    void Release()
    {
        ScriptObject* target = object;
        if (target && !(reinterpret_cast<uintptr_t>(target) & 1))
        {
            const uint32_t state = target->referenceState;
            if (state & 0x3fffff)
            {
                target->referenceState = state - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
            }
        }
    }

    ScriptReference Copy() const
    {
        ScriptReference copy = { object };
        if (copy.object)
        {
            ++copy.object->referenceState;
            copy.object->referenceState &= 0x8fbfffff;
        }
        return copy;
    }
};

struct VM
{
    std::aligned_storage<0xa8, 8>::type state;
    bool cancelled;
};

struct ResultReceiver;

struct Value
{
    const void* dispatch;
    uint64_t Bonus;
    char* value_VNumber;
};

struct ScriptCallbackState
{
    VM* load;
    ResultReceiver* receiver;
    ScriptReference result;
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String)(void* receiver, ScriptReference* result);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(ResultReceiver* receiver, ScriptObject* object);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String(void* unusedContext, VM* vm, const Value* obj, ResultReceiver* receiver)
{
    ScriptCallbackState args = { vm, receiver, { 0 } };
    Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String(obj->value_VNumber + Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String_at_8, &args.result);
    if (!args.load->cancelled)
    {
        ResultReceiver* destination = args.receiver;
        ScriptReference result = args.result.Copy();
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(destination, result.object);
        result.Release();
    }
    args.result.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Multitouch_Vector_String

// @f4 0x142402fa0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Multitouch_4 {
struct Multitouch : NativeBaseA, NativeBaseB
{
};

extern void (Multitouch::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_4)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t Bonus;
    Multitouch* value_VNumber;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_Multitouch_4(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->value_VNumber->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_4)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Multitouch_4

// @f4 0x142403010  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Multitouch_5 {
struct Multitouch : NativeBaseA, NativeBaseB
{
};

extern void (Multitouch::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_5)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t Bonus;
    Multitouch* value_VNumber;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_Multitouch_5(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->value_VNumber->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_5)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_ui_Multitouch_5

// @f4 0x142403080  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouchinputmode.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_MultitouchInputModeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_ui_MultitouchInputMode_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class MultitouchInputMode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MultitouchInputMode(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_vftable;
    }
    static Pickable<MultitouchInputMode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class MultitouchInputMode;
}}

namespace Classes { namespace fl_ui {
class MultitouchInputMode
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* GESTURE;
    const char* NONE;
    const char* TOUCH_POINT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MultitouchInputMode(ClassTraits::fl_ui::MultitouchInputMode& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_ui_MultitouchInputMode_vftable;
        GESTURE = "gesture";
        NONE = "none";
        TOUCH_POINT = "touchPoint";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12258 (TypeInfo "MultitouchInputMode", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::MultitouchInputMode> ClassTraits::fl_ui::MultitouchInputMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MultitouchInputMode> ctr(new (mh) MultitouchInputMode(vm, Scaleform_GFx_AS3_fl_ui_MultitouchInputModeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::MultitouchInputMode> itr(static_cast<InstanceTraits::fl_ui::MultitouchInputMode*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_ui_MultitouchInputModeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_ui::MultitouchInputMode> cl(new (mh) Classes::fl_ui::MultitouchInputMode(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_MakeClassTraits

// @f4 0x142403190  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.cpp:101
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuBuiltInItems
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuBuiltInItems(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_vftable;
    }
    static Pickable<ContextMenuBuiltInItems> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuBuiltInItems
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuBuiltInItems(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_vftable;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenuBuiltInItems;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12060 (TypeInfo "ContextMenuBuiltInItems", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuBuiltInItems> ClassTraits::fl_ui::ContextMenuBuiltInItems::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuBuiltInItems> ctr(new (mh) ContextMenuBuiltInItems(vm, Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsCI));
    Pickable<InstanceTraits::fl_ui::ContextMenuBuiltInItems> itr(new (mh) InstanceTraits::fl_ui::ContextMenuBuiltInItems(vm, Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_MakeClassTraits

// @f4 0x142403270  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuitem.cpp:70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_ContextMenuItemCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuItem
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuItem(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_vftable;
    }
    static Pickable<ContextMenuItem> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuItem;
}}

namespace Classes { namespace fl_ui {
class ContextMenuItem;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f12368 (TypeInfo "ContextMenuItem", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuItem> ClassTraits::fl_ui::ContextMenuItem::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuItem> ctr(new (mh) ContextMenuItem(vm, Scaleform_GFx_AS3_fl_ui_ContextMenuItemCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_ui::ContextMenuItem> itr(static_cast<InstanceTraits::fl_ui::ContextMenuItem*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_ui_ContextMenuItemCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_MakeClassTraits

// @f4 0x142403350  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.cpp:95
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_ui_ContextMenuClipboardItemsCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_ui {
class ContextMenuClipboardItems
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuClipboardItems(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_vftable;
    }
    static Pickable<ContextMenuClipboardItems> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_ui {
class ContextMenuClipboardItems
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ContextMenuClipboardItems(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_vftable;
    }
};
}}

namespace Classes { namespace fl_ui {
class ContextMenuClipboardItems;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f120c0 (TypeInfo "ContextMenuClipboardItems", package "flash.ui"; its factory slot is this function)
Pickable<ClassTraits::fl_ui::ContextMenuClipboardItems> ClassTraits::fl_ui::ContextMenuClipboardItems::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ContextMenuClipboardItems> ctr(new (mh) ContextMenuClipboardItems(vm, Scaleform_GFx_AS3_fl_ui_ContextMenuClipboardItemsCI));
    Pickable<InstanceTraits::fl_ui::ContextMenuClipboardItems> itr(new (mh) InstanceTraits::fl_ui::ContextMenuClipboardItems(vm, Scaleform_GFx_AS3_fl_ui_ContextMenuClipboardItemsCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_MakeClassTraits

// @f4 0x142403430  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_ContextMenu(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}

// @f4 0x142403450  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ContextMenuBuiltInItems {
struct ScriptValue
{
    ScriptValue* Scaleform_GFx_AS3_Value_operator_assign_ContextMenuBuiltInItems(const ScriptValue& source);
};

void Scaleform_GFx_AS3_Value_Pick_Object(ScriptValue* value, const ScriptValue& source);

ScriptValue* ScriptValue::Scaleform_GFx_AS3_Value_operator_assign_ContextMenuBuiltInItems(const ScriptValue& v)
{
    Scaleform_GFx_AS3_Value_Pick_Object(this, v);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ContextMenuBuiltInItems

// @f4 0x142403470  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ContextMenuClipboardItems {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_ContextMenuClipboardItems(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ContextMenuClipboardItems

// @f4 0x1424034a0  Scaleform/gfx/as3/as3_vm.h:2400
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_fl_ui {
void Scaleform_GFx_AS3_VM_constructBuiltinObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 Scaleform_GFx_AS3_VM_ConstructBuiltinObject_fl_ui(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 pobj, unsigned __int64 gname, unsigned int argc, unsigned __int64 argv)
{
	Scaleform_GFx_AS3_VM_constructBuiltinObject(auiArg0, auiArg1, pobj, gname, (unsigned int)argc, argv);
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_fl_ui

// @f4 0x1424034d0  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_fl_ui {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI[];

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* a_value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* a_value);

void Scaleform_GFx_AS3_Convert_fl_ui(void* vm, unsigned __int64* to, void* from)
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
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI, &value, from);
    *to = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value); else Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_fl_ui

// @f4 0x142403600  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_ContextMenu {
// Scaleform_GFx_AS3_Value_Pick_ContextMenu: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_ContextMenu(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_ContextMenu

// @f4 0x142403610  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_ContextMenuBuiltInItems {
// Scaleform_GFx_AS3_Value_Pick_ContextMenuBuiltInItems: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_ContextMenuBuiltInItems(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_ContextMenuBuiltInItems

// @f4 0x142403620  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_ContextMenuClipboardItems {
// Scaleform_GFx_AS3_Value_Pick_ContextMenuClipboardItems: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_ContextMenuClipboardItems(void* a_first, void* v, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, v, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_ContextMenuClipboardItems

// @f4 0x142403630  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_fl_ui {
// Scaleform AS3 value (src: Scaleform GFx 4 SDK layout): kind in the low 5 flag bits, weak-reference bit 9.
class Value
{
public:
    Value() throw() : flags(0), bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kNamespace = 9
    };

    KindType GetKind() const { return KindType(flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void Release()
    {
        if (IsWeakRef())
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }

    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();   // ReleaseInternal
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef() throw();   // ReleaseWeakRef

    uint32_t flags;     // 0x00
    void* bonus;        // 0x08
    void* value_VNumber;       // 0x10
    void* value_VS__2;        // 0x18
};

extern char Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI;   // target type info for the conversion

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, void* type, Value* result, const Value* source) throw();

// Converts argument index (if present) to the target type and stores the object pointer.
void Scaleform_GFx_AS3_ReadArg_fl_ui(void* vm, uint32_t n, void** result, uint32_t argc, const Value* argv)
{
    if (argc > n)
    {
        Value value;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI, &value, &argv[n]);
        *result = value.value_VNumber;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_fl_ui

// @f4 0x1424036a0  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_ui {
// Scripted value holder: type tag first, then the managing interface and the payload.
struct ScaleformValue
{
    uint32_t type;
    void* objectInterface;
    void* data;
    uint64_t dataAux;

    ScaleformValue() : type(0), objectInterface(0) {}
    int GetKind() const { return type & 0x1f; }
    bool IsDisplayObject() const { return (type >> 9) & 1; }
    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsDisplayObject())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
};

class ScaleformMemberName;
extern ScaleformMemberName Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI;

struct VM
{
    void* unk00;
    void Scaleform_GFx_AS3_Impl_CoerceInternal(ScaleformMemberName* name, ScaleformValue* value);
};

struct ValueReader
{
    void* unk00;
    ValueReader* Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_ui(VM* object, void** result);
};

// Reads one member of the object, hands back its payload and releases the value.
ValueReader* ValueReader::Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_ui(VM* vm, void** to)
{
    ScaleformValue r;
    vm->Scaleform_GFx_AS3_Impl_CoerceInternal(&Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI, &r);
    *to = r.data;
    r.Release();
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_ui

// @f4 0x142403720  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_ui {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct ContextMenuBuiltInItems
{
    void* vtable;
    void* _pRCC;
    void* pNext;
    unsigned long long flags;
    unsigned int RefCount;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, ContextMenuBuiltInItems* entry) throw();
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ContextMenuBuiltInItems* entry);

struct TaggedHandle
{
    ContextMenuBuiltInItems* entry;

    TaggedHandle(const TaggedHandle& other) : entry(other.entry) {}

    ~TaggedHandle()
    {
        ContextMenuBuiltInItems* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (ContextMenuBuiltInItems*)((char*)current - 1);
            } else {
                unsigned int count = current->RefCount;
                if (count & 0x3FFFFF) {
                    current->RefCount = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(current);
                }
            }
        }
    }
};

struct HandleSink
{
    HandleSink* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_ui(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_ui(void* to, TaggedHandle from)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(to, from.entry);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_ui

// @f4 0x142403830  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_ui {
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

extern char Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_ui(Record* self, uint64_t vm, uint64_t second, int argc, uint64_t argv, uint64_t* da) {
    self->first = vm;
    self->second = second;
    self->third = *da;
    if (argc != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_ui_ContextMenuBuiltInItemsTI, &result, argv);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_ui

// @f4 0x1424038c0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:170
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_ctor

// @f4 0x1424038f0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:148
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_ctor

// @f4 0x142403920  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:58
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_ctor

// @f4 0x142403950  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.cpp:94
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_ctor

// @f4 0x142403980  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.cpp:72
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_ctor

// @f4 0x1424039b0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.cpp:45
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_ctor {
struct ContextMenuBuiltInItems
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned int u44;
};
extern void* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(ContextMenuBuiltInItems* apThis);

ContextMenuBuiltInItems* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_ctor(ContextMenuBuiltInItems* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_vftable;
	apThis->u40 = 0x1010101;
	apThis->u44 = 0x1010101;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_ctor

// @f4 0x1424039e0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.cpp:88
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_ctor

// @f4 0x142403a10  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.cpp:66
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_ctor

// @f4 0x142403a40  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.cpp:42
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_ctor {
struct ContextMenuClipboardItems
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned char selectAll;
};
extern void* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(ContextMenuClipboardItems* apThis);

ContextMenuClipboardItems* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_ctor(ContextMenuClipboardItems* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_vftable;
	apThis->u40 = 0;
	apThis->selectAll = 1;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_ctor

// @f4 0x142403a70  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuitem.cpp:63
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_ctor {
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_vftable[];

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void* object);

// Runs the base constructor, then installs the derived vtable.
void* Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_ctor(void* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(object);
    *static_cast<const void* const**>(object) = Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_ctor

// @f4 0x142403aa0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keylocation.cpp:61
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_ctor

// @f4 0x142403ad0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keylocation.cpp:39
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_ctor {
struct KeyLocation
{
	void** pVtable;
	char pad08[0x48];
	unsigned int LEFT;
	unsigned int NUM_PAD;
	unsigned __int64 u58;
};
extern void* Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_vftable[];
void Scaleform_GFx_AS3_Class_ctor(KeyLocation* apThis);

KeyLocation* Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_ctor(KeyLocation* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_vftable;
	apThis->LEFT = 1;
	apThis->NUM_PAD = 3;
	apThis->u58 = 2;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_ctor

// @f4 0x142403b10  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:600
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_ctor

// @f4 0x142403b40  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:280
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_ctor {
struct Keyboard;
struct ClassTraits;
extern void Scaleform_GFx_AS3_Class_ctor(Keyboard*, ClassTraits*);
extern const void* const Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_vftable[];

struct Keyboard {
    const void* dispatch;
    void* _pRCC;
    void* collectorLinks[2];
    unsigned RefCount;
    ClassTraits* pTraits;
    void* DynAttrs;
    void* pUserDataHolder;
    void* ParentClass;
    void* pPrototype;
    enum { A, ALTERNATE, B, BACKQUOTE, BACKSLASH, BACKSPACE, C, CAPS_LOCK };
    unsigned firstKeyCodes[8];
    const void* CharCodeStrings;
    enum { COMMA, COMMAND, CONTROL, D, DELETE, DOWN, E, END, ENTER, EQUAL, ESCAPE, F, F1, F10, F11, F12, F13, F14, F15, F2, F3, F4, F5, F6, F7, F8, F9, G, H, HOME, I, INSERT, J, K };
    unsigned remainingKeyCodes[34];
    const char* keyNames[72];
    enum { L, LEFT, LEFTBRACKET, M, MINUS, N, NUMBER_0, NUMBER_1, NUMBER_2, NUMBER_3, NUMBER_4, NUMBER_5, NUMBER_6, NUMBER_7, NUMBER_8, NUMBER_9, NUMPAD, NUMPAD_0, NUMPAD_1, NUMPAD_2, NUMPAD_3, NUMPAD_4, NUMPAD_5, NUMPAD_6, NUMPAD_7, NUMPAD_8, NUMPAD_9, NUMPAD_ADD, NUMPAD_DECIMAL, NUMPAD_DIVIDE, NUMPAD_ENTER, NUMPAD_MULTIPLY, NUMPAD_SUBTRACT, O, P, PAGE_DOWN, PAGE_UP, PERIOD, Q, QUOTE, R, RIGHT, RIGHTBRACKET, S, SEMICOLON, SHIFT, SLASH, SPACE };
    unsigned middleKeyCodes[48];
    const char* keyCharacters[72];
    enum { T, TAB, U, UP, V, W, X, Y, Z };
    unsigned lastKeyCodes[9];
    Keyboard* Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_ctor(ClassTraits* traits);
};

Keyboard* Keyboard::Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_ctor(ClassTraits* t) {
    Scaleform_GFx_AS3_Class_ctor(this, t);
    dispatch = Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_vftable;

    firstKeyCodes[A] = 0x41;
    firstKeyCodes[ALTERNATE] = 0x12;
    firstKeyCodes[B] = 0x42;
    firstKeyCodes[BACKQUOTE] = 0xc0;
    firstKeyCodes[BACKSLASH] = 0xdc;
    firstKeyCodes[BACKSPACE] = 8;
    firstKeyCodes[C] = 0x43;
    firstKeyCodes[CAPS_LOCK] = 0x14;
    CharCodeStrings = 0;
    remainingKeyCodes[COMMA] = 0xbc;
    remainingKeyCodes[COMMAND] = 0xf;
    remainingKeyCodes[CONTROL] = 0x11;
    remainingKeyCodes[D] = 0x44;
    remainingKeyCodes[DELETE] = 0x2e;
    remainingKeyCodes[DOWN] = 0x28;
    remainingKeyCodes[E] = 0x45;
    remainingKeyCodes[END] = 0x23;
    remainingKeyCodes[ENTER] = 0xd;
    remainingKeyCodes[EQUAL] = 0xbb;
    remainingKeyCodes[ESCAPE] = 0x1b;
    remainingKeyCodes[F] = 0x46;
    remainingKeyCodes[F1] = 0x70;
    remainingKeyCodes[F10] = 0x79;
    remainingKeyCodes[F11] = 0x7a;
    remainingKeyCodes[F12] = 0x7b;
    remainingKeyCodes[F13] = 0x7c;
    remainingKeyCodes[F14] = 0x7d;
    remainingKeyCodes[F15] = 0x7e;
    remainingKeyCodes[F2] = 0x71;
    remainingKeyCodes[F3] = 0x72;
    remainingKeyCodes[F4] = 0x73;
    remainingKeyCodes[F5] = 0x74;
    remainingKeyCodes[F6] = 0x75;
    remainingKeyCodes[F7] = 0x76;
    remainingKeyCodes[F8] = 0x77;
    remainingKeyCodes[F9] = 0x78;
    remainingKeyCodes[G] = 0x47;
    remainingKeyCodes[H] = 0x48;
    remainingKeyCodes[HOME] = 0x24;
    remainingKeyCodes[I] = 0x49;
    remainingKeyCodes[INSERT] = 0x2d;
    remainingKeyCodes[J] = 0x4a;
    remainingKeyCodes[K] = 0x4b;

    keyNames[0] = "Begin";
    keyNames[1] = "Break";
    keyNames[2] = "ClrDsp";
    keyNames[3] = "ClrLn";
    keyNames[4] = "Delete";
    keyNames[5] = "DelChr";
    keyNames[6] = "DelLn";
    keyNames[7] = "Down";
    keyNames[8] = "End";
    keyNames[9] = "Exec";
    keyNames[10] = "F1";
    keyNames[11] = "F10";
    keyNames[12] = "F11";
    keyNames[13] = "F12";
    keyNames[14] = "F13";
    keyNames[15] = "F14";
    keyNames[16] = "F15";
    keyNames[17] = "F16";
    keyNames[18] = "F17";
    keyNames[19] = "F18";
    keyNames[20] = "F19";
    keyNames[21] = "F2";
    keyNames[22] = "F20";
    keyNames[23] = "F21";
    keyNames[24] = "F22";
    keyNames[25] = "F23";
    keyNames[26] = "F24";
    keyNames[27] = "F25";
    keyNames[28] = "F26";
    keyNames[29] = "F27";
    keyNames[30] = "F28";
    keyNames[31] = "F29";
    keyNames[32] = "F3";
    keyNames[33] = "F30";
    keyNames[34] = "F31";
    keyNames[35] = "F32";
    keyNames[36] = "F33";
    keyNames[37] = "F34";
    keyNames[38] = "F35";
    keyNames[39] = "F4";
    keyNames[40] = "F5";
    keyNames[41] = "F6";
    keyNames[42] = "F7";
    keyNames[43] = "F8";
    keyNames[44] = "F9";
    keyNames[45] = "Find";
    keyNames[46] = "Help";
    keyNames[47] = "Home";
    keyNames[48] = "Insert";
    keyNames[49] = "InsChr";
    keyNames[50] = "InsLn";
    keyNames[51] = "Left";
    keyNames[52] = "Menu";
    keyNames[53] = "ModeSw";
    keyNames[54] = "Next";
    keyNames[55] = "PgDn";
    keyNames[56] = "PgUp";
    keyNames[57] = "Pause";
    keyNames[58] = "Prev";
    keyNames[59] = "Print";
    keyNames[60] = "PrntScrn";
    keyNames[61] = "Redo";
    keyNames[62] = "Reset";
    keyNames[63] = "Right";
    keyNames[64] = "ScrlLck";
    keyNames[65] = "Select";
    keyNames[66] = "Stop";
    keyNames[67] = "SysReq";
    keyNames[68] = "Sys";
    keyNames[69] = "Undo";
    keyNames[70] = "Up";
    keyNames[71] = "User";

    middleKeyCodes[L] = 0x4c;
    middleKeyCodes[LEFT] = 0x25;
    middleKeyCodes[LEFTBRACKET] = 0xdb;
    middleKeyCodes[M] = 0x4d;
    middleKeyCodes[MINUS] = 0xbd;
    middleKeyCodes[N] = 0x4e;
    middleKeyCodes[NUMBER_0] = 0x30;
    middleKeyCodes[NUMBER_1] = 0x31;
    middleKeyCodes[NUMBER_2] = 0x32;
    middleKeyCodes[NUMBER_3] = 0x33;
    middleKeyCodes[NUMBER_4] = 0x34;
    middleKeyCodes[NUMBER_5] = 0x35;
    middleKeyCodes[NUMBER_6] = 0x36;
    middleKeyCodes[NUMBER_7] = 0x37;
    middleKeyCodes[NUMBER_8] = 0x38;
    middleKeyCodes[NUMBER_9] = 0x39;
    middleKeyCodes[NUMPAD] = 0x15;
    middleKeyCodes[NUMPAD_0] = 0x60;
    middleKeyCodes[NUMPAD_1] = 0x61;
    middleKeyCodes[NUMPAD_2] = 0x62;
    middleKeyCodes[NUMPAD_3] = 0x63;
    middleKeyCodes[NUMPAD_4] = 0x64;
    middleKeyCodes[NUMPAD_5] = 0x65;
    middleKeyCodes[NUMPAD_6] = 0x66;
    middleKeyCodes[NUMPAD_7] = 0x67;
    middleKeyCodes[NUMPAD_8] = 0x68;
    middleKeyCodes[NUMPAD_9] = 0x69;
    middleKeyCodes[NUMPAD_ADD] = 0x6b;
    middleKeyCodes[NUMPAD_DECIMAL] = 0x6e;
    middleKeyCodes[NUMPAD_DIVIDE] = 0x6f;
    middleKeyCodes[NUMPAD_ENTER] = 0x6c;
    middleKeyCodes[NUMPAD_MULTIPLY] = 0x6a;
    middleKeyCodes[NUMPAD_SUBTRACT] = 0x6d;
    middleKeyCodes[O] = 0x4f;
    middleKeyCodes[P] = 0x50;
    middleKeyCodes[PAGE_DOWN] = 0x22;
    middleKeyCodes[PAGE_UP] = 0x21;
    middleKeyCodes[PERIOD] = 0xbe;
    middleKeyCodes[Q] = 0x51;
    middleKeyCodes[QUOTE] = 0xde;
    middleKeyCodes[R] = 0x52;
    middleKeyCodes[RIGHT] = 0x27;
    middleKeyCodes[RIGHTBRACKET] = 0xdd;
    middleKeyCodes[S] = 0x53;
    middleKeyCodes[SEMICOLON] = 0xba;
    middleKeyCodes[SHIFT] = 0x10;
    middleKeyCodes[SLASH] = 0xbf;
    middleKeyCodes[SPACE] = 0x20;

    keyCharacters[0] = "\xef\x9c\xaa";
    keyCharacters[1] = "\xef\x9c\xb2";
    keyCharacters[2] = "\xef\x9c\xba";
    keyCharacters[3] = "\xef\x9c\xb9";
    keyCharacters[4] = "\xef\x9c\xa8";
    keyCharacters[5] = "\xef\x9c\xbe";
    keyCharacters[6] = "\xef\x9c\xbc";
    keyCharacters[7] = "\xef\x9c\x81";
    keyCharacters[8] = "\xef\x9c\xab";
    keyCharacters[9] = "\xef\x9d\x82";
    keyCharacters[10] = "\xef\x9c\x84";
    keyCharacters[11] = "\xef\x9c\x8d";
    keyCharacters[12] = "\xef\x9c\x8e";
    keyCharacters[13] = "\xef\x9c\x8f";
    keyCharacters[14] = "\xef\x9c\x90";
    keyCharacters[15] = "\xef\x9c\x91";
    keyCharacters[16] = "\xef\x9c\x92";
    keyCharacters[17] = "\xef\x9c\x93";
    keyCharacters[18] = "\xef\x9c\x94";
    keyCharacters[19] = "\xef\x9c\x95";
    keyCharacters[20] = "\xef\x9c\x96";
    keyCharacters[21] = "\xef\x9c\x85";
    keyCharacters[22] = "\xef\x9c\x97";
    keyCharacters[23] = "\xef\x9c\x98";
    keyCharacters[24] = "\xef\x9c\x99";
    keyCharacters[25] = "\xef\x9c\x9a";
    keyCharacters[26] = "\xef\x9c\x9b";
    keyCharacters[27] = "\xef\x9c\x9c";
    keyCharacters[28] = "\xef\x9c\x9d";
    keyCharacters[29] = "\xef\x9c\x9e";
    keyCharacters[30] = "\xef\x9c\x9f";
    keyCharacters[31] = "\xef\x9c\xa0";
    keyCharacters[32] = "\xef\x9c\x86";
    keyCharacters[33] = "\xef\x9c\xa1";
    keyCharacters[34] = "\xef\x9c\xa2";
    keyCharacters[35] = "\xef\x9c\xa3";
    keyCharacters[36] = "\xef\x9c\xa4";
    keyCharacters[37] = "\xef\x9c\xa5";
    keyCharacters[38] = "\xef\x9c\xa6";
    keyCharacters[39] = "\xef\x9c\x87";
    keyCharacters[40] = "\xef\x9c\x88";
    keyCharacters[41] = "\xef\x9c\x89";
    keyCharacters[42] = "\xef\x9c\x8a";
    keyCharacters[43] = "\xef\x9c\x8b";
    keyCharacters[44] = "\xef\x9c\x8c";
    keyCharacters[45] = "\xef\x9d\x85";
    keyCharacters[46] = "\xef\x9d\x86";
    keyCharacters[47] = "\xef\x9c\xa9";
    keyCharacters[48] = "\xef\x9c\xa7";
    keyCharacters[49] = "\xef\x9c\xbd";
    keyCharacters[50] = "\xef\x9c\xbb";
    keyCharacters[51] = "\xef\x9c\x82";
    keyCharacters[52] = "\xef\x9c\xb5";
    keyCharacters[53] = "\xef\x9d\x87";
    keyCharacters[54] = "\xef\x9d\x80";
    keyCharacters[55] = "\xef\x9c\xad";
    keyCharacters[56] = "\xef\x9c\xac";
    keyCharacters[57] = "\xef\x9c\xb0";
    keyCharacters[58] = "\xef\x9c\xbf";
    keyCharacters[59] = "\xef\x9c\xb8";
    keyCharacters[60] = "\xef\x9c\xae";
    keyCharacters[61] = "\xef\x9d\x84";
    keyCharacters[62] = "\xef\x9c\xb3";
    keyCharacters[63] = "\xef\x9c\x83";
    keyCharacters[64] = "\xef\x9c\xaf";
    keyCharacters[65] = "\xef\x9d\x81";
    keyCharacters[66] = "\xef\x9c\xb4";
    keyCharacters[67] = "\xef\x9c\xb1";
    keyCharacters[68] = "\xef\x9c\xb7";
    keyCharacters[69] = "\xef\x9d\x83";
    keyCharacters[70] = "\xef\x9c\x80";
    keyCharacters[71] = "\xef\x9c\xb6";

    lastKeyCodes[T] = 0x54;
    lastKeyCodes[TAB] = 9;
    lastKeyCodes[U] = 0x55;
    lastKeyCodes[UP] = 0x26;
    lastKeyCodes[V] = 0x56;
    lastKeyCodes[W] = 0x57;
    lastKeyCodes[X] = 0x58;
    lastKeyCodes[Y] = 0x59;
    lastKeyCodes[Z] = 0x5a;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_ctor

// @f4 0x142404710  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:129
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_ctor

// @f4 0x142404740  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:36
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_ui_Mouse_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_ui_Mouse_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_ui_Mouse_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_ui_Mouse_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_ctor

// @f4 0x142404770  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mousecursor.cpp:63
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_ctor

// @f4 0x1424047a0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mousecursor.cpp:40
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_ctor {
struct MouseCursor
{
	void** pVtable;
	char pad08[0x48];
	void** ARROW;
	void** AUTO;
	void** BUTTON;
	void** HAND;
	void** IBEAM;
};
extern void* Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_vftable[];
void Scaleform_GFx_AS3_Class_ctor(MouseCursor* apThis);
extern void* str_arrow[];
extern void* str_auto[];
extern void* str_button[];
extern void* str_hand[];
extern void* str_ibeam[];

MouseCursor* Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_ctor(MouseCursor* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_vftable;
	apThis->ARROW = str_arrow;
	apThis->AUTO = str_auto;
	apThis->BUTTON = str_button;
	apThis->HAND = str_hand;
	apThis->IBEAM = str_ibeam;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_ctor

// @f4 0x142404800  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:168
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_ctor

// @f4 0x142404830  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:37
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_ctor

// @f4 0x142404860  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouchinputmode.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_ctor

// @f4 0x142404890  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouchinputmode.cpp:38
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* self);
extern "C" void* Scaleform_GFx_AS3_Classes_fl_ui_MultitouchInputMode_vftable;
extern "C" const char str_gesture[];
extern "C" const char str_none[];
extern "C" const char str_touchPoint[];

extern "C" void* Scaleform_GFx_AS3_Classes_fl_ui_MultitouchInputMode_ctor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    Scaleform_GFx_AS3_Class_ctor(self);
    *reinterpret_cast<void**>(p) = &Scaleform_GFx_AS3_Classes_fl_ui_MultitouchInputMode_vftable;
    *reinterpret_cast<const char**>(p + 0x50) = str_gesture;
    *reinterpret_cast<const char**>(p + 0x58) = str_none;
    *reinterpret_cast<const char**>(p + 0x60) = str_touchPoint;
    return self;
}

// @f4 0x142404910  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_ui {
struct VM
{
    char field_00[0xa8];
    uint8_t HandleException;
};

struct ContextMenuBuiltInItems
{
    char field_00[0x20];
    uint32_t RefCount;
};

struct Holder
{
    VM* context;
    void* target;
    ContextMenuBuiltInItems* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, ContextMenuBuiltInItems* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ContextMenuBuiltInItems* object);

inline bool IsTagged(ContextMenuBuiltInItems* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(ContextMenuBuiltInItems* object)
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
void Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_ui(Holder* holder)
{
    if (!holder->context->HandleException) {
        void* target = holder->target;
        ContextMenuBuiltInItems* object = holder->object;
        if (object) {
            object->RefCount = (object->RefCount + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, object);
        Release(object);
    }
    ContextMenuBuiltInItems* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<ContextMenuBuiltInItems*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->RefCount;
        if ((refs & 0x3fffff) != 0) {
            held->RefCount = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_ui

// @f4 0x1424049c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ContextMenu {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_dtor(ContextMenu* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_dtor

// @f4 0x142404a40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ContextMenuBuiltInItems {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_dtor(ContextMenuBuiltInItems* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_dtor

// @f4 0x142404ac0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ContextMenuClipboardItems {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_dtor(ContextMenuClipboardItems* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_dtor

// @f4 0x142404b40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ContextMenuItem {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_dtor(ContextMenuItem* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_dtor

// @f4 0x142404ba0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct KeyLocation {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_dtor(KeyLocation* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_dtor

// @f4 0x142404c10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Keyboard {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_dtor(Keyboard* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_dtor

// @f4 0x142404c70
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_dtor {
extern "C" void Scaleform_GFx_AS3_Class_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

struct Keyboard {
    uint8_t unk00[0x70];
    void* CharCodeStrings;
};

extern "C" void Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_dtor(Keyboard* self)
{
    void* p = self->CharCodeStrings;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->CharCodeStrings = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
            Scaleform_GFx_AS3_Class_dtor(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if ((v & 0x3FFFFF) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Class_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_dtor

// @f4 0x142404cc0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Mouse {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_dtor(Mouse* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_dtor

// @f4 0x142404d30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_dtor {
// Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_dtor: Scaleform::GFx::AS3::ClassTraits::fl_ui::MouseCursor::~MouseCursor
// src: PDB 1.10.155

// Scaleform::GFx::AS3::Traits::~Traits
extern "C" __int64 Scaleform_GFx_AS3_Traits_dtor(__int64);

// Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseInternal
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

// Stand-in for the Traits object with refcount at offset 0x20
struct Traits {
    char pad[0x20];
    unsigned int RefCount;
    char pad2[0x100 - 0x24]; // size doesn't matter, just for offset
};

// Stand-in for the class containing ITraits at offset 0xc8
struct MouseCursor {
    char pad[0xC8];
    Traits* ITraits_pObject;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_dtor(MouseCursor* cursor) {
    Traits* pObject = cursor->ITraits_pObject;
    if (pObject != nullptr) {
        if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0) {
            cursor->ITraits_pObject = reinterpret_cast<Traits*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            Scaleform_GFx_AS3_Traits_dtor(reinterpret_cast<__int64>(cursor));
            return;
        }
        unsigned int RefCount = pObject->RefCount;
        if ((RefCount & 0x3FFFFF) != 0) {
            pObject->RefCount = RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(reinterpret_cast<__int64>(cursor));
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_dtor

// @f4 0x142404da0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Multitouch {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_dtor(Multitouch* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_dtor

// @f4 0x142404e10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct MultitouchInputMode {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_dtor(MultitouchInputMode* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_dtor

// @f4 0x142404e80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_scalar_deleting_dtor {
struct ContextMenu {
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

void Scaleform_GFx_AS3_Traits_dtor(ContextMenu* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
ContextMenu* Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_scalar_deleting_dtor(ContextMenu* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenu_scalar_deleting_dtor

// @f4 0x142404ef0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_scalar_deleting_dtor {
// Owner deleting destructor: releases the owner's resources and, when bit 0 of the flags is set, frees it to the heap
// at Scaleform_Memory_pGlobalHeap.  src: symbol map (Owner::ReleaseResources)

class IMemoryHeap
{
public:
	virtual void Unk00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Deallocate();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Free(void* a_memory);  // 60
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

class ContextMenu
{
public:
	void ReleaseResources();
	ContextMenu* Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_scalar_deleting_dtor(uint32_t a_flags);
};

ContextMenu* ContextMenu::Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_scalar_deleting_dtor(uint32_t a_flags)
{
	ReleaseResources();
	if (a_flags & 1)
		Scaleform_Memory_pGlobalHeap->Free(this);
	return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_scalar_deleting_dtor

// @f4 0x142404f30
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_scalar_deleting_dtor

// @f4 0x142404f70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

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

// The reference-counted object reached through the tagged slot.  src: reasoned name
struct RefCounted {
    char pad00[0x20];
    uint32_t count;  // 0x20
};

// The object that owns the tagged reference slot.  src: reasoned name
struct PackageDataOwner {
    char pad00[0xc8];
    void* slot;  // 0xc8
};

// Releases the tagged reference, destroys the object and frees its storage when asked.  src: reasoned name
PackageDataOwner* PackageDataOwner_Destroy(PackageDataOwner* self, unsigned int flags)
{
    void* tagged = self->slot;
    if (tagged != NULL) {
        if (((uintptr_t)tagged & 1) != 0) {
            self->slot = (void*)((uintptr_t)tagged - 1);
        } else {
            RefCounted* object = (RefCounted*)tagged;
            if ((object->count & 0x3fffff) != 0) {
                object->count = object->count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }

    Scaleform_GFx_AS3_Traits_dtor(self);

    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuBuiltInItems_scalar_deleting_dtor

// @f4 0x142404fe0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_scalar_deleting_dtor

// @f4 0x142405020
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_scalar_deleting_dtor

// @f4 0x142405060
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor {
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

struct Traits
{
    char pad00[0x20];
    uint32_t RefCount;          // 0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Traits* object) throw();

class Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    ~Base_Scaleform_GFx_AS3_Traits_dtor() throw();
    char pad[0xc8];
};

class ContextMenuClipboardItems : public Base_Scaleform_GFx_AS3_Traits_dtor
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor(uint32_t flags);

    Traits* ITraits;   // 0xC8
};

void* ContextMenuClipboardItems::Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor(uint32_t flags)
{
    Traits* object = ITraits;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            ITraits = (Traits*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->RefCount;
            if (count & 0x3fffff)
            {
                object->RefCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }
    this->Base_Scaleform_GFx_AS3_Traits_dtor::~Base_Scaleform_GFx_AS3_Traits_dtor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor

// @f4 0x1424050d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor

// @f4 0x142405110
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_scalar_deleting_dtor

// @f4 0x142405150
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_scalar_deleting_dtor {
struct ContextMenuItem {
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

void Scaleform_GFx_AS3_Traits_dtor(ContextMenuItem* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
ContextMenuItem* Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_scalar_deleting_dtor(ContextMenuItem* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_ContextMenuItem_scalar_deleting_dtor

// @f4 0x1424051c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_scalar_deleting_dtor {
struct KeyLocation {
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

void Scaleform_GFx_AS3_Traits_dtor(KeyLocation* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
KeyLocation* Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_scalar_deleting_dtor(KeyLocation* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_KeyLocation_scalar_deleting_dtor

// @f4 0x142405230
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_KeyLocation_scalar_deleting_dtor

// @f4 0x142405270
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_scalar_deleting_dtor {
struct Keyboard {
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

void Scaleform_GFx_AS3_Traits_dtor(Keyboard* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Keyboard* Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_scalar_deleting_dtor(Keyboard* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Keyboard_scalar_deleting_dtor

// @f4 0x1424052e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_scalar_deleting_dtor {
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

struct Keyboard {
    char pad00[0x70];
    uintptr_t gcObject;  // 70 (bit 0 set: tagged, not owned)

    Keyboard* Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_scalar_deleting_dtor(uint32_t flags);
};
// Base class destructor.
void Scaleform_GFx_AS3_Class_dtor(Keyboard* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Keyboard* Keyboard::Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_scalar_deleting_dtor(uint32_t flags)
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
    Scaleform_GFx_AS3_Class_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_scalar_deleting_dtor

// @f4 0x142405350
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_scalar_deleting_dtor {
struct Mouse {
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

void Scaleform_GFx_AS3_Traits_dtor(Mouse* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Mouse* Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_scalar_deleting_dtor(Mouse* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Mouse_scalar_deleting_dtor

// @f4 0x1424053c0
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_ui_Mouse_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_scalar_deleting_dtor

// @f4 0x142405400
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_scalar_deleting_dtor {
struct MouseCursor {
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

void Scaleform_GFx_AS3_Traits_dtor(MouseCursor* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
MouseCursor* Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_scalar_deleting_dtor(MouseCursor* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MouseCursor_scalar_deleting_dtor

// @f4 0x142405470
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_scalar_deleting_dtor {
// Forward declarations

extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void Scaleform_GFx_AS3_Class_dtor(void *thisptr); // Scaleform::GFx::AS3::Class::~Class // src: PDB 1.10.155

// Scalar deleting destructor for Scaleform::GFx::AS3::Classes::fl_ui::MouseCursor // src: PDB 1.10.155
void *Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_scalar_deleting_dtor(void *thisptr, int doFree)
{
    Scaleform_GFx_AS3_Class_dtor(thisptr);
    if (doFree & 1)
    {
        void **heap = (void **)Scaleform_Memory_pGlobalHeap;
        void **vtable = (void **)*heap;
        ((void(*)(void *, void *))vtable[0xC])(heap, thisptr);
    }
    return thisptr;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_MouseCursor_scalar_deleting_dtor

// @f4 0x1424054b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_scalar_deleting_dtor {
struct Multitouch {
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

void Scaleform_GFx_AS3_Traits_dtor(Multitouch* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Multitouch* Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_scalar_deleting_dtor(Multitouch* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_Multitouch_scalar_deleting_dtor

// @f4 0x142405520
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_scalar_deleting_dtor {
struct ResourceNode;
struct ScaleformHeap;

struct HeapDispatch
{
    void (*otherOperations[12])();
    void (*free)(ScaleformHeap* heap, void* storage);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(ResourceNode* node);

ResourceNode* Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_scalar_deleting_dtor(ResourceNode* node, uint32_t flags)
{
    Scaleform_GFx_AS3_Class_dtor(node);
    if (flags & 1)
    {
        ScaleformHeap* heap = Scaleform_Memory_pGlobalHeap;
        heap->dispatch->free(heap, node);
    }
    return node;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_scalar_deleting_dtor

// @f4 0x142405560
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_scalar_deleting_dtor {
struct MultitouchInputMode {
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

void Scaleform_GFx_AS3_Traits_dtor(MultitouchInputMode* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
MultitouchInputMode* Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_scalar_deleting_dtor(MultitouchInputMode* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ui_MultitouchInputMode_scalar_deleting_dtor

// @f4 0x1424055d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_MultitouchInputMode_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_ui_MultitouchInputMode_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_MultitouchInputMode_scalar_deleting_dtor

// @f4 0x1424056a0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.h:164
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_MakeInstance {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_vftable[];

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);

ObjectOutput* Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_MakeInstance(ObjectOutput* output, void* t)
{
    CreatedObject* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(object, t);
        output->object = object;
        object->unknown000 = Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_vftable;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_MakeInstance

// @f4 0x142405710  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.h:117
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_MakeInstance {
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint64_t, uint64_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_vftable[];

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_MakeInstance(uint64_t arg1, uint64_t t, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(t, t, arg3, arg4);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(callResult1, t);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0x1010101;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_vftable);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x44) = 0x1010101;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_MakeInstance

// @f4 0x142405790  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.h:114
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_MakeInstance {
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint64_t, uint64_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_vftable[];

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_MakeInstance(uint64_t arg1, uint64_t t, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(t, t, arg3, arg4);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(callResult1, t);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_vftable);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x44) = 1;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_MakeInstance

// @f4 0x142405810  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:155
extern unsigned char Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenu_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(output, created);
}

// @f4 0x142405870  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenubuiltinitems.cpp:79
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_MakeObject {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned int u40;
	unsigned int u44;
};

extern char Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_Value_Pick_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_MakeObject(void*, unsigned __int64 result, unsigned __int64 t)
{
	Result0* alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
	Result0* v0;
	if (alloc)
	{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(alloc, t);
	alloc->u40 = 0x1010101;
	alloc->p0 = Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuBuiltInItems_vftable;
	alloc->u44 = 0x1010101;
	v0 = alloc;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Object(result, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuBuiltInItems_MakeObject

// @f4 0x1424058e0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenuclipboarditems.cpp:73
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_MakeObject {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned int u40;
	unsigned char u44;
};

extern char Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_Value_Pick_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_MakeObject(void*, unsigned __int64 result, unsigned __int64 t)
{
	Result0* alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
	Result0* v0;
	if (alloc)
	{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(alloc, t);
	alloc->u40 = 0;
	alloc->p0 = Scaleform_GFx_AS3_Instances_fl_ui_ContextMenuClipboardItems_vftable;
	alloc->u44 = 1;
	v0 = alloc;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Object(result, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_ui_ContextMenuClipboardItems_MakeObject

// @f4 0x142405980  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:110
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsGet_AS3_Obj_Ui_All {
extern char str_The_method_instance_ContextMenu_builtInI[];

struct Dummy
{
    void* p;
};

class FlashUI
{
public:
    virtual void Slot0();
    virtual void Output(uint32_t kind, const char* name);
};

struct Holder
{
    char pad0[0x20];
    FlashUI* target;     // 0x20
};

struct Movie
{
    char pad0[0x80];
    Holder* holder;     // 0x80
};

struct Menu
{
    char pad0[0x28];
    Movie* movie;       // 0x28
};

void Scaleform_GFx_AS3_VM_constructBuiltinObject(Holder* holder, Dummy* result, void* out, const char* name, uint32_t a, void* b);

void* Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsGet_AS3_Obj_Ui_All(Menu* self, void* out)
{
    *(void**)out = 0;
    self->movie->holder->target->Output(2, str_The_method_instance_ContextMenu_builtInI);
    Dummy result;
    Scaleform_GFx_AS3_VM_constructBuiltinObject(self->movie->holder, &result, out, "flash.ui.ContextMenuBuiltInItems", 0, 0);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsGet_AS3_Obj_Ui_All

// @f4 0x142405a00  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:64
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsGet_SPtr {
extern char str_The_method_instance_ContextMenu_builtInI[];

struct Dummy
{
    void* p;
};

class FlashUI
{
public:
    virtual void Slot0();
    virtual void Output(uint32_t kind, const char* name);
};

struct Holder
{
    char pad0[0x20];
    FlashUI* target;     // 0x20
};

struct Movie
{
    char pad0[0x80];
    Holder* holder;     // 0x80
};

struct ContextMenu
{
    char pad0[0x28];
    Movie* pTraits;       // 0x28
    void builtInItemsGet(void* out);
};

void Scaleform_GFx_AS3_VM_constructBuiltinObject(Holder* holder, Dummy* result, void* out, const char* name, uint32_t a, void* b);

void ContextMenu::builtInItemsGet(void* out)
{
    pTraits->holder->target->Output(2, str_The_method_instance_ContextMenu_builtInI);
    Dummy result;
    Scaleform_GFx_AS3_VM_constructBuiltinObject(pTraits->holder, &result, out, "flash.ui.ContextMenuBuiltInItems", 0, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsGet_SPtr

// @f4 0x142405a70  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:73
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct ContextMenu { unsigned char unknown[0x28]; Runtime* runtime;
    void builtInItemsSet() const;
};
extern const char str_The_method_instance_ContextMenu_builtInI_2[];

void ContextMenu::builtInItemsSet() const
{
    runtime->services->log->Write(2, str_The_method_instance_ContextMenu_builtInI_2);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsSet

// @f4 0x142405aa0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:285
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_capsLockGet {
extern "C" void Scaleform_GFx_KeyboardState_GetKeyModifiers(void* self, uint8_t* out);

extern "C" void Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_capsLockGet(void* self, uint8_t* out)
{
    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x80);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x2D0);
    uint8_t* d = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x10)) + 0x2230;
    uint8_t result;
    Scaleform_GFx_KeyboardState_GetKeyModifiers(d, &result);
    *out = (result >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_capsLockGet

// @f4 0x142405af0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:95
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_clone {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct ContextMenu { unsigned char unknown[0x28]; Runtime* runtime;
    void clone() const;
};
extern const char str_The_method_instance_ContextMenu_clone_is[];

void ContextMenu::clone() const
{
    runtime->services->log->Write(2, str_The_method_instance_ContextMenu_clone_is);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_clone

// @f4 0x142405b20  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:50
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_cursorGet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Mouse;
struct Traits;
struct Object3;

struct Mouse
{
    uint8_t pad0[0x28];
    Traits* pTraits; // +0x28
    void cursorGet(void* apArg2);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* pVM; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void Scaleform_GFx_AS3_MovieRoot_GetMouseCursorType(void*, void*, int);

void Mouse::cursorGet(void* result)
{
    Scaleform_GFx_AS3_MovieRoot_GetMouseCursorType(pTraits->pVM->m2d0, result, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_cursorGet

// @f4 0x142405b40  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:41
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_cursorSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Mouse;
struct Traits;
struct Object3;

struct Mouse
{
    uint8_t pad0[0x28];
    Traits* pTraits; // +0x28
    void cursorSet(void* apArg2, void* apArg3);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* pVM; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void Scaleform_GFx_AS3_MovieRoot_SetMouseCursorType(void*, void*, int);

void Mouse::cursorSet(void* result, void* value)
{
    Scaleform_GFx_AS3_MovieRoot_SetMouseCursorType(pTraits->pVM->m2d0, value, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_cursorSet

// @f4 0x142405b60  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:116
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_AS3_Obj_Ui_All {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_SPtr(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_AS3_Obj_Ui_All(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_SPtr(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_AS3_Obj_Ui_All

// @f4 0x142405b80  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:80
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_SPtr {
struct ContextMenu;
struct Traits;
struct Object3;
struct Object4;
struct Array;
struct VM;
struct FlashUI;

struct ContextMenu
{
    uint8_t pad0[0x28];
    Traits* m28;
    void customItemsGet(Object3* apArg2);
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80;
};

struct Object3
{
    Array* m0;
};

struct Object4
{
    void* m0;
};

struct Array
{
    uint8_t pad0[0x20];
    int RefCount;
};

struct VM
{
    uint8_t pad0[0x20];
    FlashUI* UI;
};

struct FlashUI
{
    virtual void unk0();
    virtual void Output(int, const char*);
};

Object4* Scaleform_GFx_AS3_VM_MakeArray(void*, void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

extern char str_The_method_instance_ContextMenu_customIt[];

void ContextMenu::customItemsGet(Object3* apArg2)
{
    Traits* first28 = m28;
    VM* first80 = first28->m80;
    Object4* result;
    {
        __int64 tmp;
        result = (Object4*)(Scaleform_GFx_AS3_VM_MakeArray(first80, &tmp));
    }
    void* value10 = result->m0;
    if (result->m0 != apArg2->m0)
    {
        void* value9 = result->m0;
        if (apArg2->m0 != 0)
        {
            void* value8;
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                void* value3 = result->m0;
                apArg2->m0 = (Array*)((uint8_t*)apArg2->m0 - 1);
                value8 = value3;
            }
            else
            {
                void* value7 = result->m0;
                if ((apArg2->m0->RefCount & 0x3fffff) != 0)
                {
                    void* value4 = apArg2->m0;
                    void* value5 = result->m0;
                    apArg2->m0->RefCount = apArg2->m0->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
                    value7 = value5;
                }
                value8 = value7;
            }
            value9 = value8;
        }
        apArg2->m0 = (Array*)value9;
        value10 = value9;
    }
    m28->m80->UI->Output(2, str_The_method_instance_ContextMenu_customIt);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_SPtr

// @f4 0x142405c10  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:88
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsSet {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct ContextMenu { unsigned char unknown[0x28]; Runtime* runtime;
    void customItemsSet() const;
};
extern const char str_The_method_instance_ContextMenu_customIt_2[];

void ContextMenu::customItemsSet() const
{
    runtime->services->log->Write(2, str_The_method_instance_ContextMenu_customIt_2);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsSet

// @f4 0x142405c40  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:59
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_hide {
// src: reasoned names for the state entries whose purposes are not yet known.
struct Reference {
    void* object;
};

struct EventPayload {
    void* target;
};

struct Event {
    Event(uint32_t eventType) : handled(false), payload() { type = eventType; }
    uint32_t type;
    bool handled;
    EventPayload payload;
};

struct UserEventHandler {
    virtual void Reserved() = 0;
    virtual void HandleEvent(void* owner, Event* event) = 0;
};

struct FallbackObject {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t property;
};

struct Owner;
struct Owner {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    uint64_t state16;
    uint64_t state17;
    uint64_t state18;
    uint64_t state19;
    uint64_t state20;
    uint64_t state21;
    uint64_t state22;
    uint64_t state23;
    uint64_t state24;
    uint64_t state25;
    uint64_t state26;
    uint64_t state27;
    uint64_t state28;
    uint64_t state29;
    uint64_t state30;
    uint64_t state31;
    uint64_t state32;
    uint64_t state33;
    uint64_t state34;
    uint64_t state35;
    uint64_t state36;
    uint64_t state37;
    uint64_t state38;
    uint64_t state39;
    uint64_t state40;
    uint64_t state41;
    uint64_t state42;
    uint64_t state43;
    uint64_t state44;
    uint64_t state45;
    uint64_t state46;
    uint64_t state47;
    uint64_t state48;
    uint64_t state49;
    uint64_t state50;
    uint64_t state51;
    uint64_t state52;
    uint64_t state53;
    uint64_t state54;
    uint64_t state55;
    uint64_t state56;
    uint64_t state57;
    uint64_t state58;
    uint64_t state59;
    uint64_t state60;
    uint64_t state61;
    uint64_t state62;
    uint64_t state63;
    uint64_t state64;
    uint64_t state65;
    uint64_t state66;
    uint64_t state67;
    uint64_t state68;
    UserEventHandler* sink;
};

struct OwnerLink {
    uint64_t state00;
    uint64_t state01;
    Owner* owner;
};

struct ViewState {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    uint64_t state16;
    uint64_t state17;
    uint64_t state18;
    uint64_t state19;
    uint64_t state20;
    uint64_t state21;
    uint64_t state22;
    uint64_t state23;
    uint64_t state24;
    uint64_t state25;
    uint64_t state26;
    uint64_t state27;
    uint64_t state28;
    uint64_t state29;
    uint64_t state30;
    uint64_t state31;
    uint64_t state32;
    uint64_t state33;
    uint64_t state34;
    uint64_t state35;
    uint64_t state36;
    uint64_t state37;
    uint64_t state38;
    uint64_t state39;
    uint64_t state40;
    uint64_t state41;
    uint64_t state42;
    uint64_t state43;
    uint64_t state44;
    uint64_t state45;
    uint64_t state46;
    uint64_t state47;
    uint64_t state48;
    uint64_t state49;
    uint64_t state50;
    uint64_t state51;
    uint64_t state52;
    uint64_t state53;
    uint64_t state54;
    uint64_t state55;
    uint64_t state56;
    uint64_t state57;
    uint64_t state58;
    uint64_t state59;
    uint64_t state60;
    uint64_t state61;
    uint64_t state62;
    uint64_t state63;
    uint64_t state64;
    uint64_t state65;
    uint64_t state66;
    uint64_t state67;
    uint64_t state68;
    uint64_t state69;
    uint64_t state70;
    uint64_t state71;
    uint64_t state72;
    uint64_t state73;
    uint64_t state74;
    uint64_t state75;
    uint64_t state76;
    uint64_t state77;
    uint64_t state78;
    uint64_t state79;
    uint64_t state80;
    uint64_t state81;
    uint64_t state82;
    uint64_t state83;
    uint64_t state84;
    uint64_t state85;
    uint64_t state86;
    uint64_t state87;
    uint64_t state88;
    uint64_t state89;
    OwnerLink* link;
};

struct Traits {
    uint64_t state00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t state04;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t state13;
    uint64_t Flags;
    uint64_t state15;
    ViewState* pVM;
};

struct Mouse {
    uint64_t state00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t state04;
    Traits* pTraits;
    void hide();
};

extern Reference* Scaleform_GFx_StateBag_GetLogState(void* source, Reference* result);
extern void Scaleform_RefCountImpl_Release(void* object);
extern void Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptWarning(void* property, const void* value);
extern const uint64_t str_No_user_event_handler_interface_is_insta;

// src: reasoned name retained as an address placeholder pending identification.
void Mouse::hide() {
    Owner* owner = pTraits->pVM->link->owner;
    if (owner->sink) {
        Event event(22);
        owner->sink->HandleEvent(owner, &event);
    } else {
        void* source = &owner->state02;
        void* objectToCheck;
        {
            Reference reference;
            objectToCheck = Scaleform_GFx_StateBag_GetLogState(source, &reference)->object;
            if (reference.object)
                Scaleform_RefCountImpl_Release(reference.object);
        }
        if (objectToCheck) {
            Reference reference;
            FallbackObject* object = static_cast<FallbackObject*>(Scaleform_GFx_StateBag_GetLogState(source, &reference)->object);
            Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptWarning(&object->property, &str_No_user_event_handler_interface_is_insta);
            if (reference.object)
                Scaleform_RefCountImpl_Release(reference.object);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_hide

// @f4 0x142405d00  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:102
namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_hideBuiltInItems {
struct FlashUI
{
    virtual ~FlashUI();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; FlashUI* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
    struct ContextMenu { unsigned char unknown[0x28]; Runtime* runtime;
    void hideBuiltInItems() const;
};
extern const char str_The_method_instance_ContextMenu_hideBuil[];

void ContextMenu::hideBuiltInItems() const
{
    runtime->services->log->Write(2, str_The_method_instance_ContextMenu_hideBuil);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_hideBuiltInItems

// @f4 0x142405df0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:64
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeSet {
struct Delegate
{
    char pad00[0x2d0];
    struct Target* target;    // 0x2d0
};

struct Target
{
    char pad00[0x10];
    void* object;                       // 0x10
};

struct Traits
{
    char pad00[0x80];
    Delegate* pVM;       // 0x80
};

struct Multitouch
{
    char pad00[0x28];
    Traits* pTraits;             // 0x28
};

struct Value
{
    const char* string;
};

void Scaleform_GFx_MovieImpl_SetMultitouchInputMode(void* object, int mode);

void Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeSet(Multitouch* self, void* result, Value** value)
{
    Delegate* delegate = self->pTraits->pVM;
    int mode = 0;
    const char* name = (*value)->string;
    if (strcmp(name, "touchPoint") == 0)
        mode = 1;
    else if (strcmp(name, "gesture") == 0)
        mode = 2;
    else if (strcmp(name, "mixed") == 0)
        mode = 3;
    Scaleform_GFx_MovieImpl_SetMultitouchInputMode(delegate->target->object, mode);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeSet

// @f4 0x142405eb0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:316
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_isAccessible {
void Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_isAccessible(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_isAccessible

// @f4 0x142405ec0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:79
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_maxTouchPointsGet {
struct Node3 {
    uint8_t field_0[0x10];
    void* field_10;
};

struct Node2 {
    uint8_t field_0[0x2d0];
    Node3* field_2d0;
};

struct Traits {
    uint8_t field_0[0x80];
    Node2* pVM;
};

struct Multitouch {
    uint8_t field_0[0x28];
    Traits* pTraits;
    void maxTouchPointsGet(int32_t* result);
};

int32_t Scaleform_GFx_MovieImpl_GetMaxTouchPoints(void* node);

void Multitouch::maxTouchPointsGet(int32_t* result) {
    Node2* second = pTraits->pVM;
    Node3* third = second->field_2d0;
    void* node = third->field_10;
    *result = Scaleform_GFx_MovieImpl_GetMaxTouchPoints(node);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_maxTouchPointsGet

// @f4 0x142405ef0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:301
extern "C" void Scaleform_GFx_KeyboardState_GetKeyModifiers(void* self, void* out);

extern "C" void Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_numLockGet(void* self, uint8_t* out)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x80);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x2d0);
    void* s = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x10);
    uint8_t buf;
    Scaleform_GFx_KeyboardState_GetKeyModifiers(reinterpret_cast<uint8_t*>(s) + 0x2230, &buf);
    *out = (buf >> 4) & 1;
}

// @f4 0x142405f40  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:77
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_show {
struct Watched;

// A report event delivered to the handler.  src: reasoned name
struct WatchedEvent {
    int32_t type;       // 0x00
    uint8_t flag;       // 0x04
    char pad05[3];      // 0x05
    uint32_t dataLo;    // 0x08
    uint32_t dataHi;    // 0x0c
};

// The handler installed on the watched object.  src: reasoned name
struct UserEventHandler {
    virtual void Unused();
    virtual void Report(Watched* watched, WatchedEvent* event);
};

// The source object whose chain of members leads to the watched object.  src: reasoned name
struct Mouse {
    char pad00[0x28];   // 0x000
    void* pTraits;       // 0x028
    void show();
};

struct OwnerA {
    char pad00[0x80];   // 0x000
    void* ownerB;       // 0x080
};

struct OwnerB {
    char pad00[0x2d0];  // 0x000
    void* ownerC;       // 0x2d0
};

struct OwnerC {
    char pad00[0x10];   // 0x000
    Watched* watched;   // 0x010
};

// The watched object and the report handler installed on it.  src: reasoned name
struct Watched {
    char pad00[0x10];         // 0x000
    char registry[0x218];     // 0x010
    UserEventHandler* handler;  // 0x228
};

extern "C" void** Scaleform_GFx_StateBag_GetLogState(void* self, void** result);
extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptWarning(void* object, const char* name);
extern "C" char str_No_user_event_handler_interface_is_insta[];

// Reports an unavailable watched object, or records the failure when no handler
// is installed.  src: reasoned name
void Mouse::show()
{
    OwnerC* c = (OwnerC*)((OwnerB*)((OwnerA*)pTraits)->ownerB)->ownerC;
    Watched* watched = c->watched;

    if (watched->handler != NULL) {
        WatchedEvent event;
        event.flag = 0;
        event.type = 0x15;
        event.dataLo = 0;
        event.dataHi = 0;
        watched->handler->Report(watched, &event);
        return;
    }

    void* slot;
    void** ref = Scaleform_GFx_StateBag_GetLogState(watched->registry, &slot);
    void* found = *ref;
    if (slot != NULL)
        Scaleform_RefCountImpl_Release(slot);

    if (found != NULL) {
        void** ref2 = Scaleform_GFx_StateBag_GetLogState(watched->registry, &slot);
        Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptWarning((char*)*ref2 + 0x18, str_No_user_event_handler_interface_is_insta);
        if (slot != NULL)
            Scaleform_RefCountImpl_Release(slot);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Mouse_show

// @f4 0x1424061b0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:107
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsGestureEventsGet {
// State object consulted by the query at 0x142101950.
struct QueryTarget {
    uint64_t unk00;
    uint64_t unk08;
    void* state;                // +0x10
};

// A record whose +0x2d0 slot holds the query target.
struct QueryRecord {
    uint8_t reserved[0x2d0];
    QueryTarget* target;        // +0x2d0
};

// An intermediate holder whose +0x80 slot holds the record.
struct Traits {
    uint8_t reserved[0x80];
    QueryRecord* pVM;        // +0x80
};

// The receiver: its +0x28 slot holds the holder.
struct Multitouch {
    uint8_t reserved[0x28];
    Traits* pTraits;        // +0x28
    void supportsGestureEventsGet(bool* out);
};

extern "C" int Scaleform_GFx_MovieImpl_GetSupportedGesturesMask(void* state);

// Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsGestureEventsGet: asks the state query whether the owner's current state is active.
void Multitouch::supportsGestureEventsGet(bool* result)
{
    Traits* holder = pTraits;
    QueryRecord* record = holder->pVM;
    QueryTarget* target = record->target;
    void* state = target->state;
    *result = Scaleform_GFx_MovieImpl_GetSupportedGesturesMask(state) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsGestureEventsGet

// @f4 0x1424061f0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:116
namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsTouchEventsGet {
extern "C" int Scaleform_GFx_MovieImpl_GetMaxTouchPoints(void* self);

struct Multitouch {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    void* pTraits;
};

struct Inner {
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
    void* unk80;
};

struct Sub {
    uint8_t unk00[0x2d0];
    void* unk2d0;
};

extern "C" void Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsTouchEventsGet(Multitouch* self, uint8_t* out)
{
    Inner* inner = static_cast<Inner*>(self->pTraits);
    Sub* sub = static_cast<Sub*>(inner->unk80);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(sub->unk2d0) + 0x10);
    int result = Scaleform_GFx_MovieImpl_GetMaxTouchPoints(target);
    *out = result != 0 ? 1 : 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsTouchEventsGet

// @f4 0x142b368b0  Scaleform/kernel/sf_hash.h:1209
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142b368f0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:47
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_Array

// @f4 0x142b36920  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:49
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenu_NativeMenu {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_clone();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenu_NativeMenu)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenu_NativeMenu()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenu_NativeMenu = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenu_NativeMenu

// @f4 0x142b36950  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_hideBuiltInItems();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_hideBuiltInItems;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_ContextMenu_5

// @f4 0x142b36980  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:45
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsGet_SPtr();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ContextMenuBuiltInItems

// @f4 0x142b369b0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:332
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_numLockGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_1()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_1 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_numLockGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_1

// @f4 0x142b369e0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:333
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_isAccessible();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_2()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_2 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_isAccessible;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Keyboard_2

// @f4 0x142b36a10  Scaleform/gfx/as3/obj/ui/as3_obj_ui_keyboard.cpp:331
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Keyboard {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_capsLockGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Keyboard)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Keyboard()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Keyboard = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Keyboard_capsLockGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Keyboard

// @f4 0x142b36a40  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:105
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Mouse_cursorGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Mouse_cursorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_1

// @f4 0x142b36a70  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:106
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Mouse_hide();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Mouse_hide;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_2

// @f4 0x142b36aa0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:107
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Mouse_show();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Mouse_show;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Mouse_3

// @f4 0x142b36ad0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:139
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_maxTouchPointsGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_maxTouchPointsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_long

// @f4 0x142b36b00  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:140
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportedGesturesGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportedGesturesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Multitouch_Vector_String

// @f4 0x142b36b30  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:141
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsGestureEventsGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_4()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_4 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsGestureEventsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_4

// @f4 0x142b36b60  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:142
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_5 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsTouchEventsGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_5()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_5 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_supportsTouchEventsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_ui_Multitouch_5

// @f4 0x142b36b90  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:137
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_ui_Multitouch

// @f4 0x142b36bc0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:46
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_builtInItemsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_ContextMenuBuiltInItems

// @f4 0x142b36bf0  Scaleform/gfx/as3/obj/ui/as3_obj_ui_contextmenu.cpp:48
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_ui_ContextMenu_customItemsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_ui_ContextMenu

// @f4 0x142b36c20  Scaleform/gfx/as3/obj/ui/as3_obj_ui_mouse.cpp:104
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Mouse_cursorSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Mouse_cursorSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Mouse

// @f4 0x142b36c50  Scaleform/gfx/as3/obj/ui/as3_obj_ui_multitouch.cpp:138
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_ui_Multitouch_inputModeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Multitouch
