// Functions of Scaleform/gfx/as3/obj/security/as3_obj_security_iuridereferencer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include "shared/ConstructedObject.h"
#include "shared/Counted.h"
#include "shared/Matrix3x4.h"
#include "shared/MovieRoot.h"

// @f4 0x1424173f0  Scaleform/gfx/as3/obj/security/as3_obj_security_xmlsignaturevalidator.cpp:91
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_MakeClassTraits {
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

extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_vftable[];
extern const ObjectDefinition Scaleform_GFx_AS3_fl_security_XMLSignatureValidatorCI;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
MovieChild* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void Scaleform_GFx_AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct VM
{
    MovieRoot* root;

    VM* Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_MakeClassTraits(MovieLoadContext* context);
};

VM* VM::Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_MakeClassTraits(MovieLoadContext* vm)
{
    MovieHeap* heap = vm->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(newRoot, vm, &Scaleform_GFx_AS3_fl_security_XMLSignatureValidatorCI);
        newRoot->dispatch = Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_vftable;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        child = Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(child, vm, &Scaleform_GFx_AS3_fl_security_XMLSignatureValidatorCI);
    }
    else
        child = nullptr;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        Scaleform_GFx_AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_MakeClassTraits

// @f4 0x1424174d0  Scaleform/gfx/as3/obj/security/as3_obj_security_iuridereferencer.cpp:62
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_MakeClassTraits {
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

extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_vftable[];
extern const ObjectDefinition Scaleform_GFx_AS3_fl_security_IURIDereferencerCI;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
MovieChild* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void Scaleform_GFx_AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct VM
{
    MovieRoot* root;

    VM* Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_MakeClassTraits(MovieLoadContext* context);
};

VM* VM::Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_MakeClassTraits(MovieLoadContext* vm)
{
    MovieHeap* heap = vm->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(newRoot, vm, &Scaleform_GFx_AS3_fl_security_IURIDereferencerCI);
        newRoot->dispatch = Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_vftable;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        child = Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(child, vm, &Scaleform_GFx_AS3_fl_security_IURIDereferencerCI);
    }
    else
        child = nullptr;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        Scaleform_GFx_AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_MakeClassTraits

// @f4 0x1424175b0  Scaleform/gfx/as3/obj/security/as3_obj_security_iuridereferencer.cpp:55
// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_vftable;
    return object;
}

// @f4 0x1424175e0  Scaleform/gfx/as3/obj/security/as3_obj_security_xmlsignaturevalidator.cpp:84
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_ctor

// @f4 0x142417610
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_dtor {

class IURIDereferencer
{
public:
    void Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_dtor();
    void Scaleform_GFx_AS3_Traits_dtor();

    char pad00[0xc8];
    uintptr_t tagged;           // 0xc8
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* object);

void IURIDereferencer::Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_dtor()
{
    uintptr_t value = tagged;
    if (value)
    {
        if (value & 1)
        {
            tagged = value - 1;
            Scaleform_GFx_AS3_Traits_dtor();
            return;
        }
        Counted* object = (Counted*)value;
        uint32_t count = object->refs;
        if (count & 0x3fffff)
        {
            object->refs = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_dtor

// @f4 0x142417670
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_dtor {
struct ScriptObject
{
    void* dispatch;
    uintptr_t taggedCollector;
    ScriptObject* next;
    ScriptObject* previous;
    uint32_t referenceState;
};

struct XMLSignatureValidator
{
    std::aligned_storage<0xc8, 8>::type bindingState;
    uintptr_t taggedObject;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ScriptObject* object);
void Scaleform_GFx_AS3_Traits_dtor(XMLSignatureValidator* binding);

void Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_dtor(XMLSignatureValidator* binding)
{
    const uintptr_t taggedObject = binding->taggedObject;
    if (taggedObject)
    {
        if (static_cast<uint8_t>(taggedObject) & 1)
        {
            binding->taggedObject = taggedObject - 1;
            return Scaleform_GFx_AS3_Traits_dtor(binding);
        }

        ScriptObject* object = reinterpret_cast<ScriptObject*>(taggedObject);
        const uint32_t state = object->referenceState;
        if (state & 0x3fffff)
        {
            object->referenceState = state - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }

    return Scaleform_GFx_AS3_Traits_dtor(binding);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_dtor

// @f4 0x1424176d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_scalar_deleting_dtor {
struct IURIDereferencer {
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

void Scaleform_GFx_AS3_Traits_dtor(IURIDereferencer* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
IURIDereferencer* Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_scalar_deleting_dtor(IURIDereferencer* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_scalar_deleting_dtor

// @f4 0x142417740
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_scalar_deleting_dtor {
struct XMLSignatureValidator {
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

void Scaleform_GFx_AS3_Traits_dtor(XMLSignatureValidator* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
XMLSignatureValidator* Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_scalar_deleting_dtor(XMLSignatureValidator* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_scalar_deleting_dtor

// @f4 0x142b37cb0  Scaleform/kernel/sf_hash.h:1209
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
