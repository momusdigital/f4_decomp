// Functions of Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "shared/CallContext.h"
#include "shared/CallState.h"
#include "shared/Counted.h"
#include "shared/Less.h"
#include "shared/Matrix3x4.h"
#include "shared/NativeBaseA.h"
#include "shared/NativeBaseB.h"
#include "shared/ResultSlot.h"
#include "shared/ResultValue.h"

// @f4 0x1424184f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_sensors_Accelerometer_0 {
struct Accelerometer : NativeBaseA, NativeBaseB
{
};

extern void (Accelerometer::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t Bonus;
    Accelerometer* value_VNumber;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_sensors_Accelerometer_0_bool(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->value_VNumber->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_sensors_Accelerometer_0

// @f4 0x142418560  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:183
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_MakeClassTraits {
struct Traits {
    void* vtable;
};

struct MemoryHeap {
    virtual void Slot0();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Release();
    virtual void Deallocate();
    virtual Traits* Allocate(uint32_t size, uint32_t alignment);
};

struct VM {
    uint8_t unknown_00[0x30];
    MemoryHeap* MHeap;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(Traits* object) : primary(object) {}

    Traits* primary;
};

extern char Scaleform_GFx_AS3_fl_sensors_AccelerometerCI;
extern char Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_vftable;
extern char Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_vftable;
extern char Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(Traits* object, VM* params, void* baseTable);
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(Traits* object, VM* params, void* baseTable);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* primary, Traits* secondary);
void Scaleform_GFx_AS3_Class_ctor(Traits* object, Traits* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_MakeClassTraits(VM* vm)
{
    MemoryHeap* allocator = vm->MHeap;

    Traits* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(primary, vm, &Scaleform_GFx_AS3_fl_sensors_AccelerometerCI);
        primary->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_vftable;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    Traits* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(secondary, vm, &Scaleform_GFx_AS3_fl_sensors_AccelerometerCI);
        secondary->vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_vftable;
    }
    else
        secondary = 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    Traits* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        Scaleform_GFx_AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_vftable;
    }
    return holder;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_MakeClassTraits

// @f4 0x142418650  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_sensors {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_sensors(void* first, VM* vm, Value* obj, void* result, uint32_t argc, void* argv)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors_at_8 + base, args.target, args.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_sensors

// @f4 0x1424186e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_sensors_Accelerometer {
struct Accelerometer : NativeBaseA, NativeBaseB
{
};

extern void (Accelerometer::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer)(bool& result);

struct Value
{
    uint64_t unknown00;
    uint64_t Bonus;
    Accelerometer* value_VNumber;  // 0x10
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_sensors_Accelerometer_0(void* self, CallState* vm, Value* obj, ResultSlot* out)
{
    CallContext args = { vm, out, false };
    (obj->value_VNumber->*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer)(args.result);
    if (!args.state->failed)
    {
        ResultSlot* slot = args.out;
        bool flag = args.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_sensors_Accelerometer

// @f4 0x142418750  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_sensors(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}

// @f4 0x142418780  Scaleform/gfx/as3/as3_value.h:675
// Scaleform_GFx_AS3_Value_Pick_fl_sensors: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_fl_sensors(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}

// @f4 0x1424187a0  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:176
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_ctor {
struct Accelerometer;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(Accelerometer* object); // base class constructor

extern void* Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_vftable[]; // the class's vtable (no RTTI name)

struct Accelerometer
{
    Accelerometer* Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_ctor();

    void** vtable; // 0x00
};

// Constructor: builds the base, then installs the vtable.
Accelerometer* Accelerometer::Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vtable = Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_ctor

// @f4 0x1424187d0  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:142
namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_ctor

// @f4 0x142418800  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:122
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_ctor

// @f4 0x142418830  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:44
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_ctor {
// The subsystem the object registers with.
struct System
{
    unsigned char m_pad000[0x10];  // 0x00
    void* m_field10;               // 0x10
};

// The owner the object hangs off; the system pointer sits far into it.
struct Owner
{
    unsigned char m_pad000[0x2d0];  // 0x000
    System* m_field2d0;             // 0x2d0
};

// The object under construction.
struct Accelerometer
{
    void* m_vtbl;                    // 0x00
    unsigned char m_pad008[0x38];    // 0x08
    Owner* VMRef;                // 0x40
    unsigned char m_pad048[0x10];    // 0x48
    unsigned int AccelerometerId;               // 0x58
};

extern "C" void* Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
extern "C" unsigned int Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;

extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(Accelerometer* self, void* arg);
extern "C" void Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(System* system, Accelerometer* self);
extern "C" void Scaleform_GFx_MovieImpl_RegisterAccelerometer(void* target, unsigned int id);

// Builds the tracked object on top of its base and registers it with the
// subsystem of the owner it was given.
Accelerometer* Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_ctor(Accelerometer* self, void* t)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(self, t);
    self->m_vtbl = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable;
    self->AccelerometerId = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount++;

    Owner* owner = self->VMRef;
    Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(owner->m_field2d0, self);
    Scaleform_GFx_MovieImpl_RegisterAccelerometer(owner->m_field2d0->m_field10, self->AccelerometerId);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_ctor

// @f4 0x142418890
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_dtor {
struct MovieBinding
{
    unsigned char bindingState[0x20];
    uint32_t refsAndFlags;
};

struct Accelerometer
{
    unsigned char movieState[0xc8];
    uintptr_t taggedBinding;
};

void Scaleform_GFx_AS3_Traits_dtor(Accelerometer* movie);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(MovieBinding* binding);

void Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_dtor(Accelerometer* movie)
{
    const uintptr_t tagged = movie->taggedBinding;
    if (tagged)
    {
        if (tagged & 1)
        {
            movie->taggedBinding = tagged - 1;
            return Scaleform_GFx_AS3_Traits_dtor(movie);
        }

        MovieBinding* binding = reinterpret_cast<MovieBinding*>(tagged);
        const uint32_t refsAndFlags = binding->refsAndFlags;
        if (refsAndFlags & 0x3fffff)
        {
            binding->refsAndFlags = refsAndFlags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(binding);
        }
    }
    return Scaleform_GFx_AS3_Traits_dtor(movie);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_dtor

// @f4 0x142418910  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:77
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_dtor {
struct Accelerometer;
struct Type1_40;
struct Type2_2d0;

struct Accelerometer
{
	char* p0;
	char pad08[0x38];
	Type1_40* VMRef;
	char pad48[0x10];
	unsigned int AccelerometerId;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
void Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers(unsigned int, Accelerometer*);
void Scaleform_GFx_MovieImpl_UnregisterAccelerometer(unsigned __int64, unsigned int);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Accelerometer*);

void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_dtor(Accelerometer* apThis)
{
	Type1_40* p402 = apThis->VMRef;
	apThis->p0 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable;
	if (!p402->u9)
	{
	if (!p402->p2d0)
	{
	Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers(0, apThis);
	}
	unsigned __int64 u102 = p402->p2d0->u10;
	if (u102)
	{
	unsigned int u582 = apThis->AccelerometerId;
	Scaleform_GFx_MovieImpl_UnregisterAccelerometer(u102, apThis->AccelerometerId);
	}
	}
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_dtor

// @f4 0x142418970
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_scalar_deleting_dtor {
struct Accelerometer {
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

void Scaleform_GFx_AS3_Traits_dtor(Accelerometer* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Accelerometer* Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_scalar_deleting_dtor(Accelerometer* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_scalar_deleting_dtor

// @f4 0x1424189e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_scalar_deleting_dtor

// @f4 0x142418a20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_scalar_deleting_dtor

// @f4 0x142418a60
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_scalar_deleting_dtor {
struct Accelerometer;
struct Type1_40;
struct Type2_2d0;
class MemoryHeap;

struct Accelerometer
{
	char* p0;
	char pad08[0x38];
	Type1_40* VMRef;
	char pad48[0x10];
	unsigned int AccelerometerId;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void V9();
	virtual void V10();
	virtual void Realloc();
	virtual void Free(Accelerometer*);
};

extern char Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers(unsigned int, Accelerometer*);
void Scaleform_GFx_MovieImpl_UnregisterAccelerometer(unsigned __int64, unsigned int);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Accelerometer*);

Accelerometer* Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_scalar_deleting_dtor(Accelerometer* apThis, unsigned int auiArg1)
{
	Type1_40* p402 = apThis->VMRef;
	apThis->p0 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable;
	if (!p402->u9)
	{
	if (!p402->p2d0)
	{
	Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers(0, apThis);
	}
	unsigned __int64 u102 = p402->p2d0->u10;
	if (u102)
	{
	Scaleform_GFx_MovieImpl_UnregisterAccelerometer(u102, apThis->AccelerometerId);
	}
	}
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->Free(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_scalar_deleting_dtor

// @f4 0x142418b00  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.h:139
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(uint64_t, uint64_t);
uint64_t Scaleform_GFx_MovieImpl_RegisterAccelerometer(uint64_t, uint32_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
extern uint32_t Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable);
        const uint32_t value4 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;
        *reinterpret_cast<uint32_t*>(callResult1 + 0x58) = value4;
        Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount = (Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount + 1);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x40);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(value8, callResult1);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x58);
        const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value10 + 0x10);
        Scaleform_GFx_MovieImpl_RegisterAccelerometer(value12, value11);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}

// @f4 0x142418ba0  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:129
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeObject {
struct Result0;
struct Type1_40;
struct Type2_2d0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
extern unsigned int Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(Type2_2d0*, Result0*);
void Scaleform_GFx_MovieImpl_RegisterAccelerometer(unsigned __int64, unsigned int);
void Scaleform_GFx_AS3_Value_Pick_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeObject(void*, unsigned __int64 result, unsigned __int64 t)
{
	Result0* alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
	Result0* v1;
	if (alloc)
	{
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(alloc, t);
	alloc->p0 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable;
	alloc->u58 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;
	++Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;
	Type1_40* p402 = alloc->p40;
	Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(p402->p2d0, alloc);
	Scaleform_GFx_MovieImpl_RegisterAccelerometer(p402->p2d0->u10, alloc->u58);
	v1 = alloc;
	}
	else
	{
	v1 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Object(result, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeObject

// @f4 0x142418c30  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:92
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_addEventListener {
struct Accelerometer;
struct DisplayObjectList;
struct ObjectClass;
struct ObjectInitData;

struct ASString
{
    ObjectClass* value;
};

struct MovieClasses
{
    unsigned char stateBeforeTrackedClass[0x1e0];
    ObjectClass* trackedClass;
};

struct MovieContext
{
    unsigned char stateBeforeClasses[0x10];
    MovieClasses* classes;
    unsigned char stateBeforeTracker[0x2b8];
    DisplayObjectList* trackedObjects;
};

struct Accelerometer
{
    unsigned char stateBeforeMovie[0x40];
    MovieContext* VMRef;

    void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_addEventListener(void* parent, const ASString& objectClass, ObjectInitData* init,
                       bool initialize, long flags, bool update);
};

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener(Accelerometer* object, void* parent, const ASString& objectClass,
                   ObjectInitData* init, bool initialize, uint32_t flags, bool update);
void Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(DisplayObjectList* list, Accelerometer* object);

void Accelerometer::Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_addEventListener(void* result, const ASString& type,
                                 ObjectInitData* listener, bool useCapture, long priority, bool useWeakReference)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener(this, result, type, listener, useCapture, priority, useWeakReference);
    if (VMRef->classes->trackedClass == type.value)
        Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(VMRef->trackedObjects, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_addEventListener

// @f4 0x142418c90  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:147
uint64_t Scaleform_GFx_MovieImpl_IsAccelerometerSupported(uint64_t);

uint64_t Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_isSupportedGet(uint64_t self, uint64_t result)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x10);
    const uint64_t callResult1 = Scaleform_GFx_MovieImpl_IsAccelerometerSupported(value4);
    *reinterpret_cast<uint8_t*>(result) = static_cast<uint8_t>(callResult1);
    return callResult1;
}

// @f4 0x142418cc0  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:53
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet {
struct Accelerometer;
struct Type1_40;
struct Type2_2d0;
struct Arg1;

struct Accelerometer
{
	char pad00[0x40];
	Type1_40* VMRef;
    void mutedGet(Arg1* apArg1);
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned char u0;
};

unsigned char Scaleform_GFx_MovieImpl_IsAccelerometerMuted(unsigned __int64);

void Accelerometer::mutedGet(Arg1* result)
{
	Type1_40* p402 = VMRef;
	unsigned char u102 = Scaleform_GFx_MovieImpl_IsAccelerometerMuted(VMRef->p2d0->u10);
	unsigned __int64 v1 = u102;
	result->u0 = (unsigned char)v1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet

// @f4 0x142418cf0  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:60
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval {
// The Scaleform value the conversion reads.  src: reasoned name (RTTI family)
struct Value {
    int32_t Flags;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t Bonus;  // +0x08
    double value_VNumber;     // +0x10
};

// Converts the value and reports the result.  src: traced callee
extern "C" bool* Scaleform_GFx_AS3_Value_Convert2Int32(Value* value, bool* converted, int32_t* number);

// Releases the value's payload.  src: traced callee
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

// Forwards the converted number to the value sink.  src: traced callee
extern "C" void Scaleform_GFx_MovieImpl_SetAccelerometerInterval(void* sink, int32_t id, int32_t number);

// The object that owns the value sink.  src: reasoned name
struct Accelerometer {
    char pad00[0x40];
    void* VMRef;   // +0x40
    char pad48[0x10];
    int32_t AccelerometerId; // +0x58
    void setRequestedUpdateInterval(double unused, double number);
};

// Converts a double to the owner's number slot and forwards it.  src: reasoned name
void Accelerometer::setRequestedUpdateInterval(double result, double number)
{
    Value value;
    value.value_VNumber = number;
    value.Flags = 4;
    value.Bonus = 0;

    bool converted;
    int32_t intervalInteger;
    bool ok = *Scaleform_GFx_AS3_Value_Convert2Int32(&value, &converted, &intervalInteger);

    if ((value.Flags & 0x1f) > 9) {
        // Bit 9 of the tag selects which release path the payload needs.
        uint8_t flags = (uint8_t)((uint32_t)value.Flags >> 9);
        if (flags & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }

    if (ok) {
        void* manager = *reinterpret_cast<void**>(static_cast<char*>(VMRef) + 0x2d0);
        void* sink = *reinterpret_cast<void**>(static_cast<char*>(manager) + 0x10);
        Scaleform_GFx_MovieImpl_SetAccelerometerInterval(sink, AccelerometerId, intervalInteger);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval

// @f4 0x142b37cf0  Scaleform/kernel/sf_hash.h:1209
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142b37d30  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:160
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_isSupportedGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_isSupportedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer

// @f4 0x142b37d60  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:34
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0

// @f4 0x142b37d90  Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.cpp:35
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors
