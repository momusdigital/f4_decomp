// Functions of Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include "shared/ASStringManager.h"
#include "shared/CheckResult.h"
#include "shared/Condition.h"
#include "shared/ConstructedObject.h"
#include "shared/Frame.h"
#include "shared/InstTraits.h"
#include "shared/ThunkInfo.h"
#include "shared/Container.h"
#include "shared/RefCounted.h"
#include "shared/ASStringNode.h"
#include "enums/Scaleform_GFx_AS3.h"

// @f4 0x14222d770  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspathcommand.cpp:74
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_display_GraphicsPathCommandCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class GraphicsPathCommand : public Traits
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

namespace fl_display
{
class GraphicsPathCommand : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    GraphicsPathCommand(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_vftable;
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
class GraphicsPathCommandClass : public Class
{
public:
    __declspec(nothrow) explicit GraphicsPathCommandClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_vftable;
        f0 = 6;
        f1 = 3;
        f2 = 2;
        f3 = 1;
        f4 = 0;
        f5 = 5;
        f6 = 4;
    }

private:
    unsigned int f0;
    unsigned int f1;
    unsigned int f2;
    unsigned int f3;
    unsigned int f4;
    unsigned int f5;
    unsigned int f6;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14222d770
Pickable<Traits> GraphicsPathCommand::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(GraphicsPathCommand), 0)) GraphicsPathCommand(vm, Scaleform_GFx_AS3_fl_display_GraphicsPathCommandCI));
    InstanceTraits::fl_display::GraphicsPathCommand* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::GraphicsPathCommand), 0))
            InstanceTraits::fl_display::GraphicsPathCommand;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_GraphicsPathCommandCI) : instance);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(GraphicsPathCommandClass), 0)) GraphicsPathCommandClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_MakeClassTraits

// @f4 0x14222ddb0  Scaleform/gfx/as3/obj/display/as3_obj_display_stagedisplaystate.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_StageDisplayStateCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14222ddb0
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_StageDisplayStateCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_StageDisplayStateCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_vftable;
        cls->s0 = "fullScreen";
        cls->s1 = "fullScreenInteractive";
        cls->s2 = "normal";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_MakeClassTraits

// @f4 0x14222df30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Stage_44 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_44_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_44)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Stage_44(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_44(Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_44_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Stage_44

// @f4 0x14222e2b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_3 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_3)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_3(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_3(target + Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_3_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_3

// @f4 0x14222e3f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_3 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_3;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14222e3f0
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_3(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_3.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_3.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_3

// @f4 0x14222e750  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_InteractiveObject_4 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_InteractiveObject_4(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4(Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_InteractiveObject_4

// @f4 0x14222e770  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_46 {
struct RefCount { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct LocalVM { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct Obj : BaseA, BaseB {};

extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* self, CheckResult* outRet, int32_t* outVal);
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

typedef void (Obj::*Method)(SPtr&, int32_t);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_46;

struct CallState {
    LocalVM& vm;
    Value& result;
    SPtr resVal;
    int32_t a1;
    CallState(LocalVM& v, Value& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x14222e770
void Func(
    const void* ti,
    LocalVM& vm,
    const Value& selfVal,
    Value& result,
    uint32_t argc,
    const Value* argv)
{
    (void)ti;
    Obj* obj = reinterpret_cast<Obj*>(selfVal.val0);
    CallState args(vm, result);
    if (argc > 0) {
        CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, &args.a1);
    }
    if (!vm.exception) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_46)(args.resVal, args.a1);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_46

// @f4 0x14222e870  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_45 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_45_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_45)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_45(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_45(target + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_45_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_45

// @f4 0x14222e8d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_1 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_1)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_1(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_1(target + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_1_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_1

// @f4 0x14222f0e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Sprite_1 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_1)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Sprite_1(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_1(target + Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_1_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Sprite_1

// @f4 0x14222f370  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspathwinding.cpp:64
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_MakeClassTraits {
// src: PC_PDB_2019 0x14222f370

class Traits;

class MemoryHeap {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void* Alloc(unsigned long long size, unsigned int alignment);
};

class VM {
public:
    char m_pad[0x30];
    MemoryHeap* MHeap;
};

class ClassObject {
public:
    void* m_vtable;
    char m_pad[0xc8];
};

class InstanceObject {
public:
    void* m_vtable;
    char m_pad[0xe8];
};

class ClassClass {
public:
    void* m_vtable;
    char m_pad[0x48];
    const char* m_name;
    const char* m_alternateName;
};

class Pickable {
public:
    Traits* pV;

    explicit Pickable(Traits* value) : pV(value) {}
    Pickable(Pickable const& other);
};

extern char Scaleform_GFx_AS3_fl_display_GraphicsPathWindingCI[];
extern char Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_vftable[];
extern char Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_vftable[];

extern void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* self, VM* vm, void* classInfo);
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* self, VM* vm, void* classInfo);
extern void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* traits, void* instanceTraits);
extern void Scaleform_GFx_AS3_Class_ctor(void* self, void* traits);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_MakeClassTraits(VM* vm) {
    MemoryHeap* heap = vm->MHeap;
    ClassObject* classObject = static_cast<ClassObject*>(heap->Alloc(sizeof(ClassObject), 0));
    if (classObject) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(classObject, vm, Scaleform_GFx_AS3_fl_display_GraphicsPathWindingCI);
        classObject->m_vtable = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_vftable;
    } else {
        classObject = 0;
    }
    Pickable result(reinterpret_cast<Traits*>(classObject));
    InstanceObject* instance = 0;
    InstanceObject* instanceAlloc = static_cast<InstanceObject*>(heap->Alloc(sizeof(InstanceObject), 0));
    if (instanceAlloc)
        instance = static_cast<InstanceObject*>(Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instanceAlloc, vm, Scaleform_GFx_AS3_fl_display_GraphicsPathWindingCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, instance);
    ClassClass* classClass = static_cast<ClassClass*>(heap->Alloc(sizeof(ClassClass), 0));
    if (classClass) {
        Scaleform_GFx_AS3_Class_ctor(classClass, result.pV);
        classClass->m_vtable = Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_vftable;
        classClass->m_name = "evenOdd";
        classClass->m_alternateName = "nonZero";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_MakeClassTraits

// @f4 0x14222f640  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_47 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_47;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14222f640
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_47(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_47.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_47.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_47

// @f4 0x14222f6d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplayObject_6 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,6,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
// stores the returned bool into the result value. // src: PC_PDB_2019 0x14222f6d0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct ThunkInfo;

// src: PC_PDB_2019 0x14222f6d0
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PC_PDB_2019 0x14222f6d0
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PC_PDB_2019 0x14222f6d0
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PC_PDB_2019 0x14222f6d0
class Value
{
public:
    unsigned long Flags;   // +0x00
    unsigned int m_pad04;  // +0x04
    void* m_pad08;         // +0x08
    VU value;              // +0x10
};

// src: PC_PDB_2019 0x14222f6d0
class VM
{
public:
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PC_PDB_2019 0x14222f6d0
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& __formal, VM& vm, const Value& obj, Value& result, unsigned int args,
                     const Value* argValues);
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6)(char* instance, bool* result);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6_at_8;

template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 6, bool>::Func(const ThunkInfo& __formal, VM& vm,
                                                                    const Value& obj, Value& result,
                                                                    unsigned int args, const Value* argValues)
{
    UnboxArgV0<bool> callArgs;

    callArgs.Vm = &vm;
    char* instance = obj.value.VS._1.VStr + Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6_at_8;
    callArgs.Result = &result;
    callArgs.r = false;
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6(instance, &callArgs.r);
    if (!callArgs.Vm->HandleException)
    {
        bool bValue = callArgs.r;
        VU returned;
        Value* pResult = callArgs.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE1 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplayObject_6

// @f4 0x14222f740  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Stage_48 {
// ActionScript 3 values, virtual machine and thunk argument block.
// Layouts follow the class definitions. // src: PDB 1.10.155

struct Value
{
    enum Kind
    {
        LastPrimitive = 9,
        KindMask = 31
    };

    union Payload
    {
        void* Object;   // +0x10
        double Number;
        struct
        {
            void* First;
            void* Second;
        } Pair;
    };

    unsigned int Flags;   // +0x00
    void* Bonus;          // +0x08
    Payload data;         // +0x10
};

struct VM
{
    char pad[0xa8];
    bool HandleException;   // +0xa8
};

// Unboxed arguments handed to the script method.
struct UnboxArgV2
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    void* Arg0;    // +0x10
    long Arg1;     // +0x18
};

// Value::ReleaseInternal / Value::ReleaseWeakRef
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
// AS3::Impl::CoerceInternal
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* vm, const void* type, Value* out, const Value* in);
// Value::Convert2Int32
void Scaleform_GFx_AS3_Value_Convert2Int32(const Value* value, bool* ok, long* out);

extern const unsigned char Scaleform_GFx_AS3_fl_display_DisplayObjectTI[];   // DisplayObject type info
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_48)(void* self, Value* result, void* arg0, long arg1);
extern int Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_48_at_8;                     // this-adjust delta for the method

// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,48,
//     Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*,
//     long>::Func
// src: PC_PDB_2019 0x14222f740
void Scaleform_GFx_AS3_ThunkFunc2_Func_Stage_48(const void* formal, VM& vm, const Value& obj, Value& result, unsigned int argc,
                   const Value* argv)
{
    void* instance = obj.data.Object;

    UnboxArgV2 args;
    args.Vm = &vm;
    args.Result = &result;
    args.Arg0 = 0;

    if (argc > 0)
    {
        Value converted;
        converted.Flags = 0;
        converted.Bonus = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &converted, argv);
        args.Arg0 = converted.data.Object;
        if (static_cast<Value::Kind>(converted.Flags & Value::KindMask) > Value::LastPrimitive)
        {
            if ((unsigned char)(converted.Flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&converted);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&converted);
        }
    }

    args.Arg1 = 0;
    long arg1 = 0;
    if (!vm.HandleException && argc > 1)
    {
        bool ok;
        Scaleform_GFx_AS3_Value_Convert2Int32(argv + 1, &ok, &args.Arg1);
        arg1 = args.Arg1;
    }

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_48((char*)instance + Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_48_at_8, args.Result, args.Arg0, arg1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Stage_48

// @f4 0x14222f8f0  Scaleform/gfx/as3/obj/display/as3_obj_display_stagequality.cpp:68
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_StageQualityCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageQuality_vftable;
extern uint8_t str_low;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14222f8f0
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_StageQualityCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_StageQualityCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x70, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_StageQuality_vftable;
        cls->f0 = "best";
        cls->f1 = "high";
        cls->f2 = (const char*)&str_low;
        cls->f3 = "medium";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_MakeClassTraits

// @f4 0x14222fb20  Scaleform/gfx/as3/obj/display/as3_obj_display_ibitmapdrawable.cpp:44
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14222fb20)

struct MemoryHeap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM {
    uint64_t f0[6];
    MemoryHeap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_IBitmapDrawableCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_MakeClassTraits(VM& vm) {
    MemoryHeap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_IBitmapDrawableCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_IBitmapDrawableCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_MakeClassTraits

// @f4 0x14222fc00  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_7 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_7)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_7(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_7(target + Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_7_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_7

// @f4 0x14222fc60  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplayObject_48 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48)(void* self, double* out);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48_at_8;
extern "C" double Scaleform_GFx_NumberUtil_NaN();

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl_display { class DisplayObject; } }

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    union VU
    {
        double NValue;
        void* VObj[2];
    };

    uint32_t Flags;
    char pad[4];
    void* Bonus;
    VU value;
};

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

}
}
}

using namespace Scaleform::GFx::AS3;


struct UnboxArgV0_Number
{
    UnboxArgV0_Number(VM& v, Value& res) throw() : vm(&v), result(&res), r(Scaleform_GFx_NumberUtil_NaN()) {}
    VM* vm;
    Value* result;
    double r;
};

// src: PC_PDB_2019 0x14222fc60
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 48, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    char* self = (char*)obj.value.VObj[0];
    UnboxArgV0_Number a(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48(self + Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48_at_8, &a.r);
    if (!a.vm->HandleException)
    {
        Value::VU v;
        v.NValue = a.r;
        Value* res = a.result;
        res->Flags = (res->Flags & 0xffffffe4) | 4;
        res->value = v;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_DisplayObject_48

// @f4 0x14222fcd0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_4 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_4)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_4(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_4(target + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_4_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_4

// @f4 0x14222fe20  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_7 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_7)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_7(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_7(target + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_7_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_7

// @f4 0x142230030  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_9;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142230030
void Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_9(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_9.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_9.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_9

// @f4 0x142230130  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_ColorTransform {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_ColorTransform(Result* result, VM* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_ColorTransform_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_ColorTransform)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_ColorTransform(void* context, VM* vm, Value* obj, uint64_t result, int32_t argc, uint64_t argv)
{
    uint8_t* data = obj->unknown010;
    Result args;
    Aux def_ags = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_ColorTransform(&args, vm, result, argc, argv, &def_ags);
    if (vm->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_ColorTransform(data + Scaleform_GFx_AS3_ThunkFunc2_Method_ColorTransform_at_8, args.unknown008, args.unknown010, args.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_ColorTransform

// @f4 0x1422302d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_49 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_49;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422302d0
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_49(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_49.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_49.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_49

// @f4 0x1422306a0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Stage_50 {
// src: PC_PDB_2019 0x1422306a0
// Scaleform AS3 thunk for Stage method 50 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance Stage;
}
}

class Value;

typedef void (Instances::fl_display::Stage::*StageMethod)(Value& result, long a0, long a1);
extern StageMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_50;   // the thunk's method pointer (code, this adjustment)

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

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
            argv[0].Convert2Int32(a0);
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
            argv[1].Convert2Int32(a1);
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
void ThunkFunc2<Instances::fl_display::Stage, 50, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::Stage* self = reinterpret_cast<Instances::fl_display::Stage*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_50)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Stage_50

// @f4 0x142230870  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BitmapData_7 {
extern "C" char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern "C" int Scaleform_GFx_AS3_ThunkFunc1_Method_BitmapData_7_at_8;

struct Value
{
    int Flags;
    char pad[4];
    unsigned __int64 Bonus;
    unsigned __int64 value;
};

struct VM
{
    char pad[0xa8];
    char flag;
};


extern "C" void (*Scaleform_GFx_AS3_ThunkFunc1_Method_BitmapData_7)(void*, Value&, void*);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(VM&, void*, Value*, const Value*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*);

// src: PC_PDB_2019 0x142230870
void Scaleform_GFx_AS3_ThunkFunc1_Func_BitmapData_7(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    void* objPtr = (void*)obj.value;
    unsigned int zero = 0;
    void* ptr = 0;
    if (argc > zero)
    {
        Value local;
        local.Flags = 0;
        local.Bonus = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &local, argv);
        int flags = local.Flags;
        ptr = (void*)local.value;
        if ((flags & 0x1f) > 9)
        {
            unsigned char shifted = (unsigned char)((unsigned int)flags >> 9);
            if ((shifted & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&local);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&local);
        }
    }
    if (vm.flag == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_BitmapData_7((char*)objPtr + Scaleform_GFx_AS3_ThunkFunc1_Method_BitmapData_7_at_8, result, ptr);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BitmapData_7

// @f4 0x142230920  Scaleform/gfx/as3/obj/display/as3_obj_display_capsstyle.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_CapsStyleCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x142230920
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_CapsStyleCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_CapsStyleCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_vftable;
        cls->s0 = "none";
        cls->s1 = "round";
        cls->s2 = "square";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_MakeClassTraits

// @f4 0x142230a30  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_9 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_9)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_9(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_9(target + Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_9_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_9

// @f4 0x1422310c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_51 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_51;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422310c0
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_51(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_51.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_51.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_51

// @f4 0x142231150  Scaleform/gfx/as3/as3_marshalling.h:2710
namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_Rectangle {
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
    uint8_t flag;
};

struct Value {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* base;
};

struct Frame {
    uint64_t pTagPtrList;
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
};

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct InitBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    void Release();
};

struct Name {
    const char* data;
};

extern "C" {
extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc5_Method_Rectangle_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc5_Method_Rectangle)(uint8_t*, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
}

void Scaleform_GFx_AS3_UnboxArgV2_ctor_BitmapData_Rectangle(Result* result, VM* context, void* arg4, uint32_t count, Frame* frame, InitBlock* init);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* context, const char* name, Variant* variant, uint64_t* slot);
void Scaleform_GFx_AS3_Value_Convert2UInt32(void* field, Name* name, uint32_t* out);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);

inline void Variant::Release()
{
    int32_t bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

void Scaleform_GFx_AS3_ThunkFunc5_Func_fl_display(void* self, VM* context, Value* obj,
                   void* result, uint32_t argc, Frame* argv)
{
    uint8_t* base = obj->base;
    Result args;
    Name name;

    {
        InitBlock init;
        init.unk00 = 0;
        init.unk08 = 0;
        init.unk10 = 0;
        init.unk18 = 0;
        init.unk20 = 0;
        Scaleform_GFx_AS3_UnboxArgV2_ctor_BitmapData_Rectangle(&args, context, result, argc, argv, &init);
    }

    args.unk20 = 0;
    if (context->flag == 0 && argc > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(context, &Scaleform_GFx_AS3_fl_geom_PointTI, &variant, &argv->unk40);
        args.unk20 = variant.extra;
        variant.Release();
    }

    args.unk28 = 0;
    if (context->flag == 0 && argc > 3)
        Scaleform_GFx_AS3_Value_Convert2UInt32(&argv->unk60, &name, &args.unk28);

    args.unk30 = 0;
    if (context->flag == 0 && argc > 4)
        Scaleform_GFx_AS3_Value_Convert2UInt32(&argv->unk80, &name, &args.unk30);

    uint32_t last = args.unk30;
    if (context->flag == 0)
        Scaleform_GFx_AS3_ThunkFunc5_Method_Rectangle(base + Scaleform_GFx_AS3_ThunkFunc5_Method_Rectangle_at_8, args.unk08, args.unk10, args.unk18,
                      args.unk20, args.unk28, last);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_Rectangle

// @f4 0x142231660  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_11 {
// src: PC_PDB_2019 0x142231660

// The Scaleform AS3 value type, the virtual machine, the thunk table entry and the dispatch
// helper this thunk uses are not part of the shared headers, so the pieces the function needs
// are declared here.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class VM;
class Value;
struct ThunkInfo;

namespace Instances
{
namespace fl_display
{
class InteractiveObject;
}
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// Outcome of a value coercion: false when the value could not be converted.
class CheckResult
{
public:
    CheckResult(bool result);
    CheckResult(const CheckResult& other);

    bool Result;
};

// The AS3 virtual machine. Only the exception flag is used here, but the members before it
// are named so the flag keeps the offset the engine's own code gives it: the two reference
// members, the initializer counter and the heap pointer, then the operand stack, the register
// file and the scope stack of the current call frame, which this function never touches.
class VM
{
public:
    virtual void Unused();

    bool Initialized;                        // 0x08
    bool InDestructor;                       // 0x09
    bool LoadingAbcFile;                     // 0x0a
    void* pStringManager;                    // 0x10
    void* pGCGuard;                          // 0x18
    void* pFlashUI;                          // 0x20
    int InInitializer;                       // 0x28
    void* pMemoryHeap;                       // 0x30
    void* pXMLSupport;                       // 0x38
    unsigned __int64 OpStack[4];             // 0x40
    unsigned __int64 RegisterFile[5];        // 0x60
    unsigned __int64 ScopeStack[4];          // 0x88
    bool HandleException;                    // 0xa8, set while an AS3 exception unwinds
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    CheckResult Convert2Int32(long& result) const;

    unsigned long Flags;                     // 0x00
    unsigned __int64 Bonus;                  // 0x08
    union
    {
        void* m_pointer;
        unsigned __int64 m_integer;
        double m_number;
        unsigned __int64 m_bits[2];
    } value;                                 // 0x10
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

// The event-dispatch base of the display tree and the interface a display object offers to
// the Flash player; a display object is both.
class EventDispatcherBase
{
public:
    virtual void Unused1();
};

class IPlayerObject
{
public:
    virtual void Unused2();
};

class InteractiveObject : public EventDispatcherBase, public IPlayerObject
{
public:
    void tabIndexSet(const Value& value, long index);
};

}  // namespace fl_display
}  // namespace Instances

// Entry of the table of compiled method pointers: the function to call and the adjustment the
// engine applies to the object pointer. Filled in when the unit is registered.
typedef void (Instances::fl_display::InteractiveObject::*MethodPtr)(const Value&, long);

extern MethodPtr Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_11;

// Unboxes the argument of a one-argument method and keeps the value the method is called on.
class UnboxArg1
{
public:
    UnboxArg1(VM& vm, Value& result, unsigned argc, const Value* argv);

    VM* m_pVM;
    Value* m_pResult;
    long m_arg;
};

inline UnboxArg1::UnboxArg1(VM& vm, Value& result, unsigned argc, const Value* argv)
    : m_pVM(&vm), m_pResult(&result), m_arg(0)
{
    if (argc > 0)
        argv->Convert2Int32(m_arg);
}

// A thunk of the AS3 method table: it unboxes the value arguments and forwards them to the
// native method the table entry names.
template <class T, int Id, class P1, class R>
class ThunkFunc1
{
public:
    static void Func(const ThunkInfo& thunkInfo, VM& vm, const Value& obj, Value& result, unsigned argc,
                     const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T, int Id, class P1, class R>
void ThunkFunc1<T, Id, P1, R>::Func(const ThunkInfo& thunkInfo, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    T* pthis = (T*)obj.value.m_pointer;
    UnboxArg1 args(vm, result, argc, argv);
    if (!vm.HandleException)
        (pthis->*Scaleform_GFx_AS3_ThunkFunc1_Method_InteractiveObject_11)(*args.m_pResult, args.m_arg);
}

template class ThunkFunc1<Instances::fl_display::InteractiveObject, 11, const Value, long>;

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_InteractiveObject_11

// @f4 0x142231830  Scaleform/gfx/as3/obj/display/as3_obj_display_stagescalemode.cpp:68
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_StageScaleModeCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x142231830
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_StageScaleModeCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_StageScaleModeCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x70, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_vftable;
        cls->f0 = "exactFit";
        cls->f1 = "noBorder";
        cls->f2 = "noScale";
        cls->f3 = "showAll";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_MakeClassTraits

// @f4 0x142231940  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_11 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_11;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142231940
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_11(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_11.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_11.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_11

// @f4 0x142231c10  Scaleform/gfx/as3/as3_marshalling.h:2731
namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_9_Point {
struct Value
{
    union
    {
        uint64_t raw00;
        int32_t bits;
    };
    uint64_t value;
    uint64_t extra;
    uint64_t unk18;
};

struct Local
{
    Value result;
    uint64_t unk20;
    uint8_t unk28;
};

struct Unboxer
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct VM
{
    uint8_t unk00[0xa8];
    uint8_t flag;
};

struct Defaults
{
    uint8_t unk00[0x40];
    Value optional2;
    Value optional3;
    Value optional4;
    Value optional5;
};

struct ThunkInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* table;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_BitmapData_Rectangle(Unboxer* self, VM* vm, const void* args, uint32_t count, Defaults* defaults, Local* out);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* vm, const void* typeInfo, Value* out, const Value* in);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* value);

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc6_Method_9_Point_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc6_Method_9_Point)(uint8_t* context, void* a, void* b, void* c, uint64_t d, uint64_t e, uint64_t f, bool g);

static inline void Release(Value* value)
{
    int32_t bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

void Scaleform_GFx_AS3_ThunkFunc6_Func_BitmapData(void* context, VM* vm, ThunkInfo* obj, const void* args, uint32_t argc, Defaults* argv)
{
    uint8_t* table = obj->table;
    Local def_ags;
    Unboxer unboxer;

    def_ags.result.raw00 = 0;
    def_ags.result.value = 0;
    def_ags.result.extra = 0;
    def_ags.result.unk18 = 0;
    def_ags.unk20 = 0;
    def_ags.unk28 = 0;

    Scaleform_GFx_AS3_UnboxArgV2_ctor_BitmapData_Rectangle(&unboxer, vm, args, argc, argv, &def_ags);

    uint64_t extra3 = 0;

    uint64_t extra1 = 0;
    if (vm->flag == 0 && argc > 2)
    {
        def_ags.result.bits = 0;
        def_ags.result.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &def_ags.result, &argv->optional2);
        extra1 = def_ags.result.extra;
        Release(&def_ags.result);
    }

    uint64_t extra2 = 0;
    if (vm->flag == 0 && argc > 3)
    {
        def_ags.result.bits = 0;
        def_ags.result.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &def_ags.result, &argv->optional3);
        extra2 = def_ags.result.extra;
        Release(&def_ags.result);
    }

    if (vm->flag == 0 && argc > 4)
    {
        def_ags.result.bits = 0;
        def_ags.result.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &def_ags.result, &argv->optional4);
        extra3 = def_ags.result.extra;
        Release(&def_ags.result);
    }

    bool fifth = false;
    if (vm->flag == 0 && argc > 5)
        fifth = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->optional5);

    if (vm->flag == 0)
        Scaleform_GFx_AS3_ThunkFunc6_Method_9_Point(table + Scaleform_GFx_AS3_ThunkFunc6_Method_9_Point_at_8, unboxer.unk08, unboxer.unk10, unboxer.unk18, extra1, extra2, extra3, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_9_Point

// @f4 0x142231e00  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_53 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_53;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142231e00
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_53(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_53.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_53.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_53

// @f4 0x142232230  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BitmapData_10 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_BitmapData_10(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10(Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BitmapData_10

// @f4 0x1422324f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_10 {
struct RefCount { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct LocalVM { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct Obj : BaseA, BaseB {};

extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* self, CheckResult* outRet, int32_t* outVal);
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

typedef void (Obj::*Method)(SPtr&, int32_t);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_10;

struct CallState {
    LocalVM& vm;
    Value& result;
    SPtr resVal;
    int32_t a1;
    CallState(LocalVM& v, Value& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1422324f0
void Func(
    const void* ti,
    LocalVM& vm,
    const Value& selfVal,
    Value& result,
    uint32_t argc,
    const Value* argv)
{
    (void)ti;
    Obj* obj = reinterpret_cast<Obj*>(selfVal.val0);
    CallState args(vm, result);
    if (argc > 0) {
        CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, &args.a1);
    }
    if (!vm.exception) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_10)(args.resVal, args.a1);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_10

// @f4 0x1422325f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Sprite_9 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_9)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Sprite_9(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_9(target + Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_9_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Sprite_9

// @f4 0x1422326c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_15 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_15;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422326c0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_15(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_15.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_15.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_15

// @f4 0x142232eb0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_11 {
namespace Scaleform
{
	namespace GFx
	{
		class ASStringManager;

		// Shared, reference-counted string data.
		class ASStringNode
		{
		public:
			const char* pData;			// 00
			ASStringManager* pManager;	// 08
			ASStringNode* pNextAlloc;	// 10
			unsigned RefCount;			// 18
			unsigned HashFlags;			// 1C
			unsigned Size;				// 20

			// Scaleform::GFx::ASStringNode::ReleaseNode
			void ReleaseNode() throw();

			void AddRef()
			{
				++RefCount;
			}

			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
		};

		// Owner of all string nodes; holds the empty and null string nodes.
		class ASStringManager
		{
		public:
			char pad00[0x40];
			ASStringNode EmptyStringNode;	// 40
			ASStringNode NullStringNode;	// 68

			ASStringNode* GetEmptyStringNode()
			{
				return &EmptyStringNode;
			}

			ASStringNode* GetNullStringNode()
			{
				return &NullStringNode;
			}
		};

		class ASString
		{
		public:
			ASStringNode* pNode;

			explicit ASString(ASStringNode* node) : pNode(node)
			{
				pNode->AddRef();
			}

			ASString(const ASString& other) : pNode(other.pNode)
			{
				pNode->AddRef();
			}

			void Release()
			{
				pNode->Release();
			}

			ASStringManager* GetManager() const
			{
				return pNode->pManager;
			}

			void AssignNode(ASStringNode* node)
			{
				node->AddRef();
				pNode->Release();
				pNode = node;
			}
		};

		namespace AS3
		{
			struct ThunkInfo;

			namespace Instances
			{
				namespace fl_display
				{
					class DisplayObject;
					class __multiple_inheritance DisplayObjectContainer;
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr() : pObject(0)
				{
				}
			};

			// Holds the built-in strings of the VM.
			class StringManager
			{
			public:
				char pad000[0x208];
				ASStringManager* pStringManager;	// 208

				ASString CreateEmptyString()
				{
					return ASString(pStringManager->GetEmptyStringNode());
				}
			};

			// Result of a conversion.
			struct CheckResult
			{
				bool Result;
			};

			class Value
			{
			public:
				unsigned long Flags;	// 00
				void* Bonus;			// 08
				void* pObject;			// 10

				enum { kKindMask = 0x1f, kString = 10, kObject = 12, kLastObject = 15 };

				unsigned GetKind() const
				{
					return Flags & kKindMask;
				}

				bool IsNull() const
				{
					unsigned kind = GetKind();
					return (kind - kObject <= kLastObject - kObject || kind == kString) && pObject == 0;
				}

				void* GetObject() const
				{
					return pObject;
				}

				// Scaleform::GFx::AS3::Value::Convert2String
				CheckResult Convert2String(ASString& result) const throw();
			};

			class VM
			{
			public:
				char pad000[0x10];
				StringManager& StringManagerRef;	// 10
				char pad018[0xa8 - 0x18];
				bool HandleException;				// A8

				StringManager& GetStringManager()
				{
					return StringManagerRef;
				}

				bool IsException() const
				{
					return HandleException;
				}
			};

			// Default argument values of a one-argument thunk.
			template <class A0>
			struct DefArgs1
			{
				ASString _0;

				DefArgs1(const ASString& a0) : _0(a0)
				{
				}
			};

			// Unboxed result and first argument of a thunk call.
			template <class R, class A0>
			class UnboxArgV1
			{
			public:
				VM& vm;
				Value& result;
				R r;
				ASString _0;

				UnboxArgV1(VM& v, Value& res, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da)
					: vm(v), result(res), _0(da._0)
				{
					if (argc > 0)
					{
						const Value& arg = argv[0];
						if (arg.IsNull())
							_0.AssignNode(_0.GetManager()->GetNullStringNode());
						else
							arg.Convert2String(_0);
					}
				}

				// Destructor: releases the result and the argument.
				void Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_display_DisplayObject() throw();
			};

			template <class T, int N, class R, class A0>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw();
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// The DisplayObjectContainer method the thunk calls.
extern void (DisplayObjectContainer::*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_11)(SPtr<DisplayObject>& result, const ASString& name);

// src: PC_PDB_2019 0x142232eb0
// Calls DisplayObjectContainer method 11 (one string argument, returns a DisplayObject).
template <>
void ThunkFunc1<DisplayObjectContainer, 11, SPtr<DisplayObject>, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw()
{
	DisplayObjectContainer* real_obj = static_cast<DisplayObjectContainer*>(obj.GetObject());
	ASString empty(vm.GetStringManager().pStringManager->GetEmptyStringNode());
	DefArgs1<const ASString&> defaults(empty);
	empty.Release();
	UnboxArgV1<SPtr<DisplayObject>, const ASString&> args(vm, result, argc, argv, defaults);
	if (!vm.IsException())
		(real_obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObjectContainer_11)(args.r, args._0);
	args.Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_display_DisplayObject();
	defaults._0.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObjectContainer_11

// @f4 0x142233120  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_3 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_3)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_3(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_3(target + Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_3_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_3

// @f4 0x1422337a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Sprite_11 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Sprite(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11(Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Sprite_11

// @f4 0x142233870  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_17 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_17_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_17)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_17(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_17(target + Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_17_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_17

// @f4 0x1422338d0  Scaleform/gfx/as3/obj/display/as3_obj_display_swfversion.cpp:78
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    uint32_t f0;
    uint32_t f1;
    uint32_t f2;
    uint32_t f3;
    uint32_t f4;
    uint32_t f5;
    uint32_t f6;
    uint32_t f7;
    uint32_t f8;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_SWFVersionCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x1422338d0
PickableClassTraits MakeClassTraits(VM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_SWFVersionCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_SWFVersionCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x78, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_vftable;
        cls->f0 = 1;
        cls->f1 = 2;
        cls->f2 = 3;
        cls->f3 = 4;
        cls->f4 = 5;
        cls->f5 = 6;
        cls->f6 = 7;
        cls->f7 = 8;
        cls->f8 = 9;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_MakeClassTraits

// @f4 0x142233c20  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_BitmapData_13 {
// src: PC_PDB_2019 0x142233c20
// Scaleform AS3 thunk for BitmapData method 13 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod Scaleform_GFx_AS3_ThunkFunc3_Method_BitmapData_13;   // the thunk's method pointer (code, this adjustment)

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
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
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

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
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

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 13, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc3_Method_BitmapData_13)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_BitmapData_13

// @f4 0x142234200  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_58 {
extern bool (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_58)(void* self, bool* out, void* a0);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_58_at_8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { char data[0x30]; };
class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseInternal() throw();
    void AssignUnsafe(bool b) throw()
    {
        VU v;
        Flags = (Flags & 0xffffffe1) | 1;
        v.BValue = b;
        value = v;
    }

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

struct UnboxArgV1_bool_DO
{
    UnboxArgV1_bool_DO(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), r(false), a0(0)
    {
        if (argc > 0)
        {
            Value t;
            Impl::CoerceInternal(v, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, t, argv[0]);
            a0 = t.value.VObj[0];
        }
    }
    VM* vm;
    Value* result;
    bool r;
    void* a0;
};

// src: PC_PDB_2019 0x142234200
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 58, bool, Instances::fl_display::DisplayObject*>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.value.VObj[0];
    UnboxArgV1_bool_DO args(vm, result, argc, argv);
    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_58((char*)self + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_58_at_8, &args.r, args.a0);
    if (!args.vm->HandleException)
    {
        args.result->AssignUnsafe(args.r);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_58

// @f4 0x142234510  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_14 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_14_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_14)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_14(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_14(Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_14_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_14

// @f4 0x142234620  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Sprite_13 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_13)(Value& result, long a0);

// src: PC_PDB_2019 0x142234620
template <>
void ThunkFunc1<Instances::fl_display::Sprite, 13, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_Sprite_13)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Sprite_13

// @f4 0x142235170  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_16 {
struct Value { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct DisplayObjectContainer : BaseA, BaseB {};

typedef void (DisplayObjectContainer::*Method)(const Value&, int32_t, int32_t);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_16;
extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* self, CheckResult* outRet, int32_t* outVal);

struct CallState {
    VM& vm;
    Value& result;
    int32_t a1;
    uint32_t pad14;
    int32_t a2;
    CallState(VM& v, Value& r) : vm(v), result(r), a1(0) {}
};

// Dispatches a 2-argument Scaleform AS3 method with a const Value result reference.
// src: PC_PDB_2019 0x142235170
void Func(
    const void* ti,
    VM& vm,
    const Value& selfVal,
    Value& result,
    uint32_t argc,
    const Value* argv)
{
    (void)ti;
    DisplayObjectContainer* obj = reinterpret_cast<DisplayObjectContainer*>(selfVal.val0);
    CallState args(vm, result);
    if (argc > 0) {
        CheckResult cr;
        Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, &args.a1);
    }
    args.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, &args.a2);
        }
        if (!vm.exception) {
            (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_16)(args.result, args.a1, args.a2);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_16

// @f4 0x1422354e0  Scaleform/gfx/as3/as3_marshalling.h:2690
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_Matrix {
extern void (*Scaleform_GFx_AS3_ThunkFunc4_Method_Matrix)(void* self, void* result, void* bitmap, void* matrix, bool a, bool b);
extern int Scaleform_GFx_AS3_ThunkFunc4_Method_Matrix_at_8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display { class Graphics; class BitmapData; }
namespace fl_geom { class Matrix; }
}

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    bool Convert2Boolean() const;
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

template <class A, class B> struct DefArgs2
{
    A _0;
    B _1;
};

template <class A, class B, class C> struct DefArgs3 : public DefArgs2<A, B>
{
    C _2;
};

template <class A, class B, class C, class D> struct DefArgs4 : public DefArgs3<A, B, C>
{
    D _3;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    VM* vm;
    Value* result;
    T1 a0;
    T2 a1;
    void* tail[2];
};

template <class Obj, int N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422354e0
template <>
void ThunkFunc4<Instances::fl_display::Graphics, 0, const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*, bool, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    DefArgs4<Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*, bool, bool> def_ags;
    def_ags._0 = 0;
    def_ags._1 = 0;
    const bool d2 = true;
    const bool d3 = false;
    def_ags._2 = d2;
    def_ags._3 = d3;
    UnboxArgV2<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*> args(vm, result, argc, argv, def_ags);
    bool a2 = d2;
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
    bool a3 = d3;
    if (!vm.HandleException && argc > 3)
        a3 = argv[3].Convert2Boolean();
    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc4_Method_Matrix((char*)self + Scaleform_GFx_AS3_ThunkFunc4_Method_Matrix_at_8, args.result, args.a0, args.a1, a2, a3);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_Matrix

// @f4 0x142235dd0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_1 {
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_1)(void* self, void* result, unsigned long a0, double a1);
extern int Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_1_at_8;
extern double real_3ff0000000000000;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() throw() {}
    bool ok;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    CheckResult Convert2Number(double& v) const;
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    void* object2;
};

namespace Instances { namespace fl_display { class Graphics; } }

template <class Obj, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

}
}
}

using namespace Scaleform::GFx::AS3;

struct UnboxArgV2
{
    VM* vm;
    Value* result;
    unsigned long a0;
    double a1;
};

// src: PC_PDB_2019 0x142235dd0
template <>
void ThunkFunc2<Instances::fl_display::Graphics, 1, const Value, unsigned long, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    UnboxArgV2 args;
    args.vm = &vm;
    args.result = &result;
    args.a0 = 0;
    if (argc > 0)
        argv[0].Convert2UInt32(args.a0);
    args.a1 = real_3ff0000000000000;
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Number(args.a1);
    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_1((char*)self + Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_1_at_8, args.result, args.a0, args.a1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_1

// @f4 0x142235ef0  Scaleform/gfx/as3/obj/display/as3_obj_display_shaderdata.cpp:44
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x142235ef0)

struct MemoryHeap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM {
    uint64_t f0[6];
    MemoryHeap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_ShaderDataCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_MakeClassTraits(VM& vm) {
    MemoryHeap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_ShaderDataCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_ShaderDataCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_MakeClassTraits

// @f4 0x142236040  Scaleform/gfx/as3/obj/display/as3_obj_display_blendmode.cpp:122
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_display_BlendModeCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class BlendMode : public Traits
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

namespace fl_display
{
class BlendMode : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    BlendMode(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_display
{
class BlendMode
{
    friend class ClassTraits::fl_display::BlendMode;

private:
    __declspec(nothrow) explicit BlendMode(ClassTraits::Traits& traits);

    char ClassState[0xc0];
};
}
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x142236040
Pickable<Traits> BlendMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(BlendMode), 0)) BlendMode(vm, Scaleform_GFx_AS3_fl_display_BlendModeCI));
    InstanceTraits::fl_display::BlendMode* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::BlendMode), 0)) InstanceTraits::fl_display::BlendMode;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_BlendModeCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_display::BlendMode), 0)) Classes::fl_display::BlendMode(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_MakeClassTraits

// @f4 0x142236120  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_18 {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_display_DisplayObject(Result* result, VM* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_18_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_18)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_DisplayObject(void* context, VM* vm, Value* obj, uint64_t result, int32_t argc, uint64_t argv)
{
    uint8_t* data = obj->unknown010;
    Result args;
    Aux def_ags = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_display_DisplayObject(&args, vm, result, argc, argv, &def_ags);
    if (vm->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_18(data + Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_18_at_8, args.unknown008, args.unknown010, args.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_18

// @f4 0x142236560  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_2 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_2_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_2)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_2(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_2(Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_2_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_2

// @f4 0x142236680  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_11 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_11)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_11(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_11(target + Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_11_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_11

// @f4 0x142236890  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_19 {
// src: PC_PDB_2019 0x142236890
// Scaleform AS3 thunk for DisplayObjectContainer method 19 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance DisplayObjectContainer;
}
}

class Value;

typedef void (Instances::fl_display::DisplayObjectContainer::*DisplayObjectContainerMethod)(Value& result, long a0, long a1);
extern DisplayObjectContainerMethod Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_19;   // the thunk's method pointer (code, this adjustment)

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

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
            argv[0].Convert2Int32(a0);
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
            argv[1].Convert2Int32(a1);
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
void ThunkFunc2<Instances::fl_display::DisplayObjectContainer, 19, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* self = reinterpret_cast<Instances::fl_display::DisplayObjectContainer*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectContainer_19)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectContainer_19

// @f4 0x142236b10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Graphics_3 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Graphics_3(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3(Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Graphics_3

// @f4 0x142236c50  Scaleform/gfx/as3/obj/display/as3_obj_display_interpolationmethod.cpp:64
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_display_InterpolationMethodCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_vftable[];
extern const void* const str_rgb[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_display {
class InterpolationMethod
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InterpolationMethod(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_vftable;
    }
    static Pickable<InterpolationMethod> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_display {
class InterpolationMethod;
}}

namespace Classes { namespace fl_display {
class InterpolationMethod
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* LINEAR_RGB;
    const char* RGB;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InterpolationMethod(ClassTraits::fl_display::InterpolationMethod& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_vftable;
        LINEAR_RGB = "linearRGB";
        RGB = (const char*)str_rgb;
    }
};
}}

}}}

// src: PC_PDB_2019 0x142236c50
Pickable<ClassTraits::fl_display::InterpolationMethod> ClassTraits::fl_display::InterpolationMethod::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<InterpolationMethod> ctr(new (mh) InterpolationMethod(vm, Scaleform_GFx_AS3_fl_display_InterpolationMethodCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_display::InterpolationMethod> itr(static_cast<InstanceTraits::fl_display::InterpolationMethod*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_display_InterpolationMethodCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_display::InterpolationMethod> cl(new (mh) Classes::fl_display::InterpolationMethod(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_MakeClassTraits

// @f4 0x142237040  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_24 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_24;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142237040
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_24(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_24.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_24.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_24

// @f4 0x1422370d0  Scaleform/gfx/as3/obj/display/as3_obj_display_shader.cpp:70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422370d0)

struct MemoryHeap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM {
    uint64_t f0[6];
    MemoryHeap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_ShaderCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_MakeClassTraits(VM& vm) {
    MemoryHeap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_ShaderCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_ShaderCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_MakeClassTraits

// @f4 0x142237480  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_26 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_26_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_26)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_26(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_26(target + Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_26_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_26

// @f4 0x142237590  Scaleform/gfx/as3/as3_marshalling.h:2690
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_4;

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x142237590
void Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_4(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_4.adj;
        Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_4.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_4

// @f4 0x142237850  Scaleform/gfx/as3/as3_marshalling.h:2731
namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_GraphicsPath {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc6_Method_GraphicsPath;

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};
struct UnboxArgV5 : public UnboxArgV4 {
    double v5;
    UnboxArgV5(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5) : UnboxArgV4(a_vm, a_res, argc, argv, d1, d2, d3, d4), v5(d5) {
        if (!a_vm.ExceptionThrown && argc > 4) { argv[4].Convert2Number(v5); }
    }
};
struct UnboxArgV6 : public UnboxArgV5 {
    double v6;
    UnboxArgV6(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5, double d6) : UnboxArgV5(a_vm, a_res, argc, argv, d1, d2, d3, d4, d5), v6(d6) {
        if (!a_vm.ExceptionThrown && argc > 5) { argv[5].Convert2Number(v6); }
    }
};

// src: PC_PDB_2019 0x142237850
void Scaleform_GFx_AS3_ThunkFunc6_Func_GraphicsPath(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV6 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc6_Method_GraphicsPath.adj;
        Scaleform_GFx_AS3_ThunkFunc6_Method_GraphicsPath.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4, args.v5, args.v6);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_GraphicsPath

// @f4 0x142237c50  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Graphics_5 {
struct AS3Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};


extern "C" {
double Scaleform_GFx_NumberUtil_NaN();
CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const AS3Value* self, CheckResult* out, double& v);
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, AS3Value&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc3_Method_Graphics_5;

struct UnboxArgV0 {
    LocalVM* vm;
    AS3Value* result;

    UnboxArgV0(LocalVM& v, AS3Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    double v1;

    UnboxArgV1(LocalVM& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV1 {
    double v2;

    UnboxArgV2(LocalVM& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2)
        : UnboxArgV1(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3 : public UnboxArgV2 {
    double v3;

    UnboxArgV3(LocalVM& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2, double def3)
        : UnboxArgV2(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x142237c50
void Scaleform_GFx_AS3_ThunkFunc3_Func_fl_display(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    AS3Value& result,
    uint32_t argc,
    const AS3Value* argv
) {
    void* obj = ti.obj;
    double d3 = Scaleform_GFx_NumberUtil_NaN();
    double d2 = Scaleform_GFx_NumberUtil_NaN();
    double d1 = Scaleform_GFx_NumberUtil_NaN();
    UnboxArgV3 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc3_Method_Graphics_5.adj;
        Scaleform_GFx_AS3_ThunkFunc3_Method_Graphics_5.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Graphics_5

// @f4 0x142237e60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_MovieClip_6 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_MovieClip_6_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_MovieClip_6)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_MovieClip_6(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_MovieClip_6(target + Scaleform_GFx_AS3_ThunkFunc1_Method_MovieClip_6_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_MovieClip_6

// @f4 0x142237f70  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_26 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_26;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142237f70
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_26(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_26.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_26.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_26

// @f4 0x1422380f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BitmapData_22 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_BitmapData_22(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22(Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_BitmapData_22

// @f4 0x142238110  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_28 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_28_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_28)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_28(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_28(target + Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_28_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_28

// @f4 0x142238170  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_15 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_15_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_15)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_15(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_15(target + Scaleform_GFx_AS3_ThunkFunc1_Method_SimpleButton_15_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SimpleButton_15

// @f4 0x1422381d0  Scaleform/gfx/as3/as3_marshalling.h:2690
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_GraphicsPath {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc4_Method_GraphicsPath;

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422381d0
void Scaleform_GFx_AS3_ThunkFunc4_Func_GraphicsPath(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc4_Method_GraphicsPath.adj;
        Scaleform_GFx_AS3_ThunkFunc4_Method_GraphicsPath.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_GraphicsPath

// @f4 0x1422384d0  Scaleform/gfx/as3/as3_marshalling.h:2690
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_6 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_6;

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422384d0
void Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_6(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_6.adj;
        Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_6.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_6

// @f4 0x142238720  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_23 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct ThunkInfo;
class Value {
public:
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class BitmapData : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_display::BitmapData::*Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_23)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x142238720
template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 23, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_display::BitmapData* self = static_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_23)(result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_23

// @f4 0x1422387b0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_4 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_4: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_4 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct Value
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct VM
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_4)(Value& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(VM& machine, Value& result, uint32_t count, const Value* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    VM& machine;
    Value& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(VM& machine, Value& result, uint32_t count, const Value* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_4(const CallInfo& info, VM& vm, const Value& obj, Value& result,
                   uint32_t argc, const Value* argv)
{
    ScriptObject* object = obj.object;
    TwoNumberArguments args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_4)(args.result, args.first, args.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_4

// @f4 0x142238ac0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_28 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_28;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142238ac0
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_28(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_28.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_28.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_28

// @f4 0x142238b50  Scaleform/gfx/as3/obj/display/as3_obj_display_jointstyle.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_JointStyleCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_JointStyle_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x142238b50
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_JointStyleCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_JointStyleCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_JointStyle_vftable;
        cls->s0 = "bevel";
        cls->s1 = "miter";
        cls->s2 = "round";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_MakeClassTraits

// @f4 0x142238c60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_30 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_30)(Value& result, long a0);

// src: PC_PDB_2019 0x142238c60
template <>
void ThunkFunc1<Instances::fl_display::Stage, 30, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_30)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_30

// @f4 0x142238e70  Scaleform/gfx/as3/as3_marshalling.h:2710
namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_BitmapData_24 {
struct Value;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* val, CheckResult* cr, uint32_t& out);
extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* val);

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

};

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct BitmapData : BaseA, BaseB {};

typedef void (BitmapData::*MethodPtr)(Value&, int32_t, uint32_t, uint32_t, uint32_t, bool);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc5_Method_BitmapData_24;

struct UnboxBase {
    LocalVM* vm;
    Value* result;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    int32_t a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, int32_t d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    uint32_t a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, int32_t d1, uint32_t d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    uint32_t a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, int32_t d1, uint32_t d2, uint32_t d3)
        : UnboxArgV2(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[2], &cr, a3);
        }
    }
};
struct UnboxArgV4 : UnboxArgV3 {
    uint32_t a4;

    __forceinline UnboxArgV4(LocalVM& v, Value& res, uint32_t argc, const Value* argv, int32_t d1, uint32_t d2, uint32_t d3, uint32_t d4)
        : UnboxArgV3(v, res, argc, argv, d1, d2, d3), a4(d4) {
        if (!v.handleException && argc > 3) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5 : UnboxArgV4 {
    bool a5;

    __forceinline UnboxArgV5(LocalVM& v, Value& res, uint32_t argc, const Value* argv, int32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, bool d5)
        : UnboxArgV4(v, res, argc, argv, d1, d2, d3, d4), a5(d5) {
        if (!v.handleException && argc > 4) {
            a5 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x142238e70
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    BitmapData* obj = (BitmapData*)_this.value.vptr.p1;
    UnboxArgV5 args(vm, result, argc, argv, 0, 0u, 0xFFu, 7u, false);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc5_Method_BitmapData_24)(*args.result, args.a1, args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_BitmapData_24

// @f4 0x142238fc0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_5 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_5: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_5 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct Value
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct VM
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_5)(Value& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(VM& machine, Value& result, uint32_t count, const Value* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    VM& machine;
    Value& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(VM& machine, Value& result, uint32_t count, const Value* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_5(const CallInfo& info, VM& vm, const Value& obj, Value& result,
                   uint32_t argc, const Value* argv)
{
    ScriptObject* object = obj.object;
    TwoNumberArguments args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_5)(args.result, args.first, args.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_5

// @f4 0x1422395e0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_25 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_25_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_25)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_25(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_25(Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_25_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_25

// @f4 0x142239670  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_6 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_6: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_6 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct Value
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct VM
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_6)(Value& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(VM& machine, Value& result, uint32_t count, const Value* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    VM& machine;
    Value& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(VM& machine, Value& result, uint32_t count, const Value* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_6(const CallInfo& info, VM& vm, const Value& obj, Value& result,
                   uint32_t argc, const Value* argv)
{
    ScriptObject* object = obj.object;
    TwoNumberArguments args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_6)(args.result, args.first, args.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_6

// @f4 0x1422397f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_30 {
namespace Scaleform
{
	namespace GFx
	{
		double Scaleform_GFx_NumberUtil_NaN();  // NumberUtil::POSITIVE_INFINITY

		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }

				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			class Value
			{
			public:
				CheckResult Convert2Number(double& result) const;

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T1>
			struct DefArgs1
			{
				DefArgs1(T1 a1) : _1(a1) {}
				T1 _1;
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				UnboxArgV1(VM& a_vm, Value& a_result, unsigned argc, const Value* argv, const DefArgs1<A1>& defaults) : vm(a_vm), result(a_result), _1(defaults._1)
				{
					if (argc > 0)
						argv[0].Convert2Number(_1);
				}

				VM& vm;         // 00
				Value& result;  // 08
				A1 _1;          // 10
			};

			template <class T, size_t N, class R, class A1>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_30_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_30)(void* self, Value& result, double a1);

// src: PC_PDB_2019 0x1422397f0
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 30, const Value, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
	char* self = static_cast<char*>(obj.pObject);
	UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(Scaleform_GFx_NumberUtil_NaN()));
	if (!vm.IsException())
		Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_30(self + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_30_at_8, args.result, args._1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_30

// @f4 0x142239880  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_32 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_32)(Value& result, long a0);

// src: PC_PDB_2019 0x142239880
template <>
void ThunkFunc1<Instances::fl_display::Stage, 32, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_32)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_32

// @f4 0x1422398f0  Scaleform/gfx/as3/as3_marshalling.h:2690
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_9;

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422398f0
void Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_9(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_9.adj;
        Scaleform_GFx_AS3_ThunkFunc4_Method_Graphics_9.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_Graphics_9

// @f4 0x142239b60  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_26 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_26_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_26)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_26(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_26(Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_26_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_26

// @f4 0x142239b80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_MovieClip_11 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_MovieClip_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_MovieClip_11)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_MovieClip_11(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_MovieClip_11(target + Scaleform_GFx_AS3_ThunkFunc1_Method_MovieClip_11_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_MovieClip_11

// @f4 0x142239be0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Loader_2 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Loader_2(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2(Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Loader_2

// @f4 0x142239c00  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_7 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_7: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_7 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct Value
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct VM
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_7)(Value& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(VM& machine, Value& result, uint32_t count, const Value* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    VM& machine;
    Value& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(VM& machine, Value& result, uint32_t count, const Value* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_7(const CallInfo& info, VM& vm, const Value& obj, Value& result,
                   uint32_t argc, const Value* argv)
{
    ScriptObject* object = obj.object;
    TwoNumberArguments args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_GraphicsPath_7)(args.result, args.first, args.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_GraphicsPath_7

// @f4 0x142239f50  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_MovieClip_12 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* VObj;
};

namespace Instances {
namespace fl_display {

class BaseA {
public:
    virtual ~BaseA();
};

class BaseB {
public:
    virtual ~BaseB();
};

class MovieClip : public BaseA, public BaseB {
public:
};

}  // namespace fl_display
}  // namespace Instances

typedef void (Instances::fl_display::MovieClip::*MovieClipMethod)(Value&, unsigned int, const Value*);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::GFx::AS3::MovieClipMethod Scaleform_GFx_AS3_ThunkFunc2_Method_MovieClip_12;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142239f50
template <>
void ThunkFunc2<Instances::fl_display::MovieClip, 12, Value, unsigned int, const Value*>::Func(
    const ThunkInfo&,
    VM&,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    (static_cast<Instances::fl_display::MovieClip*>(obj.VObj)->*Scaleform_GFx_AS3_ThunkFunc2_Method_MovieClip_12)(result, argc, argv);
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_MovieClip_12

// @f4 0x14223a060  Scaleform/gfx/as3/as3_marshalling.h:2731
namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_Graphics {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc6_Method_Graphics;

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};
struct UnboxArgV5 : public UnboxArgV4 {
    double v5;
    UnboxArgV5(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5) : UnboxArgV4(a_vm, a_res, argc, argv, d1, d2, d3, d4), v5(d5) {
        if (!a_vm.ExceptionThrown && argc > 4) { argv[4].Convert2Number(v5); }
    }
};
struct UnboxArgV6 : public UnboxArgV5 {
    double v6;
    UnboxArgV6(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5, double d6) : UnboxArgV5(a_vm, a_res, argc, argv, d1, d2, d3, d4, d5), v6(d6) {
        if (!a_vm.ExceptionThrown && argc > 5) { argv[5].Convert2Number(v6); }
    }
};

// src: PC_PDB_2019 0x14223a060
void Scaleform_GFx_AS3_ThunkFunc6_Func_Graphics(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV6 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc6_Method_Graphics.adj;
        Scaleform_GFx_AS3_ThunkFunc6_Method_Graphics.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4, args.v5, args.v6);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_Graphics

// @f4 0x14223a240  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Loader_3 {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_system_LoaderContext(Result* result, VM* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Loader_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Loader_3)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_Loader_3(void* context, VM* vm, Value* obj, uint64_t result, int32_t argc, uint64_t argv)
{
    uint8_t* data = obj->unknown010;
    Result args;
    Aux def_ags = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_system_LoaderContext(&args, vm, result, argc, argv, &def_ags);
    if (vm->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_Loader_3(data + Scaleform_GFx_AS3_ThunkFunc2_Method_Loader_3_at_8, args.unknown008, args.unknown010, args.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Loader_3

// @f4 0x14223a5e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_34 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_34_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_34)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_34(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_34(target + Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_34_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_34

// @f4 0x14223a640  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Bitmap_5 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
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
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    bool Convert2Boolean() const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Bitmap : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_display::Bitmap::*Scaleform_GFx_AS3_ThunkFunc1_Method_Bitmap_5)(const Value& result, bool a0);   // Method

// src: PC_PDB_2019 0x14223a640
template <>
void ThunkFunc1<Instances::fl_display::Bitmap, 5, const Value, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_display::Bitmap* self = static_cast<Instances::fl_display::Bitmap*>(obj.GetObject());
    bool a0 = false;
    if (argc > 0)
        a0 = argv[0].Convert2Boolean();
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Bitmap_5)(result, a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Bitmap_5

// @f4 0x14223a6a0  Scaleform/gfx/as3/obj/display/as3_obj_display_linescalemode.cpp:68
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_LineScaleModeCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14223a6a0
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_LineScaleModeCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_LineScaleModeCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x70, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_vftable;
        cls->f0 = "horizontal";
        cls->f1 = "none";
        cls->f2 = "normal";
        cls->f3 = "vertical";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_MakeClassTraits

// @f4 0x14223a7b0  Scaleform/gfx/as3/obj/display/as3_obj_display_gradienttype.cpp:64
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_display_GradientTypeCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_display_GradientType_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class GradientType : public Traits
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

namespace fl_display
{
class GradientType : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    GradientType(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_vftable;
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
class GradientTypeClass : public Class
{
public:
    __declspec(nothrow) explicit GradientTypeClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_display_GradientType_vftable;
        linear = "linear";
        radial = "radial";
    }

private:
    const char* linear;
    const char* radial;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223a7b0
Pickable<Traits> GradientType::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(GradientType), 0)) GradientType(vm, Scaleform_GFx_AS3_fl_display_GradientTypeCI));
    InstanceTraits::fl_display::GradientType* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::GradientType), 0)) InstanceTraits::fl_display::GradientType;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_GradientTypeCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(GradientTypeClass), 0)) GradientTypeClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_MakeClassTraits

// @f4 0x14223a8b0  Scaleform/gfx/as3/obj/display/as3_obj_display_actionscriptversion.cpp:64
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_display_ActionScriptVersionCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class ActionScriptVersion : public Traits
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

namespace fl_display
{
class ActionScriptVersion : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ActionScriptVersion(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_vftable;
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
class ActionScriptVersionClass : public Class
{
public:
    __declspec(nothrow) explicit ActionScriptVersionClass(ClassTraits::Traits& traits) : Class(traits)
    {
        major = 2;
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_vftable;
        minor = 3;
    }

private:
    int major;
    int minor;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223a8b0
Pickable<Traits> ActionScriptVersion::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ActionScriptVersion), 0)) ActionScriptVersion(vm, Scaleform_GFx_AS3_fl_display_ActionScriptVersionCI));
    InstanceTraits::fl_display::ActionScriptVersion* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::ActionScriptVersion), 0)) InstanceTraits::fl_display::ActionScriptVersion;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_ActionScriptVersionCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ActionScriptVersionClass), 0)) ActionScriptVersionClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_MakeClassTraits

// @f4 0x14223a9b0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_11 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_11_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_11)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_11(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_11(Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_11_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_11

// @f4 0x14223ac50  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Loader_fl_system {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_utils_ByteArray_fl_system(Result* result, VM* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Loader_fl_system_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Loader_fl_system)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_Loader_fl_system(void* context, VM* vm, Value* obj, uint64_t result, int32_t argc, uint64_t argv)
{
    uint8_t* data = obj->unknown010;
    Result args;
    Aux def_ags = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_utils_ByteArray_fl_system(&args, vm, result, argc, argv, &def_ags);
    if (vm->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_Loader_fl_system(data + Scaleform_GFx_AS3_ThunkFunc2_Method_Loader_fl_system_at_8, args.unknown008, args.unknown010, args.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Loader_fl_system

// @f4 0x14223acd0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_28 {
// src: PC_PDB_2019 0x14223acd0
// Scaleform AS3 thunk for BitmapData method 28 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod)(Value& result, long a0, long a1);
extern BitmapDataMethod Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_28;   // the thunk's method pointer (code, this adjustment)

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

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
            argv[0].Convert2Int32(a0);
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
            argv[1].Convert2Int32(a1);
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
void ThunkFunc2<Instances::fl_display::BitmapData, 28, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_28)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_28

// @f4 0x14223ae30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Graphics_12 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Graphics_12(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12(Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Graphics_12

// @f4 0x14223b060  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_34 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_34;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b060
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_34(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_34.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_34.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_34

// @f4 0x14223b0f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Loader_5 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Loader_5(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5(Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Loader_5

// @f4 0x14223b180  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_BitmapData_29 {
// src: PC_PDB_2019 0x14223b180
// Scaleform AS3 thunk for BitmapData method 29 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod Scaleform_GFx_AS3_ThunkFunc3_Method_BitmapData_29;   // the thunk's method pointer (code, this adjustment)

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
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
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

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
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

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 29, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc3_Method_BitmapData_29)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_BitmapData_29

// @f4 0x14223b2e0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_13 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_13_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_13(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_13(Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_13_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_13

// @f4 0x14223b300  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_15 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_15(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15(Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_15

// @f4 0x14223b390  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Loader {
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Loader_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Loader)(intptr_t base, void* arg, uint8_t flag);

uint8_t Scaleform_GFx_AS3_Value_Convert2Boolean(void* arg);

struct VM {
    uint8_t unk00[0xa8];
    uint8_t flag;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_Loader(void* unused, VM* vm, void* obj, void* arg, uint32_t argc, void* argv)
{
    void* base = *(void**)((char*)obj + 0x10);
    uint8_t result = 1;

    if (argc > 0)
        result = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);

    if (vm->flag == 0)
    {
        intptr_t offset = Scaleform_GFx_AS3_ThunkFunc1_Method_Loader_at_8;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Loader(offset + (intptr_t)base, arg, result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Loader

// @f4 0x14223b3f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_37 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_37;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b3f0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_37(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_37.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Stage_37.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Stage_37

// @f4 0x14223b480  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_BitmapData_30 {
// src: PC_PDB_2019 0x14223b480
// Scaleform AS3 thunk for BitmapData method 30 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod Scaleform_GFx_AS3_ThunkFunc3_Method_BitmapData_30;   // the thunk's method pointer (code, this adjustment)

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
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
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

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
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

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 30, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc3_Method_BitmapData_30)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_BitmapData_30

// @f4 0x14223b570  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_14 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_14_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_14)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_14(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_14(Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_14_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_14

// @f4 0x14223b590  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_16 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			struct ThunkInfo;
			class VM;
			namespace Instances { namespace fl_display { class MovieClip; } }

			class Value
			{
			public:
				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16)(void* self, Value& result);

// src: PC_PDB_2019 0x14223b590
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 16, const Value>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned, const Value*)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16(static_cast<char*>(obj.pObject) + Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16_at_8, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_16

// @f4 0x14223b5b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_36 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_36;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b5b0
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_36(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_36.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_36.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_36

// @f4 0x14223b640  Scaleform/gfx/as3/obj/display/as3_obj_display_igraphicspath.cpp:44
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14223b640)

struct MemoryHeap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM {
    uint64_t f0[6];
    MemoryHeap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_IGraphicsPathCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_MakeClassTraits(VM& vm) {
    MemoryHeap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_IGraphicsPathCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_IGraphicsPathCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_MakeClassTraits

// @f4 0x14223b860  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_31_ByteArray {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_Rectangle_fl_utils_ByteArray(Result* result, VM* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_31_ByteArray_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_31_ByteArray)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_31_ByteArray(void* context, VM* vm, Value* obj, uint64_t result, int32_t argc, uint64_t argv)
{
    uint8_t* data = obj->unknown010;
    Result args;
    Aux def_ags = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_Rectangle_fl_utils_ByteArray(&args, vm, result, argc, argv, &def_ags);
    if (vm->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_31_ByteArray(data + Scaleform_GFx_AS3_ThunkFunc2_Method_31_ByteArray_at_8, args.unknown008, args.unknown010, args.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_31_ByteArray

// @f4 0x14223b8e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_17 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_17(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17(Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_17

// @f4 0x14223b900  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_15 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_15: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_15 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct Value
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct VM
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_15)(Value& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(VM& machine, Value& result, uint32_t count, const Value* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    VM& machine;
    Value& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(VM& machine, Value& result, uint32_t count, const Value* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_15(const CallInfo& info, VM& vm, const Value& obj, Value& result,
                   uint32_t argc, const Value* argv)
{
    ScriptObject* object = obj.object;
    TwoNumberArguments args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_15)(args.result, args.first, args.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_15

// @f4 0x14223ba40  Scaleform/gfx/as3/obj/display/as3_obj_display_stagealign.cpp:76
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_display_StageAlignCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class StageAlign : public Traits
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

namespace fl_display
{
class StageAlign : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    StageAlign(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_display
{
class StageAlign
{
    friend class ClassTraits::fl_display::StageAlign;

private:
    __declspec(nothrow) explicit StageAlign(ClassTraits::Traits& traits);

    char ClassState[0x90];
};
}
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223ba40
Pickable<Traits> StageAlign::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(StageAlign), 0)) StageAlign(vm, Scaleform_GFx_AS3_fl_display_StageAlignCI));
    InstanceTraits::fl_display::StageAlign* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::StageAlign), 0)) InstanceTraits::fl_display::StageAlign;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_StageAlignCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_display::StageAlign), 0)) Classes::fl_display::StageAlign(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_MakeClassTraits

// @f4 0x14223bc90  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_32_Rectangle {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_Vector_uint(Result* result, VM* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_32_Rectangle_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_32_Rectangle)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_32_Rectangle(void* context, VM* vm, Value* obj, uint64_t result, int32_t argc, uint64_t argv)
{
    uint8_t* data = obj->unknown010;
    Result args;
    Aux def_ags = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_Vector_uint(&args, vm, result, argc, argv, &def_ags);
    if (vm->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_32_Rectangle(data + Scaleform_GFx_AS3_ThunkFunc2_Method_32_Rectangle_at_8, args.unknown008, args.unknown010, args.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_32_Rectangle

// @f4 0x14223bd10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_18 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_18(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18(Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_18

// @f4 0x14223bd30  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_38 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_38;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(LocalVM& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223bd30
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_38(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_38.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplayObject_38.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplayObject_38

// @f4 0x14223bdc0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_16 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_16: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_16 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct Value
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct VM
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_16)(Value& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(VM& machine, Value& result, uint32_t count, const Value* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    VM& machine;
    Value& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(VM& machine, Value& result, uint32_t count, const Value* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_16(const CallInfo& info, VM& vm, const Value& obj, Value& result,
                   uint32_t argc, const Value* argv)
{
    ScriptObject* object = obj.object;
    TwoNumberArguments args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_Graphics_16)(args.result, args.first, args.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Graphics_16

// @f4 0x14223be90  Scaleform/gfx/as3/obj/display/as3_obj_display_spreadmethod.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_SpreadMethodCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_vftable;
extern uint8_t str_pad;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14223be90
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_SpreadMethodCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_SpreadMethodCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_vftable;
        cls->s0 = (const char*)&str_pad;
        cls->s1 = "reflect";
        cls->s2 = "repeat";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_MakeClassTraits

// @f4 0x14223bfa0  Scaleform/gfx/as3/obj/display/as3_obj_display_pixelsnapping.cpp:66
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_PixelSnappingCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14223bfa0
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_PixelSnappingCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_PixelSnappingCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_vftable;
        cls->s0 = "always";
        cls->s1 = "auto";
        cls->s2 = "never";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_MakeClassTraits

// @f4 0x14223c350  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_33 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_33_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_33)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_33(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_33(Scaleform_GFx_AS3_ThunkFunc2_Method_BitmapData_33_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_BitmapData_33

// @f4 0x14223c370  Scaleform/gfx/as3/obj/display/as3_obj_display_igraphicsdata.cpp:44
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14223c370)

struct MemoryHeap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM {
    uint64_t f0[6];
    MemoryHeap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_IGraphicsDataCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_MakeClassTraits(VM& vm) {
    MemoryHeap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_IGraphicsDataCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_IGraphicsDataCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_MakeClassTraits

// @f4 0x14223c450  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_19 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_19(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19(Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_19

// @f4 0x14223c590  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdatachannel.cpp:68
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_MakeClassTraits {
// src: PC_PDB_2019 0x14223c590
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapDataChannel::MakeClassTraits

// Memory allocator exposing its allocation routine in virtual slot 0x50.  src: reasoned name (vtable slot).
struct AllocatorVTable {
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
    void* (__fastcall* allocate)(void* self, uint32_t byteCount, uint32_t flags);
};

struct Allocator {
    AllocatorVTable* vtable;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Allocator* allocator;
};

struct Result {
    void* first;
};

extern "C" {
extern char Scaleform_GFx_AS3_fl_display_BitmapDataChannelCI[];
extern char Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_vftable[];
extern char Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* object, Context* context, const void* tag);
void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* object, Context* context, const void* tag);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* first, void* second);
void Scaleform_GFx_AS3_Class_ctor(void* object, void* first);
}

Result* Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_MakeClassTraits(Result* result, Context* vm)
{
    void* first;
    void* second = nullptr;
    Allocator* allocator = vm->allocator;
    if (void* p = allocator->vtable->allocate(allocator, 0xd0, 0))
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(p, vm, &Scaleform_GFx_AS3_fl_display_BitmapDataChannelCI);
        *(void**)p = &Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_vftable;
        first = p;
    }
    else
    {
        first = nullptr;
    }

    AllocatorVTable* vtable = allocator->vtable;
    result->first = first;
    if (void* q = vtable->allocate(allocator, 0xf0, 0))
    {
        second = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(q, vm, &Scaleform_GFx_AS3_fl_display_BitmapDataChannelCI);
    }
    else
    {
        second = nullptr;
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result->first, second);

    if (void* r = allocator->vtable->allocate(allocator, 0x60, 0))
    {
        Scaleform_GFx_AS3_Class_ctor(r, result->first);
        *(void**)r = &Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_vftable;
        *(uint32_t*)((char*)r + 0x50) = 8;
        *(uint32_t*)((char*)r + 0x54) = 4;
        *(uint32_t*)((char*)r + 0x58) = 2;
        *(uint32_t*)((char*)r + 0x5c) = 1;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_MakeClassTraits

// @f4 0x14223c690  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_20 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_20(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20(Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_MovieClip_20

// @f4 0x14223c760  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Stage_41 {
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

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_41_at_8;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_41;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_ASString(Args* args, VM* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_Stage_41(void* formal, VM* vm, Value* obj, void* result, uint32_t argc, const void* argv)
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
      Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_ASString(&args, vmCopy, arg, argc, (void*)argv, &def_ags);

      if (vmCopy->flag == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_41_at_8;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_Stage_41(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Stage_41

// @f4 0x14223caa0  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_fl_filters {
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

void* Scaleform_GFx_AS3_Value_ctor_fl_filters(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_fl_filters

// @f4 0x14223cad0  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_FrameLabel {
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

void* Scaleform_GFx_AS3_Value_ctor_FrameLabel(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_FrameLabel

// @f4 0x14223cb00  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scene {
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

void* Scaleform_GFx_AS3_Value_ctor_Scene(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scene

// @f4 0x14223cb30  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_fl_vec {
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

void* Scaleform_GFx_AS3_Value_ctor_fl_vec(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_fl_vec

// @f4 0x14223cb60  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AVM1Movie(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cb80  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Bitmap(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cba0  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_BitmapData_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_BitmapData_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_BitmapData_SPtr

// @f4 0x14223cbc0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_display_BitmapData(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cbe0  Scaleform/kernel/SF_RefCount.h:438
namespace ns_Scaleform_Ptr_Scaleform_RefCountNTSImpl_operator_assign {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_RefCountNTSImpl_operator_assign(Holder* destination, Holder* src)
{
    RefCounted* replacement = src->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_RefCountNTSImpl_operator_assign

// @f4 0x14223cc20  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_DisplayObject(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cc40  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_DisplayObjectContainer(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cc60  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_FrameLabel(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cc80  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Graphics(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cca0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_GraphicsPath(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223ccc0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_InteractiveObject(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cce0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Loader(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cd00  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_LoaderInfo(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cd20  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_MorphShape(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cd40  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_MovieClip(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cd60  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Scene(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cd80  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Shape(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cda0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_SimpleButton(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cdc0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Sprite(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223cde0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Stage(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14223ce00  Scaleform/gfx/GFx_ASString.h:876
namespace ns_Scaleform_GFx_ASString_operator_assign_StringDH {
namespace Scaleform {

class String {
public:
    const char* pData;
};

struct StringData {
    unsigned __int64 sizeFlags;
    unsigned int hash;
    char chars[1];
};

class StringDH : public String {
public:
    void* pHeap;
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    long refCount;
    unsigned int hashFlags;
    size_t size;
    void ReleaseNode();
};

struct ASStringManager {
    char pad[8];
    ASStringNode* CreateStringNode(const char* chars, size_t length);
};

struct ASConstString {
    ASStringNode* pNode;
};

struct ASString : ASConstString {
    void operator=(const StringDH& str);
};

inline ASStringNode* CallCreate(ASString* self, const char* chars, size_t len) {
    return self->pNode->pManager->CreateStringNode(chars, len);
}

// src: PC_PDB_2019 0x14223ce00
void ASString::operator=(const StringDH& str)
{
    const StringData* data = reinterpret_cast<const StringData*>((uintptr_t)str.pData & ~(uintptr_t)3);
    const char* chars = data->chars;
    size_t len = data->sizeFlags & 0x7fffffffffffffffULL;
    ASStringManager* pMgr = pNode->pManager;
    ASStringNode* pNew = pMgr->CreateStringNode(chars, len);
    ++pNew->refCount;
    ASStringNode* pOld = pNode;
    if (--pOld->refCount == 0)
        pOld->ReleaseNode();
    pNode = pNew;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_StringDH

// @f4 0x14223d080  Scaleform/gfx/as3/as3_vm.h:2400
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_fl_filters {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d080
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::ConstructBuiltinObject(void* pobj, void* gname, int argc, void* argv)
{
    return constructBuiltinObject(pobj, gname, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_fl_filters

// @f4 0x14223d0b0  Scaleform/gfx/as3/as3_vm.h:2400
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_fl_utils {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d0b0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::ConstructBuiltinObject(void* pobj, void* gname, int argc, void* argv)
{
    return constructBuiltinObject(pobj, gname, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_fl_utils

// @f4 0x14223d0e0  Scaleform/gfx/as3/as3_vm.h:2400
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_Rectangle {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d0e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::ConstructBuiltinObject(void* pobj, void* gname, int argc, void* argv)
{
    return constructBuiltinObject(pobj, gname, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_Rectangle

// @f4 0x14223d110  Scaleform/gfx/as3/as3_vm.h:2400
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_Vector_double {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;
class Value;

template <class T>
class SPtr {
public:
    T* pObject;
};

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
};

namespace Instances {
namespace fl_vec {
class Vector_double;
}
}

class VM {
public:
    template <class T>
    CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14223d110
template <class T>
CheckResult VM::ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned int argc, const Value* argv) {
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl_vec::Vector_double>(
    SPtr<Instances::fl_vec::Vector_double>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_Vector_double

// @f4 0x14223d140  Scaleform/gfx/as3/as3_vm.h:2400
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_Vector_uint {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value;

template <class T>
class SPtr
{
public:
    T* pObject;
};

class CheckResult
{
public:
    CheckResult(bool r);
    ~CheckResult()
    {
    }

private:
    bool Result;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint : public Object
{
};
}
}

class VM
{
public:
    template <class C>
    CheckResult ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14223d140
template <class C>
CheckResult VM::ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv)
{
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl_vec::Vector_uint>(SPtr<Instances::fl_vec::Vector_uint>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_Vector_uint

// @f4 0x14223d410  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_Matrix {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_geom_MatrixTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Matrix; } }

template <class To, class From> void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d410
template <>
void Convert<Instances::fl_geom::Matrix*, Value>(VM& vm, Instances::fl_geom::Matrix*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_MatrixTI, r, from);
    to = (Instances::fl_geom::Matrix*)r.object;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Convert_Matrix

// @f4 0x14223d540  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_Rectangle {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_geom_RectangleTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Rectangle; } }

template <class To, class From> void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d540
template <>
void Convert<Instances::fl_geom::Rectangle*, Value>(VM& vm, Instances::fl_geom::Rectangle*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_RectangleTI, r, from);
    to = (Instances::fl_geom::Rectangle*)r.object;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Convert_Rectangle

// @f4 0x14223d720  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_Vector_double {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_vec_Vector_doubleTI;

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

namespace Instances { namespace fl_vec { class Vector_double; } }

// src: PC_PDB_2019 0x14223d720
template <class T, class F>
void Convert(VM& vm, T& to, const F& from);

template <>
void Convert<Instances::fl_vec::Vector_double*, Value>(VM& vm, Instances::fl_vec::Vector_double*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_vec_Vector_doubleTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_double*>(v.pObject);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Convert_Vector_double

// @f4 0x14223d8a0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_fl_accessibility(uint64_t to,uint64_t *from)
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

// @f4 0x14223d8f0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_ApplicationDomain(uint64_t to,uint64_t *from)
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

// @f4 0x14223d940  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_BitmapData(uint64_t to,uint64_t *from)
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

// @f4 0x14223d990  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_fl_utils(uint64_t to,uint64_t *from)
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

// @f4 0x14223d9e0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_DisplayObject(uint64_t to,uint64_t *from)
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

// @f4 0x14223da30  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_DisplayObjectContainer(uint64_t to,uint64_t *from)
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

// @f4 0x14223da80  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_EventDispatcher(uint64_t to,uint64_t *from)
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

// @f4 0x14223dad0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Graphics(uint64_t to,uint64_t *from)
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

// @f4 0x14223db20  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Loader(uint64_t to,uint64_t *from)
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

// @f4 0x14223db70  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_LoaderInfo(uint64_t to,uint64_t *from)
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

// @f4 0x14223dbc0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Point(uint64_t to,uint64_t *from)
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

// @f4 0x14223dc10  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Rectangle(uint64_t to,uint64_t *from)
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

// @f4 0x14223dc60  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Scene(uint64_t to,uint64_t *from)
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

// @f4 0x14223dcb0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_fl_media(uint64_t to,uint64_t *from)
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

// @f4 0x14223dd00  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Sprite(uint64_t to,uint64_t *from)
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

// @f4 0x14223dd50  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Stage(uint64_t to,uint64_t *from)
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

// @f4 0x14223dda0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_fl_text(uint64_t to,uint64_t *from)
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

// @f4 0x14223ddf0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Transform(uint64_t to,uint64_t *from)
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

// @f4 0x14223de40  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Vector3D(uint64_t to,uint64_t *from)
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

// @f4 0x14223de90  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Vector_uint(uint64_t to,uint64_t *from)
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

// @f4 0x14223e370  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_BitmapData_20 {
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

namespace Instances { namespace fl_display {
class BitmapData
{
};
}}

// src: PC_PDB_2019 0x14223e370
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::BitmapData, 20, 2, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_BitmapData_20

// @f4 0x14223e5b0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:105
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_BitmapData_3 {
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

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_BitmapData(ResultHolder* result, SourceObject* sm)
{
    void* handler = sm->handler;
    void* object = Scaleform_GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject*)object)->refCount;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_BitmapData_3

// @f4 0x14223e740  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_DisplayObject {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class StringManager;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class Value
			{
			public:
				Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
				{
					uint32_t f = other.Flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (other.IsWeakRef())
							other.AddRefWeakRef();
						else
							other.AddRefInternal();
					}
				}

				static const Value& GetUndefined();

				int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
				static bool IsRefCounted(int8_t kind) { return kind > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

				struct VU { void* first; void* second; };

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10

			private:
				void AddRefWeakRef() const;
				void AddRefInternal() const;
			};

			namespace Impl
			{
				template <class T, size_t N, size_t M, class R> Value GetMethodDefArg(StringManager& sm);

				// src: PC_PDB_2019 0x14223e740
				template <>
				Value GetMethodDefArg<Instances::fl_display::DisplayObject, 20, 0, const Value&>(StringManager&)
				{
					return Value::GetUndefined();
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_DisplayObject

// @f4 0x14223eb90  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:59
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Graphics {
// addr: 0x14223eb90
// src: Fallout symbol name and disassembly

struct ASString
{
    void* value;
    ASString(void* p) : value(p) {}
    ASString(const ASString& o) : value(o.value) {}
};

struct StringManager
{
    uint8_t unk00[0x208];
    void* unk208;
};

extern "C" void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* a, const char* b, uint32_t c, void* d);

struct Holder
{
    static ASString Scaleform_GFx_AS3_Impl_GetMethodDefArg_Graphics(StringManager& mgr);
};

ASString Holder::Scaleform_GFx_AS3_Impl_GetMethodDefArg_Graphics(StringManager& sm)
{
    void* m = sm.unk208;
    ASString s(Scaleform_GFx_ASStringManager_CreateConstStringNode(m, "evenOdd", 7, 0));
    ++(*(uint32_t*)((char*)s.value + 0x18));
    return s;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Graphics

// @f4 0x14223ee40  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_InteractiveObject {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_display { class InteractiveObject; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14223ee40
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::InteractiveObject, 1, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_InteractiveObject

// @f4 0x14223eeb0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_InteractiveObject_5 {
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

namespace Instances { namespace fl_display {
class InteractiveObject
{
};
}}

// src: PC_PDB_2019 0x14223eeb0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::InteractiveObject, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_InteractiveObject_5

// @f4 0x14223ef90  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_LoaderInfo {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Classes { namespace fl_display { class LoaderInfo; } }

namespace Impl {

// src: PC_PDB_2019 0x14223ef90
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Classes::fl_display::LoaderInfo, 0, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_LoaderInfo

// @f4 0x14223eff0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_LoaderInfo {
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

namespace Instances { namespace fl_display {
class LoaderInfo
{
};
}}

// src: PC_PDB_2019 0x14223eff0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::LoaderInfo, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_LoaderInfo

// @f4 0x14223f050  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_LoaderInfo_17 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_display { class LoaderInfo; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14223f050
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::LoaderInfo, 17, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_LoaderInfo_17

// @f4 0x14223f0d0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:46
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_MovieClip_13_1 {
namespace Scaleform { namespace GFx { namespace AS3
{
    typedef uint32_t UInt32;

    class StringManager;

    namespace Instances { namespace fl_display
    {
        class MovieClip;
    } }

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
            kVTableIndClosure,
            kInstanceTraits,
            kClassTraits,
            kString
        };

        enum { kKindMask = 0x1F, kWeakRef = 9 };

        Value(const Value& other)
            : Flags(other.Flags)
            , Bonus(other.Bonus)
            , value(other.value)
        {
            if (other.IsRefCounted())
                other.AddRef();
        }

        static const Value& GetNull();

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kClassTraits; }
        bool IsWeakRef() const { return ((Flags >> kWeakRef) & 1) != 0; }

    private:
        void AddRef() const
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }

        void AddRefWeakRef() const;
        void AddRefInternal() const;

        struct ValueUnion
        {
            void* VS1;
            void* VS2;
        };

        UInt32     Flags;
        void*      Bonus;
        ValueUnion value;
    };

    namespace Impl
    {
        // src: PC_PDB_2019 0x14223f0d0
        template <typename T, int N, int M, typename R>
        Value GetMethodDefArg(StringManager&)
        {
            return Value::GetNull();
        }

        template Value GetMethodDefArg<Instances::fl_display::MovieClip, 13, 1, const Value&>(StringManager&);
    }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_MovieClip_13_1

// @f4 0x14223f130  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_MovieClip_13_0 {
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

namespace Instances { namespace fl_display {
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f130
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 13, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_MovieClip_13_0

// @f4 0x14223f190  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:53
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_MovieClip_14_1 {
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

namespace Instances { namespace fl_display {
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f190
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_MovieClip_14_1

// @f4 0x14223f1f0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_MovieClip_14_0 {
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

namespace Instances { namespace fl_display {
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f1f0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_display_MovieClip_14_0

// @f4 0x14223f4b0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Stage_40 {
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

namespace Instances { namespace fl_display {
class Stage
{
};
}}

// src: PC_PDB_2019 0x14223f4b0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::Stage, 40, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Stage_40

// @f4 0x14223f5d0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Stage_47 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl_display { class Stage; } }

namespace Impl {

// src: PC_PDB_2019 0x14223f5d0
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl_display::Stage, 47, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Stage_47

// @f4 0x14223f800  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_GFx_AS3_Instances_AS3_Obj_Display_All {
// src: reasoned 0x14223f800
struct Descr_x { char pad[40]; };
struct DescrArray_x { Descr_x* data; };
typedef bool (*Less_x)(const Descr_x&, const void*);
unsigned __int64 Scaleform_Alg_LowerBoundSliced_AS3(DescrArray_x* arr, unsigned __int64 start, unsigned __int64 end, const void* val, Less_x less) {
    __int64 len = end - start;
    while (len > 0) {
        __int64 half = len >> 1;
        unsigned __int64 mid = start + half;
        if (less(arr->data[mid], val)) {
            start = mid + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_GFx_AS3_Instances_AS3_Obj_Display_All

// @f4 0x14223f8a0  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_GFx_AS3_Instances_AS3_Obj_Display_All_2 {
// src: PC_PDB_2019 0x14223f8a0 (Scaleform::Alg::LowerBoundSliced<const Descr*, Descr, bool (*)(const Descr&, const Descr&)>,
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp): binary search for the first frame script not less than val.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    namespace GFx
    {
        namespace AS3
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
            class Value
            {
            public:
                unsigned int Flags;     // 00
                unsigned int Bonus;     // 04
                void* VS1;              // 08
                void* VS2;              // 10
                void* VS3;              // 18
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            // src: PC_PDB_2019 (MovieClip::FrameScript::Descr)
                            struct Descr
                            {
                                Value Method;          // 00
                                unsigned int Frame;    // 20
                            };
                        };
                    };
                }
            }
        }
    }

    namespace Alg
    {
        // src: Scaleform SDK (Alg::LowerBoundSliced)
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0) {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val)) {
                    first = middle + 1;
                    len = len - half - 1;
                } else {
                    len = half;
                }
            }
            return (UPInt)first;
        }
    }
}

typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameScriptDescr;

template Scaleform::UPInt Scaleform::Alg::LowerBoundSliced<const FrameScriptDescr*, FrameScriptDescr,
    bool (*)(const FrameScriptDescr&, const FrameScriptDescr&)>(const FrameScriptDescr* const& arr, Scaleform::UPInt start,
    Scaleform::UPInt end, const FrameScriptDescr& val, bool (*less)(const FrameScriptDescr&, const FrameScriptDescr&));
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_GFx_AS3_Instances_AS3_Obj_Display_All_2

// @f4 0x14223f940  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_AVM1Movie {
// src: PC_PDB_2019 0x14223f940
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>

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

namespace Instances { namespace fl_display {

class BitmapData : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::BitmapData>(
    Pickable<GFx::AS3::Instances::fl_display::BitmapData> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AVM1Movie

// @f4 0x14223f950  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Bitmap {
// src: PC_PDB_2019 0x14223f950
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>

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

namespace Instances { namespace fl_display {

class Bitmap : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Bitmap>(
    Pickable<GFx::AS3::Instances::fl_display::Bitmap> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Bitmap

// @f4 0x14223f960  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_BitmapData {
namespace Scaleform
{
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
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223f960
void Scaleform_GFx_AS3_Value_Pick_BitmapData(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable v)
{
    apThis->Pick(v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_BitmapData

// @f4 0x14223f970  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_DisplayObject {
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
namespace fl_display
{
class DisplayObject : public Object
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

// src: PC_PDB_2019 0x14223f970
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::DisplayObject>(Pickable<Instances::fl_display::DisplayObject>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_DisplayObject

// @f4 0x14223f980  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_DisplayObjectContainer {
// src: PC_PDB_2019 0x14223f980
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Graphics>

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

namespace Instances { namespace fl_display {

class Graphics : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Graphics>(
    Pickable<GFx::AS3::Instances::fl_display::Graphics> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_DisplayObjectContainer

// @f4 0x14223f990  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_FrameLabel {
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
namespace fl_display
{
class FrameLabel : public Object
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

// src: PC_PDB_2019 0x14223f990
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::FrameLabel>(Pickable<Instances::fl_display::FrameLabel>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_FrameLabel

// @f4 0x14223f9a0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Graphics {
// src: PC_PDB_2019 0x14223f9a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>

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

namespace Instances { namespace fl_display {

class InteractiveObject : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::InteractiveObject>(
    Pickable<GFx::AS3::Instances::fl_display::InteractiveObject> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Graphics

// @f4 0x14223f9b0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_GraphicsPath {
// src: PC_PDB_2019 0x14223f9b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>
// Forwards a pickable AS3 instance to the generic Pick.

namespace Scaleform
{

// A pointer wrapper the AS3 instance types are passed in.
template <class T>
class Pickable
{
public:
	Pickable(T* a_ptr) : m_ptr(a_ptr) {}

	T* m_ptr;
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
namespace fl_display
{

class GraphicsPath : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

class Value
{
public:
	template <class T>
	void Pick(Pickable<T> v)
	{
		Pick(v.m_ptr);
	}

	void Pick(Object* p);
};

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_GraphicsPath

// @f4 0x14223f9c0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_InteractiveObject {
namespace Scaleform
{
    template<class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx { namespace AS3
    {
        class Object
        {
        public:
            virtual ~Object();
        };

        namespace Instances { namespace fl_display
        {
            class LoaderInfo : public Object
            {
            };
        } }

        class Value
        {
        public:
            struct Extra
            {
                void* pWeakProxy;
            };

            struct VU
            {
                void* VS1;
                void* VS2;
            };

            void Pick(Object* v);

            // src: PC_PDB_2019 0x14223f9c0
            template<typename T>
            void Pick(Pickable<T> v)
            {
                Pick(v.GetPtr());
            }

            unsigned long Flags;
            Extra         Bonus;
            VU            value;
        };

        template void Value::Pick<Instances::fl_display::LoaderInfo>(Pickable<Instances::fl_display::LoaderInfo> v);
    } }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_InteractiveObject

// @f4 0x14223f9d0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Loader {
// src: PC_PDB_2019 0x14223f9d0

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
                namespace fl_display
                {
                    class Loader : public Object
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

            // src: PC_PDB_2019 0x14223f9d0
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Loader>(Pickable<Instances::fl_display::Loader> v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Loader

// @f4 0x14223f9e0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_LoaderInfo {
// src: PC_PDB_2019 0x14223f9e0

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
namespace fl_display
{

class MovieClip : public Object
{
};

}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_LoaderInfo

// @f4 0x14223f9f0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_MorphShape {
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
    namespace fl_display
    {
        class MorphShape : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

// src: PC_PDB_2019 0x14223f9f0
template void Value::Pick<Instances::fl_display::MorphShape>(Pickable<Instances::fl_display::MorphShape> p);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_MorphShape

// @f4 0x14223fa00  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_MovieClip {
// src: PC_PDB_2019 0x14223fa00
//
// Scaleform::GFx::AS3::Value::Pick<fl_display::Shape>: a pickable instance is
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
				namespace fl_display
				{
					class Shape : public Object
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Shape>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Shape> a_value);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_MovieClip

// @f4 0x14223fa10  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scene {
// src: PC_PDB_2019 0x14223fa10

namespace Scaleform
{

// A thin wrapper the generated accessors use to hand one AS3 object over.
template <class T>
class Pickable
{
public:
    T* pObject;
};

namespace GFx
{
namespace AS3
{

class Object;

class Value
{
public:
    void Pick(Object* pObject);

    template <class T>
    void Pick(Scaleform::Pickable<T> v)
    {
        Pick((Object*)v.pObject);
    }
};

namespace Instances
{
namespace fl_display
{
class Scene;
}
} // namespace Instances

template void Value::Pick(Scaleform::Pickable<Instances::fl_display::Scene>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scene

// @f4 0x14223fa20  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Shape {
// src: PC_PDB_2019 0x14223fa20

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
                namespace fl_display
                {
                    class Sprite : public Object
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

            // src: PC_PDB_2019 0x14223fa20
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Sprite>(Pickable<Instances::fl_display::Sprite> v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Shape

// @f4 0x14223fa30  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_SimpleButton {
namespace Scaleform
{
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
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223fa30
void Scaleform_GFx_AS3_Value_Pick_SimpleButton(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable v)
{
    apThis->Pick(v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SimpleButton

// @f4 0x14223fa40  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Sprite {
// src: PC_PDB_2019 0x14223fa40

namespace Scaleform
{

template<class T>
class Pickable
{
public:
    T *pV;   // 0x00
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
    void Pick(Object *pobject);

    template<class T>
    void Pick(Pickable<T> v);
};

namespace Instances
{
namespace fl_display
{

class Stage : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

template<class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

template void Value::Pick<Instances::fl_display::Stage>(Pickable<Instances::fl_display::Stage>);

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Sprite

// @f4 0x14223fa50  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Stage {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};

// A wrapper that carries one AS3 object pointer.
template <class T>
class Pickable {
public:
    T* pV;   // +0x00
};

class Value {
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances {
namespace fl_display {

class Stage : public Object {};

} // namespace fl_display
} // namespace Instances

template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223fa50
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Stage>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Stage>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Stage

// @f4 0x142240100  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_fl_accessibility {
// src: PC_PDB_2019 0x142240100
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesTI[];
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
void Scaleform_GFx_AS3_ReadArg_fl_accessibility(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_fl_accessibility

// @f4 0x142240170  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_BitmapData {
// src: PC_PDB_2019 0x142240170
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_BitmapDataTI[];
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
void Scaleform_GFx_AS3_ReadArg_BitmapData(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_BitmapDataTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_BitmapData

// @f4 0x1422401e0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_fl_filters {
// src: PC_PDB_2019 0x1422401e0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_filters_BitmapFilterTI[];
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
void Scaleform_GFx_AS3_ReadArg_fl_filters(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_filters_BitmapFilterTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_fl_filters

// @f4 0x142240250  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_ColorTransform {
// src: PC_PDB_2019 0x142240250
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_ColorTransformTI[];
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
void Scaleform_GFx_AS3_ReadArg_ColorTransform(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_ColorTransformTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_ColorTransform

// @f4 0x1422402c0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_DisplayObject {
// src: PC_PDB_2019 0x1422402c0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * __ptr64>

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
class Value;

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value & v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value & v);

namespace Instances { namespace fl_display { class DisplayObject; } }

struct TypeInfo
{
    unsigned    Type;
};

union VU
{
    void *      Ptr;
    double      Number;
    bool        Boolean;
    int         Int32;
    unsigned    UInt32;
    __int64     Qwords[2];
};

struct Extra
{
    unsigned __int64    Bits;
};

class Value
{
public:
    enum ValueType
    {
        VT_Undefined    = 0,
        VT_Object       = 9
    };
    enum
    {
        VF_WeakRef      = 0x200
    };

    unsigned long   Flags;
    Extra           Bonus;
    VU              value;

    Value() : Flags(VT_Undefined) { Bonus.Bits = 0; }

    void Release()
    {
        ValueType type = (ValueType)(Flags & 0x1F);
        if (type > VT_Object)
        {
            bool weak = (Flags & VF_WeakRef) != 0;
            if (weak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(*this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(*this);
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(VM & vm, const TypeInfo & type, Value & result, const Value & v);

extern const TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

template<class T>
void ReadArg(VM & vm, unsigned int n, T & result, unsigned int argc, const Value * argv)
{
    if (argc > n)
    {
        Value v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, v, argv[n]);
        result = static_cast<T>(v.value.Ptr);
        v.Release();
    }
}

template void ReadArg<Instances::fl_display::DisplayObject *>(VM & vm, unsigned int n,
    Instances::fl_display::DisplayObject * & result, unsigned int argc, const Value * argv);

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_DisplayObject

// @f4 0x142240330  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_fl_system {
// src: PC_PDB_2019 0x142240330
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_system_LoaderContextTI[];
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
void Scaleform_GFx_AS3_ReadArg_fl_system(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_system_LoaderContextTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_fl_system

// @f4 0x1422403a0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix {
// src: PC_PDB_2019 0x1422403a0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_MatrixTI[];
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
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_MatrixTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix

// @f4 0x142240410  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_Object {
struct LocalVariant;

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct LocalData
{
    int flags;
    int unk04;
    void* unk08;
    void* result;
};

struct Traits
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual bool unk58(void* item, LocalData* local) = 0;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    Traits* unk1d8;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LocalVariant*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LocalVariant*);

void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_Object(VM* vm, uint32_t n, void** out, uint32_t argc, Value* argv)
{
    if (argc <= n)
        return;

    Traits* lookup = vm->unk1d8;

    LocalData local;
    local.flags = 0;
    local.unk08 = 0;

    Value* item = &argv[n];
    if (lookup->unk58(item, &local))
        *out = local.result;

    int flags = local.flags;
    if ((flags & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((LocalVariant*)&local);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((LocalVariant*)&local);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_Object

// @f4 0x142240490  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Point {
// src: PC_PDB_2019 0x142240490
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_PointTI[];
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
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Point(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_PointTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Point

// @f4 0x142240500  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle {
// src: PC_PDB_2019 0x142240500
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_RectangleTI[];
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
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_RectangleTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle

// @f4 0x142240570  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_SoundTransform {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_media_SoundTransformTI;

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

namespace Instances { namespace fl_media { class SoundTransform; } }

// src: PC_PDB_2019 0x142240570
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_media::SoundTransform*>(VM& vm, unsigned int n, Instances::fl_media::SoundTransform*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_media_SoundTransformTI, v, argv[n]);
        result = static_cast<Instances::fl_media::SoundTransform*>(v.pObject);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_SoundTransform

// @f4 0x1422405e0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_display_Sprite {
// src: PC_PDB_2019 0x1422405e0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_SpriteTI[];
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
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_display_Sprite(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_SpriteTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_display_Sprite

// @f4 0x142240650  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Transform {
// src: PC_PDB_2019 0x142240650
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_TransformTI[];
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
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Transform(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_TransformTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Transform

// @f4 0x1422406c0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D {
// src: PC_PDB_2019 0x1422406c0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI[];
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
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_Vector3DTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D

// @f4 0x142240730  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Vector_double {
// src: PC_PDB_2019 0x142240730
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_vec_Vector_doubleTI[];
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
void Scaleform_GFx_AS3_ReadArg_fl_vec(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_vec_Vector_doubleTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Vector_double

// @f4 0x1422407a0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int {
// src: PC_PDB_2019 0x1422407a0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_vec_Vector_intTI[];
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
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_vec_Vector_intTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int

// @f4 0x142240810  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Vector_object {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_vec_Vector_objectTI;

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

namespace Instances { namespace fl_vec { class Vector_object; } }

// src: PC_PDB_2019 0x142240810
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_vec::Vector_object*>(VM& vm, unsigned int n, Instances::fl_vec::Vector_object*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_vec_Vector_objectTI, v, argv[n]);
        result = static_cast<Instances::fl_vec::Vector_object*>(v.pObject);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Vector_object

// @f4 0x142240880  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_vec_Vector_uintTI;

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

namespace Instances { namespace fl_vec { class Vector_uint; } }

// src: PC_PDB_2019 0x142240880
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_vec::Vector_uint*>(VM& vm, unsigned int n, Instances::fl_vec::Vector_uint*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_vec_Vector_uintTI, v, argv[n]);
        result = static_cast<Instances::fl_vec::Vector_uint*>(v.pObject);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint

// @f4 0x1422408f0  Scaleform/kernel/sf_alg.h:31
namespace ns_Scaleform_Alg_Swap_Instances {
struct Source;
struct LocalVariant;

struct Descr {
    int32_t Method_Flags;
    uint64_t Method_Bonus;
    uint64_t Method_value_VNumber;
    uint64_t Method_value_VS__2;
    uint32_t Frame;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source*);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(Descr* variant, Descr* other);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LocalVariant*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LocalVariant*);

void Scaleform_Alg_Swap_Instances(Descr* a, Descr* b)
{
    Descr temp;
    temp.Method_Flags = a->Method_Flags;
    temp.Method_Bonus = a->Method_Bonus;
    temp.Method_value_VNumber = a->Method_value_VNumber;
    temp.Method_value_VS__2 = a->Method_value_VS__2;

    int bitsCopy = a->Method_Flags;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Source*)a);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Source*)a);
    }

    temp.Frame = a->Frame;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(a, b);
    a->Frame = b->Frame;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(b, &temp);
    b->Frame = temp.Frame;

    int tempBits = temp.Method_Flags;
    if ((tempBits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)tempBits >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((LocalVariant*)&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((LocalVariant*)&temp);
    }
}
}   // namespace ns_Scaleform_Alg_Swap_Instances

// @f4 0x142240eb0  Scaleform/gfx/as3/as3_marshalling.h:937
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_Object {
struct LocalVariant;

struct ResultHolder {
    uint32_t flags;
    uint32_t unk04;
    uint64_t value;
    uint64_t unk10;
};

struct Traits {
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
    virtual bool unk58(void* arg, ResultHolder* result);
};

struct Owner {
    uint8_t unk000[0x1d8];
    Traits* provider;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LocalVariant*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LocalVariant*);

Owner* Scaleform_GFx_AS3_Impl_Coerce_ctor_Object(Owner* owner, Owner* vm, uint64_t* to, void* from)
{
    ResultHolder r;
    r.flags = 0;
    r.value = 0;

    if (vm->provider->unk58(from, &r))
        *to = r.unk10;

    uint32_t flags = r.flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((LocalVariant*)&r);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((LocalVariant*)&r);
    }

    return owner;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_Object

// @f4 0x1422411b0  Scaleform/gfx/as3/as3_marshalling.h:999
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_Vector3D {
class AS3Value
{
public:
    AS3Value() throw() : flags(0), bonus(0) {}
    ~AS3Value() throw()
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
    void* object;       // 0x10
    void* extra;        // 0x18
};

extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI;   // target type info for the conversion

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, void* type, AS3Value* result, const AS3Value* source) throw();

struct Coerce
{
    Coerce(void* vm, void** to, const AS3Value& from);
};

Coerce::Coerce(void* vm, void** to, const AS3Value& from)
{
    AS3Value r;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &r, &from);
    *to = r.object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_Vector3D

// @f4 0x142241740  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Graphics {
// src: PC_PDB_2019 0x142241740

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

namespace Instances
{
namespace fl_display
{

// The AS3 object the smart pointer owns. Only the reference count of its base
// is touched by the release path of this function; the words ahead of it
// belong to the bases (vtable and GC bookkeeping).
class Graphics
{
public:
    void*    pVTable;
    void*    pWeakRef;
    void*    pPrototype;
    void*    pGCState;
    unsigned RefCount;

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal() const;
};

} // namespace fl_display
} // namespace Instances

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value* to, Instances::fl_display::Graphics* pobject);

// Reference counted smart pointer to an AS3 object. A pointer with the lowest
// bit set refers to an immutable object and is released by clearing that bit.
template<class T>
class SPtr
{
public:
    T* pObject;

    SPtr(const SPtr& src) : pObject(src.pObject) {}

    void Release()
    {
        T* pObj = pObject;
        if (pObj)
        {
            if ((uintptr_t)pObj & 1)
                pObject = (T*)((uintptr_t)pObj - 1);
            else if (pObj->RefCount & 0x3fffffu)
            {
                pObj->RefCount = pObj->RefCount - 1;
                pObj->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
    }
};

namespace Impl
{

template<class T, class U>
class ConvertUnsafe
{
public:
    ConvertUnsafe(U& to, T from)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(&to, from.pObject);
        from.Release();
    }
};

} // namespace Impl

template class Impl::ConvertUnsafe<SPtr<Instances::fl_display::Graphics>, Value>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Graphics

// @f4 0x142241890  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Point {
namespace Scaleform {
namespace GFx {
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

namespace Instances {
namespace fl_geom {
class Point : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    ~SPtr() throw()
    {
        T* object = pObject;
        if (object)
        {
            if ((uintptr_t)object & 1)
            {
                pObject = (T*)((uintptr_t)object - 1);
            }
            else if (object->RefCount & 0x3FFFFF)
            {
                object->RefCount = object->RefCount - 1;
                object->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

class Value
{
public:
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Instances::fl_geom::Point* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

namespace Impl {

class ConvertUnsafe
{
public:
    ConvertUnsafe* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Point(Value& to, SPtr<Instances::fl_geom::Point> from);
};

// src: PC_PDB_2019 0x142241890
ConvertUnsafe* ConvertUnsafe::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Point(Value& to, SPtr<Instances::fl_geom::Point> from)
{
    to.Scaleform_GFx_AS3_Value_AssignUnsafe_Object(from.pObject);
    return this;
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Point

// @f4 0x142241fb0  Scaleform/gfx/as3/as3_marshalling.h:1522
namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_Instances {
struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dest
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value* source);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value* source);

Dest* Scaleform_GFx_AS3_DefArgs3_ctor_Instances(Dest* dest, void* a0, uint32_t a1, Value* a2)
{
    dest->unk00 = a0;
    dest->unk08 = a1;
    dest->unk10 = a2->flags;
    dest->unk18 = a2->unk08;
    dest->unk20 = a2->unk10;
    dest->unk28 = a2->unk18;

    uint32_t flags = a2->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_AddRefWeakRef(a2);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(a2);
    }
    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_Instances

// @f4 0x142242140  Scaleform/gfx/as3/as3_marshalling.h:1536
namespace ns_Scaleform_GFx_AS3_DefArgs4_ctor_Instances {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value {
    uint32_t Flags;
    uint32_t pad;
    uint64_t Bonus;
    uint64_t v0;
    uint64_t v1;

    void AddRef() const;
private:
    void AddRefWeakRef() const;      // src: PDB
    void AddRefInternal() const;     // src: PDB
};

inline void Value::AddRef() const
{
    if ((int)(Flags & 0x1f) > 9) {
        if ((uint8_t)(Flags >> 9) & 1) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }
}

struct DefArgs4_x {
    void* a0;
    int a1;
    Value a2;
    void* a3;
};

// src: reasoned 0x142242140
DefArgs4_x* Scaleform_GFx_AS3_DefArgs4_ctor_Instances(DefArgs4_x* self, void* a0, int a1, const Value& a2, void* a3)
{
    self->a0 = a0;
    self->a1 = a1;
    self->a2.Flags = a2.Flags;
    self->a2.Bonus = a2.Bonus;
    self->a2.v0 = a2.v0;
    self->a2.v1 = a2.v1;
    a2.AddRef();
    self->a3 = a3;
    return self;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs4_ctor_Instances

// @f4 0x1422422b0  Scaleform/gfx/as3/as3_marshalling.h:1550
namespace ns_Scaleform_GFx_AS3_DefArgs5_ctor_Instances {
struct Source;

struct Value
{
    int32_t bits;
    uint64_t value_VNumber;
    uint64_t extra0;
    uint64_t extra1;
};

struct Result
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    int32_t bits;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source*);

Result* Scaleform_GFx_AS3_DefArgs5_ctor_Instances(Result* self, void* a0, uint32_t a1, Value* a2, uint64_t a3, uint32_t a4)
{
    self->unk00 = a0;
    self->unk08 = a1;
    self->bits = a2->bits;
    self->unk18 = a2->value_VNumber;
    self->unk20 = a2->extra0;
    self->unk28 = a2->extra1;

    int bitsCopy = a2->bits;
    if ((bitsCopy & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Source*)a2);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Source*)a2);
    }

    self->unk30 = a3;
    self->unk38 = a4;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs5_ctor_Instances

// @f4 0x142242e20  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_accessibility {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_accessibility { class AccessibilityProperties; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<const Value, Instances::fl_accessibility::AccessibilityProperties*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_accessibility::AccessibilityProperties*>& da);
    VM& vm;
    Value& result;
    Instances::fl_accessibility::AccessibilityProperties* a0;
};

// src: PC_PDB_2019 0x142242e20
UnboxArgV1<const Value, Instances::fl_accessibility::AccessibilityProperties*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_accessibility::AccessibilityProperties*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesTI, r, argv[0]);
        a0 = (Instances::fl_accessibility::AccessibilityProperties*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_accessibility

// @f4 0x142242eb0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_display_BitmapData_AS3_Obj_Display_All {
// src: PC_PDB_2019 0x142242eb0 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_BitmapDataTI[];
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
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_BitmapData(UnboxArg *self, VM *vm, void *result, unsigned int argc, const Value *argv, void *const *da)
{
    self->vm = vm;
    self->second = result;
    self->object = *da;
    if (argc) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_BitmapDataTI), tmp, *argv);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_display_BitmapData_AS3_Obj_Display_All

// @f4 0x142242f40  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_display_DisplayObject {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> struct DefArgs1 { T _0; };

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    T* pObject;
};

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<const Value, Instances::fl_display::DisplayObject*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da);
    VM& vm;
    Value& result;
    Instances::fl_display::DisplayObject* a0;
};

// src: PC_PDB_2019 0x142242f40
UnboxArgV1<const Value, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, r, argv[0]);
        a0 = (Instances::fl_display::DisplayObject*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_display_DisplayObject

// @f4 0x142242fd0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_Object {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl {
struct Object;
}
}

template <typename T>
struct SPtr {
  T *pObject;
};

struct Value {
  struct Extra {
    void *pWeakProxy;
  };

  union VU {
    struct VS {
      struct V1 {
        void *VFunct;
      } _1;
    } VS;
  };

  unsigned long Flags;
  Extra Bonus;
  VU value;
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value *pValue);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value *pValue);

template <typename T>
struct DefArgs1 {
  T _0;
};

namespace ClassTraits {
namespace fl {
struct Object {
  void *vtable;
  virtual void pad_0();
  virtual void pad_1();
  virtual void pad_2();
  virtual void pad_3();
  virtual void pad_4();
  virtual void pad_5();
  virtual void pad_6();
  virtual void pad_7();
  virtual void pad_8();
  virtual void pad_9();
  virtual void pad_10();
  virtual char Coerce(const Value *pArg, Value *pResult);
};
}
}

namespace AS3 {

struct VM {
  char pad[0x1d8];
  SPtr<ClassTraits::fl::Object> TraitsObject;
};

}

template <typename T, typename U>
struct UnboxArgV1 {
  AS3::VM *Vm;
  Value *r;
  U a0;

  UnboxArgV1(AS3::VM &vm, Value &result, unsigned int argc, const Value *argv, const DefArgs1<U> &da);
};

}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

UnboxArgV1<const Value, Instances::fl::Object *>::UnboxArgV1(
    AS3::VM &vm, Value &result, unsigned int argc, const Value *argv, const DefArgs1<Instances::fl::Object *> &da) // src: PC_PDB_2019 0x142242fd0
{
  this->Vm = &vm;
  this->r = &result;
  this->a0 = da._0;
  if (argc != 0) {
    ClassTraits::fl::Object *pObject = vm.TraitsObject.pObject;
    Value v8;
    v8.Flags = 0;
    v8.Bonus.pWeakProxy = nullptr;
    if (pObject->Coerce(argv, &v8)) {
      this->a0 = (Instances::fl::Object *)v8.value.VS._1.VFunct;
    }
    unsigned int flags = v8.Flags;
    if (((int)(flags & 0x1F)) > 9) {
      if ((unsigned char)(flags >> 9) & 1) {
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v8);
      } else {
        Scaleform_GFx_AS3_Value_ReleaseInternal(&v8);
      }
    }
  }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_Object

// @f4 0x142243060  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_geom_Rectangle {
// src: PC_PDB_2019 0x142243060 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_RectangleTI[];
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
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_geom_Rectangle(UnboxArg *self, VM *vm, void *result, unsigned int argc, const Value *argv, void *const *da)
{
    self->vm = vm;
    self->second = result;
    self->object = *da;
    if (argc) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_RectangleTI), tmp, *argv);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_geom_Rectangle

// @f4 0x142243180  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_display_Sprite {
// src: PC_PDB_2019 0x142243180 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_SpriteTI[];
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
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_Sprite(UnboxArg *self, VM *vm, void *result, unsigned int argc, const Value *argv, void *const *da)
{
    self->vm = vm;
    self->second = result;
    self->object = *da;
    if (argc) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_SpriteTI), tmp, *argv);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_display_Sprite

// @f4 0x142243210  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Transform {
// src: PC_PDB_2019 0x142243210 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_TransformTI[];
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
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_Transform(UnboxArg *self, VM *vm, void *result, unsigned int argc, const Value *argv, void *const *da)
{
    self->vm = vm;
    self->second = result;
    self->object = *da;
    if (argc) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_TransformTI), tmp, *argv);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Transform

// @f4 0x1422432a0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Vector_int {
// src: PC_PDB_2019 0x1422432a0 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_vec_Vector_intTI[];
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
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_Vector_int(UnboxArg *self, VM *vm, void *result, unsigned int argc, const Value *argv, void *const *da)
{
    self->vm = vm;
    self->second = result;
    self->object = *da;
    if (argc) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_vec_Vector_intTI), tmp, *argv);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Vector_int

// @f4 0x142243450  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_long_DisplayObject {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<long, Instances::fl_display::DisplayObject*>;
}
}
}

// src: PC_PDB_2019 0x142243450
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_long_DisplayObject

// @f4 0x1422434e0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_long_ctor {
struct VM {
};

struct Value {
    unsigned long Flags;
    void* Bonus;
    unsigned long long value;
};

struct DefArgs1 {
    long _0;
};

struct UnboxArgV1 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    long a0;
    UnboxArgV1(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};


CheckResult Scaleform_GFx_AS3_Value_Convert2Int32(Value const* self, CheckResult* result, long* out);

// src: PC_PDB_2019 0x1422434e0
UnboxArgV1::UnboxArgV1(VM& vm_, Value& result_, unsigned int argc_, Value const* argv, DefArgs1 const& da)
{
    vm = &vm_;
    result = &result_;
    argc = 0;
    a0 = da._0;
    if (argc_) {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2Int32(argv, &check, &a0);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_long_ctor

// @f4 0x142243530  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_Array_Point {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl::Array>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x142243530
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_Array_Point

// @f4 0x1422435c0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_utils_ByteArray_Rectangle {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x1422435c0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_utils_ByteArray_Rectangle

// @f4 0x142243700  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_DisplayObject_long {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VM;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
};
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    T* pObject;
};

template <class T>
struct DefArgs1
{
    T _0;
};

template <class R>
class UnboxArgV0
{
public:
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}
    VM& vm;
    Value& result;
    R r;
};


template <class R, class T1>
class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);
    T1 a0;
};

// src: PC_PDB_2019 0x142243700
template <>
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, long>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<long>& da)
    : UnboxArgV0<SPtr<Instances::fl_display::DisplayObject>>(vm, result), a0(da._0)
{
    if (argc != 0)
    {
        argv[0].Convert2Int32(a0);
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_DisplayObject_long

// @f4 0x142243750  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_fl_display_DisplayObject {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> struct DefArgs1 { T _0; };

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    T* pObject;
};

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da);
    VM& vm;
    Value& result;
    SPtr<Instances::fl_display::DisplayObject> r;
    Instances::fl_display::DisplayObject* a0;
};

// src: PC_PDB_2019 0x142243750
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, r, argv[0]);
        a0 = (Instances::fl_display::DisplayObject*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_fl_display_DisplayObject

// @f4 0x142243810  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_Object_Rectangle {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Object
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl::Object>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243810
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_Object_Rectangle

// @f4 0x1422438a0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_fl_geom_Point {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x1422438a0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_fl_geom_Point

// @f4 0x142243930  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Point_Vector3D {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
class Vector3D
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Vector3D*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Vector3D*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Vector3D*>;
}
}
}

// src: PC_PDB_2019 0x142243930
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Point_Vector3D

// @f4 0x1422439c0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Rectangle_ulong {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class VM;
			namespace Instances { namespace fl_geom { class Rectangle; } }

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			class Value
			{
			public:
				CheckResult Convert2UInt32(unsigned long& result) const;
				uint8_t raw[0x20];
			};

			template <class T>
			class SPtr
			{
			public:
				SPtr() : pObject(0) {}
				T* pObject;
			};

			template <class T1>
			struct DefArgs1
			{
				T1 _1;
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A1>& da);

				VM& Vm;         // 00
				Value& Result;  // 08
				R r;            // 10
				A1 _1;          // 18
			};

			// src: PC_PDB_2019 0x1422439c0
			template <>
			UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, unsigned long>::UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<unsigned long>& da)
				: Vm(vm), Result(result), r(), _1(da._1)
			{
				if (argc > 0)
					argv[0].Convert2UInt32(_1);
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Rectangle_ulong

// @f4 0x142243aa0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_fl_geom_Rectangle {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243aa0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_SPtr_fl_geom_Rectangle

// @f4 0x142243b30  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Vector3D_Point {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Point
{
};
class Vector3D
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Vector3D>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x142243b30
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Vector3D_Point

// @f4 0x142243bc0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Vector_uint {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_vec::Vector_uint>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243bc0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Vector_uint

// @f4 0x142243c50  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_display_BitmapData_AS3_Obj_Display_All_2 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_display_BitmapDataTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class BitmapData; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<Value, Instances::fl_display::BitmapData*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da);
    VM& vm;
    Value& result;
    Instances::fl_display::BitmapData* a0;
};

// src: PC_PDB_2019 0x142243c50
UnboxArgV1<Value, Instances::fl_display::BitmapData*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_BitmapDataTI, r, argv[0]);
        a0 = (Instances::fl_display::BitmapData*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_display_BitmapData_AS3_Obj_Display_All_2

// @f4 0x142243ce0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_DisplayObject {
extern const unsigned char Scaleform_GFx_AS3_fl_display_DisplayObjectTI[];

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct Value
{
    int Flags;         // 0x0
    int pad_04;        // 0x4
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;  // 0x18
        } VS;
        double VNumber;  // 0x10
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs1<DisplayObject*>
struct DefArgs1_DisplayObjectPtr
{
    void* _0;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::UnboxArgV1<bool, DisplayObject*>
struct UnboxArgV1_bool_DisplayObjectPtr
{
    void* Vm;     // 0x0
    Value* Result;  // 0x8
    bool r;       // 0x10
    void* a0;     // 0x18
};

extern "C" void* Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, Value* result, const Value* from);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);

// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*>::UnboxArgV1  // src: PDB 1.10.155
UnboxArgV1_bool_DisplayObjectPtr* Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_DisplayObject(UnboxArgV1_bool_DisplayObjectPtr* this_ptr,
                                                 void* vm,
                                                 Value* result,
                                                 unsigned int argc,
                                                 const Value* argv,
                                                 const DefArgs1_DisplayObjectPtr* da)
{
    this_ptr->Vm = vm;
    this_ptr->Result = result;
    this_ptr->r = false;
    this_ptr->a0 = da->_0;
    if (argc != 0)
    {
        Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &to, argv);
        int flags = to.Flags;
        this_ptr->a0 = to.value.VS.VStr;
        if ((flags & 0x1f) > 9)
        {
            if (((unsigned char)((unsigned int)flags >> 9)) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&to);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&to);
        }
    }
    return this_ptr;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_DisplayObject

// @f4 0x142243d70  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_Point {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_geom_PointTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Point; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<bool, Instances::fl_geom::Point*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_geom::Point*>& da);
    VM& vm;
    Value& result;
    bool flag;
    Instances::fl_geom::Point* a0;
};

// src: PC_PDB_2019 0x142243d70
UnboxArgV1<bool, Instances::fl_geom::Point*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_geom::Point*>& da)
    : vm(vm), result(result), flag(false), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_PointTI, r, argv[0]);
        a0 = (Instances::fl_geom::Point*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_bool_Point

// @f4 0x142243e00  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_long_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct VM;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_long_ctor(Object* apArg1, VM* vm, void* result, int apArg4, Object6* argv, Object2* da)
{
    StackObj58 tmp;
    apArg1->m8 = result;
    apArg1->m0 = vm;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(argv, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m18;
    sub2->m0 = da->m4;
    if (vm->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(&argv->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_long_ctor

// @f4 0x142243f20  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_bool_ctor {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);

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
        int iValue;
        double dValue;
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
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue<T1>(argv[0], a0);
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
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            a1 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[1]);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, long, bool>;
}
}
}

// src: PC_PDB_2019 0x142243f20
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_bool_ctor

// @f4 0x142243fa0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ulong_double {
struct VM
{
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Extra
{
    uint32_t value00;
    uint32_t unk04;
    uint64_t value08;
};

struct Slot
{
    uint8_t unk00[0x20];
};

struct Context
{
    uint8_t unk00[0x20];
    Slot slot;
};

struct Result
{
    VM* object;
    void* provider;
    uint32_t value10;
    uint64_t value18;
};

void Scaleform_GFx_AS3_Value_Convert2UInt32(Context* context, uint32_t* scratch, uint32_t* value);
uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Slot* slot, uint32_t* scratch, uint64_t* value);

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_ulong_double(Result* result, VM* vm, void* provider, uint32_t count, Context* argv, Extra* da)
{
    uint32_t scratch;

    result->provider = provider;
    result->object = vm;
    result->value10 = da->value00;

    if (count != 0)
        Scaleform_GFx_AS3_Value_Convert2UInt32(argv, &scratch, &result->value10);

    result->value18 = da->value08;

    if (vm->flagA8 == 0 && count > 1)
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->slot, &scratch, &result->value18);

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_ulong_double

// @f4 0x142244030  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_double_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct VM;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_double_ctor(Object* apArg1, VM* vm, void* result, int apArg4, Object6* argv, Object2* da)
{
    StackObj58 tmp;
    apArg1->m8 = result;
    apArg1->m0 = vm;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m18;
    sub2->m0 = da->m8;
    if (vm->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_double_ctor

// @f4 0x142244420  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_display_DisplayObject_long {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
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
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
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

template class UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, long>;
}
}
}

// src: PC_PDB_2019 0x142244420
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_display_DisplayObject_long

// @f4 0x142244610  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_ASString {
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
extern uint8_t Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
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

// src: PC_PDB_2019 0x142244610
UnboxArgV2* Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_ASString(UnboxArgV2* self, VM& vm_, Value& r_, uint32_t argc, const Value* argv, const DefPair& da) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = da.d1;
    if (argc > 0) {
        Value conv;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm_, &Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, &conv, &argv[0]);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_ASString

// @f4 0x142244730  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Object {
// Scaleform_GFx_AS3_UnboxArgV2_ctor_Object: 284 bytes.
// Real name (PC_PDB_2019):
//   Scaleform::GFx::AS3::UnboxArgV2<Value const, Instances::fl::Object*,
//                                   Instances::fl_geom::Matrix*>::UnboxArgV2
// Defined under its FUN_ name (accepted, flagged Q9).
// src: PC_PDB_2019 0x142244730

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

// ---------------------------------------------------------------- Value (32B)
class Value
{
public:
    unsigned long Flags;        // +0x00
    unsigned char pad04[4];     // +0x04
    unsigned long long Bonus;   // +0x08
    struct VU { unsigned long long v[2]; } value;   // +0x10

    Value() : Flags(0), Bonus(0) {}

    ~Value()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseObj();
        }
    }

    int  GetKind()   const { return (int)(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void* GetObj()   const { return (void*)value.v[0]; }

private:
    void ReleaseWeakRef();
    void ReleaseObj();
};

// ------------------------------------------------------------ traits / types
class Traits
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual bool Coerce(Value const& from, Value& to);   // vtable +0x58
};

// --------------------------------------------------------------- VM (720 B)
class VM
{
public:
    unsigned char pad000[0xa8];     // 0x000
    bool HandleException;           // 0x0a8
    unsigned char pad0a9[0x1d8 - 0xa9];
    Traits* TraitsObject;           // 0x1d8
};

// ------------------------------------------------------------------ DefArgs2
struct DefArgs2
{
    void* _0;   // +0x00  Object*
    void* _1;   // +0x08  Matrix*
};

// -------------------------------------------------------------------- target
struct Unbox
{
    VM*    pVm;      // +0x00
    Value* pResult;  // +0x08
    void*  a0;       // +0x10
    void*  a1;       // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, void const* ti, Value& to, Value const& from);
extern "C" unsigned char Scaleform_GFx_AS3_fl_geom_MatrixTI[];

inline void Value::ReleaseObj() { Scaleform_GFx_AS3_Value_ReleaseInternal(this); }

extern "C" Unbox* Scaleform_GFx_AS3_UnboxArgV2_ctor_Object(Unbox* self, VM& vm, Value& result,
                                unsigned argc, Value const* argv,
                                DefArgs2 const& da)
{
    self->pVm     = &vm;
    self->pResult = &result;
    self->a0      = da._0;
    if (argc)
    {
        Value v;
        if (vm.TraitsObject->Coerce(*argv, v))
            self->a0 = v.GetObj();
    }

    self->a1 = da._1;

    if (!vm.HandleException && argc > 1)
    {
        Value v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_MatrixTI, v, argv[1]);
        self->a1 = v.GetObj();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Object

// @f4 0x142244850  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Rectangle_ulong {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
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
namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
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

template class UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142244850
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Rectangle_ulong

// @f4 0x142244ec0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_Rectangle {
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
    void* GetObject() const { return pObject; }
    bool Convert2Boolean() const;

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

struct TypeInfo;
class VM;

namespace Impl {
// src: Scaleform SDK (Impl::CoerceInternal)
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Rectangle; } }

// src: Scaleform SDK (fl_geom::RectangleTI)
extern const TypeInfo Scaleform_GFx_AS3_fl_geom_RectangleTI;

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the member used here)
class VM
{
public:
    bool IsException() const { return HandleException; }

    char unk000[0xa8];
    bool HandleException;   // a8
};

// src: Scaleform SDK (DefArgs1<T1> / DefArgs2<T1, T2>: default argument values)
template <class T1>
struct DefArgs1
{
    T1 _1;   // 00
};

template <class T1, class T2>
struct DefArgs2 : public DefArgs1<T1>
{
    T2 _2;   // 08
};

// src: Scaleform SDK (UnboxArgV1<R, T1>: reads the first native argument, keeping the default when it is missing)
template <class R, class T1>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da) :
        vm(vm),
        Result(result),
        _1(da._1)
    {
        if (argc > 0)
            _1 = argv[0].Convert2Boolean();
    }

    VM& vm;           // 00
    Value& Result;    // 08
    T1 _1;            // 10
};

// src: Scaleform SDK (UnboxArgV2<R, T1, T2>: also reads the second argument)
template <class R, class T1, class T2>
struct UnboxArgV2 : public UnboxArgV1<R, T1>
{
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 _2;            // 18
};

// src: PC_PDB_2019 0x142244ec0
template <>
UnboxArgV2<const Value, bool, Instances::fl_geom::Rectangle*>::UnboxArgV2(
    VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<bool, Instances::fl_geom::Rectangle*>& da) :
    UnboxArgV1<const Value, bool>(vm, result, argc, argv, da),
    _2(da._2)
{
    if (!vm.IsException() && argc > 1) {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_RectangleTI, v, argv[1]);
        _2 = static_cast<Instances::fl_geom::Rectangle*>(v.GetObject());
    }
}

}}}   // Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_Rectangle

// @f4 0x142244fa0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_long_BitmapData {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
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
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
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
        : pVM(&vm), pResult(&result), m_leading(0), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->m_leading = 0;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142244fa0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_long_BitmapData

// @f4 0x1422450c0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_unsigned_long_long_long_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct VM;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_unsigned_long_long_long_ctor(Object* vm, VM* a_result, void* result, int argv, Object6* da, Object2* apArg6)
{
    StackObj58 tmp;
    vm->m8 = result;
    vm->m0 = a_result;
    vm->m10 = 0;
    Object3* sub = (Object3*)&vm->m18;
    sub->m0 = apArg6->m0;
    if (argv != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(da, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&vm->m20;
    sub2->m0 = apArg6->m4;
    if (a_result->ma8 == 0 && (unsigned int)argv > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(&da->m20, &tmp, sub2);
    }
    return vm;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_unsigned_long_long_long_ctor

// @f4 0x142245150  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_DisplayObject_long {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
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
class DisplayObject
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

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut);

template <>
__forceinline void UnboxValue<Instances::fl_display::DisplayObject*>(VM& arVM, const Value& arValue,
                                                                   Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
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
            UnboxValue(vm, argv[0], a0);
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
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*,
                          long>;
}
}
}

// src: PC_PDB_2019 0x142245150
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_DisplayObject_long

// @f4 0x142245220  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_Rectangle {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct VM;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void* Scaleform_GFx_AS3_Value_Convert2UInt32(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_ctor_Rectangle_ulong(Object* apArg1, VM* vm, void* result, int apArg4, Object6* argv, Object2* da)
{
    StackObj58 tmp;
    apArg1->m8 = result;
    apArg1->m0 = vm;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32(argv, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = da->m4;
    if (vm->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32(&argv->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_SPtr_Rectangle

// @f4 0x1422452b0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_filters {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_filters_BitmapFilterTI;
extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
    U _1;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Rectangle
{
};
}

namespace fl_filters
{
class BitmapFilter
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_filters::BitmapFilter*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_filters_BitmapFilterTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_filters::BitmapFilter*>(temp.value.pObject);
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
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->m_leading.pObject = 0;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*,
                          Instances::fl_filters::BitmapFilter*>;
}
}
}

// src: PC_PDB_2019 0x1422452b0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_filters

// @f4 0x1422453d0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct VM;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_ctor(Object* apArg1, VM* vm, void* result, int apArg4, Object6* argv, Object2* da)
{
    StackObj58 tmp;
    apArg1->m8 = result;
    apArg1->m0 = vm;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = da->m8;
    if (vm->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_ctor

// @f4 0x142245460  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_Point {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
    U _1;                                   // +0x08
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
namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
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
        : pVM(&vm), pResult(&result), m_leading(0)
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
    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<bool, Instances::fl_geom::Point*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245460
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_Point

// @f4 0x142245530  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_long_ulong_AS3_Obj_Display_All {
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

template class UnboxArgV3<const Value, long, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245530
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_long_ulong_AS3_Obj_Display_All

// @f4 0x1422455b0  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_long_ulong_AS3_Obj_Display_All_2 {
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

template class UnboxArgV3<const Value, long, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1422455b0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_long_ulong_AS3_Obj_Display_All_2

// @f4 0x142245630  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_long_Rectangle {
struct LocalContext;
struct LocalVariant;

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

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
    uint8_t HandleException;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
};

struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_bool_ctor(Result* self, VM* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(LocalContext*,const void*,LocalVariant*,uint64_t*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LocalVariant*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LocalVariant*);
extern char Scaleform_GFx_AS3_fl_geom_RectangleTI;

inline void Variant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((LocalVariant*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((LocalVariant*)this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_long_Rectangle(Result* self, VM* vm, void* result, uint32_t argc, Frame* argv, Source* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_bool_ctor(self, vm, result, argc, argv, da);
    self->unk20 = da->unk08;
    if (vm->HandleException == 0 && argc > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal((LocalContext*)vm, &Scaleform_GFx_AS3_fl_geom_RectangleTI, (LocalVariant*)&variant, &argv->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_long_Rectangle

// @f4 0x142245700  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_double {
namespace Scaleform { namespace GFx { namespace AS3 {

// The outcome of a conversion: false when it raised an AS3 exception.
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}

    bool Result;
};

class Value {
public:
    CheckResult Convert2Number(double& result) const;

    uint8_t unk00[0x20];
};

class VM {
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;   // 0xa8
};

// Default values of the arguments of a thunked call.
template <typename T1, typename T2>
struct DefArgs2 {
    T1 d0;
    T2 d1;
};

template <typename T1, typename T2, typename T3>
struct DefArgs3 : DefArgs2<T1, T2> {
    T3 d2;
};

template <typename R, typename T1, typename T2>
class UnboxArgV2 {
public:
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T1, T2>& da);

    uint8_t unk00[0x20];
};

// Reads the third argument of a thunked call, or keeps its default when it is missing.
template <typename R, typename T1, typename T2, typename T3>
class UnboxArgV3 : public UnboxArgV2<R, T1, T2> {
public:
    typedef UnboxArgV2<R, T1, T2> TBase;

    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : TBase(vm, result, argc, argv, da)
        , a2(da.d2)
    {
        if (!vm.IsException() && argc > 2)
            argv[2].Convert2Number(a2);
    }

    T3 a2;
};

// src: PC_PDB_2019 0x142245700
template UnboxArgV3<const Value, double, double, double>::UnboxArgV3(VM&, Value&, unsigned, const Value*, const DefArgs3<double, double, double>&);

} } }
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_double

// @f4 0x142245790  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_BitmapData_Matrix {
struct Result {
    uint8_t unk00[0x20];
    uint8_t flag;
};

struct VM {
    uint8_t unk00[0xa8];
    uint8_t unkA8;
};

struct Arg6 {
    uint8_t unk00[0x10];
    uint8_t flag;
};

struct Arg5 {
    uint8_t unk00[0x40];
    uint8_t unk40;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_BitmapData_Matrix(void* self, void* arg2, void* arg3, uint32_t arg4, void* arg5, void* arg6);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* arg);

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_BitmapData_Matrix(Result* self, VM* vm, void* result, uint32_t argc, Arg5* argv, Arg6* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_BitmapData_Matrix(self, vm, result, argc, argv, da);
    self->flag = da->flag;
    if (vm->unkA8 == 0 && argc > 2)
        self->flag = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->unk40);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_BitmapData_Matrix

// @f4 0x142245810  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_display_BitmapData_Rectangle_Point {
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
struct LocalVariant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_BitmapData_Rectangle(Result* self, VM* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* context, const void* name, LocalVariant* out, uint64_t* slot);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LocalVariant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LocalVariant* variant);
extern char Scaleform_GFx_AS3_fl_geom_PointTI;

inline void LocalVariant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_Rectangle_Point(Result* self, VM* vm, void* result, uint32_t argc, Frame* argv, Source* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_BitmapData_Rectangle(self, vm, result, argc, argv, da);
    self->unk20 = da->unk10;
    if (vm->flag == 0 && argc > 2) {
        LocalVariant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &variant, &argv->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_display_BitmapData_Rectangle_Point

// @f4 0x1422458e0  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_Object {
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

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_Object(Result* self, VM* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* context, const void* name, Variant* out, uint64_t* slot);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
extern char Scaleform_GFx_AS3_fl_geom_ColorTransformTI;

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

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_Object(Result* self, VM* vm, void* result, uint32_t argc, Frame* argv, Source* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_Object(self, vm, result, argc, argv, da);
    self->unk20 = da->unk10;
    if (vm->flag == 0 && argc > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_ColorTransformTI, &variant, &argv->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_Object

// @f4 0x1422459b0  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_vec {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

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

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
};
class Vector_double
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

    typename StoredArg<T2>::Type a1;        // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*,
                          const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1422459b0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_vec

// @f4 0x142245b40  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_Rectangle_ulong {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

template <class T> class SPtr;
namespace Instances { namespace fl_geom { class Rectangle; } }

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x142245b40
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<SPtr<Instances::fl_geom::Rectangle>, unsigned long, unsigned long, bool>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_Rectangle_ulong

// @f4 0x142245bc0  Scaleform/gfx/as3/as3_marshalling.h:2442
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_bool_double_double_bool_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x142245bc0
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<bool, double, double, bool>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_bool_double_double_bool_ctor

// @f4 0x142245c40  Scaleform/gfx/as3/as3_marshalling.h:2494
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_Point_ulong {
struct Object
{
    uint8_t unk00[0x28];
    void* unk28;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_Point(Object* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5);

Object* Scaleform_GFx_AS3_UnboxArgV3_ctor_Point_ulong(Object* self, void* vm, void* arg2, uint32_t argc, void* argv, void* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_Point(self, vm, arg2, argc, argv, da);

    void* result;
    if (argc > 2)
        result = (uint8_t*)argv + 0x40;
    else
        result = (uint8_t*)da + 0x10;

    self->unk28 = result;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_Point_ulong

// @f4 0x142245ca0  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_long_ulong {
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x0c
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
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, long, unsigned long, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245ca0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_long_ulong

// @f4 0x142245d20  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_double {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Number(double& v) const;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2, class T3> struct DefArgs4 : public DefArgs3<T0, T1, T2>
{
    T3 _3;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x20];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

template <class T0, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<T0, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);
    T4 a3;
};

// src: PC_PDB_2019 0x142245d20
template <class T0, class T1, class T2, class T3, class T4>
UnboxArgV4<T0, T1, T2, T3, T4>::UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
    : UnboxArgV3<T0, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
{
    if (!vm.HandleException && argc > 3)
        argv[3].Convert2Number(a3);
}

template UnboxArgV4<const Value, double, double, double, double>::UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<double, double, double, double>& da);

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_double

// @f4 0x142245db0  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_BitmapData_Matrix {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_utils_ByteArrayTI;
extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Matrix
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_utils_ByteArrayTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Matrix*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Matrix*>(temp.value.pObject);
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
            UnboxValue(vm, argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*,
                          bool, bool>;
}
}
}

// src: PC_PDB_2019 0x142245db0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_BitmapData_Matrix

// @f4 0x142245e50  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_Rectangle_ulong {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);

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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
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
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245e50
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_Rectangle_ulong

// @f4 0x142245ed0  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_BitmapData_Rectangle {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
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
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, Instances::fl_display::BitmapData*>;
}
}
}

// src: PC_PDB_2019 0x142245ed0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_BitmapData_Rectangle

// @f4 0x142245fa0  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_fl_filters {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_filters_BitmapFilterTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}

namespace fl_filters
{
class BitmapFilter
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_filters::BitmapFilter*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_filters_BitmapFilterTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_filters::BitmapFilter*>(temp.value.pObject);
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
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*>;
}
}
}

// src: PC_PDB_2019 0x142245fa0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_fl_filters

// @f4 0x142246130  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_long_Rectangle {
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
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x30
};

template class UnboxArgV4<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long>;
}
}
}

// src: PC_PDB_2019 0x142246130
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_long_Rectangle

// @f4 0x1422461b0  Scaleform/gfx/as3/as3_marshalling.h:2517
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_Point_ulong {
struct Context;
struct Object;
struct Variant;

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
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
    uint64_t unka0;
    uint8_t flag;
};

struct Frame {
    uint64_t pTagPtrList;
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
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct LocalVariant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};
void Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_Point(Object*,void*,void*,uint32_t,void*,void*);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context*,const void*,Variant*,uint64_t*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant*);
extern char Scaleform_GFx_AS3_fl_geom_PointTI;

inline void LocalVariant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant*)this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV4_ctor_ulong(Result* self, VM* vm, void* result, uint32_t argc, Frame* argv, Source* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_bool_Point((Object*)self, vm, result, argc, argv, da);
    uint64_t* slot = (argc > 2) ? &argv->unk40 : &da->unk10;
    self->unk28 = (uint64_t)slot;
    self->unk30 = da->unk30;
    if (vm->flag == 0 && argc > 3) {
        LocalVariant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal((Context*)vm, &Scaleform_GFx_AS3_fl_geom_PointTI, (Variant*)&variant, &argv->unk60);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_Point_ulong

// @f4 0x142246290  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_long_ulong {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);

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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x0c
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x10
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
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, long, unsigned long, unsigned long, unsigned long, bool>;
}
}
}

// src: PC_PDB_2019 0x142246290
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_long_ulong

// @f4 0x142246310  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_double {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apdValue);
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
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
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, double, double, double, double, double>;
}
}
}

// src: PC_PDB_2019 0x142246310
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_double

// @f4 0x1422463a0  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_BitmapData_ulong {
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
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

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1422463a0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_BitmapData_ulong

// @f4 0x142246430  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_fl_display_BitmapData {
struct Context;
struct Variant;

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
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
    uint64_t unka0;
    uint8_t HandleException;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Frame {
    uint64_t pTagPtrList;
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
};

struct LocalVariant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV4_ctor_BitmapData(Result* self, VM* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context*,const void*,Variant*,uint64_t*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant*);
extern char Scaleform_GFx_AS3_fl_geom_PointTI;

inline void LocalVariant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant*)this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV5_ctor_BitmapData(Result* self, VM* vm, void* result, uint32_t argc, Frame* argv, Source* da)
{
    Scaleform_GFx_AS3_UnboxArgV4_ctor_BitmapData(self, vm, result, argc, argv, da);
    self->unk30 = da->unk20;
    if (vm->HandleException == 0 && argc > 4) {
        LocalVariant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal((Context*)vm, &Scaleform_GFx_AS3_fl_geom_PointTI, (Variant*)&variant, &argv->unk80);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_fl_display_BitmapData

// @f4 0x142246500  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_Object {
struct Context;
struct Variant;

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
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
    uint64_t unka0;
    uint8_t flag;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Frame {
    uint64_t pTagPtrList;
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
};

struct LocalVariant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV4_ctor_Object(Result* self, VM* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context*,const void*,Variant*,uint64_t*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant*);
extern char Scaleform_GFx_AS3_fl_geom_RectangleTI;

inline void LocalVariant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant*)this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV5_ctor_Object(Result* self, VM* vm, void* result, uint32_t argc, Frame* argv, Source* da)
{
    Scaleform_GFx_AS3_UnboxArgV4_ctor_Object(self, vm, result, argc, argv, da);
    self->unk30 = da->unk20;
    if (vm->flag == 0 && argc > 4) {
        LocalVariant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal((Context*)vm, &Scaleform_GFx_AS3_fl_geom_RectangleTI, (Variant*)&variant, &argv->unk80);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_Object

// @f4 0x1422465d0  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_long_BitmapData {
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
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

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leadingArgument;              // +0x10
    T1 a0;                                  // +0x18
    T2 a1;                                  // +0x20
    T3 a2;                                  // +0x28
    T4 a3;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x38
};

template class UnboxArgV5<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long, long>;
}
}
}

// src: PC_PDB_2019 0x1422465d0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_long_BitmapData

// @f4 0x142246660  Scaleform/gfx/as3/as3_marshalling.h:2548
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_bool_ulong {
// src: PC_PDB_2019 0x142246660

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class VM;

namespace Instances { namespace fl_geom { class Point; } }

// Result of a Value conversion.
class CheckResult
{
public:
    unsigned char Code;
};

class Value
{
public:
    unsigned long      Flags;   // 0x00
    unsigned long      Unused;  // 0x04
    unsigned long long Bonus;   // 0x08
    union VU
    {
        void*              Obj;
        long long          Int;
        double             Num;
        unsigned long long Words[2];
    } value;                    // 0x10

    CheckResult Convert2UInt32(unsigned long& result) const;
};

class VM
{
public:
    unsigned char Reserved[0xa8];
    bool HandleException;       // 0xa8
};

// Default-argument store: a const reference parameter is kept as the
// underlying object so a caller can bind the default directly to it.
template <class T>
struct DefArgStore { typedef T Type; };
template <class T>
struct DefArgStore<const T&> { typedef T Type; };

template <class T1>
struct DefArgs1
{
    T1 Arg1;
};

template <class T1, class T2>
struct DefArgs2 : public DefArgs1<T1>
{
    T2 Arg2;
};

template <class T1, class T2, class T3>
struct DefArgs3 : public DefArgs2<T1, T2>
{
    typename DefArgStore<T3>::Type Arg3;
};

template <class T1, class T2, class T3, class T4>
struct DefArgs4 : public DefArgs3<T1, T2, T3>
{
    T4 Arg4;
};

template <class T1, class T2, class T3, class T4, class T5>
struct DefArgs5 : public DefArgs4<T1, T2, T3, T4>
{
    T5 Arg5;
};

// Holds up to four unboxed arguments of one call.
template <class T1, class T2, class T3, class T4, class T5>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs4<T2, T3, T4, T5>& da);

protected:
    VM*    pVM;      // 0x00
    Value* pResult;  // 0x08
    T1     Result;   // 0x10
    T2     Arg1;     // 0x18
    T3     Arg2;     // 0x20
    T4     Arg3;     // 0x28
    T5     Arg4;     // 0x30
};

// Unboxes the fifth argument of a call.
template <class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV5 : public UnboxArgV4<T1, T2, T3, T4, T5>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs5<T2, T3, T4, T5, T6>& da);

    T6 Arg5;         // 0x38
};

template <class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV5<T1, T2, T3, T4, T5, T6>::UnboxArgV5(
    VM& vm, Value& result, unsigned int argc, const Value* argv,
    const DefArgs5<T2, T3, T4, T5, T6>& da)
    : UnboxArgV4<T1, T2, T3, T4, T5>(vm, result, argc, argv, da),
      Arg5(da.Arg5)
{
    if (!vm.HandleException && argc > 4)
        argv[4].Convert2UInt32(Arg5);
}

typedef Instances::fl_geom::Point* PointPtr;

template class UnboxArgV5<bool, PointPtr, unsigned long, const Value&, PointPtr,
                          unsigned long>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_bool_ulong

// @f4 0x1422466f0  Scaleform/gfx/as3/as3_marshalling.h:2579
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_double {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apdValue);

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
        double dValue;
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : DefArgs5<T, U, V, W, X>
{
    Y _5;                                   // +0x20
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);

    T5 a4;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<Leading, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
        : UnboxArgV5<Leading, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
    {
        if (!vm.HandleException && argc > 5)
            UnboxValue<T6>(argv[5], a5);
    }

    T6 a5;                                  // +0x38
};

template class UnboxArgV6<const Value, double, double, double, double, double, double>;
}
}
}

// src: PC_PDB_2019 0x1422466f0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_double

// @f4 0x142246780  Scaleform/gfx/as3/as3_marshalling.h:2579
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_BitmapData_Point {
struct LocalContext;
struct Frame;
struct Result;
struct Source;

struct LocalResult {
    uint8_t unk00[0x38];
    uint8_t flag;
};

struct VM {
    uint8_t unk00[0xa8];
    uint8_t flag;
};

struct Arg4 {
    uint8_t unk00[0xa0];
    uint8_t unkA0;
};

struct Arg5 {
    uint8_t unk00[0x28];
    uint8_t flag;
};
Result* Scaleform_GFx_AS3_UnboxArgV5_ctor_BitmapData(Result*, LocalContext*, void*, uint32_t, Frame*, Source*);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* object);

LocalResult* Scaleform_GFx_AS3_UnboxArgV6_ctor(LocalResult* result, VM* vm, void* arg2, uint32_t argc, Arg4* argv, Arg5* da)
{
    Scaleform_GFx_AS3_UnboxArgV5_ctor_BitmapData(reinterpret_cast<Result*>(result), reinterpret_cast<LocalContext*>(vm), arg2, argc, reinterpret_cast<Frame*>(argv), reinterpret_cast<Source*>(da));
    result->flag = da->flag;
    if (vm->flag == 0 && argc > 5)
        result->flag = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->unkA0);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_BitmapData_Point

// @f4 0x142246800  Scaleform/gfx/as3/as3_marshalling.h:2579
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_Object {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_geom { class Matrix; class ColorTransform; class Rectangle; }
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
    char pad[0x38];
};

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<T0, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da);
    T6 a5;
};

// src: PC_PDB_2019 0x142246800
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV6<T0, T1, T2, T3, T4, T5, T6>::UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
    : UnboxArgV5<T0, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
{
    if (!vm.HandleException && argc > 5)
        a5 = argv[5].Convert2Boolean();
}

template class UnboxArgV6<const Value, Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_Object

// @f4 0x142246880  Scaleform/gfx/as3/as3_marshalling.h:2579
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_long {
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : DefArgs5<T, U, V, W, X>
{
    Y _5;                                   // +0x20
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

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leadingArgument;              // +0x10
    T1 a0;                                  // +0x18
    T2 a1;                                  // +0x20
    T3 a2;                                  // +0x28
    T4 a3;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);

    T5 a4;                                  // +0x38
};

template <class Leading, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<Leading, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
        : UnboxArgV5<Leading, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
    {
        if (!vm.HandleException && argc > 5)
            UnboxValue<T6>(argv[5], a5);
    }

    T6 a5;                                  // +0x40
};

template class UnboxArgV6<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142246880
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_long

// @f4 0x142246950  Scaleform/gfx/as3/obj/display/as3_obj_display_avm1movie.cpp:76
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_ctor {
struct AVM1Movie;

struct AVM1Movie
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_ctor(AVM1Movie* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_AVM1Movie;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_ctor

// @f4 0x142246980  Scaleform/gfx/as3/obj/display/as3_obj_display_avm1movie.cpp:53
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_ctor {
struct AVM1Movie;

struct AVM1Movie
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_ctor(AVM1Movie* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_AVM1Movie;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_ctor

// @f4 0x1422469b0  Scaleform/gfx/as3/obj/display/as3_obj_display_avm1movie.cpp:37
// Base constructor of the object.
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_vftable;
    return object;
}

// @f4 0x1422469e0  Scaleform/gfx/as3/obj/display/as3_obj_display_actionscriptversion.cpp:57
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_ctor {
struct ActionScriptVersion;

struct ActionScriptVersion
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_ctor(ActionScriptVersion* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_ctor

// @f4 0x142246a10  Scaleform/gfx/as3/obj/display/as3_obj_display_actionscriptversion.cpp:37
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_ctor {
struct ActionScriptVersion;

struct ActionScriptVersion
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int ACTIONSCRIPT2; // +0x50
    int ACTIONSCRIPT3; // +0x54
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_ctor(ActionScriptVersion* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_vftable;
    apArg1->ACTIONSCRIPT2 = 2;
    apArg1->ACTIONSCRIPT3 = 3;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_ctor

// @f4 0x142246a40  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:318
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_ctor {
struct Bitmap;

struct Bitmap
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_ctor(Bitmap* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Bitmap;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_ctor

// @f4 0x142246a70  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:295
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_ctor {
struct Bitmap;

struct Bitmap
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_ctor(Bitmap* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Bitmap;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_ctor

// @f4 0x142246aa0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:54
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_Bitmap_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_display_Bitmap_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_display_Bitmap_vftable);
  self[0xe] = 0;
  *(uint32_t *)(self + 0xf) = 0;
  *(uint8_t *)((int64_t)self + 0x7c) = 1;
  return self;
}

// @f4 0x142246ad0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1407
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_ctor {
struct BitmapData;

struct BitmapData
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_ctor(BitmapData* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_ctor

// @f4 0x142246b00  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1385
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_ctor {
struct BitmapData;

struct BitmapData
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_ctor(BitmapData* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_ctor

// @f4 0x142246b30  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:219
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_ctor {
struct BitmapData;

struct BitmapData
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* pImageResource; // +0x40
    void* pImage; // +0x48
    void* pDefImpl; // +0x50
    void* m58; // +0x58
    unsigned char Transparent; // +0x60
    uint8_t pad61[0x3];
    int ClearColor; // +0x64
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_ctor(BitmapData* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable;
    apArg1->pImageResource = 0;
    apArg1->pImage = 0;
    apArg1->pDefImpl = 0;
    apArg1->m58 = 0;
    (&apArg1->Transparent)[0] = 1;
    apArg1->ClearColor = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_ctor

// @f4 0x142246b70  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdatachannel.cpp:61
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_ctor {
struct BitmapDataChannel;

struct BitmapDataChannel
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_ctor(BitmapDataChannel* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_ctor

// @f4 0x142246ba0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdatachannel.cpp:39
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_ctor {
struct BitmapDataChannel;

struct BitmapDataChannel
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int ALPHA; // +0x50
    int BLUE; // +0x54
    int GREEN; // +0x58
    int RED; // +0x5c
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_ctor(BitmapDataChannel* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_vftable;
    apArg1->ALPHA = 8;
    apArg1->BLUE = 4;
    apArg1->GREEN = 2;
    apArg1->RED = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_ctor

// @f4 0x142246be0  Scaleform/gfx/as3/obj/display/as3_obj_display_blendmode.cpp:115
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_ctor {
struct BlendMode;

struct BlendMode
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_ctor(BlendMode* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_ctor

// @f4 0x142246c10  Scaleform/gfx/as3/obj/display/as3_obj_display_blendmode.cpp:49
extern uint8_t str_add[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_BlendMode_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_BlendMode_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_BlendMode_vftable);
  self[10] = reinterpret_cast<uint64_t>(str_add);
  self[0xb] = (uint64_t)"alpha";
  self[0xc] = (uint64_t)"darken";
  self[0xd] = (uint64_t)"difference";
  self[0xe] = (uint64_t)"erase";
  self[0xf] = (uint64_t)"hardlight";
  self[0x10] = (uint64_t)"invert";
  self[0x11] = (uint64_t)"layer";
  self[0x12] = (uint64_t)"lighten";
  self[0x13] = (uint64_t)"multiply";
  self[0x14] = (uint64_t)"normal";
  self[0x15] = (uint64_t)"overlay";
  self[0x16] = (uint64_t)"screen";
  self[0x17] = (uint64_t)"subtract";
  return self;
}

// @f4 0x142246cf0  Scaleform/gfx/as3/obj/display/as3_obj_display_capsstyle.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_ctor {
struct CapsStyle;

struct CapsStyle
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_ctor(CapsStyle* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_ctor

// @f4 0x142246d20  Scaleform/gfx/as3/obj/display/as3_obj_display_capsstyle.cpp:38
extern uint8_t str_none[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_vftable);
  self[10] = reinterpret_cast<uint64_t>(str_none);
  self[0xb] = (uint64_t)"round";
  self[0xc] = (uint64_t)"square";
  return self;
}

// @f4 0x142246d80  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h:276
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_fl_display {
struct Source;

struct Descr {
    int32_t Method_Flags;
    uint64_t Method_Bonus;
    uint64_t Method_value_VNumber;
    uint64_t Method_value_VS__2;
    uint32_t Frame;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source*);

Descr* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_fl_display(Descr* dest, Descr* o)
{
    dest->Method_Flags = o->Method_Flags;
    dest->Method_Bonus = o->Method_Bonus;
    dest->Method_value_VNumber = o->Method_value_VNumber;
    dest->Method_value_VS__2 = o->Method_value_VS__2;

    int32_t bitsCopy = o->Method_Flags;
    if ((bitsCopy & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Source*)o);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Source*)o);
    }

    dest->Frame = o->Frame;
    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_fl_display

// @f4 0x142246df0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h:275
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_uint {
struct Source;

struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Descr {
    uint32_t flags;
    uint32_t unk04;
    uint64_t Method_Bonus;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t Frame;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source*);

Descr* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_uint(Descr* result, uint32_t f, Value* frMethod)
{
    result->flags = frMethod->flags;
    result->Method_Bonus = frMethod->unk08;
    result->unk10 = frMethod->unk10;
    result->unk18 = frMethod->unk18;

    uint32_t flags = frMethod->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_AddRefWeakRef(reinterpret_cast<Source*>(frMethod));
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(reinterpret_cast<Source*>(frMethod));
    }

    result->Frame = f;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_uint

// @f4 0x142246e70  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1412
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor {
struct DisplayObject;

struct DisplayObject
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor(DisplayObject* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_DisplayObject;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor

// @f4 0x142246ea0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1389
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor {
struct DisplayObject;

struct DisplayObject
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor(DisplayObject* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_vftable;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor

// @f4 0x142246ed0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:184
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor {
extern const void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_vftable[];
extern const void* Scaleform_GFx_AS3_PtrReleaseProxy_328_vftable[];

namespace Scaleform {

struct AllocInfo {
    unsigned int StatId;
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info = 0);
};

class RefCountImplCore {
public:
    volatile int RefCount;

    RefCountImplCore() {
        RefCount = 1;
    }

    virtual ~RefCountImplCore();
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}

    Ptr<T>& operator=(T* p) {
        if (pObject)
            pObject->Base.Release();
        pObject = p;
        return *this;
    }
};

namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
struct PtrReleaseProxy {
    RefCountVImpl Base;
    void* Data;
    size_t Size;
    size_t Capacity;

    PtrReleaseProxy() : Base() {
        *reinterpret_cast<const void**>(&Base) = Scaleform_GFx_AS3_PtrReleaseProxy_328_vftable;
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    void* operator new(size_t sz, const void* thisPtr);
    void operator delete(void*, const void*) {}
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
};

namespace InstanceTraits {
class Traits;
}

namespace Instances {

namespace fl_events {
class EventDispatcher {
public:
    const void* pVtable;
    uint64_t f08[10];

protected:
    EventDispatcher(InstanceTraits::Traits& t);
};
}

namespace fl_display {

class LoaderInfo;

class DisplayObjectBase : public fl_events::EventDispatcher {
protected:
    DisplayObjectBase(InstanceTraits::Traits& t) : fl_events::EventDispatcher(t) {
        pVtable = Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_vftable;
    }
};

class DisplayObject : public DisplayObjectBase {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

protected:
    DisplayObject(InstanceTraits::Traits& t);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <int Stat>
inline void* Scaleform::GFx::AS3::PtrReleaseProxy<Stat>::operator new(size_t sz, const void* thisPtr) {
    Scaleform::AllocInfo info;
    info.StatId = Stat;
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, sz, &info);
}

// src: PC_PDB_2019 0x142246ed0
Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::DisplayObject(
    Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : DisplayObjectBase(t)
    , pLoaderInfo()
    , pDispObj()
    , pReleaseProxy()
{
    pReleaseProxy = new (this) PtrReleaseProxy<328>();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor

// @f4 0x142246f80  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:603
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_ctor {
struct DisplayObjectContainer;

struct DisplayObjectContainer
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_ctor(DisplayObjectContainer* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_DisplayObjectContainer;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_ctor

// @f4 0x142246fb0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:580
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_ctor {
struct DisplayObjectContainer;

struct DisplayObjectContainer
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_ctor(DisplayObjectContainer* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_DisplayObjectContainer;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_ctor

// @f4 0x142246fe0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ctor {
// src: PC_PDB_2019 0x142246fe0
extern void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_vftable;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void* self, void* traits);

struct DisplayObjectContainer
{
    void* vtable;
    char between[0x68];
    unsigned __int64 field70;
};

DisplayObjectContainer* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ctor(DisplayObjectContainer* self, void* t)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(self, t);
    void* vtable = &Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_vftable;
    unsigned __int64* field = &self->field70;
    *field = 0;
    self->vtable = vtable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ctor

// @f4 0x142247010  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.cpp:107
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_ctor {
struct FrameLabel;

struct FrameLabel
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_ctor(FrameLabel* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_ctor

// @f4 0x142247040  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.cpp:85
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_ctor {
struct FrameLabel;

struct FrameLabel
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_ctor(FrameLabel* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_ctor

// @f4 0x142247070  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.cpp:44
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_ctor {
// src: PC_PDB_2019 0x142247070

namespace Scaleform { namespace GFx { namespace AS3 {

// The vtable the game's FrameLabel instances carry.
extern "C" const char Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_vftable[];

class Global;
class StringManager;

// A reference counted line of string data; ASString points at one.
class ASStringNode
{
public:
    void*    pVTable;    // 0x00
    void*    unk08;      // 0x08
    void*    unk10;      // 0x10
    unsigned RefCount;   // 0x18

    void AddRef() { ++RefCount; }
};

// The block the string manager keeps its shared strings in.
class StringStorage
{
public:
    char         unk00[0x40];   // 0x00
    ASStringNode EmptyNode;     // 0x40
};

// One counted pointer to string data.
class ASString
{
public:
    ASStringNode* pNode;        // 0x00

    ASString& operator=(ASStringNode* pnode)
    {
        pNode = pnode;
        pnode->AddRef();
        return *this;
    }
};

class StringManager
{
public:
    char              unk000[0x208];   // 0x000
    StringStorage*    pStorage;        // 0x208
};

class Global
{
public:
    void*          unk00;           // 0x00
    void*          unk08;           // 0x08
    StringManager* pStringManager;  // 0x10
};

// Common base of the instance-traits and class-traits objects.
class Traits
{
public:
    char     unk00[0x80];   // 0x00
    Global*  pGlobal;       // 0x80
};

namespace InstanceTraits
{
class Traits : public Scaleform::GFx::AS3::Traits
{
};
}

namespace Instances { namespace fl
{

// Base of every ActionScript instance: reference count, traits and the slots
// each generated class adds after it.
class Object
{
public:
    const void*                vfptr;     // 0x00
    void*                      unk08;     // 0x08
    void*                      unk10;     // 0x10
    void*                      unk18;     // 0x18
    unsigned                   RefCount;  // 0x20
    unsigned                   unk24;     // 0x24
    Scaleform::GFx::AS3::InstanceTraits::Traits* pTraits;   // 0x28
    void*                      unk30;     // 0x30
    void*                      unk38;     // 0x38

protected:
    Object(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}}

namespace Instances { namespace fl_display
{

class FrameLabel : public Scaleform::GFx::AS3::Instances::fl::Object
{
public:
    unsigned long  FrameNumber;   // 0x40
    ASString       FrameName;     // 0x48

protected:
    FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

FrameLabel::FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : Scaleform::GFx::AS3::Instances::fl::Object(t)
{
    FrameNumber = (unsigned long)-1;
    vfptr = Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_vftable;
    FrameName = &pTraits->pGlobal->pStringManager->pStorage->EmptyNode;
}

}}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_ctor

// @f4 0x1422470d0  Scaleform/gfx/as3/obj/display/as3_obj_display_gradienttype.cpp:57
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_ctor {
struct GradientType;

struct GradientType
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_ctor(GradientType* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_ctor

// @f4 0x142247100  Scaleform/gfx/as3/obj/display/as3_obj_display_gradienttype.cpp:37
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_GradientType_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_GradientType_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_GradientType_vftable);
  self[10] = (uint64_t)"linear";
  self[0xb] = (uint64_t)"radial";
  return self;
}

// @f4 0x142247140  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:949
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_ctor {
struct Graphics;

struct Graphics
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_ctor(Graphics* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_ctor

// @f4 0x142247170  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:927
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_ctor {
struct Graphics;

struct Graphics
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_ctor(Graphics* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_ctor

// @f4 0x1422471a0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:109
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_ctor {
struct Graphics;

struct Graphics
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* pDrawing; // +0x40
    void* pDispObj; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Graphics_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_Graphics_ctor(Graphics* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_Graphics_vftable;
    apArg1->pDrawing = 0;
    apArg1->pDispObj = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_ctor

// @f4 0x1422471d0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:226
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_ctor {
struct GraphicsPath;

struct GraphicsPath
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_ctor(GraphicsPath* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_ctor

// @f4 0x142247200  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:204
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_ctor {
struct GraphicsPath;

struct GraphicsPath
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_ctor(GraphicsPath* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_ctor

// @f4 0x142247230  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:57
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_ctor {
extern "C" char Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_vftable;
extern "C" char str_evenOdd;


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
    VM* pVM;
};

struct GraphicsPath {
    const void* vtable;
    uint8_t unk08[0x28 - 0x08];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    void* commands;
    void* data;
    ASStringNode* Winding;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void* object);
extern "C" ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char(void* arg, const char* name);

GraphicsPath* Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_ctor(GraphicsPath* object)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_vftable;
    object->commands = 0;
    object->data = 0;

    void* arg = object->pTraits->pVM->StringManagerRef->pStringManager;
    ASStringNode* result = Scaleform_GFx_ASStringManager_CreateStringNode_char(arg, &str_evenOdd);
    object->Winding = result;
    ++result->RefCount;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_ctor

// @f4 0x142247290  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspathcommand.cpp:67
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_ctor {
struct GraphicsPathCommand;

struct GraphicsPathCommand
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_ctor(GraphicsPathCommand* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_ctor

// @f4 0x1422472c0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspathcommand.cpp:42
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_vftable);
  *(uint32_t *)(self + 10) = 6;
  *(uint32_t *)((int64_t)self + 0x54) = 3;
  *(uint32_t *)(self + 0xb) = 2;
  *(uint64_t *)((int64_t)self + 0x5c) = 1;
  *(uint32_t *)((int64_t)self + 100) = 5;
  *(uint32_t *)(self + 0xd) = 4;
  return self;
}

// @f4 0x142247310  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspathwinding.cpp:57
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_ctor {
struct GraphicsPathWinding;

struct GraphicsPathWinding
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_ctor(GraphicsPathWinding* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_ctor

// @f4 0x142247340  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspathwinding.cpp:37
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_vftable);
  self[10] = (uint64_t)"evenOdd";
  self[0xb] = (uint64_t)"nonZero";
  return self;
}

// @f4 0x142247380  Scaleform/gfx/as3/obj/display/as3_obj_display_ibitmapdrawable.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_ctor {
struct IBitmapDrawable;

struct IBitmapDrawable
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_ctor(IBitmapDrawable* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_ctor

// @f4 0x1422473b0  Scaleform/gfx/as3/obj/display/as3_obj_display_igraphicsdata.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_ctor {
struct IGraphicsData;

struct IGraphicsData
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_ctor(IGraphicsData* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_ctor

// @f4 0x1422473e0  Scaleform/gfx/as3/obj/display/as3_obj_display_igraphicspath.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_ctor {
struct IGraphicsPath;

struct IGraphicsPath
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_ctor(IGraphicsPath* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_ctor

// @f4 0x142247410  Scaleform/gfx/GFx_ImageResource.h:91
namespace ns_Scaleform_GFx_ImageResource_ctor_ImageBase {
// src: PC_PDB_2019 0x142247410
// Scaleform::GFx::ImageResource::ImageResource(Render::ImageBase* pimage, Resource::ResourceUse use)
// (Scaleform/GFx/GFx_ImageResource.cpp): an image resource whose delegate image forwards to the wrapped image;
// an image source is kept as the source, a plain image as the image.

extern const void* const Scaleform_GFx_Resource_vftable[];   // Scaleform::GFx::Resource vtable
extern const void* const Scaleform_GFx_ImageResource_vftable[];   // Scaleform::GFx::ImageResource vtable
extern const void* const Scaleform_GFx_ImageResource_ImageDelegate_vftable[];   // Scaleform::GFx::ImageResource::ImageDelegate vtable

namespace Scaleform
{
    // src: Scaleform SDK (AtomicInt: a volatile value)
    template <class T>
    class AtomicInt
    {
    public:
        // Reads the previous value (kept for its volatile access), then stores the new one.
        void Store_Release(T val)
        {
            T old = Value;
            old = Value;
            Value = val;
        }

        volatile T Value;
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Stores the pointer, then reads it back.
        void Store_Release(T* val)
        {
            Value = val;
            T* check = Value;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

namespace Render
{
    // src: Scaleform SDK (Render::ImageBase)
    class ImageBase : public RefCountImplCore
    {
    public:
        enum ImageType
        {
            Type_Image = 0
        };

        virtual int GetFormat() const;
        virtual int GetFormatNoConv() const;
        virtual ImageType GetImageType() const;
    };

    class Texture;

    // src: Scaleform SDK (Render::Image, reduced)
    class Image : public ImageBase
    {
    public:
        Image() : pUpdateSync(0), pInverseMatrix(0), pMatrix(0) {}
        virtual ~Image();

        AtomicPtr<Texture> pTexture;   // 10
        void* pUpdateSync;          // 18
        void* pInverseMatrix;       // 20
        void* pMatrix;              // 28
    };

    class ImageSource;
}

namespace GFx
{
    // src: Scaleform SDK (ResourceKey)
    class ResourceKey
    {
    public:
        ResourceKey();

        void* pKeyInterface;   // 00
        void* hKeyData;        // 08
    };

    // src: Scaleform SDK (Resource: ref count and owning library)
    class Resource
    {
    public:
        enum ResourceUse
        {
            Use_None = 0,
            Use_Bitmap = 1
        };

        // The derived class passes its vtable: the base one is in place while the count is set.
        Resource(const void* const* pvtable)
        {
            vfptr = Scaleform_GFx_Resource_vftable;
            RefCount.Store_Release(1);
            pLib = 0;
            vfptr = pvtable;
        }

        const void* const* vfptr;   // 00
        AtomicInt<int> RefCount;    // 08
        void* pLib;                 // 10
    };

    // src: Scaleform SDK (ImageResource)
    class ImageResource : public Resource
    {
    public:
        // src: Scaleform SDK (ImageResource::ImageDelegate)
        class ImageDelegate : public Render::Image
        {
        public:
            ImageDelegate()
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ImageResource_ImageDelegate_vftable;
            }
        };

        ImageResource(Render::ImageBase* pimage, ResourceUse use) throw();

        void SetImage(Render::Image* pimage);
        void SetImageSource(Render::ImageSource* pimage);

        Render::ImageBase* pImage;   // 18
        ImageDelegate Delegate;      // 20
        ResourceKey Key;             // 50
        ResourceUse UseType;         // 60
    };

    ImageResource::ImageResource(Render::ImageBase* pimageBase, ResourceUse use) throw()
        : Resource(Scaleform_GFx_ImageResource_vftable), pImage(0), UseType(use)
    {
        if (pimageBase) {
            if (pimageBase->GetImageType() != Render::ImageBase::Type_Image)
                SetImageSource((Render::ImageSource*)pimageBase);
            else
                SetImage((Render::Image*)pimageBase);
        }
    }
}
}
}   // namespace ns_Scaleform_GFx_ImageResource_ctor_ImageBase

// @f4 0x1422474f0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:263
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor {
struct InteractiveObject;

struct InteractiveObject
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor(InteractiveObject* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_InteractiveObject;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor

// @f4 0x142247520  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:240
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor {
struct InteractiveObject;

struct InteractiveObject
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor(InteractiveObject* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_InteractiveObject;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor

// @f4 0x142247550  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:63
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable);
  self[0xe] = 0;
  return self;
}

// @f4 0x142247580  Scaleform/gfx/as3/obj/display/as3_obj_display_interpolationmethod.cpp:57
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_ctor {
struct InterpolationMethod;

struct InterpolationMethod
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_ctor(InterpolationMethod* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_ctor

// @f4 0x1422475b0  Scaleform/gfx/as3/obj/display/as3_obj_display_interpolationmethod.cpp:37
extern uint8_t str_rgb[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_vftable);
  self[10] = (uint64_t)"linearRGB";
  self[0xb] = reinterpret_cast<uint64_t>(str_rgb);
  return self;
}

// @f4 0x1422475f0  Scaleform/gfx/as3/obj/display/as3_obj_display_jointstyle.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_ctor {
struct JointStyle;

struct JointStyle
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_ctor(JointStyle* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_ctor

// @f4 0x142247620  Scaleform/gfx/as3/obj/display/as3_obj_display_jointstyle.cpp:38
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_JointStyle_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_JointStyle_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_JointStyle_vftable);
  self[10] = (uint64_t)"bevel";
  self[0xb] = (uint64_t)"miter";
  self[0xc] = (uint64_t)"round";
  return self;
}

// @f4 0x142247670  Scaleform/gfx/as3/obj/display/as3_obj_display_linescalemode.cpp:61
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_ctor {
struct LineScaleMode;

struct LineScaleMode
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_ctor(LineScaleMode* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_ctor

// @f4 0x1422476a0  Scaleform/gfx/as3/obj/display/as3_obj_display_linescalemode.cpp:39
extern uint8_t str_none[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_vftable);
  self[10] = (uint64_t)"horizontal";
  self[0xb] = reinterpret_cast<uint64_t>(str_none);
  self[0xc] = (uint64_t)"normal";
  self[0xd] = (uint64_t)"vertical";
  return self;
}

// @f4 0x1422476f0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:401
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_ctor {
struct Loader;

struct Loader
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_ctor(Loader* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Loader;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_ctor

// @f4 0x142247720  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:378
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_ctor {
struct Loader;

struct Loader
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_ctor(Loader* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Loader;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_ctor

// @f4 0x142247750  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:73
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ctor {
struct ConstructedObject;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(ConstructedObject*);

extern const char Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable;

struct Loader;

struct VtableSlot {
    const void* value;
};

struct Loader {
    const void* vtable;
    uint8_t unk08[0x70 - 0x08];
    uint64_t pContextMenu;
    uint64_t pContentLoaderInfo;
};

Loader* Scaleform_GFx_AS3_Instances_fl_display_Loader_ctor(Loader* object)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor((ConstructedObject*)object);
    uint64_t zero = 0;
    const void** vtableSlot = &object->vtable;
    object->pContextMenu = zero;
    *vtableSlot = &Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable;
    object->pContentLoaderInfo = zero;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ctor

// @f4 0x142247780  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:553
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_ctor {
struct LoaderInfo;

struct LoaderInfo
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_ctor(LoaderInfo* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_ctor

// @f4 0x1422477b0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:519
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_ctor {
struct LoaderInfo;

struct LoaderInfo
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_ctor(LoaderInfo* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_ctor

// @f4 0x1422477e0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:499
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_ctor {
struct LoaderInfo;

struct LoaderInfo
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_ctor(LoaderInfo* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_ctor

// @f4 0x142247810  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ctor {
extern const char Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_vftable;

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor();

void* Scaleform_GFx_AS3_VM_GetFrameAppDomain(void* arg);

struct LoaderInfo
{
    const char* vtable;
    char unk08[0x20];
    void* pTraits;
    char unk30[0x28];
    void* unk58;
    void* Content;
    void* pLoader;
    void* AppDomain;
};

struct Nested
{
    char unk00[0x20];
    uint32_t flags;
};

LoaderInfo* Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ctor(LoaderInfo* self)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor();

    self->vtable = &Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_vftable;
    self->unk58 = 0;
    self->Content = 0;
    self->pLoader = 0;

    void* ptr = *(void**)((char*)self->pTraits + 0x80);
    Nested* nested = (Nested*)Scaleform_GFx_AS3_VM_GetFrameAppDomain(ptr);
    self->AppDomain = nested;

    if (nested != 0) {
        uint32_t flags = nested->flags;
        ++flags;
        flags &= 0x8fbfffff;
        nested->flags = flags;
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ctor

// @f4 0x142247870  Scaleform/gfx/as3/obj/display/as3_obj_display_morphshape.cpp:76
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_ctor {
struct MorphShape;

struct MorphShape
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_ctor(MorphShape* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_MorphShape;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_ctor

// @f4 0x1422478a0  Scaleform/gfx/as3/obj/display/as3_obj_display_morphshape.cpp:53
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_ctor {
struct MorphShape;

struct MorphShape
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_ctor(MorphShape* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_MorphShape;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_ctor

// @f4 0x1422478d0  Scaleform/gfx/as3/obj/display/as3_obj_display_morphshape.cpp:37
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MorphShape_ctor {
struct MorphShape;

struct MorphShape
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_MorphShape_vftable[];
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_MorphShape_ctor(MorphShape* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_MorphShape_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MorphShape_ctor

// @f4 0x142247900  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:1017
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_ctor {
struct MovieClip;

struct MovieClip
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_ctor(MovieClip* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_MovieClip;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_ctor

// @f4 0x142247930  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:994
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_ctor {
struct MovieClip;

struct MovieClip
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_ctor(MovieClip* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_vftable;
    apArg1->m78 = 0x1a;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_ctor

// @f4 0x142247960  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:111
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ctor {
struct MovieClip;

struct MovieClip
{
    void* m0; // +0x0
    bool pad8[0x68];
    void* pContextMenu; // +0x70
    void* pGraphics; // +0x78
    void* mFrameScript_pData; // +0x80
    int m88; // +0x88
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_MovieClip_vftable[];
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ctor(MovieClip* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(apArg1);
    apArg1->pContextMenu = 0;
    apArg1->pGraphics = 0;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_display_MovieClip_vftable;
    (&apArg1->mFrameScript_pData)[0] = 0;
    (&apArg1->m88)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ctor

// @f4 0x1422479a0  Scaleform/gfx/as3/obj/display/as3_obj_display_pixelsnapping.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_ctor {
struct PixelSnapping;

struct PixelSnapping
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_ctor(PixelSnapping* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_ctor

// @f4 0x1422479d0  Scaleform/gfx/as3/obj/display/as3_obj_display_pixelsnapping.cpp:38
extern uint8_t str_auto[];
extern uint8_t str_always[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_vftable);
  self[10] = reinterpret_cast<uint64_t>(str_always);
  self[0xb] = reinterpret_cast<uint64_t>(str_auto);
  self[0xc] = (uint64_t)"never";
  return self;
}

// @f4 0x142247a20  Scaleform/gfx/as3/obj/display/as3_obj_display_swfversion.cpp:71
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_ctor {
struct SWFVersion;

struct SWFVersion
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_ctor(SWFVersion* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_ctor

// @f4 0x142247a50  Scaleform/gfx/as3/obj/display/as3_obj_display_swfversion.cpp:44
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_ctor {
struct SWFVersion;

struct SWFVersion
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int FLASH1; // +0x50
    int FLASH2; // +0x54
    int FLASH3; // +0x58
    int FLASH4; // +0x5c
    int FLASH5; // +0x60
    int FLASH6; // +0x64
    int FLASH7; // +0x68
    int FLASH8; // +0x6c
    int FLASH9; // +0x70
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_ctor(SWFVersion* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_vftable;
    apArg1->FLASH1 = 1;
    apArg1->FLASH2 = 2;
    apArg1->FLASH3 = 3;
    apArg1->FLASH4 = 4;
    apArg1->FLASH5 = 5;
    apArg1->FLASH6 = 6;
    apArg1->FLASH7 = 7;
    apArg1->FLASH8 = 8;
    apArg1->FLASH9 = 9;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_ctor

// @f4 0x142247ab0  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:192
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_ctor {
struct Scene;

struct Scene
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_ctor(Scene* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_ctor

// @f4 0x142247ae0  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:170
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_ctor {
struct Scene;

struct Scene
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_ctor(Scene* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_ctor

// @f4 0x142247b10  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:48
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_ctor {
struct Scene;

struct Scene
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* SceneInfo; // +0x40
    void* SpriteObj; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Scene_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_Scene_ctor(Scene* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_Scene_vftable;
    apArg1->SceneInfo = 0;
    apArg1->SpriteObj = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_ctor

// @f4 0x142247b40  Scaleform/gfx/as3/obj/display/as3_obj_display_shader.cpp:63
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_ctor {
struct Shader;

struct Shader
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_ctor(Shader* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_ctor

// @f4 0x142247b70  Scaleform/gfx/as3/obj/display/as3_obj_display_shaderdata.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_ctor {
struct ShaderData;

struct ShaderData
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_ctor(ShaderData* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_ctor

// @f4 0x142247ba0  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:154
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_ctor {
struct Shape;

struct Shape
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_ctor(Shape* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_DisplayObject;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_ctor

// @f4 0x142247bd0  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:132
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_ctor {
struct Shape;

struct Shape
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_ctor(Shape* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_DisplayObject;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_ctor

// @f4 0x142247c00  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:44
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_display_Shape_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable);
  self[0xe] = 0;
  return self;
}

// @f4 0x142247c30  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:397
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_ctor {
struct SimpleButton;

struct SimpleButton
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_ctor(SimpleButton* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_SimpleButton;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_ctor

// @f4 0x142247c60  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:374
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_ctor {
struct SimpleButton;

struct SimpleButton
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_ctor(SimpleButton* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_SimpleButton;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_ctor

// @f4 0x142247c90  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:75
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_ctor {
struct SimpleButton;

struct SimpleButton
{
    void* __restrict m0; // +0x0
    char pad8[0x68];
    void* pContextMenu; // +0x70
    void* __restrict m78; // +0x78
    void* __restrict m80; // +0x80
    void* DownStateObject; // +0x88
    void* HitTestStateObject; // +0x90
};

extern bool Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_vftable[];
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_ctor(SimpleButton* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(apArg1);
    apArg1->pContextMenu = 0;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_vftable;
    apArg1->m78 = 0;
    (&apArg1->m80)[0] = 0;
    apArg1->DownStateObject = 0;
    (&apArg1->HitTestStateObject)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_ctor

// @f4 0x142247cd0  Scaleform/gfx/as3/obj/display/as3_obj_display_spreadmethod.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_ctor {
struct SpreadMethod;

struct SpreadMethod
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_ctor(SpreadMethod* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_ctor

// @f4 0x142247d00  Scaleform/gfx/as3/obj/display/as3_obj_display_spreadmethod.cpp:38
extern uint8_t str_pad[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_vftable);
  self[10] = reinterpret_cast<uint64_t>(str_pad);
  self[0xb] = (uint64_t)"reflect";
  self[0xc] = (uint64_t)"repeat";
  return self;
}

// @f4 0x142247d50  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:496
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_ctor {
struct Sprite;

struct Sprite
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_ctor(Sprite* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Sprite;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_ctor

// @f4 0x142247d80  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:473
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_ctor {
struct Sprite;

struct Sprite
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_ctor(Sprite* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Sprite;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_ctor

// @f4 0x142247db0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:75
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_ctor {
struct ConstructedObject;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(ConstructedObject*);

extern const char Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable;

struct Sprite;

struct VtableSlot {
    const void* value;
};

struct Sprite {
    const void* vtable;
    uint8_t unk08[0x70 - 0x08];
    uint64_t pContextMenu;
    uint64_t pGraphics;
};

Sprite* Scaleform_GFx_AS3_Instances_fl_display_Sprite_ctor(Sprite* object)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor((ConstructedObject*)object);
    uint64_t zero = 0;
    const void** vtableSlot = &object->vtable;
    object->pContextMenu = zero;
    *vtableSlot = &Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable;
    object->pGraphics = zero;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_ctor

// @f4 0x142247de0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:847
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_ctor {
struct Stage;

struct Stage
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_ctor(Stage* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Stage;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_ctor

// @f4 0x142247e10  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:808
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_Stage_ctor {
struct Stage;

struct Stage
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_Stage_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_Stage_ctor(Stage* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_Stage_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_Stage_ctor

// @f4 0x142247e40  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:787
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_ctor {
struct Stage;

struct Stage
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_ctor(Stage* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Stage;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_ctor
