// Functions of Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <type_traits>
#include "shared/AnimationContext.h"
#include "shared/CallContext.h"
#include "shared/CallState.h"
#include "shared/ConstructedObject.h"
#include "shared/Counted.h"
#include "shared/Less.h"
#include "shared/Matrix3x4.h"
#include "shared/NativeBaseA.h"
#include "shared/NativeBaseB.h"
#include "shared/ResultSlot.h"
#include "shared/ResultValue.h"
#include "shared/CheckResult.h"
#include "shared/ASStringNode.h"

// @f4 0x142400620  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:305
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_MakeClassTraits {
struct SubObject {
    void* vtable;
};

struct MemoryHeap {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual SubObject* Allocate(uint32_t size, uint32_t alignment);
};

struct VM {
    uint8_t unknown_00[0x30];
    MemoryHeap* allocator;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(SubObject* object) : primary(object) {}

    SubObject* primary;
};

extern char Scaleform_GFx_AS3_fl_external_ExtensionContextCI;
extern char Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_vftable;
extern char Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_vftable;
extern char Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(SubObject* object, VM* params, void* baseTable);
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(SubObject* object, VM* params, void* baseTable);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(SubObject* primary, SubObject* secondary);
void Scaleform_GFx_AS3_Class_ctor(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_MakeClassTraits(VM* vm)
{
    MemoryHeap* allocator = vm->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(primary, vm, &Scaleform_GFx_AS3_fl_external_ExtensionContextCI);
        primary->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_vftable;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(secondary, vm, &Scaleform_GFx_AS3_fl_external_ExtensionContextCI);
        secondary->vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_vftable;
    }
    else
        secondary = 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        Scaleform_GFx_AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_vftable;
    }
    return holder;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_MakeClassTraits

// @f4 0x142400710  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExtensionContext_Object {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_Object(void* unused, VM* ctx, Value* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object_at_8, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExtensionContext_Object

// @f4 0x142400900  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_external_ExtensionContext_2 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_ExtensionContext(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2(Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_external_ExtensionContext_2

// @f4 0x142400920  Scaleform/gfx/as3/as3_marshalling.h:2626
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExtensionContext(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3_at_8, apD);
}

// @f4 0x142400bb0  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:251
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_external_ExternalInterfaceCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_external {
class ExternalInterface
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ExternalInterface(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_vftable;
    }
    static Pickable<ExternalInterface> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_external {
class ExternalInterface;
}}

namespace Classes { namespace fl_external {
class ExternalInterface
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ExternalInterface(ClassTraits::fl_external::ExternalInterface& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0fd20 (TypeInfo "ExternalInterface", package "flash.external"; its factory slot is this function)
Pickable<ClassTraits::fl_external::ExternalInterface> ClassTraits::fl_external::ExternalInterface::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ExternalInterface> ctr(new (mh) ExternalInterface(vm, Scaleform_GFx_AS3_fl_external_ExternalInterfaceCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_external::ExternalInterface> itr(static_cast<InstanceTraits::fl_external::ExternalInterface*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_external_ExternalInterfaceCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_external::ExternalInterface> cl(new (mh) Classes::fl_external::ExternalInterface(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_MakeClassTraits

// @f4 0x142400ca0  Scaleform/gfx/as3/as3_marshalling.h:2626
struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_external_ExternalInterface)(bool& result);

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExternalInterface_0(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_external_ExternalInterface)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}

// @f4 0x142400d10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExternalInterface_1 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,1,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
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

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1)(char* instance, bool* result);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1_at_8;

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExternalInterface_1(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<bool> args;

    args.Vm = vm;
    char* instance = obj->value.VS._1.VStr + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1_at_8;
    args.Result = result;
    args.r = false;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1(instance, &args.r);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExternalInterface_1

// @f4 0x142400d80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ExternalInterface {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_ExternalInterface(void* unused, VM* vm, Value* obj, char* result, unsigned int argc, Unknown* argv) {
    char* data = obj->data;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (!vm->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface(data + Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ExternalInterface

// @f4 0x142400de0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExternalInterface_3 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3_at_8;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExternalInterface_3(void* owner, VM* vm, AnimationContext* obj, void* result) {
    char* anchor = obj->anchor;
    Frame args;
    args.object = vm;
    args.target = result;
    args.ref = &args.object->node->attachment->object;
    ++args.ref->RefCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3_at_8, &args.ref);
    if (!args.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(args.target, &args.ref);
    args.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_external_ExternalInterface_3

// @f4 0x142401040  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_external_ExternalInterface_5 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_ExternalInterface(uint64_t first, uint64_t second, Object* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5(Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_external_ExternalInterface_5

// @f4 0x142401060  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_fl_external {
struct RefCountedPtr;

void Scaleform_GFx_AS3_Value_Pick_Object(RefCountedPtr* self, void* src);

// Stand-in for the pointer-like object whose assignment this forwards.
struct RefCountedPtr {
    void set(void* src);
};

RefCountedPtr* Scaleform_GFx_AS3_Value_operator_assign_fl_external(RefCountedPtr* self, void* v) {
    Scaleform_GFx_AS3_Value_Pick_Object(self, v);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_fl_external

// @f4 0x1424010b0  Scaleform/gfx/as3/as3_marshalling.h:1201
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal() throw();

    void AddRef() throw() { refCount = (refCount + 1) & 0x8FBFFFFF; }

    void Release() throw()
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
    CollectedPointer(const CollectedPointer& other) throw() : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }

    ~CollectedPointer() throw()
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
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(CollectedObject* object) throw();
    void Scaleform_GFx_AS3_ConvertUnsafe_fl_external(const CollectedPointer& reference);
};

// Passes the referenced object on, holding an extra reference to it for the duration of the call.
void ScriptInstance::Scaleform_GFx_AS3_ConvertUnsafe_fl_external(const CollectedPointer& reference)
{
    CollectedPointer held(reference);
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(held.object);
}

// @f4 0x142401170  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_ExtensionContext {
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
StringManager* Scaleform_GFx_AS3_Impl_GetMethodDefArg_ExtensionContext(StringManager* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_ExtensionContext

// @f4 0x1424011e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_ExternalInterface {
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
StringManager* Scaleform_GFx_AS3_Impl_GetMethodDefArg_ExternalInterface(StringManager* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_ExternalInterface

// @f4 0x142401260  Scaleform/gfx/as3/as3_value.h:675
// Scaleform_GFx_AS3_Value_Pick_fl_external: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_fl_external(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}

// @f4 0x142401270  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_external {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct ExtensionContext
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, ExtensionContext* entry) throw();
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ExtensionContext* entry);

struct TaggedHandle
{
    ExtensionContext* entry;

    TaggedHandle(const TaggedHandle& other) : entry(other.entry) {}

    ~TaggedHandle()
    {
        ExtensionContext* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (ExtensionContext*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(current);
                }
            }
        }
    }
};

struct HandleSink
{
    HandleSink* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_external(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_external(void* to, TaggedHandle from)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(to, from.entry);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_external

// @f4 0x142401350  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_external {
struct ASStringNode;

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// src: Scaleform GFx SDK (public) string node and AS3 value layout
struct ASStringNode
{
    const char* data;
    char* manager;
    ASStringNode* nextAlloc;
    uint32_t refCount;

    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct ASString
{
    ASStringNode* node;

    ASString(const ASString& other) : node(other.node) { node->AddRef(); }

    void SetEmpty()
    {
        ASStringNode* empty = reinterpret_cast<ASStringNode*>(node->manager + 0x68);
        empty->AddRef();
        node->Release();
        node = empty;
    }
};


struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    void* object;

    CheckResult Convert2String(ASString& result) const;
};

struct StringConverter
{
    void* unk00;
    void* unk08;
    void* unk10;
    ASString str;

    StringConverter(void* a, void* b, int convert, const Value& value, const ASString& init);
};

// src: reasoned name; keeps a string that is optionally converted from a value
StringConverter::StringConverter(void* vm, void* result, int argc, const Value& argv, const ASString& da)
    : unk00(vm), unk08(result), unk10(0), str(da)
{
    if (argc)
    {
        uint32_t kind = argv.flags & 0x1f;
        if (((kind >= 12 && kind <= 15) || kind == 10) && argv.object == 0)
            str.SetEmpty();
        else
            argv.Convert2String(str);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_external

// @f4 0x142401400  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_external {
// src: PC_PDB_2019 0x142401400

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
namespace fl_external { class ExtensionContext; }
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
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,
    Scaleform::GFx::ASString const&,
    Scaleform::GFx::ASString const&>::UnboxArgV2(
        Scaleform::GFx::AS3::VM& vm,
        Scaleform::GFx::AS3::Value& result,
        unsigned int argc,
        Scaleform::GFx::AS3::Value const* argv,
        Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const&, Scaleform::GFx::ASString const&> const& da)
    : UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,
                 Scaleform::GFx::ASString const&>(vm, result, argc, argv, da),
      a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        a1 = argv[1];
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_external

// @f4 0x142401530  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:298
// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_vftable;
    return object;
}

// @f4 0x142401560  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:230
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_ctor

// @f4 0x142401590  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:210
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_ctor

// @f4 0x1424015c0  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:50
namespace ns_Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_ctor {

// Holds a pointer to the shared default object.  src: reasoned name
struct StringManager {
    ASStringNode* value;  // +0x00
};

// The source record reached through the owner.  src: reasoned name
struct VM {
    char pad00[0x10];
    StringManager* slot;  // +0x10
};

// The owner record reached from the derived object.  src: reasoned name
struct Traits {
    char pad00[0x80];
    VM* source;  // +0x80
};

// The constructed object: two references to the default object.  src: reasoned name
struct ExtensionContext {
    void* vfptr;             // +0x00
    char pad08[0x20];        // +0x08
    Traits* owner;            // +0x28
    char pad30[0x28];        // +0x30
    ASStringNode* first;       // +0x58
    ASStringNode* second;      // +0x60
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(ExtensionContext* self);
extern "C" char Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable[];

// src: reasoned name
ExtensionContext* Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_ctor(ExtensionContext* self)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(self);
    self->vfptr = Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable;

    ASStringNode* first = self->owner->source->slot->value;
    self->first = first;
    first->RefCount++;

    ASStringNode* second = self->owner->source->slot->value;
    self->second = second;
    second->RefCount++;

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_ctor

// @f4 0x142401620  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:244
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_ctor

// @f4 0x142401650  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:37
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_ctor

// @f4 0x1424016b0  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_external {
struct VM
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
    VM* context;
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
void Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_external(Holder* holder)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_external

// @f4 0x142401750
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_external {
struct ExtensionContext {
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
    ExtensionContext* refObject;
    ASStringNode* counter;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* counter);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t arg1, ExtensionContext* refObject);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ExtensionContext* refObject);

void Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_external(TargetObject* target) {
    ASStringNode* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }

    VM* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        ExtensionContext* refObject = target->refObject;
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

    ExtensionContext* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<ExtensionContext*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(refObject);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_external

// @f4 0x142401800
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_fl_external {
struct ASStringNode
{
    uint8_t  unk00[0x18];
    int32_t  refCount; // 0x18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* shared);
struct Scaleform_GFx_AS3_UnboxArgV2_dtor_SPtr_Object;
void Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_external(Scaleform_GFx_AS3_UnboxArgV2_dtor_SPtr_Object* object);

// Reasoned: releases the shared data (0x20), then the rest.
struct Scaleform_GFx_AS3_UnboxArgV2_dtor_SPtr_Object
{
    void Scaleform_GFx_AS3_UnboxArgV2_dtor_SPtr();

    uint8_t               unk00[0x20];
    ASStringNode* shared; // 0x20
};

void Scaleform_GFx_AS3_UnboxArgV2_dtor_SPtr_Object::Scaleform_GFx_AS3_UnboxArgV2_dtor_SPtr()
{
    ASStringNode* s = shared;
    if (--s->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(s);
    Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_external(this);
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_fl_external

// @f4 0x142401830
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ExtensionContext {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_dtor(ExtensionContext* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_dtor

// @f4 0x1424018b0  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_dtor {
extern "C" void* Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable;
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void* self);

struct ExtensionContext {
    void* vtable;
    uint8_t unk08[0x50];
    void* ptr58;
    void* ptr60;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_dtor(ExtensionContext* self)
{
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable;
    void* p60 = self->ptr60;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p60) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(p60);
    }
    void* p58 = self->ptr58;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p58) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(p58);
    }
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_dtor

// @f4 0x1424018f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct ExternalInterface {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_dtor(ExternalInterface* self) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_dtor

// @f4 0x142401980
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_scalar_deleting_dtor {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// Reference-counted traits object; RefCount sits at offset 0x20. // src: PDB 1.10.155
struct Traits
{
    char pad0[0x20];
    uint32_t RefCount;
};

// Heap object with a vtable; the Free slot sits at vtable offset 0x60.
struct GlobalHeapVtable
{
    char pad0[0x60];
    void (*Free)(void* heap, void* ptr);
};

struct GlobalHeap
{
    GlobalHeapVtable* vtable;
};

// ClassTraits object; the managed object pointer sits at offset 0xc8. // src: PDB 1.10.155
struct ExtensionContext
{
    char pad0[0xc8];
    Traits* pObject;
};

// ReleaseInternal of the GC reference-counted base. // src: PDB 1.10.155
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Traits* pObject);
// Traits base destructor. // src: PDB 1.10.155
extern "C" void Scaleform_GFx_AS3_Traits_dtor(ExtensionContext* pTraits);

// ClassTraits::fl_external::ExtensionContext scalar deleting destructor. // src: PDB 1.10.155
ExtensionContext* Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_scalar_deleting_dtor(ExtensionContext* this_ptr, int flags)
{
    Traits* pObject = this_ptr->pObject;
    if (pObject != nullptr)
    {
        if (((uintptr_t)pObject & 1) != 0)
        {
            this_ptr->pObject = (Traits*)((char*)pObject - 1);
        }
        else
        {
            uint32_t refCount = pObject->RefCount;
            if ((refCount & 0x3fffffu) != 0)
            {
                pObject->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(this_ptr);
    if ((flags & 1) != 0)
    {
        GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        heap->vtable->Free(heap, this_ptr);
    }
    return this_ptr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExtensionContext_scalar_deleting_dtor

// @f4 0x1424019f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_scalar_deleting_dtor

// @f4 0x142401a30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_scalar_deleting_dtor

// @f4 0x142401a70
namespace ns_Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_scalar_deleting_dtor {
extern char Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void* object);

struct ExtensionContext;

struct ASStringNode {
    char pad00[0x18];
    int refCount;
};

struct MemoryHeap {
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
    virtual void Free(void* object);
};

struct ExtensionContext {
    void* vtable;
    char pad08[0x50];
    ASStringNode* block58;
    ASStringNode* block60;
};

ExtensionContext* Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_scalar_deleting_dtor(ExtensionContext* self, int freeFlags)
{
    self->vtable = (void*)&Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable;

    ASStringNode* block60 = self->block60;
    if (--block60->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(block60);
    }

    ASStringNode* block58 = self->block58;
    if (--block58->refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(block58);
    }

    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(self);

    if (freeFlags & 1) {
        MemoryHeap* subsystem = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        subsystem->Free(self);
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_scalar_deleting_dtor

// @f4 0x142401ae0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_scalar_deleting_dtor {
struct ExternalInterface {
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

void Scaleform_GFx_AS3_Traits_dtor(ExternalInterface* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
ExternalInterface* Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_scalar_deleting_dtor(ExternalInterface* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_external_ExternalInterface_scalar_deleting_dtor

// @f4 0x142401b50
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_scalar_deleting_dtor

// @f4 0x142401c00  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.h:145
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable[];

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

    ASStringNodeHolder& operator=(const ASStringNodeHolder& other)
    {
        pNode = other.pNode;
        ASStringNode* node = pNode;
        ++node->RefCount;
        return *this;
    }
};

struct ASString : ASStringNodeHolder
{
    using ASStringNodeHolder::operator=;
};

struct StringManager
{
    ASStringNodeHolder Builtins[1];
};

namespace AS3
{
struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_external { class ExtensionContext; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object {};
class EventDispatcher : public Event {};
}
namespace fl_external
{
class ExtensionContext : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_external::ExtensionContext> MakeInstance(ExtensionContext& t);
};
}
}

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
protected:
    __declspec(nothrow) EventDispatcher(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char eventState[0x20];
    AS3::Traits* pTraits;
    char eventTail[0x28];
};
}

namespace fl_external
{
class ExtensionContext : public fl_events::EventDispatcher
{
public:
    __forceinline __declspec(nothrow) explicit ExtensionContext(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_vftable;
        field58 = pTraits->pVM->StringManagerRef.Builtins[0];
        field60 = pTraits->pVM->StringManagerRef.Builtins[0];
    }

private:
    ASString field58;
    ASString field60;
};
}
}

namespace InstanceTraits
{
namespace fl_external
{
// src: PC_PDB_2019 0x142401c00
Pickable<Instances::fl_external::ExtensionContext> ExtensionContext::MakeInstance(ExtensionContext& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_external::ExtensionContext>(
        storage ? new (storage) Instances::fl_external::ExtensionContext(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_external_ExtensionContext_MakeInstance

// @f4 0x142401d60  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:56
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_actionScriptDataGet()
{
}

// @f4 0x142401d70  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:80
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_actionScriptDataSet()
{
}

// @f4 0x142401d80  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:109
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_addCallback {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct ExternalInterface;
struct Traits;
struct Object3;

struct ExternalInterface
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
    void addCallback(void* apArg2, void* apArg3, void* apArg4);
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

void Scaleform_GFx_AS3_MovieRoot_AddInvokeAlias(void*, void*, void*);

void ExternalInterface::addCallback(void* result, void* functionName, void* closure)
{
    Scaleform_GFx_AS3_MovieRoot_AddInvokeAlias(m28->m80->m2d0, functionName, closure);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_addCallback

// @f4 0x142401da0  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:42
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_availableGet {
namespace Scaleform { namespace GFx {

class ExternalInterface;

class MovieImpl
{
public:
    ExternalInterface* GetExternalInterface() const { return externalInterface; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230;
    ExternalInterface* externalInterface;   // +0x238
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

namespace Classes { namespace fl_external {

class ExternalInterface
{
public:
    void availableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "available" (property getter of the ActionScript class ExternalInterface)
void ExternalInterface::availableGet(bool& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->GetExternalInterface() != NULL;
}

} }   // namespace Classes::fl_external

} } }   // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_availableGet

// @f4 0x142401dd0  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:101
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_call()
{
}

// @f4 0x142401ff0  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:235
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_createExtensionContext()
{
}

// @f4 0x142402000  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:158
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_dispose()
{
}

// @f4 0x142402010  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:260
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_getExtensionDirectory()
{
}

// @f4 0x142402020  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:62
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_marshallExceptionsGet {
struct Arg1;
struct ExternalInterface;
struct Local8;
struct Traits;
struct Type4_80;
struct Type5_2d0;
struct Type6_10;
struct Result0;
struct Type8_0;

struct Arg1
{
	unsigned char u0;
};

struct ExternalInterface
{
	char pad00[0x28];
	Traits* pTraits;
    void marshallExceptionsGet(Arg1* apArg1);
};

struct Local8
{
	unsigned __int64 u0;
};

struct Traits
{
	char pad00[0x80];
	Type4_80* pVM;
};

struct Type4_80
{
	char pad00[0x2d0];
	Type5_2d0* p2d0;
};

struct Type5_2d0
{
	char pad00[0x10];
	Type6_10* p10;
};

struct Member10_Type6_10
{
	char data[0x8];
};

struct Type6_10
{
	char pad00[0x10];
	Member10_Type6_10 k10;
};

struct Result0
{
	Type8_0* p0;
};

struct Member18_Type8_0
{
	char data[0x8];
};

struct Type8_0
{
	char pad00[0x18];
	Member18_Type8_0 k18;
};

extern char str_ExternalInterface_marshallExceptions_is[];
Result0* Scaleform_GFx_StateBag_GetLogState(void*, void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogWarning(void*, void*);

void ExternalInterface::marshallExceptionsGet(Arg1* result)
{
	Local8 kLocal8;
	result->u0 = 0;
	Result0* logState = Scaleform_GFx_StateBag_GetLogState(&pTraits->pVM->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	Type8_0* v1 = logState->p0;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	if (v1)
	{
	Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogWarning(&v1->k18, str_ExternalInterface_marshallExceptions_is);
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_marshallExceptionsGet

// @f4 0x142402080  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:78
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_marshallExceptionsSet {
struct ExternalInterface;
struct Local8;
struct Traits;
struct Type3_80;
struct Type4_2d0;
struct Type5_10;
struct Result0;
struct Type7_0;

struct ExternalInterface
{
	char pad00[0x28];
	Traits* p28;
    void marshallExceptionsSet();
};

struct Local8
{
	unsigned __int64 u0;
};

struct Traits
{
	char pad00[0x80];
	Type3_80* pVM;
};

struct Type3_80
{
	char pad00[0x2d0];
	Type4_2d0* p2d0;
};

struct Type4_2d0
{
	char pad00[0x10];
	Type5_10* p10;
};

struct Member10_Type5_10
{
	char data[0x8];
};

struct Type5_10
{
	char pad00[0x10];
	Member10_Type5_10 k10;
};

struct Result0
{
	Type7_0* p0;
};

struct Member18_Type7_0
{
	char data[0x8];
};

struct Type7_0
{
	char pad00[0x18];
	Member18_Type7_0 k18;
};

extern char str_ExternalInterface_marshallExceptions_is[];
Result0* Scaleform_GFx_StateBag_GetLogState(void*, void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogWarning(void*, void*);

void ExternalInterface::marshallExceptionsSet()
{
	Local8 kLocal8;
	Result0* logState = Scaleform_GFx_StateBag_GetLogState(&p28->pVM->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	Type7_0* v1 = logState->p0;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	if (v1)
	{
	Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogWarning(&v1->k18, str_ExternalInterface_marshallExceptions_is);
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_marshallExceptionsSet

// @f4 0x1424020e0  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:94
namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_objectIDGet {
void Scaleform_RefCountImpl_Release(void* object);   // Scaleform::RefCountVImpl::Release

namespace Scaleform {

template <class T> class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    char pad00[0x18];
    int RefCount;       // 0x18
};

class ASConstString { };
class ASString : public ASConstString
{
public:
    ASString& operator=(const ASString& src)
    {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
        return *this;
    }
    ASStringNode* pNode;
};

class LogState;
template <class T> class LogBase
{
public:
    void LogWarning(const char* fmt, ...) const;
};
struct LogStateHeader { void* vptr; char pad08[0x10]; };
class LogState : public LogStateHeader, public LogBase<LogState>
{
};

class StateBag
{
public:
    Ptr<LogState> GetLogState() const;
};

struct LogOwner { char pad00[0x10]; StateBag bag; };
struct LogHolder { char pad00[0x10]; LogOwner* pOwner; };
struct StrHolder { char pad00[0x10]; ASStringNode* pEmpty; };
struct Root
{
    char pad00[0x10];
    StrHolder* pStrings;        // 0x10
    char pad18[0x2d0 - 0x18];
    LogHolder* pLog;            // 0x2d0
};
struct VMBase { char pad00[0x80]; Root* pRoot; };

namespace AS3 {
class Class { public: virtual void v0(); char pad08[0x20]; VMBase* pVM; };

namespace Classes { namespace fl_external {

class ExternalInterface : public Class
{
public:
    void objectIDGet(ASString& result);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

// src: PC_PDB_2019 0x1424020e0
void ExternalInterface::objectIDGet(ASString& result)
{
    ASStringNode* empty = pVM->pRoot->pStrings->pEmpty;
    empty->AddRef();
    result.pNode->Release();
    result.pNode = empty;
    LogState* pLog = pVM->pRoot->pLog->pOwner->bag.GetLogState().GetPtr();
    if (pLog)
        pLog->LogWarning("ExternalInterface::objectID is not supported.");
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_objectIDGet

// @f4 0x142b36630  Scaleform/kernel/sf_hash.h:1209
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142b36670  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:41
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_dispose();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_dispose;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_3

// @f4 0x142b366a0  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:38
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_actionScriptDataGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_actionScriptDataGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExtensionContext_Object

// @f4 0x142b366d0  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:214
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_marshallExceptionsGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_marshallExceptionsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_1

// @f4 0x142b36700  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:216
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_objectIDGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_objectIDGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_external_ExternalInterface_3

// @f4 0x142b36730  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:213
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_external_ExternalInterface {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_availableGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_external_ExternalInterface)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_external_ExternalInterface()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_external_ExternalInterface = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_availableGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_external_ExternalInterface

// @f4 0x142b36760  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:280
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_external_ExtensionContext {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_getExtensionDirectory();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_external_ExtensionContext)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_external_ExtensionContext()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_external_ExtensionContext = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_getExtensionDirectory;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_external_ExtensionContext

// @f4 0x142b36790  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:39
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_external_ExtensionContext_1 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_actionScriptDataSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_external_ExtensionContext_1)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_external_ExtensionContext_1()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_external_ExtensionContext_1 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_actionScriptDataSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_external_ExtensionContext_1

// @f4 0x142b367c0  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:215
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_marshallExceptionsSet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_marshallExceptionsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_ExternalInterface

// @f4 0x142b367f0  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:279
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_createExtensionContext();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_0()
{
	Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_0 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_external_ExtensionContext_createExtensionContext;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_0

// @f4 0x142b36820  Scaleform/gfx/as3/obj/external/as3_obj_external_extensioncontext.cpp:40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_call();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2()
{
	Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_external_ExtensionContext_call;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExtensionContext_2

// @f4 0x142b36850  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:217
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_4 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_addCallback();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_4()
{
	Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_4 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_addCallback;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_4

// @f4 0x142b36880  Scaleform/gfx/as3/obj/external/as3_obj_external_externalinterface.cpp:218
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_call();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5()
{
	Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5 = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_external_ExternalInterface_call;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_external_ExternalInterface_5
