// Functions of Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <type_traits>
#include "shared/AllocInfo.h"
#include "shared/CreatedObject.h"
#include "shared/RCntPtr.h"
#include "shared/ScaleformHeap.h"
#include "shared/TableType.h"
#include "shared/RefCounted.h"
#include "shared/HandleManager.h"
#include "shared/ASStringManager.h"
#include "shared/ASStringNode.h"
#include "shared/Container.h"

// @f4 0x14221be60
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_scalar_deleting_dtor {
struct Holder;
struct Manager;
struct LocalRefCounted;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct NetStatusEvent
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
    RefCounted* unk60;
    RefCounted* unk68;
};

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
    virtual void Free(void* object);
};

extern Manager* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder*);

NetStatusEvent* Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_scalar_deleting_dtor(NetStatusEvent* object, int flags)
{
    RefCounted* a = object->unk68;
    if (--a->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<LocalRefCounted*>(a));

    RefCounted* b = object->unk60;
    if (--b->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<LocalRefCounted*>(b));

    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(reinterpret_cast<Holder*>(object));

    if (flags & 1)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_scalar_deleting_dtor

// @f4 0x14221bec0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor

// @f4 0x14221bf30
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor

// @f4 0x14221bf70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor

// @f4 0x14221bfb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_scalar_deleting_dtor

// @f4 0x14221bff0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_scalar_deleting_dtor

// @f4 0x14221c060
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_scalar_deleting_dtor

// @f4 0x14221c0a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_scalar_deleting_dtor

// @f4 0x14221c0e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_scalar_deleting_dtor

// @f4 0x14221c120
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_scalar_deleting_dtor

// @f4 0x14221c190
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_scalar_deleting_dtor

// @f4 0x14221c1d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_scalar_deleting_dtor

// @f4 0x14221c240
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_scalar_deleting_dtor

// @f4 0x14221c280
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_scalar_deleting_dtor

// @f4 0x14221c2f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_scalar_deleting_dtor

// @f4 0x14221c330
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_scalar_deleting_dtor

// @f4 0x14221c370
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_scalar_deleting_dtor

// @f4 0x14221c3b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_scalar_deleting_dtor

// @f4 0x14221c420
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_scalar_deleting_dtor

// @f4 0x14221c460
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_scalar_deleting_dtor

// @f4 0x14221c4a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_scalar_deleting_dtor {
struct Holder;
struct Manager;
struct LocalRefCounted;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct StatusEvent
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t Type;
    uint64_t CurrentTarget;
    uint64_t Target;
    uint64_t unk58;
    RefCounted* unk60;
    RefCounted* unk68;
};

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
    virtual void Free(void* object);
};

extern Manager* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder*);

StatusEvent* Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_scalar_deleting_dtor(StatusEvent* object, int flags)
{
    RefCounted* a = object->unk68;
    if (--a->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<LocalRefCounted*>(a));

    RefCounted* b = object->unk60;
    if (--b->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<LocalRefCounted*>(b));

    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(reinterpret_cast<Holder*>(object));

    if (flags & 1)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_scalar_deleting_dtor

// @f4 0x14221c500
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_scalar_deleting_dtor

// @f4 0x14221c570
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_scalar_deleting_dtor

// @f4 0x14221c5b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_scalar_deleting_dtor

// @f4 0x14221c620
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TextEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_TextEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TextEvent_scalar_deleting_dtor

// @f4 0x14221c660
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_scalar_deleting_dtor

// @f4 0x14221c6a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_scalar_deleting_dtor {
struct MemoryHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // slot 12 (+0x60)  src: reasoned
};

struct ASStringNode {
    char pad[0x18];
    int RefCount;
    void Scaleform_GFx_ASStringNode_ReleaseNode();   // ReleaseNode  src: PDB
};

struct ErrorEvent {
    char pad[0x60];
    ASStringNode* pText;   // src: reasoned
    void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor();   // Event::~Event  src: PDB
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // src: reasoned

// src: PC_PDB_2019 0x14221c6a0
ErrorEvent* Scaleform_GFx_AS3_Instances_fl_events_TextEvent_scalar_deleting_dtor(ErrorEvent* self, unsigned flags) {
    ASStringNode* node = self->pText;
    if (--node->RefCount == 0) {
        node->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    self->Scaleform_GFx_AS3_Instances_fl_events_Event_dtor();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_scalar_deleting_dtor

// @f4 0x14221c6f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_scalar_deleting_dtor

// @f4 0x14221c760
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_scalar_deleting_dtor

// @f4 0x14221c7a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_scalar_deleting_dtor

// @f4 0x14221c7e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_scalar_deleting_dtor

// @f4 0x14221c820
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_scalar_deleting_dtor

// @f4 0x14221c890
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TouchEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_events_TouchEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TouchEvent_scalar_deleting_dtor

// @f4 0x14221c8d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_scalar_deleting_dtor

// @f4 0x14221c980
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_scalar_deleting_dtor

// @f4 0x14221c9f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_scalar_deleting_dtor

// @f4 0x14221ca30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_scalar_deleting_dtor

// @f4 0x14221ca70
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scalar_deleting_dtor {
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
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scalar_deleting_dtor

// @f4 0x14221cab0  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_AS3Constructor {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    bool Result;
};

class StringManager;

class Value
{
public:
    void Assign(const Value& other);
    CheckResult ToStringValue(StringManager& sm);

    int GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        int kind = GetKind();
        return ((kind >= 12 && kind <= 15) || kind == 10) && pObject == 0;
    }

    unsigned long Flags;        // 0x00
    char pad04[4];
    void* Bonus;                // 0x08
    void* pObject;              // 0x10
    void* pExtra;               // 0x18
};

struct LocalVM
{
    char pad00[0x10];
    StringManager* pStringManager;      // 0x10
};

struct Traits
{
    char pad00[0x80];
    LocalVM* pVM;                  // 0x80
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits;          // 0x28
    char pad30[0x10];
};
}
namespace fl_events {

class Event : public fl::Object
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    char pad40[0x20];
};

class AppLifecycleEvent : public Event
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
public:
    Value Status;                       // 0x60
};

// src: PC_PDB_2019 0x14221cab0
void AppLifecycleEvent::AS3Constructor(unsigned int argc, const Value* argv)
{
    Event::AS3Constructor(argc, argv);
    LocalVM* vm = pTraits->pVM;
    if (argc >= 4)
    {
        Status.Assign(argv[3]);
        if (!argv[3].IsNullObject())
            Status.ToStringValue(*vm->pStringManager);
    }
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_AS3Constructor

// @f4 0x14221cb30  Scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.cpp:89
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_AS3Constructor {
struct SourceObject;
struct TargetObject;

struct SourceData
{
    uint8_t unk00[0x60];
    uint32_t flags;
    uint8_t unk64[0x0c];
    uint64_t value;
};

struct ErrorEvent
{
    uint8_t unk00[0x68];
    uint32_t field68;
};
void Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(SourceObject*,uint32_t,TargetObject*);

void Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_AS3Constructor(ErrorEvent* target, uint32_t argc, SourceData* argv)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor((SourceObject*)target, argc, (TargetObject*)argv);

    if (argc < 4)
        return;

    uint32_t kind = argv->flags & 0x1f;

    if (kind - 0xc <= 3 || kind == 0xa)
    {
        if (argv->value == 0)
            return;
    }

    if (kind - 2 <= 1)
        target->field68 = (uint32_t)argv->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_AS3Constructor

// @f4 0x14221cb90  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:235
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor {

struct Error {
    void* pad0;
    ASStringNode* Message;
};

Error* Scaleform_GFx_AS3_VM_Error_ctor(Error* out, int id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* arg, Error* text);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* shared);

namespace Scaleform { namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    bool Convert2Boolean() const;
    char pad[0x20];
};

struct Services {
    char pad[0x80];
    void* settings;
};

namespace Instances { namespace fl {

class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Services* services;   // 0x28
    char pad30[0x10];
};

}

namespace fl_events {

class Event : public fl::Object
{
protected:
    // src: PC_PDB_2019 0x14221cb90
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    ASString Type;          // 0x40
    void* CurrentTarget;    // 0x48
    void* Target;           // 0x50
    unsigned int Phase;     // 0x58
    bool Bubbles : 1;       // 0x5c
    bool Cancelable : 1;
};

void Event::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc < 1)
    {
        void* settings = services->settings;
        Error temp;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(settings, Scaleform_GFx_AS3_VM_Error_ctor(&temp, 0x427, settings));
        ASStringNode* shared = temp.Message;
        if (--shared->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(shared);
        return;
    }
    argv[0].Convert2String(Type);
    if (argc >= 2)
        Bubbles = argv[1].Convert2Boolean();
    if (argc >= 3)
        Cancelable = argv[2].Convert2Boolean();
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor

// @f4 0x14221cc50  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:184
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_AS3Constructor {
struct FocusEvent;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct FocusEvent
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
    uint8_t pad30[0x30];
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
    Object2* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0xf];
    void* m70; // +0x70
    uint8_t pad78[0x8];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct StackObj48
{
};

unsigned char Scaleform_GFx_AS3_Value_Convert2Boolean(void*);
void* Scaleform_GFx_AS3_Value_Convert2UInt32(void*, void*, void*);
unsigned char Scaleform_GFx_AS3_VM_IsOfType(void*, void*, const char*, void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(void*, int, void*);
void* Scaleform_GFx_AS3_SPtr_SetPtr_InteractiveObject(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_AS3Constructor(FocusEvent* apArg1, unsigned int apArg2, Object3* argv)
{
    int v;
    StackObj48 tmp2;
    Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(apArg1, apArg2, argv);
    if ((unsigned int)apArg2 >= 4)
    {
        if (apArg1->m68 != 0)
        {
            if ((((unsigned __int64)apArg1->m68) & 1) != 0)
            {
                apArg1->m68 = (Object2*)((uint8_t*)apArg1->m68 - 1);
            }
            else
            {
                if ((apArg1->m68->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m68;
                    apArg1->m68->m20 = apArg1->m68->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
                }
            }
            apArg1->m68 = 0;
        }
        void* value8 = argv->m70;
        if (argv->m70 != 0)
        {
            void* value5 = argv->m70;
            unsigned char result3 = Scaleform_GFx_AS3_VM_IsOfType(apArg1->m28->m80, &argv->m60, "flash.display.InteractiveObject", apArg1->m28->m80->m1a0);
            if (result3 != 0)
            {
                Scaleform_GFx_AS3_SPtr_SetPtr_InteractiveObject(&apArg1->m68, value5);
            }
            value8 = value5;
        }
    }
    if ((unsigned int)apArg2 >= 5)
    {
        unsigned char result5 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->m80);
        apArg1->m60 = result5;
    }
    if ((unsigned int)apArg2 >= 6)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32(&argv->ma0, &tmp2, &v);
        apArg1->m64 = v;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_AS3Constructor

// @f4 0x14221cea0  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:114
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_AS3Constructor {
struct IOErrorEvent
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
};

struct TargetObject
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
};

void Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(IOErrorEvent* source, uint32_t count, TargetObject* target);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(void* targetData, uint32_t* result, void* sourceData);

void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_AS3Constructor(IOErrorEvent* source, uint32_t count, TargetObject* argv)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(source, count, argv);

    if (count >= 4)
    {
        uint32_t result;
        Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv->unk60, &result, &source->unk70);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_AS3Constructor

// @f4 0x14221cef0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:357
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_AS3Constructor {
// src: PC_PDB_2019 0x14221cef0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (header helper PixelsToTwips)
        template <class T> T PixelsToTwips(T value);

        template <>
        inline double PixelsToTwips<double>(double value)
        {
            return value * 20.0;
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class VMAppDomain;

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (members, Number, GetObject, conversions)
            class Value
            {
            public:
                typedef double Number;

                Object* GetObject() const { return VObj; }

                CheckResult Convert2Number(Number& result) const;
                CheckResult Convert2Int32(long& result) const;
                bool Convert2Boolean() const;

                unsigned long Flags;
                uint8_t unknown004[0xc];
                Object* VObj;
                uint8_t unknown018[0x8];
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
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

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<VMAppDomain>
            {
            public:
                VMAppDomain& operator*() const { return *pObject; }

                VMAppDomain* pObject;
            };

            // src: PDB 1.10.155 (members, IsOfType, GetCurrentAppDomain)
            class VM
            {
            public:
                bool IsOfType(const Value& value, const char* typeName, VMAppDomain& domain);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, slots, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void AS3Constructor(unsigned int argc, const Value* argv);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class InteractiveObject : public fl::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr, Release)
            template <>
            class SPtr<Instances::fl_display::InteractiveObject>
            {
            public:
                SPtr& operator=(Instances::fl_display::InteractiveObject* p) { return SetPtr(p); }

                SPtr& SetPtr(Instances::fl_display::InteractiveObject* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                void Release()
                {
                    if (pObject)
                    {
                        // a tagged pointer holds no reference
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_display::InteractiveObject*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable Instances::fl_display::InteractiveObject* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class Event : public fl::Object
                    {
                    protected:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                    public:
                        uint8_t unknown040[0x1c];
                        bool Bubbles : 1;
                    };

                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class MouseEvent : public Event
                    {
                    protected:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                    public:
                        int Delta;
                        SPtr<fl_display::InteractiveObject> RelatedObj;
                        double LocalX;
                        double LocalY;
                        unsigned int ButtonsMask;
                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                    };

                    void MouseEvent::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc < 2)
                        {
                            // a mouse event bubbles by default
                            Bubbles = true;
                        }
                        if (argc >= 4)
                        {
                            Value::Number v;
                            argv[3].Convert2Number(v).DoNotCheck();
                            LocalX = Render::PixelsToTwips(v);
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v).DoNotCheck();
                            LocalY = Render::PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            RelatedObj = 0;
                            AS3::Object* related = argv[5].GetObject();
                            if (related)
                            {
                                if (GetVM().IsOfType(argv[5], "flash.display.InteractiveObject", GetVM().GetCurrentAppDomain()))
                                {
                                    RelatedObj = static_cast<fl_display::InteractiveObject*>(related);
                                }
                            }
                        }
                        if (argc >= 7)
                        {
                            CtrlKey = argv[6].Convert2Boolean();
                        }
                        if (argc >= 8)
                        {
                            AltKey = argv[7].Convert2Boolean();
                        }
                        if (argc >= 9)
                        {
                            ShiftKey = argv[8].Convert2Boolean();
                        }
                        if (argc >= 10)
                        {
                            // the left button
                            if (argv[9].Convert2Boolean())
                            {
                                ButtonsMask |= 1;
                            }
                            else
                            {
                                ButtonsMask &= ~1;
                            }
                        }
                        if (argc >= 11)
                        {
                            long v;
                            argv[10].Convert2Int32(v).DoNotCheck();
                            Delta = v;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_AS3Constructor

// @f4 0x14221d0a0  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:112
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_AS3Constructor {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    void* node;
};

namespace AS3 {

class CheckResult {
public:
    CheckResult(const CheckResult& other);
    bool result;
};

class Value {
public:
    class Extra {
    public:
        uint64_t bits;
    };

    class VU {
    public:
        uint64_t bits[2];
    };

    CheckResult Convert2String(ASString& out) const;

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances {
namespace fl_events {

class Event {
protected:
    virtual void AS3Constructor(unsigned int argc, Value const* argv);
};

class NetStatusEvent : public Event {
protected:
    virtual void AS3Constructor(unsigned int argc, Value const* argv);
};

// src: PC_PDB_2019 0x14221d0a0
void NetStatusEvent::AS3Constructor(unsigned int argc, Value const* argv)
{
    Event::AS3Constructor(argc, argv);
    if (argc >= 4) {
        argv[3].Convert2String(*reinterpret_cast<ASString*>(reinterpret_cast<char*>(this) + 0x60));
    }
    if (argc >= 5) {
        argv[4].Convert2String(*reinterpret_cast<ASString*>(reinterpret_cast<char*>(this) + 0x68));
    }
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_AS3Constructor

// @f4 0x14221d360  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:111
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_AS3Constructor {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;
class VM;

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
        kString = 10,
        kObject = 12,
        kThunkClosure = 15
    };

    unsigned GetKind() const { return Flags & 0x1F; }
    bool IsObject() const { return static_cast<unsigned>(GetKind() - kObject) <= static_cast<unsigned>(kThunkClosure - kObject); }
    bool IsString() const { return GetKind() == kString; }
    bool IsNull() const { return (IsObject() || IsString()) && pObject == NULL; }

    void Assign(const Value& other);
    CheckResult ToStringValue(StringManager& sm);

    unsigned long Flags;
    void* Bonus;
    void* pObject;
    void* pObject2;
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }

    void* pVTable;
    void* pMovieRoot;
    StringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual ~Event();
    VM& GetVM() const { return pTraits->GetVM(); }

protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    void* pRCC;
    void* pNext;
    void* pPrev;
    unsigned int RefCount;
    Traits* pTraits;
    char unk30[0x60 - 0x30];
};

// src: PC_PDB_2019 0x14221d360
class StageOrientationEvent : public Event
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    Value BeforeOrientation;
    Value AfterOrientation;
};

} } // namespace Instances::fl_events
} } } // namespace Scaleform::GFx::AS3


namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void StageOrientationEvent::AS3Constructor(unsigned int argc, const Value* argv)
{
    Event::AS3Constructor(argc, argv);

    VM& vm = GetVM();
    if (argc >= 4)
    {
        BeforeOrientation.Assign(argv[3]);
        if (!argv[3].IsNull())
            BeforeOrientation.ToStringValue(vm.GetStringManager());
    }
    if (argc >= 5)
    {
        AfterOrientation.Assign(argv[4]);
        if (!argv[3].IsNull())
            AfterOrientation.ToStringValue(vm.GetStringManager());
    }
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_AS3Constructor

// @f4 0x14221d430  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:405
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_AS3Constructor {
struct TouchEvent;
struct Object2;
struct Object3;
struct Traits;
struct VM;

struct TouchEvent
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
    uint8_t pad30[0x30];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    Object3* m68; // +0x68
    double m70; // +0x70
    double m78; // +0x78
    double m80; // +0x80
    double m88; // +0x88
    uint8_t pad90[0x10];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x3];
    unsigned char mac; // +0xac
    unsigned char mad; // +0xad
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0xf];
    void* mb0; // +0xb0
    uint8_t padb8[0x8];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x1f];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x1f];
    unsigned char m100; // +0x100
    uint8_t pad101[0x1f];
    unsigned char m120; // +0x120
    uint8_t pad121[0x1f];
    unsigned char m140; // +0x140
    uint8_t pad141[0x1f];
    unsigned char m160; // +0x160
    uint8_t pad161[0x1f];
    unsigned char m180; // +0x180
    uint8_t pad181[0x1f];
    unsigned char m1a0; // +0x1a0
    uint8_t pad1a1[0x1f];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x1f];
    unsigned char m1e0; // +0x1e0
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80; // +0x80
};

struct VM
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct StackObj58
{
};

unsigned char Scaleform_GFx_AS3_Value_Convert2Boolean(void*);
void* Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*);
void* Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);
unsigned char Scaleform_GFx_AS3_VM_IsOfType(void*, void*, const char*, void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(void*, int, void*);
void* Scaleform_GFx_AS3_SPtr_SetPtr_InteractiveObject(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_AS3Constructor(TouchEvent* apArg1, unsigned int apArg2, Object2* argv)
{
    StackObj58 tmp;
    double v;
    Scaleform_GFx_AS3_Instances_fl_events_Event_AS3Constructor(apArg1, apArg2, argv);
    if ((unsigned int)apArg2 >= 4)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(&argv->m60, &tmp, &apArg1->ma8);
    }
    if ((unsigned int)apArg2 >= 5)
    {
        unsigned char result3 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->m80);
        apArg1->mac = result3;
    }
    if ((unsigned int)apArg2 >= 6)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->ma0, &tmp, &v);
        apArg1->mad = 1;
        apArg1->m70 = v * 2e+01;
    }
    if ((unsigned int)apArg2 >= 7)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->mc0, &tmp, &v);
        apArg1->mad = 1;
        apArg1->m78 = v * 2e+01;
    }
    if ((unsigned int)apArg2 >= 8)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->me0, &tmp, &v);
        apArg1->mad = 1;
        apArg1->m80 = v * 2e+01;
    }
    if ((unsigned int)apArg2 >= 9)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->m100, &tmp, &v);
        apArg1->mad = 1;
        apArg1->m88 = v * 2e+01;
    }
    if ((unsigned int)apArg2 >= 0xa)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->m120, &tmp, &apArg1->ma0);
    }
    if ((unsigned int)apArg2 >= 0xb)
    {
        if (apArg1->m68 != 0)
        {
            if ((((unsigned __int64)apArg1->m68) & 1) != 0)
            {
                apArg1->m68 = (Object3*)((uint8_t*)apArg1->m68 - 1);
            }
            else
            {
                if ((apArg1->m68->m20 & 0x3fffff) != 0)
                {
                    void* value10 = apArg1->m68;
                    apArg1->m68->m20 = apArg1->m68->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value10);
                }
            }
            apArg1->m68 = 0;
        }
        void* value15 = argv->mb0;
        if (argv->mb0 != 0)
        {
            void* value12 = argv->mb0;
            unsigned char result10 = Scaleform_GFx_AS3_VM_IsOfType(apArg1->m28->m80, &argv->m140, "flash.display.InteractiveObject", apArg1->m28->m80->m1a0);
            if (result10 != 0)
            {
                Scaleform_GFx_AS3_SPtr_SetPtr_InteractiveObject(&apArg1->m68, value12);
            }
            value15 = value12;
        }
    }
    if ((unsigned int)apArg2 >= 0xc)
    {
        unsigned char result12 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->m160);
        apArg1->m61 = result12;
    }
    if ((unsigned int)apArg2 >= 0xd)
    {
        unsigned char result13 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->m180);
        apArg1->m60 = result13;
    }
    if ((unsigned int)apArg2 >= 0xe)
    {
        unsigned char result14 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->m1a0);
        apArg1->m62 = result14;
    }
    if ((unsigned int)apArg2 >= 0xf)
    {
        unsigned char result15 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->m1c0);
        apArg1->m63 = result15;
    }
    if ((unsigned int)apArg2 >= 0x10)
    {
        unsigned char result16 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv->m1e0);
        apArg1->m64 = result16;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_AS3Constructor

// @f4 0x14221d8b0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_fl_events {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct ASString;
struct ASStringNode;

struct ASString
{
    ASStringNode* m0; // +0x0
};

struct ASStringNode
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};

void Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_Obj_Events_All_2(void*, void*, void*, int);

void Scaleform_Hash_Add_ASString(void* apArg1, ASString* key, void* apArg3)
{
    StackObj20 e;
    ASStringNode* value = key->m0;
    e.m8 = apArg3;
    e.m0 = key;
    Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_Obj_Events_All_2(apArg1, apArg1, &e, value->m1c);
}
}   // namespace ns_Scaleform_Hash_Add_fl_events

// @f4 0x14221dc90  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_fl_events {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_fl_events(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_fl_events(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_fl_events(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_fl_events(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_fl_events

// @f4 0x14221dce0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_fl_events {
void Scaleform_ArrayDataBase_ResizeNoConstruct_fl_events(void*, void*, int);

void Scaleform_ArrayBase_Clear_fl_events(void* apArg1)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_fl_events(apArg1, apArg1, 0);
}
}   // namespace ns_Scaleform_ArrayBase_Clear_fl_events

// @f4 0x14221dcf0  Scaleform/kernel/sf_arraystaticbuff.h:119
namespace ns_Scaleform_ArrayStaticBuff_Clear {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refAndFlags;
};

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
    virtual void Free(void* memory);
};

struct Container
{
    uint64_t unk00;
    uint64_t count;
    uint64_t unk10;
    uint64_t inlineBuffer;
    uint8_t unk20[0xf8];
    RefCounted** items;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* object);

void Scaleform_ArrayStaticBuff_Clear(Container* container)
{
    RefCounted** items = container->items;
    RefCounted** inlineBuffer = (RefCounted**)&container->inlineBuffer;

    if (items != inlineBuffer) {
        uint64_t remaining = container->count;
        if (remaining != 0) {
            do {
                RefCounted* object = *items;
                if (object != 0) {
                    if ((uintptr_t)object & 1) {
                        *items = (RefCounted*)((uintptr_t)object - 1);
                    } else {
                        uint32_t refAndFlags = object->refAndFlags;
                        if ((refAndFlags & 0x3fffff) != 0) {
                            object->refAndFlags = refAndFlags - 1;
                            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                        }
                    }
                }
                ++items;
                --remaining;
            } while (remaining != 0);
        }
        MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
        allocator->Free(container->items);
        container->items = inlineBuffer;
        container->count = 0;
    } else {
        container->items = inlineBuffer;
        container->count = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuff_Clear

// @f4 0x14221ddb0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_fl_events {
struct Manager;

class MemoryManager {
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
    virtual void Free(void* block);
};


extern Manager* Scaleform_Memory_pGlobalHeap;

struct RefObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Slot {
    int64_t key;
    RefObject* obj;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

void Scaleform_HashSetBase_Clear_fl_events(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefObject* obj = slot.obj;
                if (--obj->refCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)obj);
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_fl_events

// @f4 0x14221de40  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_fl_events {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t refCount;
    void ReleaseNode();
};

}}

struct Object
{
    int64_t NextInChain;
    Scaleform::GFx::ASStringNode* Value;
    uint8_t unknown010[0x8];
};

void Scaleform_HashsetNodeEntry_Clear_Instances(Object* object)
{
    Scaleform::GFx::ASStringNode* node = object->Value;
    if (--node->refCount == 0)
        node->ReleaseNode();
    object->NextInChain = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_fl_events

// @f4 0x14221de70  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_Clone {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_Clone(Object2* apArg1, Object* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(apArg1, apArg2);
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&apArg2->m0->m60, &apArg1->m60);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_Clone

// @f4 0x14221deb0  Scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.cpp:101
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_Clone {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad0[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString& operator=(const ASString& rhs) {
        ASStringNode* p = rhs.pNode;
        ++p->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            old->ReleaseNode();
        }
        pNode = p;
        return *this;
    }
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(const SPtr& other);
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad0[0x58];
    virtual SPtr<Event> Clone() const;
};

class TextEvent : public Event {
public:
    ASString Text;

    virtual SPtr<Event> Clone() const {
        SPtr<Event> p = Event::Clone();
        static_cast<TextEvent*>(p.pObject)->Text = Text;
        return p;
    }
};

class ErrorEvent : public TextEvent {
public:
    int errorID;

protected:
    virtual SPtr<Event> Clone() const;
};

SPtr<Event> ErrorEvent::Clone() const {
    SPtr<Event> p = TextEvent::Clone();
    static_cast<ErrorEvent*>(p.pObject)->errorID = errorID;
    return p;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_Clone

// @f4 0x14221e820  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_Clone {
// src: PC_PDB_2019 0x14221e820
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    char pad08[0x18];
    unsigned int RefCount; // +0x20
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
};

template <class T> class SPtr
{
public:
    T* pObject;
    SPtr() : pObject(0) {}
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
};

namespace Instances {
namespace fl_display { class InteractiveObject : public RefCountBaseGC<328> {}; }
namespace fl_events {

class Event : public RefCountBaseGC<328>
{
public:
    virtual SPtr<Event> Clone() const;
    char pad24[0x58 - 0x24];
};

class FocusEvent : public Event
{
public:
    virtual SPtr<Event> Clone() const;
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

SPtr<Event> FocusEvent::Clone() const
{
    SPtr<Event> result = Event::Clone();
    FocusEvent* pe = (FocusEvent*)result.pObject;
    pe->RelatedObj = RelatedObj;
    pe->ShiftKey = ShiftKey;
    pe->KeyCode = KeyCode;
    return result;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_Clone

// @f4 0x14221e8d0  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:341
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_Clone {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
    unsigned char m8c; // +0x8c
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
    unsigned char m8c; // +0x8c
};

void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_Clone(Object* apArg1, Object2* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m61 = apArg1->m61;
    value->m62 = apArg1->m62;
    value->m63 = apArg1->m63;
    value->m64 = apArg1->m64;
    value->m68 = apArg1->m68;
    value->m70 = apArg1->m70;
    value->m78 = apArg1->m78;
    value->m80 = apArg1->m80;
    value->m88 = apArg1->m88;
    value->m8c = apArg1->m8c;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_Clone

// @f4 0x14221e960  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:107
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_Clone {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    char pad00[0x18];
    int32_t RefCount;       // 0x18
};

class ASString
{
public:
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

namespace AS3 {

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event
{
public:
    virtual void Slot0();
    virtual SPtr<Event> Clone() const;
    char pad[0x60 - 8];
};

class ErrorEvent : public Event
{
public:
    char pad60[0x10];       // 0x60
};

class IOErrorEvent : public ErrorEvent
{
protected:
    virtual SPtr<Event> Clone() const;

public:
    ASString Text;          // 0x70
};

// src: PC_PDB_2019 0x14221e960
SPtr<Event> IOErrorEvent::Clone() const
{
    SPtr<Event> result = Event::Clone();
    IOErrorEvent* clone = static_cast<IOErrorEvent*>(result.pObject);
    clone->Text = Text;
    return result;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_Clone

// @f4 0x14221e9b0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:256
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_Clone {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    unsigned char m70; // +0x70
    unsigned char m71; // +0x71
    unsigned char m72; // +0x72
    unsigned char m73; // +0x73
    int m74; // +0x74
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    unsigned char m70; // +0x70
    unsigned char m71; // +0x71
    unsigned char m72; // +0x72
    unsigned char m73; // +0x73
    int m74; // +0x74
};

void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_Clone(Object* apArg1, Object2* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m64 = apArg1->m64;
    value->m68 = apArg1->m68;
    value->m6c = apArg1->m6c;
    value->m70 = apArg1->m70;
    value->m71 = apArg1->m71;
    value->m72 = apArg1->m72;
    value->m73 = apArg1->m73;
    value->m74 = apArg1->m74;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_Clone

// @f4 0x14221ea20  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:421
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_Clone {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    unsigned char m84; // +0x84
    unsigned char m85; // +0x85
    unsigned char m86; // +0x86
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    unsigned char m84; // +0x84
    unsigned char m85; // +0x85
    unsigned char m86; // +0x86
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    Object7* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_Clone(Object* apArg1, Object2* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(apArg1, apArg2);
    Object3* value2 = apArg2->m0;
    apArg2->m0->m84 = apArg1->m84;
    value2->m85 = apArg1->m85;
    value2->m86 = apArg1->m86;
    value2->m60 = apArg1->m60;
    Object4* value9 = (Object4*)&apArg1->m68;
    Object6* value10 = (Object6*)&value2->m68;
    if ((void*)&apArg1->m68 != (void*)&value2->m68)
    {
        Object4* sub = (Object4*)&apArg1->m68;
        if (sub->m0 != 0)
        {
            sub->m0->m20 = (sub->m0->m20 + 1) & 0x8fbfffff;
        }
        Object6* sub2 = (Object6*)&value2->m68;
        if (sub2->m0 != 0)
        {
            if ((((unsigned __int64)sub2->m0) & 1) != 0)
            {
                sub2->m0 = (Object7*)((uint8_t*)sub2->m0 - 1);
            }
            else
            {
                if ((sub2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = sub2->m0;
                    sub2->m0->m20 = sub2->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value7);
                }
            }
        }
        sub2->m0 = (Object7*)sub->m0;
        value9 = sub;
        value10 = sub2;
    }
    value2->m70 = apArg1->m70;
    value2->m78 = apArg1->m78;
    value2->m80 = apArg1->m80;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_Clone

// @f4 0x14221eb10  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:121
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_Clone {
struct RefCounted
{
    uint8_t unk00[0x18];
    int refCount;
};

struct Holder
{
    uint8_t unk00[0x60];
    RefCounted* first;
    RefCounted* second;
};

void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(Holder* dest, Holder* source);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

Holder* Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_Clone(Holder* dest, Holder* source)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(dest, source);

    Holder* src = *(Holder**)source;

    RefCounted* first = dest->first;
    ++first->refCount;
    RefCounted* oldFirst = src->first;
    if (--oldFirst->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(oldFirst);
    src->first = first;

    RefCounted* second = dest->second;
    ++second->refCount;
    RefCounted* oldSecond = src->second;
    if (--oldSecond->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(oldSecond);
    src->second = second;

    return source;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_Clone

// @f4 0x14221eb80  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:213
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_Clone {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned char mb0; // +0xb0
    unsigned char mb1; // +0xb1
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned char mb0; // +0xb0
    unsigned char mb1; // +0xb1
};

void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_Clone(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_Clone(Object* apArg1, Object2* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m90 = apArg1->m90;
    value->m98 = apArg1->m98;
    value->ma0 = apArg1->ma0;
    value->ma8 = apArg1->ma8;
    value->mb0 = apArg1->mb0;
    value->mb1 = apArg1->mb1;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_Clone

// @f4 0x14221ec00  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_Clone {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
    void* m68; // +0x68
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
    void* m68; // +0x68
};

void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_Clone(Object* apArg1, Object2* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m68 = apArg1->m68;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_Clone

// @f4 0x14221ec40  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:137
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_Clone {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_Clone(Object2* apArg1, Object* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&apArg2->m0->m60, &apArg1->m60);
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&value->m80, &apArg1->m80);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_Clone

// @f4 0x14221ec90  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_Clone {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    char pad00[0x18];
    int32_t RefCount;       // 0x18
};

class ASString
{
public:
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

namespace AS3 {

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event
{
public:
    virtual void Slot0();
    virtual SPtr<Event> Clone() const;
    char pad[0x60 - 8];
};

class StatusEvent : public Event
{
public:
    virtual SPtr<Event> Clone() const;

    ASString Code;      // 0x60
    ASString Level;     // 0x68
};

// src: PC_PDB_2019 0x14221ec90
SPtr<Event> StatusEvent::Clone() const
{
    SPtr<Event> result = Event::Clone();
    StatusEvent* clone = static_cast<StatusEvent*>(result.pObject);
    clone->Code = Code;
    clone->Level = Level;
    return result;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_Clone

// @f4 0x14221ed00  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:106
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_Clone {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char unk00[0x18];
    int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
    ASString& operator=(const ASString& src)
    {
        ASStringNode* n = src.pNode;
        ++n->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = n;
        return *this;
    }
};

namespace AS3 {

template <class T> class SPtr
{
public:
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void v0();
    char unk08[0x58];
    virtual SPtr<Event> Clone() const;
};

class TextEvent : public Event
{
public:
    ASString Text;
    virtual SPtr<Event> Clone() const;
};

SPtr<Event> TextEvent::Clone() const
{
    SPtr<Event> r = Event::Clone();
    static_cast<TextEvent*>(r.pObject)->Text = Text;
    return r;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_Clone

// @f4 0x14221ed50  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:490
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_Clone {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class SPtr_Event;
struct TouchEvent;
struct Object4;
struct Object5;
struct Object6;
struct Object7;


class SPtr_Event
{
public:
    SPtr_Event() {}
    TouchEvent* pObject; // +0x0
};

struct TouchEvent
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    unsigned char mac; // +0xac
    unsigned char mad; // +0xad
    SPtr_Event Scaleform_GFx_AS3_Instances_fl_events_Event_Clone() const;
    SPtr_Event Clone() const;
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    Object7* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

// src: PC_PDB_2019 0x14221ed50 (the base Event::Clone call is still a placeholder)
SPtr_Event TouchEvent::Clone() const
{
    SPtr_Event result = Scaleform_GFx_AS3_Instances_fl_events_Event_Clone();
    TouchEvent* pObject2 = result.pObject;
    result.pObject->m60 = this->m60;
    pObject2->m61 = this->m61;
    pObject2->m62 = this->m62;
    pObject2->m63 = this->m63;
    pObject2->m64 = this->m64;
    pObject2->ma0 = this->ma0;
    Object4* value9 = (Object4*)&this->m68;
    Object6* value10 = (Object6*)&pObject2->m68;
    if ((void*)&this->m68 != (void*)&pObject2->m68)
    {
        Object4* sub = (Object4*)&this->m68;
        if (sub->m0 != 0)
        {
            sub->m0->m20 = (sub->m0->m20 + 1) & 0x8fbfffff;
        }
        Object6* sub2 = (Object6*)&pObject2->m68;
        if (sub2->m0 != 0)
        {
            if ((((unsigned __int64)sub2->m0) & 1) != 0)
            {
                sub2->m0 = (Object7*)((uint8_t*)sub2->m0 - 1);
            }
            else
            {
                if ((sub2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = sub2->m0;
                    sub2->m0->m20 = sub2->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value7);
                }
            }
        }
        sub2->m0 = (Object7*)sub->m0;
        value9 = sub;
        value10 = sub2;
    }
    pObject2->m70 = this->m70;
    pObject2->m78 = this->m78;
    pObject2->m90 = this->m90;
    pObject2->m98 = this->m98;
    pObject2->m80 = this->m80;
    pObject2->m88 = this->m88;
    pObject2->ma8 = this->ma8;
    pObject2->mac = this->mac;
    pObject2->mad = this->mad;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_Clone

// @f4 0x14221ee90  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:278
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_Clone {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    uint8_t pada0[0x10];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    uint8_t pada0[0x10];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
};

void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_Clone(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_Clone(Object* apArg1, Object2* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_Clone(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m90 = apArg1->m90;
    value->m98 = apArg1->m98;
    value->mb0 = apArg1->mb0;
    value->mb8 = apArg1->mb8;
    value->mc0 = apArg1->mc0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_Clone

// @f4 0x14221efb0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1360
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateAccelerometerEventObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object5* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x380];
    void* m380;
};

struct Object5
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};

struct Object6
{
    uint8_t pad0[0x18];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

extern "C" void Scaleform_GFx_AS3_Value_ctor_ASString(void*, void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void*, void*);
extern "C" void Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*, int, void*);

void* Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateAccelerometerEventObject(Object2* apArg1, Object* apArg2, Object6* evtId, void* type, void* target)
{
    struct { uint32_t m0; uint8_t pad[0x1c]; } v;
    uint32_t& tmp = v.m0;
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Value_ctor_ASString(&tmp, type, evtId, type);
    Scaleform_GFx_AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, apArg1->m28->m80->m380, 1, &tmp);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(&apArg2->m0->m50, target);
    apArg2->m0->m5c |= 1;
    apArg2->m0->m5c &= -3;
    apArg2->m0->m78 = evtId->m18;
    apArg2->m0->m60 = evtId->m20;
    apArg2->m0->m68 = evtId->m28;
    apArg2->m0->m70 = evtId->m30;
    uint32_t value = tmp;
    if ((int)(value & 0x1f) > 9)
    {
        if (((uint8_t)(value >> 9) & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&tmp);
            return apArg2;
        }
        Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp);
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateAccelerometerEventObject

// @f4 0x14221f1a0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:447
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject {
struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* inner;
};

void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* inner);
void* Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject(void* target, void* arg2, void* arg3, uint8_t arg4, uint8_t arg5);

void* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(Holder* holder, void* arg2, void* type, uint8_t bubbles, uint8_t cancelable)
{
    void* inner = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(holder->inner);
    Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject(inner, arg2, type, bubbles, cancelable);
    return arg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject

// @f4 0x14221f360  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:469
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateFocusEventObject {
struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* obj);
void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateFocusEventObject(void* target, void* arg2, void* arg3, void* arg4, uint32_t stack20, uint8_t stack28, uint32_t stack30);

void* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateFocusEventObject(Owner* owner, void* arg2, void* type, void* relatedObj,
                    uint32_t controllerIdx, uint8_t shiftKey, uint32_t keyCode)
{
    void* result = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(owner->unk28);
    Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateFocusEventObject(result, arg2, type, relatedObj, controllerIdx, shiftKey, keyCode);
    return arg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateFocusEventObject

// @f4 0x14221f3d0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1322
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateGamePadAnalogEventObject {
struct Variant
{
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t*);

inline void Variant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((uint32_t*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((uint32_t*)this);
    }
}

struct Args
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10;
    int8_t unk11;
    uint16_t unk12;
    float flt14;
    float flt18;
};

struct Object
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
    uint32_t unk58;
    uint8_t flag5c;
    uint8_t unk5d;
    uint16_t unk5e;
    uint32_t unk60;
    int32_t unk64;
    double dbl68;
    double dbl70;
};

struct Provider
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t m_parentIndices_m_data;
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
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    void* unk330;
};

struct Source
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
    Provider* provider80;
};

struct State
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Source* source28;
};

void Scaleform_GFx_AS3_Value_ctor_ASString(Variant* variant, void* handle, Args* args);
void Scaleform_GFx_AS3_ASVM_constructInstance(Provider* provider, Object** result, void* data, int flags, Variant* variant);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(uint64_t* slot, void* value);

Object** Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateGamePadAnalogEventObject(State* state, Object** result, Args* evtId, void* type, void* target)
{
    *result = 0;

    Variant v;
    Scaleform_GFx_AS3_Value_ctor_ASString(&v, type, evtId);

    Provider* provider = state->source28->provider80;
    Scaleform_GFx_AS3_ASVM_constructInstance(provider, result, provider->unk330, 1, &v);

    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(&(*result)->unk50, target);

    (*result)->flag5c |= 1;
    (*result)->flag5c &= 0xfd;
    (*result)->unk60 = evtId->unk08;
    (*result)->unk64 = evtId->unk11;
    (*result)->dbl68 = (double)evtId->flt14;
    (*result)->dbl70 = (double)evtId->flt18;

    v.Release();
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateGamePadAnalogEventObject

// @f4 0x14221f7b0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:475
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject {
extern uint64_t Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(uint64_t);
extern void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateIOErrorEventObject(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject(int64_t argument1,uint64_t argument2,uint64_t errText)
{
  uint64_t all;

  all = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateIOErrorEventObject((uint64_t)(all), (uint64_t)(argument2), (uint64_t)(errText));
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject

// @f4 0x14221f7f0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1300
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateKeyboardEventObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object6* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x320];
    unsigned char m320;
    uint8_t pad321[0x7];
    unsigned char m328;
    uint8_t pad329[0x97];
    unsigned char m3c0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    unsigned char m60;
    uint8_t pad61[0xb];
    unsigned char m6c;
    uint8_t pad6d[0xb];
    int m78;
};

struct Object7
{
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    unsigned char m10;
    signed char m11;
    unsigned char m12;
    unsigned char m13;
};

struct Object8
{
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    unsigned char m10;
    signed char m11;
    unsigned char m12;
    unsigned char m13;
};

extern "C" void* Scaleform_GFx_AS3_Value_ctor_ASString(void*, void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
extern "C" void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void*, void*);
extern "C" void* Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*, int, void*);
extern "C" unsigned char Scaleform_GFx_EventId_ConvertKeyCodeToAscii(Object8*);

void* Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateKeyboardEventObject(Object2* apArg1, Object* apArg2, Object7* evtId, void* type, void* target)
{
    struct { int m0; uint8_t pad[0x1c]; } v;
    int& tmp = v.m0;
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Value_ctor_ASString(&tmp, type, evtId, type);
    Object5* value2 = (Object5*)&apArg1->m28->m80->m328;
    if (apArg1->m28->m80->m3c0 == 0)
    {
        value2 = (Object5*)&apArg1->m28->m80->m320;
    }
    Object4* value3 = apArg1->m28->m80;
    Scaleform_GFx_AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, value2->m0, 1, &tmp);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(&apArg2->m0->m50, target);
    Object8* sub = (Object8*)&apArg2->m0->m60;
    Object6* value7 = apArg2->m0;
    sub->m0 = evtId->m0;
    sub->m4 = evtId->m4;
    sub->m8 = evtId->m8;
    sub->mc = evtId->mc;
    sub->m10 = evtId->m10;
    sub->m11 = evtId->m11;
    sub->m12 = evtId->m12;
    sub->m13 = evtId->m13;
    if (value7->m6c == 0)
    {
        unsigned char result4 = Scaleform_GFx_EventId_ConvertKeyCodeToAscii(sub);
        value7->m6c = result4;
    }
    apArg2->m0->m5c |= 1;
    apArg2->m0->m5c &= -3;
    if (value3->m3c0 != 0)
    {
        apArg2->m0->m78 = evtId->m11;
    }
    uint32_t value = (uint32_t)tmp;
    if ((int)(value & 0x1f) > 9)
    {
        uint32_t shifted = value >> 9;
        if ((uint8_t)shifted & 1)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&tmp);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp);
        }
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateKeyboardEventObject

// @f4 0x14221fa80  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:507
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateMouseCursorEventObject {
extern uint64_t Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(uint64_t);
extern void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateMouseCursorEventObject(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateMouseCursorEventObject(int64_t argument1,uint64_t argument2,uint64_t cursor,uint32_t controllerIdx)
{
  uint64_t all;

  all = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateMouseCursorEventObject((uint64_t)(all), (uint64_t)(argument2), (uint64_t)(cursor), (uint64_t)(controllerIdx));
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateMouseCursorEventObject

// @f4 0x14221fe30  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:500
extern uint64_t Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(uint64_t);
extern void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateNetStatusEvent(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateNetStatusEvent(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint64_t all;

  all = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateNetStatusEvent((uint64_t)(all), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return argument2;
}

// @f4 0x14221ff60  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:453
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateProgressEventObject {
extern uint64_t Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(uint64_t);
extern void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateProgressEventObject(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateProgressEventObject(int64_t argument1,uint64_t argument2,uint64_t type)
{
  uint64_t all;

  all = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateProgressEventObject((uint64_t)(all), (uint64_t)(argument2), (uint64_t)(type));
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateProgressEventObject

// @f4 0x14221ffa0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1342
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateStatusEventObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object5* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x378];
    void* m378;
};

struct Object5
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    unsigned char m60;
    uint8_t pad61[0x7];
    unsigned char m68;
};

struct Object6
{
    uint8_t pad0[0x18];
    Object7* m18;
    Object8* m20;
};

struct Object7
{
    void* m0;
};

struct Object8
{
    void* m0;
};

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal();
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
void* Scaleform_GFx_AS3_Value_ctor_ASString(void*, void*, void*, void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void*, void*);
bool Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*, uint32_t, void*);
void Scaleform_GFx_ASString_operator_assign_char(void*, unsigned __int64);

struct Value
{
    uint32_t m0;
    uint8_t pad[0x1c];
};

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*);

void* Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateStatusEventObject(Object2* apArg1, Object* apArg2, Object6* evtId, void* type, void* target)
{
    Value v;
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Value_ctor_ASString(&v, type, evtId, type);
    Scaleform_GFx_AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, apArg1->m28->m80->m378, 1, &v);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(&apArg2->m0->m50, target);
    (&apArg2->m0->m5c)[0] |= 1;
    (&apArg2->m0->m5c)[0] &= 0xfd;
    Scaleform_GFx_ASString_operator_assign_char(&apArg2->m0->m60, (((unsigned __int64)evtId->m18->m0) & 0xfffffffffffffffc) + 0xc);
    Scaleform_GFx_ASString_operator_assign_char(&apArg2->m0->m68, (((unsigned __int64)evtId->m20->m0) & 0xfffffffffffffffc) + 0xc);
    uint32_t flags = (&v.m0)[0];
    if ((int)(flags & 0x1f) > 9)
    {
        if ((((uint8_t)(flags >> 9)) & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v);
            return apArg2;
        }
        Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateStatusEventObject

// @f4 0x1422200d0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_fl_events {
// src: PC_PDB_2019 0x1422200d0
// Scaleform ConstructorMov<AS3::Instances::fl_events::EventDispatcher::Listener>::DestructArray: destroys count
// listeners (releasing their handler values), last first.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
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

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseWeakRef();
    void ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* V1;
    void* V2;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
public:
    struct Listener
    {
        int Priority;
        bool UseWeakRef;
        Value mFunction;
    };
};
}
}
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<GFx::AS3::Instances::fl_events::EventDispatcher::Listener>::DestructArray(GFx::AS3::Instances::fl_events::EventDispatcher::Listener* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Listener();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_fl_events

// @f4 0x142220b70  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:719
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events {
extern void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DoDispatchEvent(uint64_t, uint64_t, uint64_t);

uint8_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(uint64_t self,int64_t evtObj,uint64_t dispObject)
{
  Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((uint64_t)(evtObj + 0x50), (uint64_t)(self));
  Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DoDispatchEvent((uint64_t)(self), (uint64_t)(evtObj), (uint64_t)(dispObject));
  return ~(*(uint8_t *)(evtObj + 0x5c) >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events

// @f4 0x142221690  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:790
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ExecuteBubblePhase {
struct Event {
    uint8_t unk00[0x58];
    uint32_t status;
};

struct Sub {
    uint8_t unk00[0x60];
    void* unk60;
};

struct Context {
    uint8_t unk00[0x08];
    uint64_t count;
    uint8_t unk10[0x108];
    Sub** items;
};

bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(Sub* item, Event* state, int zero);
bool Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped(Event* state);

bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ExecuteBubblePhase(void* unused, Event* evtObj, Context* evtFlowArray)
{
    evtObj->status = 3;
    uint64_t count = evtFlowArray->count;
    for (uint64_t i = 0; i < count; i++)
    {
        Sub* item = evtFlowArray->items[i];
        if (!Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(item, evtObj, 0))
        {
            void* flag = evtFlowArray->items[i]->unk60;
            if (flag != 0)
                *(uint16_t*)((uint8_t*)flag + 0x88) |= 0x20;
            return false;
        }
        if (Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped(evtObj))
            return false;
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ExecuteBubblePhase

// @f4 0x142221730  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:769
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ExecuteCapturePhase {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 (Scaleform::ArrayStaticBuff<T, SS, SID>)
template <class T, int SS, int SID> class ArrayStaticBuff
{
public:
    uint64_t GetSize() const { return Size; }
    T& operator[](uint64_t i) { return Data[i]; }

    MemoryHeap* pHeap;     // 000
    uint64_t Size;         // 008
    uint64_t Reserved;     // 010
    T Static[SS];          // 018
    T* Data;               // 118
};

namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::DisplayObject, reduced: the flags word at +0x88)
class DisplayObject
{
public:
    enum { Mask_ExecutionAborted = 0x20 };
    void SetExecutionAborted() { Flags |= Mask_ExecutionAborted; }

    char Unk00[0x88];
    uint16_t Flags;   // 88
};

namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::SPtr<T>)
template <class T> class SPtr
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace Instances {
namespace fl_display { class DisplayObject; }

namespace fl_events {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::Event)
class Event
{
public:
    enum { Phase_Capture = 1 };
    bool IsPropagationStopped() const;

    char Unk00[0x58];
    unsigned int Phase;   // 58
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher)
class EventDispatcher
{
protected:
    bool ExecuteCapturePhase(Event* evtObj, ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray);
    bool DispatchSingleEvent(Event* evtObj, bool capture);
};

}  // namespace fl_events

namespace fl_display {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_display::DisplayObject, reduced)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    char Unk00[0x60];
    GFx::DisplayObject* pDispObj;   // 60
};

}  // namespace fl_display

namespace fl_events {

// src: PC_PDB_2019 0x142221730
bool EventDispatcher::ExecuteCapturePhase(Event* evtObj, ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray)
{
    evtObj->Phase = Event::Phase_Capture;
    for (int64_t i = (int64_t)evtFlowArray.GetSize() - 1; i >= 0; --i)
    {
        if (!evtFlowArray[i]->DispatchSingleEvent(evtObj, true))
        {
            if (evtFlowArray[i]->pDispObj)
                evtFlowArray[i]->pDispObj->SetExecutionAborted();
            return false;
        }
        if (evtObj->IsPropagationStopped())
            return false;
    }
    return true;
}

}  // namespace fl_events
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ExecuteCapturePhase

// @f4 0x1422217d0  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:92
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_ForEachChild_GC {
// src: PC_PDB_2019 0x1422217d0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            // A dynamically typed AS3 value: a tag at the front, the payload
            // behind it.
            class Value
            {
            public:
                // True when the value holds a reference counted object that
                // the collector has to visit.
                bool IsCollectible() const
                {
                    return (int)(Flags & 0x1f) > 10 && ((unsigned char)(Flags >> 9) & 1) == 0;
                }

                unsigned int Flags;     // +0x00
                char         m_payload[0x1c];
            };

            void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class AppLifecycleEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;      // +0x48
                        const RefCountBaseGC<328>* m_pChild50;      // +0x50
                        char                       m_pad58[0x08];   // +0x58
                        Value                      Status;          // +0x60
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, op);

    if (m_pChild48)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (Status.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, Status, op);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_ForEachChild_GC

// @f4 0x142221840  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:330
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_events_Event_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(self + 0x48) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x48));
  }
  if (*(int64_t *)(self + 0x50) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x50));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_ForEachChild_GC

// @f4 0x142221890  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1195
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Class_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Class_ForEachChild_GC();
  if (*(int64_t *)(self + 0x50) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x50));
  }
  if (*(int64_t *)(self + 0x58) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x58));
  }
  return;
}

// @f4 0x1422218e0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:435
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC {
struct EventDispatcher
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* unk48;
};

void Scaleform_GFx_AS3_Object_ForEachChild_GC(EventDispatcher* context);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_ForEachChild_GC(void* list, void* a, void* b, void* c, EventDispatcher* context, bool flag);

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC(EventDispatcher* context, void* prcc, void* op)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(context);

    if (context->unk48 != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_ForEachChild_GC(context->unk48, prcc, op, context->unk40, context, true);
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_ForEachChild_GC((char*)context->unk48 + 8, prcc, op, context->unk40, context, false);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC

// @f4 0x142221950  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:165
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ForEachChild_GC {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned int N>
class RefCountBaseGC;

template <unsigned int N>
class RefCountCollector;

typedef void (*ForEachChildGCCallback)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class Object
{
public:
    virtual ~Object();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildGCCallback op) const;
};

namespace Instances {
namespace fl_events {

class FocusEvent : public Object
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildGCCallback op) const;
};

}
}
}
}
}

// src: PC_PDB_2019 0x142221950
void Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::ForEachChild_GC(Scaleform::GFx::AS3::RefCountCollector<328>* prcc, void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*, Scaleform::GFx::AS3::RefCountBaseGC<328> const**)) const
{
    Scaleform::GFx::AS3::Object::ForEachChild_GC(prcc, op);

    if (*(void**)((uint8_t*)this + 0x48) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x48));
    }

    if (*(void**)((uint8_t*)this + 0x50) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x50));
    }

    if (*(void**)((uint8_t*)this + 0x68) != 0) {
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)((uint8_t*)this + 0x68));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ForEachChild_GC

// @f4 0x1422219b0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:391
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_ForEachChild_GC {
namespace Scaleform { namespace GFx {
class ASString { public: void *pNode; };
namespace AS3 {
template<int> class RefCountCollector;
template<int> class RefCountBaseGC;
typedef RefCountCollector<328> Collector;
typedef void (*ChildOp)(Collector *, const RefCountBaseGC<328> **);
class VM {
public:
    void *pVTable;
    bool Initialized, InDestructor;
};
class Value {
public:
    unsigned long Flags;
    void *Bonus;
    unsigned __int64 value[2];
    bool IsValidWeakRef() const;
};
void ForEachChild_GC_Internal(Collector *, const Value &, ChildOp);
inline void ForEachChild_GC(Collector *prcc, const Value &value, ChildOp op) {
    enum { KindMask = 31 };
    unsigned long flags = value.Flags;
    if (static_cast<int>(flags & KindMask) > 10 && !(static_cast<unsigned char>(flags >> 9) & 1))
        ForEachChild_GC_Internal(prcc, value, op);
}
namespace Instances { namespace fl_events {
class EventDispatcher {
public:
    struct Listener { unsigned Priority; Value mFunction; };
    struct ListenerArray {
        Listener *Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };
    class ListenersHash {
    public:
        struct Entry { __int64 NextInChain; ASString Key; ListenerArray *Value; };
        struct Table { unsigned __int64 EntryCount, SizeMask; Entry Entries[1]; };
        Table *pTable;
        struct ConstIterator {
            const ListenersHash *pHash;
            __int64 Index;
            ConstIterator(const ListenersHash *hash, __int64 index) : pHash(hash), Index(index) {}
            bool IsEnd() const { return !pHash || !pHash->pTable || Index > (__int64)pHash->pTable->SizeMask; }
            const Entry &operator*() const { return pHash->pTable->Entries[Index]; }
            void operator++() {
                const Table *table = pHash->pTable;
                if (Index <= (__int64)table->SizeMask) { ++Index; while ((unsigned __int64)Index <= table->SizeMask && table->Entries[Index].NextInChain == -2) ++Index; }
            }
        };
        struct Iterator : ConstIterator { Iterator(const ConstIterator &it) : ConstIterator(it) {} };
        ConstIterator Begin() const {
            if (!pTable) return ConstIterator(0,0);
            unsigned __int64 i=0;
            while (i <= pTable->SizeMask && pTable->Entries[i].NextInChain == -2) ++i;
            return ConstIterator(this,i);
        }
        void ForEachChild_GC(Collector *, ChildOp, const VM &, const EventDispatcher &, bool) const;
    };
protected:
    void OnRemoveEventListener(const ASString &, bool, unsigned __int64);
};
extern void Scaleform_ArrayBase_RemoveAt_fl_events(EventDispatcher::ListenerArray *, unsigned __int64);

// src: PC_PDB_2019 0x1422219b0
void EventDispatcher::ListenersHash::ForEachChild_GC(Collector *prcc, ChildOp op, const VM &vm, const EventDispatcher &ed, bool useCapture) const {
    for (Iterator it = Begin(); !it.IsEnd(); ++it) {
        ListenerArray *listeners = (*it).Value;
        if (!listeners) continue;
        if (vm.InDestructor) {
            for (unsigned __int64 i = 0, size = listeners->Size; i < size; ++i) {
                const Value &v = listeners->Data[i].mFunction;
                if (v.IsValidWeakRef()) AS3::ForEachChild_GC(prcc,v,op);
            }
        } else {
            for (unsigned __int64 i = 0, size = listeners->Size; i < size;) {
                const Value &v = listeners->Data[i].mFunction;
                if (v.IsValidWeakRef()) {
                    AS3::ForEachChild_GC(prcc,v,op);
                    ++i;
                } else {
                    Scaleform_ArrayBase_RemoveAt_fl_events(listeners,i);
                    const_cast<EventDispatcher &>(ed).OnRemoveEventListener((*it).Key,useCapture,--size);
                }
            }
        }
    }
}
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_ForEachChild_GC

// @f4 0x142221c00  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:352
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ForEachChild_GC {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
template <int Stat> class RefCountCollector;
typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);
class Object : public RefCountBaseGC<328> {
public:
    virtual ~Object();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = (reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
template <class T>
inline void ForEachChild_GC(RefCountCollector<328>* prcc, const SPtr<T>& v, GcOp op) {
    if (v.GetPtr())
        (*op)(prcc, const_cast<const RefCountBaseGC<328>**>(reinterpret_cast<RefCountBaseGC<328>* const*>(&v.pObject)));
}
class InteractiveObjectAS : public Object {};
namespace Instances { namespace fl_events {
class MouseEvent : public Object {
protected:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
public:
    uint8_t m_eventData[0x48 - sizeof(Object)];
    SPtr<InteractiveObjectAS> RelatedObj;   // 48
    SPtr<InteractiveObjectAS> Target;       // 50
    uint64_t unk58;
    uint64_t unk60;
    SPtr<InteractiveObjectAS> CurrentTarget;   // 68
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142221c00
void Instances::fl_events::MouseEvent::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const {
    Object::ForEachChild_GC(prcc, op);
    AS3::ForEachChild_GC(prcc, RelatedObj, op);
    AS3::ForEachChild_GC(prcc, Target, op);
    AS3::ForEachChild_GC(prcc, CurrentTarget, op);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ForEachChild_GC

// @f4 0x142221c60  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:103
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_ForEachChild_GC {
// src: PC_PDB_2019 0x142221c60

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            // A dynamically typed AS3 value: a tag at the front, the payload
            // behind it.
            class Value
            {
            public:
                // True when the value holds a reference counted object that
                // the collector has to visit.
                bool IsCollectible() const
                {
                    return (int)(Flags & 0x1f) > 10 && ((unsigned char)(Flags >> 9) & 1) == 0;
                }

                unsigned int Flags;     // +0x00
                char         m_payload[0x1c];
            };

            void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class StageOrientationEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;          // +0x48
                        const RefCountBaseGC<328>* m_pChild50;          // +0x50
                        char                       m_pad58[0x08];       // +0x58
                        Value                      BeforeOrientation;   // +0x60
                        Value                      AfterOrientation;    // +0x80
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, op);

    if (m_pChild48)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (BeforeOrientation.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, BeforeOrientation, op);

    if (AfterOrientation.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, AfterOrientation, op);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_ForEachChild_GC

// @f4 0x142221d00  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:400
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ForEachChild_GC {
// src: PC_PDB_2019 0x142221d00

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x40];     // +0x08
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild48;   // +0x48
                        const RefCountBaseGC<328>* m_pChild50;   // +0x50
                        char                       m_pad58[0x10]; // +0x58
                        const RefCountBaseGC<328>* m_pChild68;   // +0x68
                    };
                }
            }
        }
    }
}

// Hands the object references this event owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, op);

    if (m_pChild48)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild48);

    if (m_pChild50)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild50);

    if (m_pChild68)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild68);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ForEachChild_GC

// @f4 0x142221d60  Scaleform/kernel/sf_hash.h:1215
namespace ns_Scaleform_HashsetNodeEntry_Free_ArrayLH {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t refCount;
    void ReleaseNode();
};

}}

struct Object
{
    int64_t NextInChain;
    Scaleform::GFx::ASStringNode* Value;
    uint8_t unknown010[0x8];
};

void Scaleform_HashsetNodeEntry_Free_ArrayLH(Object* object)
{
    Scaleform::GFx::ASStringNode* node = object->Value;
    if (--node->refCount == 0)
        node->ReleaseNode();
    object->NextInChain = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_ArrayLH

// @f4 0x142221d90  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_fl_events {
struct ASStringNode {
    void* pData;
    void* pManager;
    void* pLower;
    unsigned long RefCount;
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

long long Scaleform_HashSetBase_findIndexCore_fl_events(HashOwner* self, const ASString* key, unsigned long long hashValue);

// src: PC_PDB_2019 0x142221d90
const unsigned long* Scaleform_Hash_Get_ArrayLH(const HashOwner* self, const ASString* key)
{
    HashData* hash = self->mHash;
    if (hash) {
        unsigned long long hashValue = key->pObject->m_hash & hash->m_header.m_mask;
        long long index = Scaleform_HashSetBase_findIndexCore_fl_events((HashOwner*)self, key, hashValue);
        if (index >= 0) {
            HashNode* node = hash->m_nodes + index;
            if (node)
                return &node->m_value;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_fl_events

// @f4 0x142221e20  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:112
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_GetEventClass {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x370];
    void* m370; // +0x370
};


void* Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_GetEventClass(Object* apArg1)
{
    return apArg1->m28->m80->m370;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_GetEventClass

// @f4 0x142221e40  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:338
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_GetEventClass {
struct Event;
struct Object2;
struct Object3;

struct Event
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x308];
    void* m308; // +0x308
};


void* Scaleform_GFx_AS3_Instances_fl_events_Event_GetEventClass(Event* apArg1)
{
    return apArg1->m28->m80->m308;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_GetEventClass

// @f4 0x142221e60  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:170
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_GetEventClass {
struct FocusEvent;
struct Object2;
struct Object3;

struct FocusEvent
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x338];
    void* m338; // +0x338
};


void* Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_GetEventClass(FocusEvent* apArg1)
{
    return apArg1->m28->m80->m338;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_GetEventClass

// @f4 0x142221e80  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:332
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_GetEventClass {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_GetEventClass();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_GetEventClass() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_GetEventClass

// @f4 0x142221e90  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_GetEventClass {
struct NetStatusEventDispatcher;
struct LocalObject;

extern char str_flash_events_IOErrorEvent[];

struct Object2 {
    const char* data;
    uint64_t length;
};

struct IOErrorEvent {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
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

struct Target {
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
    void* unk1a0;
};
void Scaleform_GFx_AS3_VM_GetClass(NetStatusEventDispatcher*,LocalObject*,void*);

void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_GetEventClass(IOErrorEvent* object)
{
    Object2 name;
    name.data = str_flash_events_IOErrorEvent;
    name.length = 0x19;

    Inner* inner = (Inner*)object->unk28;
    Target* target = (Target*)inner->unk80;
    Scaleform_GFx_AS3_VM_GetClass((NetStatusEventDispatcher*)target, (LocalObject*)&name, target->unk1a0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_GetEventClass

// @f4 0x142221ed0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:251
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_GetEventClass {
struct KeyboardEvent;
struct Object2;
struct Object3;

struct KeyboardEvent
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x320];
    void* m320; // +0x320
};


void* Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_GetEventClass(KeyboardEvent* apArg1)
{
    return apArg1->m28->m80->m320;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_GetEventClass

// @f4 0x142221ef0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:416
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_GetEventClass {
struct MouseEvent;
struct Object2;
struct Object3;

struct MouseEvent
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x310];
    void* m310; // +0x310
};


void* Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_GetEventClass(MouseEvent* apArg1)
{
    return apArg1->m28->m80->m310;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_GetEventClass

// @f4 0x142221f10  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:133
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_GetEventClass {
struct LocalObject {
    const char* data;
    uint64_t length;
};

struct Traits {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    void* unk80;
};

struct NetStatusEvent {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* target;
};

struct NetStatusEventDispatcher {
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
    void* unk1a0;
};

void Scaleform_GFx_AS3_VM_GetClass(NetStatusEventDispatcher* dispatcher, LocalObject* type, void* target);

void Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_GetEventClass(NetStatusEvent* owner)
{
    LocalObject type;
    type.data = "flash.events.NetStatusEvent";
    type.length = 0x1b;

    Traits* target = owner->target;
    NetStatusEventDispatcher* dispatcher = (NetStatusEventDispatcher*)target->unk80;
    Scaleform_GFx_AS3_VM_GetClass(dispatcher, &type, dispatcher->unk1a0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_GetEventClass

// @f4 0x142221f50  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:204
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_GetEventClass {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_GetEventClass();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_GetEventClass() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_GetEventClass

// @f4 0x142221f60  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:120
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_GetEventClass {
struct ProgressEvent;
struct Object2;
struct Object3;

struct ProgressEvent
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x360];
    void* m360; // +0x360
};


void* Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_GetEventClass(ProgressEvent* apArg1)
{
    return apArg1->m28->m80->m360;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_GetEventClass

// @f4 0x142221f80  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:132
struct Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_GetEventClass_struct368
{
    uint8_t unknown000[0x368];
    uint64_t field368;
};

struct Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_GetEventClass_struct80
{
    uint8_t unknown000[0x80];
    Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_GetEventClass_struct368* field80;
};

struct Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_GetEventClass_struct28
{
    uint8_t unknown000[0x28];
    Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_GetEventClass_struct80* field28;
};

uint64_t Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_GetEventClass(Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_GetEventClass_struct28* object)
{
    return object->field28->field80->field368;
}

// @f4 0x142221fa0  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_GetEventClass {
struct StatusEvent;
struct Traits;
struct Object3;

struct StatusEvent
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x348];
    void* m348; // +0x348
};


void* Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_GetEventClass(StatusEvent* apArg1)
{
    return apArg1->m28->m80->m348;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_GetEventClass

// @f4 0x142221fc0  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:101
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_GetEventClass {
struct TextEvent;
struct Object2;
struct Object3;

struct TextEvent
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x348];
    void* m348; // +0x348
};


void* Scaleform_GFx_AS3_Instances_fl_events_TextEvent_GetEventClass(TextEvent* apArg1)
{
    return apArg1->m28->m80->m348;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_GetEventClass

// @f4 0x142221fe0  Scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.cpp:82
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_GetEventClass {
struct TimerEvent;
struct Traits;
struct Object3;

struct TimerEvent
{
    uint8_t pad0[0x28];
    Traits* pTraits; // +0x28
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x358];
    void* m358; // +0x358
};


void* Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_GetEventClass(TimerEvent* apArg1)
{
    return apArg1->pTraits->m80->m358;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_GetEventClass

// @f4 0x142222000  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:481
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_GetEventClass {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_GetEventClass();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_GetEventClass() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_GetEventClass

// @f4 0x142222010  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:269
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_GetEventClass {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_GetEventClass();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_GetEventClass() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_GetEventClass

// @f4 0x142222020  Scaleform/gfx/as3/obj/events/as3_obj_events_event.h:94
const char* Scaleform_GFx_AS3_Instances_fl_events_Event_GetEventName()
{
    return "Event";
}

// @f4 0x142222030  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:129
const char* Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_GetEventName()
{
    return "NetStatusEvent";
}

// @f4 0x142222040  Scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.h:89
const char* Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_GetEventName()
{
    return "TimerEvent";
}

// @f4 0x142222050  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_fl_events {
namespace Scaleform {

struct ArrayDefaultPolicy;

namespace GFx {

struct ASStringHashFunctor;

// An AS3 string: a handle to a reference-counted buffer that also caches the string's hash.
class ASString
{
public:
    struct Data
    {
        uint8_t       Header[0x1c];     // 0x00 the reference count, the length and the text
        unsigned long Hash;             // 0x1c
    };

    Data* pData;                        // 0x00
};

namespace AS3 {
namespace Instances {
namespace fl_events {

class EventDispatcher
{
public:
    struct Listener;
};

} // namespace fl_events
} // namespace Instances
} // namespace AS3

} // namespace GFx

// The array the listeners are kept in; only its type is needed here.
template <class T, int H, class Policy>
class ArrayLH;

// One entry of a hash table: the key, the value and the functor that hashes the key.
template <class K, class V, class H>
class HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    K Key;                              // 0x00
    V Value;
};

template <class K, class V, class H>
unsigned __int64 HashNode<K, V, H>::GetHash() const
{
    return Key.pData->Hash;
}

template class HashNode<GFx::ASString,
                        ArrayLH<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2, ArrayDefaultPolicy>*,
                        GFx::ASStringHashFunctor>;

} // namespace Scaleform

// src: PC_PDB_2019 0x142222050
}   // namespace ns_Scaleform_HashNode_GetHash_fl_events

// @f4 0x142222060  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_fl_events {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int Scaleform_HashNode_NodeRef_GetHash_ArrayLH(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_fl_events

// @f4 0x142222070  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_AccelerometerEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_AccelerometerEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_AccelerometerEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_AccelerometerEvent

// @f4 0x142222080  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_AppLifecycleEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_AppLifecycleEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_AppLifecycleEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_AppLifecycleEvent

// @f4 0x142222090  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_AsyncErrorEvent {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class Event;
}
}
}
}
}

namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    T* GetPtr() const;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142222090
Scaleform::GFx::AS3::Instances::fl_events::Event*
Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::Event>::GetPtr() const
{
    return pV;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_AsyncErrorEvent

// @f4 0x1422220a0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_ErrorEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_ErrorEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_ErrorEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_ErrorEvent

// @f4 0x1422220b0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_events_Event_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_events_Event_GetPtr();
};

void* Obj::Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_events_Event_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_events_Event_GetPtr

// @f4 0x1422220c0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_EventDispatcher {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_EventDispatcher();
};

void* Obj::Scaleform_Pickable_GetPtr_EventDispatcher()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_EventDispatcher

// @f4 0x1422220d0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_FocusEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_FocusEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_FocusEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_FocusEvent

// @f4 0x1422220e0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_GeolocationEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_GeolocationEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_GeolocationEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_GeolocationEvent

// @f4 0x1422220f0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_GestureEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_GestureEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_GestureEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_GestureEvent

// @f4 0x142222100  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_GetPtr {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class IMEEvent;

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx

template <typename T>
class Pickable
{
public:
    T* GetPtr() const;

private:
    T* pV;
};

} // namespace Scaleform

Scaleform::GFx::AS3::Instances::fl_events::IMEEvent*
Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent>::GetPtr() const // src: PC_PDB_2019 0x142222100
{
    return pV;
}
}   // namespace ns_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_GetPtr

// @f4 0x142222110  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_IOErrorEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_IOErrorEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_IOErrorEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_IOErrorEvent

// @f4 0x142222120  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_KeyboardEvent {
// src: PC_PDB_2019 0x142222120

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class Event;

class KeyboardEvent
{
public:
    Event* pEvent;
    int EvtId;
    int KeyLocation;
};

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace Scaleform {

template <typename T>
class Pickable
{
public:
    T* pV;

    T* GetPtr() const;
};

template <typename T>
T* Pickable<T>::GetPtr() const
{
    return pV;
}

} // namespace Scaleform

template class Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>;
}   // namespace ns_Scaleform_Pickable_GetPtr_KeyboardEvent

// @f4 0x142222130  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_MouseEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_MouseEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_MouseEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_MouseEvent

// @f4 0x142222140  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_NetStatusEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_NetStatusEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_NetStatusEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_NetStatusEvent

// @f4 0x142222150  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_PressAndTapGestureEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_PressAndTapGestureEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_PressAndTapGestureEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_PressAndTapGestureEvent

// @f4 0x142222160  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_ProgressEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_ProgressEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_ProgressEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_ProgressEvent

// @f4 0x142222170  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_StageOrientationEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_StageOrientationEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_StageOrientationEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_StageOrientationEvent

// @f4 0x142222180  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_StatusEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_StatusEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_StatusEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_StatusEvent

// @f4 0x142222190  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_TextEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_TextEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_TextEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_TextEvent

// @f4 0x1422221a0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_TimerEvent {
struct Obj
{
    void* f;
    void* Scaleform_Pickable_GetPtr_TimerEvent();
};

void* Obj::Scaleform_Pickable_GetPtr_TimerEvent()
{
    return f;
}
}   // namespace ns_Scaleform_Pickable_GetPtr_TimerEvent

// @f4 0x1422221b0  Scaleform/kernel/SF_RefCount.h:339
namespace ns_Scaleform_Pickable_GetPtr_TouchEvent {
// src: PC_PDB_2019 0x1422221b0

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {

class AccelerometerEvent {
};

} // namespace fl_events
} // namespace Instances

template <class T>
class SPtr {
    T* pObject;

public:
    T* GetPtr() const;
};

template <class T>
T* SPtr<T>::GetPtr() const { return pObject; }

template class SPtr<Instances::fl_events::AccelerometerEvent>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_Pickable_GetPtr_TouchEvent

// @f4 0x1422221c0  Scaleform/kernel/SF_RefCount.h:339
__int64 Scaleform_Pickable_GetPtr_TransformGestureEvent(const __int64* value)
{
    return *value;
}

// @f4 0x1422221d0  Scaleform/gfx/as3/abc/as3_abc_type.h:294
namespace ns_Scaleform_GFx_AS3_SPtr_GetPtr_AccelerometerEvent {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_events {
class GeolocationEvent;
}
} // namespace Instances

template <class T>
class SPtr {
    T* pObject;
public:
    T* GetPtr() const;
};

// src: PC_PDB_2019 0x1422221d0
template <class T>
T* SPtr<T>::GetPtr() const {
    return pObject;
}

template class SPtr<Instances::fl_events::GeolocationEvent>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_SPtr_GetPtr_AccelerometerEvent

// @f4 0x1422221e0  Scaleform/gfx/as3/abc/as3_abc_type.h:294
namespace ns_Scaleform_GFx_AS3_SPtr_GetPtr_fl_gfx {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_gfx {
class GamePadAnalogEvent;
}
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
    T* GetPtr() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// Returns the referenced object pointer held by the smart pointer.
// src: PC_PDB_2019 0x1422221e0
Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent*
Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent>::GetPtr() const
{
    return pObject;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_GetPtr_fl_gfx

// @f4 0x1422221f0  Scaleform/gfx/as3/abc/as3_abc_type.h:294
namespace ns_Scaleform_GFx_AS3_SPtr_GetPtr_GeolocationEvent {
// src: PC_PDB_2019 0x1422221f0

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_events {

class Event {
};

class KeyboardEvent : public Event {
public:
    int EvtId;
    int KeyLocation;
};

} // namespace fl_events
} // namespace Instances

// A ref-counted smart pointer: the managed object pointer sits at offset 0.
template <class T>
class SPtr {
    T* pObject;

public:
    T* GetPtr() const;
};

template <class T>
T* SPtr<T>::GetPtr() const {
    return pObject;
}

// Instantiate the specialization so the accessor is emitted into this unit.
template class SPtr<Instances::fl_events::KeyboardEvent>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_SPtr_GetPtr_GeolocationEvent

// @f4 0x142222200  Scaleform/gfx/as3/abc/as3_abc_type.h:294
namespace ns_Scaleform_GFx_AS3_SPtr_GetPtr_fl_display {
// src: PC_PDB_2019 0x142222200

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class InteractiveObject;

} // namespace fl_display
} // namespace Instances

// Smart pointer holding a single object pointer at offset zero.
template <class T>
class SPtr
{
public:
    T* GetPtr() const;

private:
    T* pObject;
};

template <class T>
T* SPtr<T>::GetPtr() const
{
    return pObject;
}

// Instantiate the specialization used by the display-object code.
template class SPtr<Instances::fl_display::InteractiveObject>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_SPtr_GetPtr_fl_display

// @f4 0x142222210  Scaleform/gfx/as3/abc/as3_abc_type.h:294
__int64 Scaleform_GFx_AS3_SPtr_GetPtr_KeyboardEvent(const __int64* value)
{
    return *value;
}

// @f4 0x142222220  Scaleform/gfx/as3/abc/as3_abc_type.h:294
__int64 Scaleform_GFx_AS3_SPtr_GetPtr_MouseEvent(const __int64* value)
{
    return *value;
}

// @f4 0x142222230  Scaleform/gfx/as3/abc/as3_abc_type.h:294
__int64 Scaleform_GFx_AS3_SPtr_GetPtr_StatusEvent(const __int64* value)
{
    return *value;
}

// @f4 0x142222240  Scaleform/gfx/as3/abc/as3_abc_type.h:292
namespace ns_Scaleform_GFx_AS3_SPtr_GetRawPtr {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display {
class InteractiveObject;
}
}

// A smart pointer to one AS3 display object. The object pointer is the only
// field, so its address is the address of the wrapper itself.
template <class T>
class SPtr {
    T* pObject;
public:
    // src: PC_PDB_2019 0x142222240
    T** GetRawPtr() const { return (T**)&pObject; }
};

}
}
}

template class Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>;
}   // namespace ns_Scaleform_GFx_AS3_SPtr_GetRawPtr

// @f4 0x142222250  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_AS3 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_AS3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_AS3()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_AS3

// @f4 0x142222260  Scaleform/kernel/sf_arraystaticbuff.h:154
namespace ns_Scaleform_ArrayStaticBuff_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayStaticBuff_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayStaticBuff_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayStaticBuff_GetSize

// @f4 0x142222270  Scaleform/gfx/as3/as3_marshalling.h:2170
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_events {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_events(Object* apArg1)
{
    return apArg1->m0->m10;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_events

// @f4 0x142222280  Scaleform/gfx/as3/as3_marshalling.h:2170
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_display {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_display(Object* apArg1)
{
    return apArg1->m0->m10;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetStringManager_fl_display

// @f4 0x142222290  Scaleform/gfx/as3/obj/events/as3_obj_events_event.h:79
extern unsigned char Scaleform_GFx_AS3_fl_events_EventTI[];

void* Scaleform_GFx_AS3_Instances_fl_events_Event_GetTypeInfo()
{
    return Scaleform_GFx_AS3_fl_events_EventTI;
}

// @f4 0x1422222a0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h:86
extern unsigned char Scaleform_GFx_AS3_fl_display_InteractiveObjectTI[];

void* Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_GetTypeInfo()
{
    return Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
}

// @f4 0x1422222b0  Scaleform/gfx/as3/as3_marshalling.h:2165
__int64 Scaleform_GFx_AS3_UnboxArgV0_GetVM_fl_events(const __int64* value)
{
    return *value;
}

// @f4 0x1422222c0  Scaleform/gfx/as3/as3_marshalling.h:2165
__int64 Scaleform_GFx_AS3_UnboxArgV0_GetVM_fl_display(const __int64* value)
{
    return *value;
}

// @f4 0x1422222d0  Scaleform/gfx/as3/as3_traits.h:935
namespace ns_Scaleform_GFx_AS3_Object_GetVMSafe {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

struct SPtrTraits
{
    uint8_t unknown000[0x80];
    VM* vm;
};

class Object
{
public:
    uint8_t unknown000[0x28];
    SPtrTraits* pTraits;

    VM& GetVMSafe() const;
};

}
}
}

Scaleform::GFx::AS3::VM& Scaleform::GFx::AS3::Object::GetVMSafe() const
{
    return *((SPtrTraits*)((uintptr_t)pTraits & ~(uintptr_t)1))->vm;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetVMSafe

// @f4 0x1422222e0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:378
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasButtonHandlers {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class EventDispatcherImpl
{
public:
    unsigned char m_unused_0000[0x12];      // +0x00
    unsigned char m_buttonHandlerCount;     // +0x12
    unsigned char m_buttonHandlerState;     // +0x13
};

class EventDispatcher
{
public:
    bool HasButtonHandlers() const;

    unsigned char m_base_0000[0x48];        // +0x00
    EventDispatcherImpl* pImpl;             // +0x48
};

// src: PC_PDB_2019 0x1422222e0
bool EventDispatcher::HasButtonHandlers() const
{
    if (pImpl)
        return pImpl->m_buttonHandlerCount > 0 || pImpl->m_buttonHandlerState > 0;
    return false;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasButtonHandlers

// @f4 0x142222300  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:981
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler {
namespace Scaleform {
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
public:
    size_t GetSize() const { return Size; }
};
template<class T> class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

template<class K, class V, class H> struct HashNode {
    struct NodeHashF {
        size_t operator()(const HashNode& node) const { return H()(node.First); }
    };
    struct NodeAltHashF {
        size_t operator()(const K& key) const { return H()(key); }
    };
    K First;
    V Second;
    bool operator==(const K& key) const { return First == key; }
};
template<class N, class H> class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    N Value;
    size_t GetCachedHash(size_t mask) const { return H()(Value) & mask; }
};
template<class N, class H> class HashsetCachedNodeEntry;
template<class T, class HashF, class AltHashF, class Alloc, class Entry> class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;
    template<class K> ptrdiff_t findIndexCore(const K& key, size_t hash) const {
        ptrdiff_t index = hash;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain == -2 || entry->GetCachedHash(pTable->SizeMask) != hash)
            return -1;
        for (;;) {
            if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == key)
                return index;
            index = entry->NextInChain;
            if (index == -1)
                return -1;
            entry = &pTable->Entries[index];
        }
    }
    template<class K> ptrdiff_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hash = AltHashF()(key);
        return findIndexCore(key, hash & pTable->SizeMask);
    }
public:
    template<class K> T* GetAlt(const K& key) {
        ptrdiff_t index = findIndexAlt(key);
        if (index >= 0)
            return &pTable->Entries[index].Value;
        return 0;
    }
};
template<class T, class H, class A, class Alloc, class Entry> class HashSet : public HashSetBase<T, H, A, Alloc, Entry> {};
template<class K, class V, class H, class Alloc, class Node = HashNode<K,V,H>,
         class Entry = HashsetCachedNodeEntry<Node, typename Node::NodeHashF>,
         class Set = HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Alloc, Entry> >
class Hash {
    Set Nodes;
public:
    V* Get(const K& key) {
        Node* node = Nodes.GetAlt(key);
        return node ? &node->Second : 0;
    }
};

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount, HashFlags, Size;
};
class ASConstString {
    ASStringNode* pNode;
public:
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
};
class ASString : public ASConstString {};
struct ASStringHashFunctor {
    size_t operator()(const ASString& string) const { return string.GetHashFlags(); }
};
namespace AS3 {
class VM;
class Traits;
class WeakProxy;
class GASRefCountBase;
struct ThunkInfo;
class Value {
    unsigned Flags;
    WeakProxy* pWeakProxy;
    union { GASRefCountBase* object; const ThunkInfo* thunk; unsigned index; } first;
    union { GASRefCountBase* receiver; const Traits* traits; } second;
};
template<class T> class SPtr { T* pObject; };
template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
protected:
    virtual void Finalize_GC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    struct DynAttrsKey {
        struct HashFunctor;
        unsigned Attributes;
        ASString Name;
    };
    struct UserDataHolder;
    SPtr<Traits> pTraits;
    Hash<DynAttrsKey, Value, DynAttrsKey::HashFunctor, AllocatorLH<DynAttrsKey, 2> > DynAttrs;
    UserDataHolder* pUserData;
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    struct Listener;
    typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenerArray;
    typedef HashNode<ASString, ListenerArray*, ASStringHashFunctor> ListenerNode;
    struct ListenersHash : Hash<ASString, ListenerArray*, ASStringHashFunctor,
                                AllocatorLH<ASString, 324>, ListenerNode,
                                HashsetNodeEntry<ListenerNode, ListenerNode::NodeHashF> > {};
    struct EventDispatcherImpl {
        ListenersHash CaptureListeners, BubbleListeners;
    };
    VM& Vm;
    AutoPtr<EventDispatcherImpl> pImpl;
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
};

// src: PC_PDB_2019 0x142222300
bool EventDispatcher::HasEventHandler(const ASString& type, bool useCapture) const
{
    if (pImpl.pObject) {
        ListenersHash& listeners = useCapture ? pImpl.pObject->CaptureListeners : pImpl.pObject->BubbleListeners;
        ListenerArray** found = listeners.Get(type);
        if (found && *found && (*found)->GetSize() > 0)
            return true;
    }
    return false;
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler

// @f4 0x1422231e0  Scaleform/gfx/as3/obj/events/as3_obj_events_event.h:98
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

class Event
{
public:
    bool IsPropagationStopped() const;

    uint8_t unknown000[0x5c];
    uint8_t flags;
};

}}}}}

bool Scaleform::GFx::AS3::Instances::fl_events::Event::IsPropagationStopped() const
{
    return (flags & 8) != 0 || (flags & 0x10) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped

// @f4 0x142223200  Scaleform/kernel/sf_keycodes.h:204
namespace ns_Scaleform_KeyModifiers_IsSpecialKeyPressed {
// src: PC_PDB_2019 0x142223200

namespace Scaleform
{

class KeyModifiers
{
public:
    bool IsSpecialKeyPressed() const;

private:
    unsigned char States;   // 0x00
};

bool KeyModifiers::IsSpecialKeyPressed() const
{
    return (States & 7) != 0;
}

}   // namespace Scaleform
}   // namespace ns_Scaleform_KeyModifiers_IsSpecialKeyPressed

// @f4 0x142223210  Scaleform/gfx/as3/as3_traits.h:417
namespace ns_Scaleform_GFx_AS3_Traits_IsUserDefined {
// src: PC_PDB_2019 0x142223210
//
// Reports whether the class traits were user defined.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class Traits {
            public:
                unsigned char pad_0000[0x70];
                unsigned __int64 Flags;   // +0x70

                bool IsUserDefined() const;
            };
        }
    }
}

bool Scaleform::GFx::AS3::Traits::IsUserDefined() const
{
    return ((Flags >> 4) & 1) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_IsUserDefined

// @f4 0x142223220  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.h:191
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_vftable[];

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

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class AccelerometerEvent : public Event
{
public:
    __forceinline explicit AccelerometerEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_vftable;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class AccelerometerEvent : public Event
{
public:
    static Pickable<Instances::fl_events::AccelerometerEvent> MakeInstance(AccelerometerEvent& t);
};

// src: PC_PDB_2019 0x142223220
Pickable<Instances::fl_events::AccelerometerEvent> AccelerometerEvent::MakeInstance(AccelerometerEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::AccelerometerEvent>(
        storage ? new (storage) Instances::fl_events::AccelerometerEvent(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_MakeInstance

// @f4 0x1422232d0  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.h:146
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_MakeInstance

// @f4 0x142223320  Scaleform/gfx/as3/obj/events/as3_obj_events_asyncerrorevent.h:131
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_MakeInstance

// @f4 0x1422233a0  Scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.h:147
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_MakeInstance {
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

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_vftable;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_MakeInstance

// @f4 0x142223410  Scaleform/gfx/as3/obj/events/as3_obj_events_event.h:247
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];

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

namespace Instances { namespace fl_events { class Event; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object
{
public:
    static Pickable<Instances::fl_events::Event> MakeInstance(Event& t);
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
    __declspec(nothrow) Object(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_events
{
class Event : public fl::Object
{
public:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits) : Object(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        field40 = &mgr->Builtin;
        field48 = 0;
        field50 = 0;
        ((unsigned char*)this)[0x5c] &= 0xc0;
        (&field58)[0] = 2;
    }

private:
    ASStringNodeHolder field40;
    __int64 field48;
    __int64 field50;
    int field58;
    unsigned char field5c;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142223410
Pickable<Instances::fl_events::Event> Event::MakeInstance(Event& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::Event>(
        storage ? new (storage) Instances::fl_events::Event(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_MakeInstance

// @f4 0x1422234b0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h:320
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_MakeInstance {
typedef uint64_t code_t(...);


extern uint64_t PTR_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable;
uint64_t Scaleform_GFx_AS3_Traits_Alloc(int64_t a1);
uint64_t * Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint64_t *a1, uint64_t);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_MakeInstance(uint64_t * __restrict a1,int64_t t)
{
  uint64_t *pu1;

  pu1 = (uint64_t *)Scaleform_GFx_AS3_Traits_Alloc(t);
  if (pu1 != (uint64_t *)0x0) {
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(pu1,t);
    *a1 = (uint64_t)(pu1);
    *pu1 = (uint64_t)(&PTR_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable);
    *(8 + pu1) = *(uint64_t *)(t + 0x80);
    pu1[9] = 0;
    *(uint8_t *)(pu1 + 10) = 1;
    return a1;
  }
  *a1 = 0;
  return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_MakeInstance

// @f4 0x142223540  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.h:216
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_MakeInstance {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(void* object, void* source);

struct ResultHolder
{
    void* unknown000;
};

ResultHolder* Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_MakeInstance(ResultHolder* output, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
    {
        output->unknown000 = Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(found, t);
        return output;
    }
    output->unknown000 = 0;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_MakeInstance

// @f4 0x142223590  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.h:249
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_vftable[];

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

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class GeolocationEvent : public Event
{
public:
    __forceinline explicit GeolocationEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_vftable;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class GeolocationEvent : public Event
{
public:
    static Pickable<Instances::fl_events::GeolocationEvent> MakeInstance(GeolocationEvent& t);
};

// src: PC_PDB_2019 0x142223590
Pickable<Instances::fl_events::GeolocationEvent> GeolocationEvent::MakeInstance(GeolocationEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::GeolocationEvent>(
        storage ? new (storage) Instances::fl_events::GeolocationEvent(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_MakeInstance

// @f4 0x142223640  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.h:290
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_MakeInstance

// @f4 0x142223690  Scaleform/gfx/as3/obj/events/as3_obj_events_imeevent.h:131
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_MakeInstance {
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

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_vftable;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_MakeInstance

// @f4 0x142223700  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.h:149
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_vftable[];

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

struct ASStringNodeHolder
{
    ASStringNode* pNode;

    ASStringNodeHolder& operator=(const ASStringNodeHolder& other)
    {
        pNode = other.pNode;
        ++pNode->RefCount;
        return *this;
    }
};

struct ASString : ASStringNodeHolder
{
    using ASStringNodeHolder::operator=;
};

struct StringManager
{
    ASStringNodeHolder Builtins[65];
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
class TextEvent : public Event {};
class ErrorEvent : public TextEvent {};
}
}

namespace Instances
{
namespace fl_events
{
class TextEvent
{
public:
protected:
    __declspec(nothrow) explicit TextEvent(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char objectState[0x20];
    AS3::Traits* pTraits;
    char rest[0x38];
};

class ErrorEvent : public TextEvent
{
public:
protected:
    __declspec(nothrow) explicit ErrorEvent(InstanceTraits::Traits& traits) : TextEvent(traits) {}

    int errorID;
};

class IOErrorEvent : public ErrorEvent
{
public:
    explicit IOErrorEvent(InstanceTraits::Traits& traits) : ErrorEvent(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_vftable;
        Text = pTraits->pVM->StringManagerRef.Builtins[0];
    }

private:
    ASString Text;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class IOErrorEvent : public ErrorEvent
{
public:
    static Pickable<Instances::fl_events::IOErrorEvent> MakeInstance(IOErrorEvent& t);
};

// src: PC_PDB_2019 0x142223700
Pickable<Instances::fl_events::IOErrorEvent> IOErrorEvent::MakeInstance(IOErrorEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::IOErrorEvent>(
        storage ? new (storage) Instances::fl_events::IOErrorEvent(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_MakeInstance

// @f4 0x142223790  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.h:262
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}

// @f4 0x1422237e0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.h:338
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_MakeInstance

// @f4 0x142223830  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.h:154
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_MakeInstance

// @f4 0x142223880  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.h:185
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_vftable[];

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
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object {};
class GestureEvent : public Event {};
}
}

namespace Instances
{
namespace fl_events
{
class GestureEvent
{
public:
protected:
    __declspec(nothrow) explicit GestureEvent(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x88];
};

class PressAndTapGestureEvent : public GestureEvent
{
public:
    explicit PressAndTapGestureEvent(InstanceTraits::Traits& traits) : GestureEvent(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_vftable;
        field98 = 0;
        field90 = 0;
        fieldA8 = 0;
        fieldA0 = 0;
        fieldB0 = 0;
    }

private:
    __int64 field90;
    __int64 field98;
    __int64 fieldA0;
    __int64 fieldA8;
    short fieldB0;
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class PressAndTapGestureEvent : public GestureEvent
{
public:
    static Pickable<Instances::fl_events::PressAndTapGestureEvent> MakeInstance(PressAndTapGestureEvent& t);
};

// src: PC_PDB_2019 0x142223880
Pickable<Instances::fl_events::PressAndTapGestureEvent> PressAndTapGestureEvent::MakeInstance(PressAndTapGestureEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::PressAndTapGestureEvent>(
        storage ? new (storage) Instances::fl_events::PressAndTapGestureEvent(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_MakeInstance

// @f4 0x142223910  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.h:170
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_MakeInstance

// @f4 0x142223960  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.h:153
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}

// @f4 0x1422239b0  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.h:172
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_MakeInstance

// @f4 0x142223a00  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.h:152
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_MakeInstance

// @f4 0x142223a50  Scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.h:139
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_vftable[];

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

namespace fl_events
{
class Event : public fl::Object
{
protected:
    __forceinline __declspec(nothrow) explicit Event(InstanceTraits::Traits& traits)
        : fl::Object(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
        Type = pTraits->pVM->StringManagerRef.pBuiltinBase;
        CurrentTarget = 0;
        Target = 0;
    }

    ASString Type;
    void* CurrentTarget;
    void* Target;
    unsigned int Phase;
    unsigned char Flags;
};

class AccelerometerEvent : public Event
{
public:
    __forceinline explicit AccelerometerEvent(InstanceTraits::Traits& traits) : Event(traits)
    {
        unsigned char* pFlags = &Flags;
        *pFlags &= 0xC0;
        unsigned int* pPhase = &Phase;
        *pPhase = 2;
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_vftable;
    }
};
}
}

namespace InstanceTraits
{
namespace fl_events
{
class Event : public fl::Object {};
class AccelerometerEvent : public Event
{
public:
    static Pickable<Instances::fl_events::AccelerometerEvent> Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_MakeInstance(AccelerometerEvent& t);
};

// src: PC_PDB_2019 0x142223220
Pickable<Instances::fl_events::AccelerometerEvent> AccelerometerEvent::Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_MakeInstance(AccelerometerEvent& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_events::AccelerometerEvent>(
        storage ? new (storage) Instances::fl_events::AccelerometerEvent(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_MakeInstance

// @f4 0x142223b00  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.h:373
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_MakeInstance

// @f4 0x142223b50  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.h:212
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}

// @f4 0x142223ba0  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:205
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_MakeObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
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
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value3;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_vftable;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value3);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_MakeObject

// @f4 0x142223c40  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:152
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_MakeObject

// @f4 0x142223c80  Scaleform/gfx/as3/obj/events/as3_obj_events_asyncerrorevent.cpp:79
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_MakeObject {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable;

struct Object
{
    void* unk00;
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
};
void* Scaleform_GFx_AS3_Traits_Alloc(void*);
void* Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_MakeObject(void* unused, void* result, void* t)
{
    Object* object = reinterpret_cast<Object*>(Scaleform_GFx_AS3_Traits_Alloc(t));
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(object, t);
        void** slot = &object->unk00;
        *slot = &Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_MakeObject

// @f4 0x142223ce0  Scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.cpp:136
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_MakeObject

// @f4 0x142223d40  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:391
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_MakeObject {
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
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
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

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value6;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
        unsigned char* hoist0 = &result->m28->m80->m10->m208->m40;
        (&result->m40)[0] = hoist0;
        Object6* sub = (Object6*)hoist0;
        ++sub->m18;
        result->m48 = 0;
        result->m50 = 0;
        (&result->m5c)[0] &= -0x40;
        result->m58 = 2;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value6);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_MakeObject

// @f4 0x142223de0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1176
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_MakeObject {
struct Object;
struct Traits;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Traits
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_MakeObject(void* apArg1, void* apArg2, Traits* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value5;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable;
        result->m40 = t->m80;
        (&result->m48)[0] = 0;
        result->m50 = 1;
        value5 = result;
    }
    else
    {
        value5 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value5);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_MakeObject

// @f4 0x142223e50  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:252
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_MakeObject

// @f4 0x142223e90  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:300
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_MakeObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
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
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value3;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_vftable;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value3);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_MakeObject

// @f4 0x142223f30  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:445
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Object(destination, found);
}

// @f4 0x142223f70  Scaleform/gfx/as3/obj/events/as3_obj_events_imeevent.cpp:96
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_MakeObject

// @f4 0x142223fd0  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:152
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_MakeObject {
// src: PC_PDB_2019 0x142223fd0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Object(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_MakeObject(uint8_t* self, uint8_t* result, uint8_t* t)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* alloc;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(alloc, t);
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_vftable;
        t1 = *(uint64_t*)(alloc + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)(alloc + 0x70) = t4;
        *(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) = (*(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) + 1);
        v0 = alloc;
        v1 = (uint8_t*)t3;
    } else {
        v0 = 0;
        v1 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_MakeObject

// @f4 0x142224050  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:325
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_MakeObject

// @f4 0x142224090  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:528
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Object(destination, found);
}

// @f4 0x1422240d0  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:169
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_MakeObject

// @f4 0x142224110  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:286
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_MakeObject {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void* Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(void*,void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void* target, void* object);

void Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_MakeObject(void* target, void* result, void* t)
{
    void* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(object, t);
        *(void**)object = &Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_vftable;
        *(void**)((char*)object + 0x98) = 0;
        *(void**)((char*)object + 0x90) = 0;
        *(void**)((char*)object + 0xa8) = 0;
        *(void**)((char*)object + 0xa0) = 0;
        *(uint16_t*)((char*)object + 0xb0) = 0;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_MakeObject

// @f4 0x142224190  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:167
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_MakeObject

// @f4 0x1422241d0  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:175
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Object(destination, found);
}

// @f4 0x142224210  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:188
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_MakeObject

// @f4 0x142224250  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:151
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_MakeObject(void* object, void* result, void* t)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(found, t);
    return Scaleform_GFx_AS3_Value_Pick_Object(result, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_MakeObject

// @f4 0x142224290  Scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.cpp:114
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_MakeObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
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
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value3;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_vftable;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value3);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_MakeObject

// @f4 0x1422243b0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:966
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveActivateHandler {
struct EventDispatcher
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
    void* unk48;
    bool MayHaveActivateHandler();
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;
};

bool EventDispatcher::MayHaveActivateHandler()
{
    Target* target = (Target*)unk48;
    if (target != 0)
        return (target->flags >> 1) & 1;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveActivateHandler

// @f4 0x1422243d0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:971
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveDeactivateHandler {
struct EventDispatcher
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
    void* unk48;
    bool MayHaveDeactivateHandler();
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;
};

bool EventDispatcher::MayHaveDeactivateHandler()
{
    Target* target = (Target*)unk48;
    if (target != 0)
        return ((target->flags >> 2) & 1) != 0;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveDeactivateHandler

// @f4 0x1422243f0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:953
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveEnterFrameHandler {
// src: PC_PDB_2019 0x1422243f0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    // An event dispatcher; the implementation behind pImpl keeps its flags at 0x10.
                    class EventDispatcher
                    {
                    public:
                        bool MayHaveEnterFrameHandler() const;

                    private:
                        struct EventDispatcherImpl
                        {
                            uint8_t m_reserved[0x10];
                            unsigned short Flags;
                        };

                        uint8_t m_reserved[0x48];
                        EventDispatcherImpl* pImpl;
                    };

                    // src: PC_PDB_2019 0x1422243f0
                    bool EventDispatcher::MayHaveEnterFrameHandler() const
                    {
                        return pImpl ? (pImpl->Flags & 1) != 0 : false;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveEnterFrameHandler

// @f4 0x142224410  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:961
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveExitFrameHandler {
struct EventDispatcher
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
    void* child;
    bool MayHaveExitFrameHandler();
};

struct Child
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;
};

bool EventDispatcher::MayHaveExitFrameHandler()
{
    Child* child = (Child*)this->child;
    if (child != 0)
        return ((child->flags >> 6) & 1) != 0;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveExitFrameHandler

// @f4 0x142224430  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:957
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveFrameConstructedHandler {
struct ExtraData
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;
};

struct EventDispatcher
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
    ExtraData* extra;
    uint32_t MayHaveFrameConstructedHandler();
};

uint32_t EventDispatcher::MayHaveFrameConstructedHandler()
{
    ExtraData* extra = this->extra;
    if (extra != 0)
        return (extra->flags >> 5) & 1;
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveFrameConstructedHandler

// @f4 0x142224450  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:976
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveRenderHandler {
struct EventDispatcherImpl
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;
};

struct EventDispatcher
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
    EventDispatcherImpl* holder;
    bool MayHaveRenderHandler();
};

bool EventDispatcher::MayHaveRenderHandler()
{
    EventDispatcherImpl* holder = this->holder;
    if (holder != 0)
        return ((holder->flags >> 3) & 1) != 0;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_MayHaveRenderHandler

// @f4 0x142224680  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1021
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_OnRemoveEventListener {
// src: PC_PDB_2019 0x142224680

namespace Scaleform {
namespace GFx {

class DisplayObject;

class ASString {
public:
    const void* pNode;
};

namespace EventId {
enum IdCode {
    Id_Dummy = 0
};
}

namespace AS3 {

class EventChains {
public:
    void RemoveFromChain(EventId::IdCode id, GFx::DisplayObject* obj);
};

namespace Instances {
namespace fl_events {

struct ChainHolder {
    char f00[0x10];
    char* f10;              // 0x10
    char f18[0x138];
    EventChains chains;     // 0x150
    char f151[0xef];
    const void* s240;       // 0x240
    char f248[0x20];
    const void* s268;       // 0x268
    const void* s270;       // 0x270
    const void* s278;       // 0x278
    const void* s280;       // 0x280
    char f288[0x38];
    const void* s2c0;       // 0x2c0
    char f2c8[0x10];
    const void* s2d8;       // 0x2d8
    const void* s2e0;       // 0x2e0
    const void* s2e8;       // 0x2e8
    char f2f0[0x08];
    const void* s2f8;       // 0x2f8
    const void* s300;       // 0x300
    const void* s308;       // 0x308
    char f310[0x08];
    const void* s318;       // 0x318
    const void* s320;       // 0x320
};

struct LocalVM {
    char f00[0x2d0];
    ChainHolder* holder; // 0x2d0
};

struct Traits {
    char f00[0x70];
    unsigned char f70_low : 5; // 0x70
    unsigned char f70_b5 : 1;
    char f71[0x07];
    unsigned int f78;       // 0x78
    char f7c[0x04];
    LocalVM* vm;        // 0x80
};

struct Counter {
    char f00[0x12];
    unsigned char c12;      // 0x12
    unsigned char c13;      // 0x13
};

class EventDispatcher {
public:
    char f00[0x28];
    unsigned long long traitsRaw; // 0x28
    char f30[0x18];
    Counter* counter;    // 0x48
    char f50[0x10];
    GFx::DisplayObject* dispObj;  // 0x60

protected:
    void OnRemoveEventListener(const ASString& type, bool useCapture, unsigned long long listener);
};

void EventDispatcher::OnRemoveEventListener(const ASString& evtType, bool useCapture, unsigned long long listenersArrSize) {
    Traits* tr = (Traits*)(traitsRaw & ~1ULL);
    LocalVM* vm = tr->vm;
    ChainHolder* h = vm->holder;
    if (!h) {
        return;
    }
    const void* s = evtType.pNode;
    int id;
    if (s == h->s270) {
        *(unsigned int*)(h->f10 + 0x2f80) |= 0x80000u;
        id = 2;
    } else if (s == h->s278) {
        id = 0x1000015;
    } else if (s == h->s280) {
        id = 0x1000016;
    } else if (s == h->s240) {
        id = 0x1000011;
    } else if (s == h->s268) {
        id = 0x1000012;
    } else if (s == h->s2c0) {
        id = 0x1000013;
    } else {
        if (h->s2e8 == s || h->s308 == s || h->s2d8 == s || h->s2e0 == s ||
            h->s300 == s || h->s2f8 == s || h->s320 == s || h->s318 == s) {
            if (useCapture) {
                if (counter->c12 < 0xff) {
                    --counter->c12;
                }
            } else {
                if (counter->c13 < 0xff) {
                    --counter->c13;
                }
            }
        }
        return;
    }

    if (listenersArrSize != 0) {
        return;
    }
    Traits* trRaw = (Traits*)traitsRaw;
    switch (trRaw->f78) {
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16:
    case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d:
        if (((unsigned char)~((unsigned char)(((const unsigned char*)trRaw)[0x70] >> 5))) & 1) {
            vm->holder->chains.RemoveFromChain((EventId::IdCode)id, dispObj);
        }
        break;
    default:
        break;
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_OnRemoveEventListener

// @f4 0x1422247d0  Scaleform/kernel/sf_arraystaticbuff.h:130
namespace ns_Scaleform_ArrayStaticBuff_PushBack {
// src: PC_PDB_2019 0x1422247d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Alloc are named by their offset)
    class MemoryHeap
    {
    public:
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
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, 0); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(oldPtr, newSize); }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer and from another pointer,
            // the destructor, operator=, AddRef, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                SPtr(const SPtr& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other);

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base): the ActionScript display object
                    class DisplayObject : public GASRefCountBase
                    {
                    };
                }
            }
        }
    }

    // the library's ConstructArray helper (the SDK's name), reduced to the one form this function uses
    template <class T>
    inline void ConstructArray(T* pdata, size_t count, const T& val)
    {
        for (size_t i = 0; i < count; ++i)
            new (pdata + i) T(val);
    }

    // src: PDB 1.10.155 (class template, members pHeap, Size, Reserved, Static and Data, PushBack); the inline buffer holds 32 elements
    template <class T, int Count, int Tag>
    class ArrayStaticBuff
    {
    public:
        typedef T ValueType;

        void PushBack(const T& val);

    private:
        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        ValueType Static[Count];
        ValueType* Data;
    };

    // written after the Scaleform GFx 4.3 source: appends to the fixed buffer while it has room; when it is full the
    // storage moves to the heap at twice the size (the references are moved by a block copy and the rest filled with null
    // pointers), and a full heap array doubles through a realloc; then the value is stored at the end
    template <>
    void ArrayStaticBuff<GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject>, 32, 2>::PushBack(const GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject>& val)
    {
        const int Count = 32;
        typedef GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject> T;

        if (Size < Count)
        {
            Static[Size++] = val;
            return;
        }
        if (Size == Count)
        {
            Reserved *= 2;
            Data = static_cast<T*>(pHeap ? pHeap->Alloc(Reserved * sizeof(T), 0) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
            memcpy(Data, Static, sizeof(Static));
            ConstructArray(Data + Size, Reserved - Size, T());
        }
        else if (Size >= Reserved)
        {
            Reserved *= 2;
            Data = static_cast<T*>(Memory::Realloc(Data, Reserved * sizeof(T)));
            ConstructArray(Data + Size, Reserved - Size, T());
        }
        Data[Size++] = val;
    }

}
}   // namespace ns_Scaleform_ArrayStaticBuff_PushBack

// @f4 0x142224b70  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_fl_events {
struct Object;

struct Value {
    int32_t bits;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Listener {
    uint64_t unk00;
    Value value;
};

struct Container {
    Listener* data;
    uint64_t size;
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_fl_events(Object*, Object*, uint64_t);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
void memmove_2(void* dest, const void* src, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_fl_events(Container* container, uint64_t index)
{
    if (container->size == 1) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_fl_events(reinterpret_cast<Object*>(container), reinterpret_cast<Object*>(container), 0);
        return;
    }

    Value* value = &container->data[index].value;
    int32_t bits = value->bits;
    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }

    uint64_t remaining = container->size - index - 1;
    memmove_2(&container->data[index], &container->data[index + 1], remaining * sizeof(Listener));
    --container->size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_fl_events

// @f4 0x142224c20  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1094
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_RemoveListenersForMovieDef_fl_events {
// src: PC_PDB_2019 0x142224c20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, comparison)
    template <class Item>
    class Ptr
    {
    public:
        bool operator==(const Item* other) const { return pObject == other; }

        Item* pObject;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class Item, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class Item, class Heap, class Growth>
    struct ArrayDataBase
    {
        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    template <class Item, class Heap, class Growth>
    struct ArrayData : public ArrayDataBase<Item, Heap, Growth>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class Item, class Heap, class Growth>
    class ArrayBase<ArrayData<Item, Heap, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Item& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveAt(unsigned __int64 index);

        ArrayData<Item, Heap, Growth> Data;
    };

    template <class Item, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Item, AllocatorLH<Item, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (members)
    template <class Key, class Mapped>
    struct HashNode
    {
        Key First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class Item>
    struct HashsetNodeEntry
    {
        __int64 NextInChain;
        Item Value;

        bool IsEmpty() const { return NextInChain == -2; }   // an empty slot's chain mark
    };

    // src: PDB 1.10.155 (member, table layout, iterators, E)
    template <class Item, class Slot>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        struct ConstIterator
        {
            ConstIterator(const HashSetBase* owner, __int64 index) : pHash(owner), Index(index) {}

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const HashSetBase* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator(const HashSetBase* owner, __int64 index) : ConstIterator(owner, index) {}

            Item& operator*() const { return const_cast<HashSetBase*>(this->pHash)->E(this->Index).Value; }
            Item* operator->() const { return &(operator*()); }
        };

        Slot& E(unsigned __int64 index) const { return ((Slot*)(pTable + 1))[index]; }

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (member, iterator types, Begin, End)
    template <class Key, class Mapped>
    class Hash
    {
    public:
        typedef HashSetBase<HashNode<Key, Mapped>, HashsetNodeEntry<HashNode<Key, Mapped> > > NodeSet;
        typedef typename NodeSet::Iterator Iterator;

        Iterator Begin() { return mHash.Begin(); }
        Iterator End() { return mHash.End(); }

        NodeSet mHash;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (member)
        class ASString
        {
        public:
            struct ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base; the hash's template chain is written as one level)
        template <class Mapped>
        class ASStringHash : public Hash<ASString, Mapped>
        {
        };

        namespace AS3
        {
            class VM;
            class VMAbcFile;
            class Traits;

            namespace Abc
            {
                // src: PDB 1.10.155 (size; its members are not used here)
                class File
                {
                public:
                    uint8_t unknown000[0x170];
                };
            }

            namespace ASVM
            {
                // src: PDB 1.10.155 (base, member)
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    Ptr<MovieDefImpl> pDefImpl;
                };
            }

            // src: PDB 1.10.155 (member, GetAbcFile)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.pObject; }

                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (slots 0-7, member, GetVM)
            class Traits
            {
            public:
                virtual void ForEachChild_GC();
                virtual ~Traits();
                virtual void Finalize_GC();
                virtual bool IsGlobal() const;
                virtual void GetName() const;
                virtual void GetQualifiedName() const;
                virtual unsigned int GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;

                VM& GetVM() const { return *pVM; }

                uint8_t unknown008[0x78];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, dereference)
            template <class Item>
            class SPtr
            {
            public:
                Item& operator*() const { return *pObject; }

                Item* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (members, kinds, helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kVTableInd = 7,
                    kVTableIndClosure = 17
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    uint8_t unknown000[0x8];
                    V2U _2;
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsValidWeakRef() const;
                const Traits& GetTraits() const { return *value.VS._2.pTraits; }
                Object* GetClosure() const { return value.VS._2.VObj; }

                unsigned long Flags;
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (GetValueTraits)
            class VM
            {
            public:
                Traits& GetValueTraits(const Value& value) const;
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

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, nested types, RemoveListenersForMovieDef)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        struct Listener
                        {
                            unsigned int Priority;
                            Value mFunction;
                        };

                        typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenerList;

                        struct ListenersHash : public ASStringHash<ListenerList*>
                        {
                        };

                    protected:
                        void RemoveListenersForMovieDef(MovieDefImpl* defimpl, ListenersHash& hash);
                    };

                    void EventDispatcher::RemoveListenersForMovieDef(MovieDefImpl* defimpl, ListenersHash& hash)
                    {
                        for (ListenersHash::Iterator pos = hash.Begin(); pos != hash.End(); ++pos)
                        {
                            ListenerList* listeners = pos->Second;
                            for (unsigned __int64 index = 0; index < listeners->GetSize();)
                            {
                                Listener& entry = (*listeners)[index];
                                VMAbcFile* file = 0;

                                if (entry.mFunction.IsValidWeakRef())
                                {
                                    // a method slot names its traits directly; a closure through its object
                                    switch (entry.mFunction.GetKind())
                                    {
                                    case Value::kVTableInd:
                                        file = entry.mFunction.GetTraits().GetFilePtr();
                                        break;
                                    case Value::kVTableIndClosure:
                                        file = entry.mFunction.GetClosure()->GetTraits().GetFilePtr();
                                        break;
                                    default:
                                        file = GetVM().GetValueTraits(entry.mFunction).GetFilePtr();
                                        break;
                                    }

                                    if (file)
                                    {
                                        const ASVM::AbcFileWithMovieDef& abcFile =
                                            static_cast<const ASVM::AbcFileWithMovieDef&>(file->GetAbcFile());
                                        if (abcFile.pDefImpl == defimpl)
                                        {
                                            listeners->RemoveAt(index);
                                            continue;
                                        }
                                    }
                                }
                                ++index;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_RemoveListenersForMovieDef_fl_events

// @f4 0x142224da0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1135
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_RemoveListenersForMovieDef_AS3_Obj_Events_All {
struct EventDispatcher;
struct Object2;

struct EventDispatcher
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    void RemoveListenersForMovieDef(void* apArg2);
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_RemoveListenersForMovieDef_fl_events(EventDispatcher*, void*, void*);

void EventDispatcher::RemoveListenersForMovieDef(void* defimpl)
{
    if (m48 != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_RemoveListenersForMovieDef_fl_events(this, defimpl, m48);
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_RemoveListenersForMovieDef_fl_events(this, defimpl, &m48->m8);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_RemoveListenersForMovieDef_AS3_Obj_Events_All

// @f4 0x142224de0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_fl_events {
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
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class EventDispatcher
{
public:
    struct Listener
    {
        unsigned int Priority;
        Scaleform::GFx::AS3::Value mFunction;
    };
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142224de0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener, AllocatorLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2> Allocator;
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
            Data = (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_fl_events

// @f4 0x142224e80  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Reset_fl_events {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
class MemoryHeap
{
public:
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
    virtual void Free(void* p);
};
}

// Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(void*);

namespace Scaleform {
template <int Stat>
class NewOverrideBase
{
public:
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class EventDispatcher
{
public:
    class ListenersHash
    {
    public:
        void* pTable;
    };

    struct EventDispatcherImpl : public NewOverrideBase<323>
    {
        ListenersHash CaptureListeners;
        ListenersHash Listeners;
        unsigned short Flags;
        unsigned char CaptureButtonHandlersCnt;
        unsigned char ButtonHandlersCnt;
    };
};
}
}
}
}

template <class T>
class AutoPtr
{
public:
    void Reset(T* p, bool owner);
    T* pObject;
    bool Owner;
};

typedef GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl EventDispatcherImpl;

// src: PC_PDB_2019 0x142224e80
template <>
void AutoPtr<EventDispatcherImpl>::Reset(EventDispatcherImpl* p, bool owner)
{
    if (pObject != p)
    {
        if (pObject != 0 && Owner)
        {
            EventDispatcherImpl* old = pObject;
            Owner = false;
            Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(&old->Listeners);   // ~EventDispatcherImpl: ~ListenersHash, last member first
            Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(&old->CaptureListeners);
            Scaleform_Memory_pGlobalHeap->Free(old);
        }
        pObject = p;
    }
    Owner = (p != 0 && owner) ? true : false;
}
}
}   // namespace ns_Scaleform_AutoPtr_Reset_fl_events

// @f4 0x142224f10  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_fl_events {
struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Object
{
    Element* data;
    uint64_t size;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_fl_events(Object* array, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_fl_events(Object* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_fl_events(array, array, newSize);

    if (newSize > oldSize)
    {
        Element* element = &array->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_fl_events

// @f4 0x142224f80  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_fl_events {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h): resizing without constructing; shrinking releases the dropped values.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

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
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { namespace AS3 {
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunk = 9
    };
    enum
    {
        kKindMask = 0x1F,
        kWeakRef = 0x200
    };

    struct VU
    {
        UPInt First;   // the value union, copied as two words
        UPInt Second;
    };

    Value() : Flags(kUndefined), pWeakProxy(0) {}
    Value(const Value& other) : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunk; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // ReleaseInternal; the shared symbol list does not name it

public:
    unsigned Flags;
    void* pWeakProxy;
    VU value;
};

namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    struct Listener
    {
        Listener() : Priority(0) {}

        int Priority;
        Value mValue;
    };
};
} }
} }

// src: PC_PDB_2019 0x142224f80
template void ArrayDataBase<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, AllocatorLH<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_fl_events

// @f4 0x142225050  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_events_Event_Set {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_events_Event_Set

// @f4 0x1422250c0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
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

// @f4 0x142225150  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:141
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_SetCode_AS3_Obj_Events_All {


ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(void* context, void* arg, long long sentinel);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);


struct StringManager
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
};

struct VM
{
    void* unk000;
    void* unk008;
    StringManager* unk010;
};

struct Traits
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    VM* unk080;
};

struct StatusEvent
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    Traits* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    ASStringNode* unk060;
    void SetCode(void* arg);
};

void StatusEvent::SetCode(void* pwstr)
{
    void* context = unk028->unk080->unk010->unk208;
    ASStringNode* newObject = Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(context, pwstr, -1);
    newObject->RefCount += 2;
    ASStringNode* oldObject = unk060;
    if (--oldObject->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(oldObject));
    unk060 = newObject;
    if (--newObject->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(newObject));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_SetCode_AS3_Obj_Events_All

// @f4 0x142225250  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mousecursorevent.h:84
namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_SetCursor {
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

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class Event
    {
    public:
        virtual ~Event();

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
    };

    class MouseCursorEvent : public Event
    {
    public:
        void SetCursor(ASString const& c);

        ASString cursor;
    };

    // src: PC_PDB_2019 0x142225250
    void MouseCursorEvent::SetCursor(ASString const& c)
    {
        cursor = c;
    }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_gfx_MouseCursorEvent_SetCursor

// @f4 0x142225280  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:242
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_SetEventId {
namespace Scaleform {

struct KeyModifiers
{
    uint8_t States;
};

namespace GFx {

class EventId
{
public:
    uint8_t ConvertKeyCodeToAscii() const;

    EventId& operator=(const EventId& o)
    {
        Id = o.Id;
        WcharCode = o.WcharCode;
        KeyCode = o.KeyCode;
        AsciiCode = o.AsciiCode;
        RollOverCnt = o.RollOverCnt;
        ControllerIndex = o.ControllerIndex;
        KeysState = o.KeysState;
        MouseWheelDelta = o.MouseWheelDelta;
        return *this;
    }

    uint32_t Id;                // 0x00
    uint32_t WcharCode;         // 0x04
    uint32_t KeyCode;           // 0x08
    uint8_t AsciiCode;          // 0x0c
    char pad0d[3];
    uint8_t RollOverCnt;        // 0x10
    char ControllerIndex;       // 0x11
    KeyModifiers KeysState;     // 0x12
    char MouseWheelDelta;       // 0x13
};

namespace AS3 { namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void Dummy0();
    char pad08[0x60 - 0x8];
};

class KeyboardEvent : public Event
{
public:
    void SetEventId(const EventId& eid);

    EventId EvtId;              // 0x60
    char pad74[4];
    int KeyLocation;            // 0x74
};

// src: PC_PDB_2019 0x142225280
void KeyboardEvent::SetEventId(const EventId& eid)
{
    EvtId = eid;
    if (!EvtId.AsciiCode)
        EvtId.AsciiCode = EvtId.ConvertKeyCodeToAscii();
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_SetEventId

// @f4 0x142225340  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:146
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_SetLevel_AS3_Obj_Events_All_2 {
// src: reasoned 0x142225340
struct ASStringNode_x { char pad[0x18]; int RefCount; void Scaleform_GFx_ASStringNode_ReleaseNode(); };
struct ASStringMgr_x { ASStringNode_x* Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(const wchar_t* s, unsigned n); };
struct Holder1 { char pad[0x80]; struct Holder2* h; };
struct Holder2 { char pad[0x10]; struct Holder3* h; };
struct Holder3 { char pad[0x208]; ASStringMgr_x* mgr; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct StatusEvent {
    char pad[0x28]; Vm_x* vm28; char pad2[0x68 - 0x30]; ASStringNode_x* Level;
    void SetLevel(wchar_t ch);
};
void StatusEvent::SetLevel(wchar_t ch)
{
    Holder3* h3 = vm28->h->h;
    ASStringMgr_x* m = h3->mgr;
    ASStringNode_x* n = m->Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(&ch, 1);
    n->RefCount += 2;
    ASStringNode_x* old = Level;
    if (--old->RefCount == 0) old->Scaleform_GFx_ASStringNode_ReleaseNode();
    Level = n;
    if (--n->RefCount == 0) n->Scaleform_GFx_ASStringNode_ReleaseNode();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_SetLevel_AS3_Obj_Events_All_2

// @f4 0x1422253d0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_fl_events {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(uint64_t* self, uint64_t p)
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_fl_events

// @f4 0x142225450  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_InteractiveObject {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_InteractiveObject(uint64_t* self, uint64_t p)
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_InteractiveObject

// @f4 0x142225620  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_SetText_wchar_t_AS3_Obj_Events_All {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString() throw()
    {
        if (--pNode->refCount == 0)
            pNode->ReleaseNode();
    }
    ASString& operator=(const ASString& other) throw()
    {
        ASStringNode* node = other.pNode;
        ++node->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const wchar_t* pstr, __int64 length) throw();
};

struct VMHeap { char pad[0x208]; ASStringManager* pStringManager; };
struct VMImpl { char pad[0x10]; VMHeap* pHeap; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 { namespace Instances { namespace fl_events {

class TextEvent
{
public:
    void SetText(const wchar_t* pwstr);

    char pad00[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x60 - 0x30];
    ASString Text;                      // 0x60
};

// src: PC_PDB_2019 0x142225620
void TextEvent::SetText(const wchar_t* pwstr)
{
    ASStringManager& sm = *pTraits->pVM->pHeap->pStringManager;
    ASString str(sm.CreateStringNode(pwstr, -1));
    Text = str;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_SetText_wchar_t_AS3_Obj_Events_All

// @f4 0x142225680  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:113
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_SetText_wchar_t_AS3_Obj_Events_All_2 {
// src: reasoned 0x142225680
struct ASStringNode_x { char pad[0x18]; int RefCount; void Scaleform_GFx_ASStringNode_ReleaseNode(); };
struct ASStringMgr_x { ASStringNode_x* Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(const wchar_t* s, unsigned n); };
struct Holder1 { char pad[0x80]; struct Holder2* h; };
struct Holder2 { char pad[0x10]; struct Holder3* h; };
struct Holder3 { char pad[0x208]; ASStringMgr_x* mgr; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct TextEvent {
    char pad[0x28]; Vm_x* vm28; char pad2[0x60 - 0x30]; ASStringNode_x* Level;
    void SetText(wchar_t ch);
};
void TextEvent::SetText(wchar_t ch)
{
    Holder3* h3 = vm28->h->h;
    ASStringMgr_x* m = h3->mgr;
    ASStringNode_x* n = m->Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(&ch, 1);
    n->RefCount += 2;
    ASStringNode_x* old = Level;
    if (--old->RefCount == 0) old->Scaleform_GFx_ASStringNode_ReleaseNode();
    Level = n;
    if (--n->RefCount == 0) n->Scaleform_GFx_ASStringNode_ReleaseNode();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_SetText_wchar_t_AS3_Obj_Events_All_2

// @f4 0x1422256f0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:994
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_WillTrigger {
// src: PC_PDB_2019 0x1422256f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the reference-counting members, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template, member pObject, GetPtr)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct, the default policy)
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (class template, members Data, Size and the policy, GetSize)
    template <class T, int HeapId, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

    private:
        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members)
        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetHashFlags)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned __int64 GetHashFlags() const { return pNode->HashFlags; }
        };

        class ASString : public ASConstString
        {
        public:
            bool operator==(const ASString& str) const { return pNode == str.pNode; }
        };

        // src: PDB 1.10.155 (struct, the string hash functor)
        struct ASStringHashFunctor
        {
            unsigned __int64 operator()(const ASString& str) const { return str.GetHashFlags(); }
        };
    }

    // src: PDB 1.10.155 (struct template, members First and Second, the two hash functors)
    template <class KeyT, class MappedT, class HashT>
    struct HashNode
    {
        template <class LookupT>
        bool operator==(const LookupT& src) const { return First == src; }

        template <class LookupT>
        static unsigned __int64 CalcHash(const LookupT& data) { return HashT()(data); }

        struct NodeHashF
        {
            template <class LookupT>
            unsigned __int64 operator()(const LookupT& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class LookupT>
            unsigned __int64 operator()(const LookupT& data) const { return HashNode<KeyT, MappedT, HashT>::CalcHash(data); }
        };

        unsigned __int64 GetHash() const { return HashT()(First); }

        KeyT First;
        MappedT Second;
    };

    // src: PDB 1.10.155 (class template, members NextInChain and Value)
    template <class KeyT, class HashT>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashT()(Value) & maskValue; }

        __int64 NextInChain;
        KeyT Value;
    };

    // src: PDB 1.10.155 (class template, member pTable, the table header, GetAlt, findIndexAlt, findIndexCore, E)
    template <class KeyT, class HashT, class AltHashF, class AllocT, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class LookupT>
        const KeyT* GetAlt(const LookupT& key) const
        {
            __int64 slot = findIndexAlt(key);
            if (slot >= 0)
                return &E(slot).Value;
            return 0;
        }

        TableType* pTable;

    private:
        const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

        template <class LookupT>
        __int64 findIndexAlt(const LookupT& key) const
        {
            if (pTable == 0)
                return -1;
            unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class LookupT>
        __int64 findIndexCore(const LookupT& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 slot = hashValue;
            const Entry* entry = &E(slot);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != slot))
                return -1;

            while (1)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                    return slot;

                slot = entry->NextInChain;
                if (slot == (unsigned __int64)-1)
                    break;

                entry = &E(slot);
            }
            return -1;
        }
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class HashT, class AltHashF, class AllocT, class Entry>
    class HashSet : public HashSetBase<KeyT, HashT, AltHashF, AllocT, Entry>
    {
    };

    // src: PDB 1.10.155 (class template, member mHash, Get)
    template <class KeyT, class MappedT, class HashT, class AllocT, class NodeT, class Entry, class Container>
    class Hash
    {
    public:
        const MappedT* Get(const KeyT& key) const
        {
            const NodeT* node = mHash.GetAlt(key);
            return node ? &node->Second : 0;
        }

        Container mHash;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class MappedT, class HashT, int StatTag>
    class HashUncachedLH
        : public Hash<KeyT, MappedT, HashT, AllocatorLH<KeyT, StatTag>, HashNode<KeyT, MappedT, HashT>,
                      HashsetNodeEntry<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF>,
                      HashSet<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF,
                              typename HashNode<KeyT, MappedT, HashT>::NodeAltHashF, AllocatorLH<KeyT, StatTag>,
                              HashsetNodeEntry<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class template, base)
        template <class MappedT>
        class ASStringHash : public HashUncachedLH<ASString, MappedT, ASStringHashFunctor, 324>
        {
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (class, members pParent after the weak-support head and AvmObjOffset)
        class AvmInteractiveObjBase;
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        class DisplayObject
        {
        public:
            InteractiveObject* GetParent() const { return pParent; }

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
            unsigned char unknown040[0x2d];
            unsigned char AvmObjOffset;
        };

        class InteractiveObject : public DisplayObject
        {
        };

        namespace AS3
        {
            class Class;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (enumeration, the display object range of the built-in traits types)
            enum BuiltinTraitsType
            {
                Traits_DisplayObject_Begin = 0x11,
                Traits_DisplayObject_End = 0x1d
            };

            // src: PDB 1.10.155 (class, base, members Flags and TraitsType, GetTraitsType, IsInstanceTraits)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }

            private:
                unsigned char unknown028[0x48];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetTraitsType)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members VMRef and pImpl, HasEventHandler, WillTrigger)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        struct Listener;
                        typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenersArray;
                        typedef ASStringHash<ListenersArray*> ListenersHash;

                        // src: PDB 1.10.155 (struct, members CaptureListeners, Listeners, Flags and the two counters)
                        struct EventDispatcherImpl
                        {
                            ListenersHash CaptureListeners;
                            ListenersHash Listeners;
                            unsigned short Flags;
                            unsigned char CaptureButtonHandlersCnt;
                            unsigned char ButtonHandlersCnt;
                        };

                        bool HasEventHandler(const ASString& type, bool useCapture) const;
                        bool WillTrigger(const ASString& type, bool useCapture) const;

                        void* VMRef;
                        AutoPtr<EventDispatcherImpl> pImpl;
                        unsigned char unknown050[8];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Obj)
            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, members pLoaderInfo and pDispObj)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        void* pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        void* pReleaseProxy;
                    };
                }
            }

            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                unsigned char unknown018[0x20];
            };

            // the object pointer may carry a set low bit; it is cleared before use
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* object;
                } held;
                held.object = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                if (held.bits & 1)
                    held.bits -= 1;
                return held.object;
            }

            // src: PDB 1.10.155 (class, bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj)
            inline AvmInteractiveObj* ToAvmInteractiveObj(GFx::InteractiveObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // written after the Scaleform GFx 4.3 source's structure: an event is delivered here when this object
                    // listens for it, or, for an instance of a display object type, when an ancestor in the display list does
                    bool EventDispatcher::WillTrigger(const ASString& type, bool useCapture) const
                    {
                        if (HasEventHandler(type, useCapture))
                            return true;
                        BuiltinTraitsType kind = GetTraitsType();
                        if (kind >= Traits_DisplayObject_Begin && kind <= Traits_DisplayObject_End && GetTraits().IsInstanceTraits())
                        {
                            const fl_display::DisplayObject* displayInstance = static_cast<const fl_display::DisplayObject*>(this);

                            if (displayInstance->pDispObj.pObject)
                            {
                                for (GFx::InteractiveObject* ancestor = displayInstance->pDispObj->GetParent(); ancestor; ancestor = ancestor->GetParent())
                                {
                                    fl_display::DisplayObject* ancestorInstance = ToAvmInteractiveObj(ancestor)->GetAS3Obj();
                                    if (ancestorInstance)
                                    {
                                        if (ancestorInstance->HasEventHandler(type, useCapture))
                                            return true;
                                    }
                                }
                            }
                        }
                        return false;
                    }

                    // src: PC_PDB_2019 0x142222300 (function name, parameter names)
                    // @f4-second-body 0x142222300
                    // the event handler test: the capture or the bubble listener table holds a non-empty list for the type
                    bool EventDispatcher::HasEventHandler(const ASString& type, bool useCapture) const
                    {
                        if (pImpl)
                        {
                            ListenersHash& table = (useCapture) ? pImpl->CaptureListeners : pImpl->Listeners;
                            ListenersArray* const* found = table.Get(type);
                            if (found && (*found) && (*found)->GetSize() > 0)
                                return true;
                        }
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_WillTrigger

// @f4 0x142225800  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:65
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXGet {
struct AccelerometerEvent
{
    unsigned char unknown[0x60];
    unsigned __int64 accelerationY;
    void accelerationXGet(unsigned __int64* result) const;
};

void AccelerometerEvent::accelerationXGet(unsigned __int64* result) const
{
    *result = accelerationY;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXGet

// @f4 0x142225810  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:72
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXSet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class AccelerometerEvent
{
public:
    void accelerationXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    double accelerationX;
};

// src: STRING "accelerationX" (property setter of the ActionScript class flash.events.AccelerometerEvent)
void AccelerometerEvent::accelerationXSet(const Value&, double value)
{
    accelerationX = value;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXSet

// @f4 0x142225820  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:79
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYGet {
struct AccelerometerEvent
{
    unsigned char unknown[0x68];
    unsigned __int64 accelerationZ;
    void accelerationYGet(unsigned __int64* result) const;
};

void AccelerometerEvent::accelerationYGet(unsigned __int64* result) const
{
    *result = accelerationZ;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYGet

// @f4 0x142225830  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:86
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYSet {
struct Record
{
    unsigned char unknown[0x68];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYSet

// @f4 0x142225840  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:93
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZGet {
struct AccelerometerEvent
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
    void accelerationZGet(unsigned __int64* result) const;
};

void AccelerometerEvent::accelerationZGet(unsigned __int64* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZGet

// @f4 0x142225850  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:100
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZSet {
struct Record
{
    unsigned char unknown[0x70];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZSet

// @f4 0x142225d30  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:55
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_afterOrientationGet {
namespace Scaleform {
namespace GFx {

struct ASStringNode;

class ASStringManager {
public:
    char pad00[0x68];
    char NullStringNode[1];
};

struct ASStringNode {
    char pad00[0x08];
    ASStringManager* pManager;
    char pad10[0x08];
    unsigned int RefCount;

    void AddRef() {
        ++RefCount;
    }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }

    void SetNull() {
        AssignNode(reinterpret_cast<ASStringNode*>(&pNode->pManager->NullStringNode));
    }
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kString = 10,
        kObject = 12
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    ASStringNode* VStr;
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsNull() const {
        KindType k = GetKind();
        return ((static_cast<unsigned int>(k - kObject) <= 3) || (k == kString)) && (VStr == 0);
    }
};

struct Obj {
    char pad00[0x80];
    Value m_80;

    void GetString(ASString& result);
};

void Obj::GetString(ASString& result) {
    if (m_80.IsNull()) {
        result.SetNull();
    } else {
        result.AssignNode(m_80.VStr);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_afterOrientationGet

// @f4 0x142225d90  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:92
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeyGet {
struct GestureEvent
{
    unsigned char unknown[0x60];
    unsigned char value;
    void altKeyGet(unsigned char* result) const;
};

void GestureEvent::altKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeyGet

// @f4 0x142225da0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:84
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeyGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_AltKey = 0x04 };

    void altKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "altKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::altKeyGet(bool& result)
{
    result = (flags & Flag_AltKey) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeyGet

// @f4 0x142225db0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:102
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeyGet {
struct MouseEvent
{
    unsigned char unknown[0x84];
    unsigned char CtrlKey;
    void altKeyGet(unsigned char* result) const;
};

void MouseEvent::altKeyGet(unsigned char* result) const
{
    *result = CtrlKey;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeyGet

// @f4 0x142225dc0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:120
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeyGet {
struct TouchEvent
{
    unsigned char unknown[0x60];
    unsigned char value;
    void altKeyGet(unsigned char* result) const;
};

void TouchEvent::altKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeyGet

// @f4 0x142225dd0  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeySet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class GestureEvent
{
public:
    void altKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    bool altKey;
};

// src: STRING "altKey" (property setter of the ActionScript class flash.events.GestureEvent)
void GestureEvent::altKeySet(const Value&, bool value)
{
    altKey = value;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeySet

// @f4 0x142225de0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:90
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeySet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_AltKey = 0x04 };

    void altKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "altKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::altKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_AltKey;
    else
        flags &= ~Flag_AltKey;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeySet

// @f4 0x142225df0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:109
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeySet {
struct Record
{
    unsigned char unknown[0x84];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeySet

// @f4 0x142225e00  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:127
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeySet {
struct Record
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeySet

// @f4 0x142225e10  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:81
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeGet {
struct GeolocationEvent
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
    void altitudeGet(unsigned __int64* result) const;
};

void GeolocationEvent::altitudeGet(unsigned __int64* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeGet

// @f4 0x142225e20  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:88
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeSet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// An ActionScript value: its kind, and the value itself.
class Value
{
public:
    double AsNumber() const { return number; }

    uint64_t unk00, unk08;
    double number;
    uint64_t unk18;
};

namespace Instances {
namespace fl_events {

class GeolocationEvent
{
public:
    void altitudeSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double altitude;
};

// src: STRING "altitude" (property setter of the ActionScript class flash.events.GeolocationEvent)
void GeolocationEvent::altitudeSet(const Value& result, double value)
{
    // The game stores the number of the result argument, not the new value.
    altitude = result.AsNumber();
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeSet

// @f4 0x142225e30  Scaleform/gfx/as3/obj/events/as3_obj_events_stageorientationevent.cpp:62
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_beforeOrientationGet {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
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
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

private:
    unsigned char allocatorState[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

namespace AS3 { class Value; }

class ASString : public ASConstString
{
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void operator=(const AS3::Value& value);


    void AssignNode(ASStringNode* node)
    {
        ++node->RefCount;
        pNode->Release();
        pNode = node;
    }
};

namespace AS3
{
class Value
{
public:
    bool IsNull() const
    {
        const unsigned kind = Flags & KindMask;
        return ((kind >= kObject && kind <= kThunkFunction) || kind == kString) && value.VStr == nullptr;
    }

    ASStringNode* GetStringNode() const { return value.VStr; }

private:
    enum KindType { kString = 10, kObject = 12, kThunkFunction = 15, KindMask = 0x1f };

    unsigned Flags;
    uintptr_t Bonus;
    union
    {
        ASStringNode* VStr;
        uintptr_t words[2];
    } value;
};
} // namespace AS3

inline void ASString::operator=(const AS3::Value& value)
{
    if (value.IsNull())
        AssignNode(GetManager()->GetNullStringNode());
    else
        AssignNode(value.GetStringNode());
}

namespace AS3
{

namespace Instances
{
namespace fl_events
{
class StageOrientationEvent
{
public:
    void beforeOrientationGet(ASString& result);

private:
    unsigned char objectState[0x60];
    Value BeforeOrientation;
};

// src: PC_PDB_2019 0x142225e30
void StageOrientationEvent::beforeOrientationGet(ASString& result)
{
    result = BeforeOrientation;
}
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_beforeOrientationGet

// @f4 0x142225e90  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:79
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_bubblesGet {
struct Event
{
    unsigned char unknown[0x5c];
    unsigned char value;
    void bubblesGet(unsigned char* result) const;
};

void Event::bubblesGet(unsigned char* result) const
{
    *result = value & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_bubblesGet

// @f4 0x142225ea0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:116
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownGet {
struct MouseEvent
{
    unsigned char unknown[0x80];
    unsigned char CtrlKey;
    void buttonDownGet(unsigned char* result) const;
};

void MouseEvent::buttonDownGet(unsigned char* result) const
{
    *result = CtrlKey & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownGet

// @f4 0x142225eb0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownSet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    enum { Flag_ButtonDown = 0x01 };

    void buttonDownSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint32_t flags;
};

// src: STRING "buttonDown" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::buttonDownSet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ButtonDown;
    else
        flags &= ~Flag_ButtonDown;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownSet

// @f4 0x142225ed0  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:58
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesLoadedGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t bytesLoaded;
};

// src: STRING "bytesLoaded" (property getter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesLoadedGet(double& result)
{
    result = static_cast<double>(bytesLoaded);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedGet

// @f4 0x142225ef0  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:65
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedSet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesLoadedSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t bytesLoaded;
};

// src: STRING "bytesLoaded" (property setter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesLoadedSet(const Value&, double value)
{
    bytesLoaded = static_cast<uint64_t>(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedSet

// @f4 0x142225f30  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:72
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesTotalGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint64_t bytesTotal;
};

// src: STRING "bytesTotal" (property getter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesTotalGet(double& result)
{
    result = static_cast<double>(bytesTotal);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalGet

// @f4 0x142225f50  Scaleform/gfx/as3/obj/events/as3_obj_events_progressevent.cpp:79
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalSet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesTotalSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint64_t bytesTotal;
};

// src: STRING "bytesTotal" (property setter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesTotalSet(const Value&, double value)
{
    bytesTotal = static_cast<uint64_t>(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalSet

// @f4 0x142225f90  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:85
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_cancelableGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class Event
{
public:
    enum { Flag_Cancelable = 0x02 };

    void cancelableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    uint8_t flags;
};

// src: STRING "cancelable" (property getter of the ActionScript class flash.events.Event)
void Event::cancelableGet(bool& result)
{
    result = (flags & Flag_Cancelable) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_cancelableGet

// @f4 0x142225fa0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeGet {
struct KeyboardEvent
{
    unsigned char unknown[0x6c];
    unsigned char value;
    void charCodeGet(unsigned* result) const;
};

void KeyboardEvent::charCodeGet(unsigned* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeGet

// @f4 0x142225fb0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:103
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeSet {
struct Record
{
    unsigned char unknown[0x6c];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeSet(Record* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeSet

// @f4 0x142225fc0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:133
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clickCountGet {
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
namespace fl_events {

class MouseEvent
{
public:
    void clickCountGet(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method MouseEvent::clickCountGet() is not implemented"
void MouseEvent::clickCountGet(SInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method MouseEvent::clickCountGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clickCountGet

// @f4 0x142225ff0  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:156
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_AS3_Obj_Events_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_AS3_Obj_Events_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_AS3_Obj_Events_All

// @f4 0x142226010  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:121
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_SPtr {
// src: PC_PDB_2019 0x142226010

extern "C" {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);                 // RefCountBaseGC::ReleaseInternal
void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(void* self, void* result);   // Event::Clone
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(void* self, void* object);   // SPtr<Event>::SetPtr
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <class T> class SPtr;

namespace Instances {
namespace fl_events {

class Event;

// The GC header at the start of every collectable object.
struct GcHeader {
    char           pad[0x20];
    unsigned int   refCount;   // +0x20
};

class Event : public GcHeader {
    char pad[0x3c];            // up to the AccelerometerEvent fields at +0x60
};

class AccelerometerEvent : public Event {
public:
    double accelerationX;      // +0x60
    double accelerationY;      // +0x68
    double accelerationZ;      // +0x70
    double timestamp;          // +0x78

    void clone(SPtr<Event>& result);
};

} // namespace fl_events
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// A copied reference to the cloned object; releasing it mirrors SPtr's lifetime.
struct ClonedRef {
    void* pObject;

    ~ClonedRef()
    {
        void* p = pObject;
        if (!p)
            return;
        if ((uintptr_t)p & 1)
            return;
        unsigned int& count = ((GcHeader*)p)->refCount;
        if (!(count & 0x3fffff))
            return;
        --count;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
    }
};

void AccelerometerEvent::clone(SPtr<Event>& result)
{
    ClonedRef p;
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(this, &p);

    AccelerometerEvent* dst = (AccelerometerEvent*)p.pObject;
    dst->timestamp     = timestamp;
    dst->accelerationX = accelerationX;
    dst->accelerationY = accelerationY;
    dst->accelerationZ = accelerationZ;

    Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(&result, p.pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_SPtr

// @f4 0x142226090  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:85
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_AS3_Obj_Events_All {
struct Object;
struct AppLifecycleEvent;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
};

struct AppLifecycleEvent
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
    virtual Object3* vf22(void*);
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object4*);
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(Object*, void*);

Object* Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_AS3_Obj_Events_All(AppLifecycleEvent* apArg1, Object* apArg2)
{
    Object4* tmp;
    apArg2->m0 = 0;
    Object3* result = apArg1->vf22(&tmp);
    Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(apArg2, result->m0);
    Object4* value = tmp;
    if (value != 0 && (((unsigned __int64)value) & 1) == 0 && (value->m20 & 0x3fffff) != 0)
    {
        value->m20 = value->m20 - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value);
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_AS3_Obj_Events_All

// @f4 0x142226340  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:235
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_AS3_Obj_Events_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_AS3_Obj_Events_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_AS3_Obj_Events_All

// @f4 0x142226360  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:193
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_SPtr {
__int64 Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(__int64);
void Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(__int64, __int64);
__int64 Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(__int64, __int64, __int64);

__int64 Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_SPtr(__int64 obj, __int64 value)
{
    __int64 ptr;
    Scaleform_GFx_AS3_Instances_fl_events_Event_Clone(obj, (__int64)&ptr);
    __int64 value2 = *(__int64*)(obj + 0x60);
    __int64 ptr2 = ptr;
    *(__int64*)(ptr2 + 0x60) = value2;
    *(__int64*)(ptr2 + 0x68) = *(__int64*)(obj + 0x68);
    *(__int64*)(ptr2 + 0x70) = *(__int64*)(obj + 0x70);
    *(__int64*)(ptr2 + 0x78) = *(__int64*)(obj + 0x78);
    *(__int64*)(ptr2 + 0x80) = *(__int64*)(obj + 0x80);
    *(__int64*)(ptr2 + 0x88) = *(__int64*)(obj + 0x88);
    *(__int64*)(ptr2 + 0x90) = *(__int64*)(obj + 0x90);
    *(__int64*)(ptr2 + 0x98) = *(__int64*)(obj + 0x98);
    __int64 result = Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(value, ptr, ptr2);
    __int64 ptr3 = ptr;
    if (ptr3 != 0) {
        if (((unsigned char)ptr3 & 1) == 0) {
            result = (unsigned int)*(int*)(ptr3 + 0x20);
            if (((unsigned int)result & 4194303) != 0) {
                *(int*)(ptr3 + 0x20) = (unsigned int)result - 1;
                result = Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ptr3);
            }
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_SPtr

// @f4 0x1422264e0  Scaleform/gfx/as3/obj/events/as3_obj_events_imeevent.cpp:48
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_clone()
{
}

// @f4 0x142226a20  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:87
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_SPtr {
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    char pad00[0x20];
    mutable uint32_t RefCount;      // 0x20

private:
    void ReleaseInternal() const;
};

namespace Instances { namespace fl_events {

class Event : public RefCountBaseGC<328>
{
};

} }

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    ~SPtr() throw()
    {
        if (pObject && !((uintptr_t)pObject & 1))
            pObject->Release();
    }
    SPtr& SetPtr(T* p) throw();

    T* pObject;
};

namespace Instances { namespace fl_events {

class StatusEvent : public Event
{
public:
    virtual ~StatusEvent();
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
    void clone(SPtr<Event>& result);

    virtual SPtr<Event> CreateEvent();
};

// src: PC_PDB_2019 0x142226a20
void StatusEvent::clone(SPtr<Event>& result)
{
    result.SetPtr(CreateEvent().pObject);
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_SPtr

// @f4 0x142226b20  Scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.cpp:75
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_AS3_Obj_Events_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_events_Event_clone(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_AS3_Obj_Events_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_events_Event_clone(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_AS3_Obj_Events_All

// @f4 0x142226b40  Scaleform/gfx/as3/obj/events/as3_obj_events_timerevent.cpp:51
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_SPtr {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_events_Event_clone();

void Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_SPtr(void)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_clone();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_SPtr

// @f4 0x142226b50  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:393
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142226b50
namespace Scaleform { namespace GFx { namespace AS3 {
template <class T> struct SPtr;
namespace Instances { namespace fl_events { class Event; } }
}}}
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const void* p) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* p, Scaleform::GFx::AS3::Instances::fl_events::Event* e) throw();
namespace Scaleform { namespace GFx { namespace AS3 {
template <int N> struct RefCountBaseGC {
    virtual void v0();
    char pad[0x18];
    unsigned Flags;
    void ReleaseInternal() const throw();
};
namespace Instances { namespace fl_events {
class Event : public RefCountBaseGC<328> {
public:
};
}}
template <class T> struct SPtr {
    T* pObject;
};
namespace Instances { namespace fl_events {
template <class T> struct TmpPtr {
    T* pObject;
    void Rel() throw() {
        T* o = pObject;
        if (o && !((unsigned long long)o & 1)) {
            unsigned f = o->Flags;
            if (f & 0x3fffff) {
                o->Flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
            }
        }
    }
};
class TouchEvent : public Event {
public:
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual void v7() throw();
    virtual void v8() throw();
    virtual void v9() throw();
    virtual void v10() throw();
    virtual void v11() throw();
    virtual void v12() throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16() throw();
    virtual void v17() throw();
    virtual void v18() throw();
    virtual void v19() throw();
    virtual void v20() throw();
    virtual void v21() throw();
    virtual TmpPtr<Event>* cloneImpl(TmpPtr<Event>* o) throw();
    char b[0x50];
    SPtr<Event> clone();
};
SPtr<Event> TouchEvent::clone()
{
    SPtr<Event> result;
    result.pObject = 0;
    TmpPtr<Event> tmp;
    TmpPtr<Event>* r = cloneImpl(&tmp);
    Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(&result, r->pObject);
    tmp.Rel();
    return result;
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_clone_AS3_Obj_Events_All

// @f4 0x142226bb0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:338
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_clone_SPtr {
// void Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::clone(SPtr<Event>& result)
// src: PC_PDB_2019 0x142226bb0
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
private:
    void ReleaseInternal() const throw();
public:
    void Release() const throw()
    {
        if ((RefCount & 0x3FFFFF) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    char pad[0x20];
    mutable unsigned int RefCount;
};

namespace Instances { namespace fl_events { class Event; } }

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject && !((unsigned __int64)pObject & 1))
            ((RefCountBaseGC<328>*)pObject)->Release();
    }
    SPtr& SetPtr(T* p) throw();
    SPtr& operator=(const SPtr& other) { return SetPtr(other.pObject); }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const;
};

class TouchEvent : public Event
{
public:
    void clone(SPtr<Event>& result);
};

// src: PC_PDB_2019 0x142226bb0
void TouchEvent::clone(SPtr<Event>& result)
{
    result = Clone();
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_clone_SPtr

// @f4 0x142226c00  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:189
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_clone_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142226c00
namespace Scaleform { namespace GFx { namespace AS3 {
template <class T> struct SPtr;
namespace Instances { namespace fl_events { class Event; } }
}}}
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const void* p) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* p, Scaleform::GFx::AS3::Instances::fl_events::Event* e) throw();
namespace Scaleform { namespace GFx { namespace AS3 {
template <int N> struct RefCountBaseGC {
    virtual void v0();
    char pad[0x18];
    unsigned Flags;
    void ReleaseInternal() const throw();
};
namespace Instances { namespace fl_events {
class Event : public RefCountBaseGC<328> {
public:
};
}}
template <class T> struct SPtr {
    T* pObject;
};
namespace Instances { namespace fl_events {
template <class T> struct TmpPtr {
    T* pObject;
    void Rel() throw() {
        T* o = pObject;
        if (o && !((unsigned long long)o & 1)) {
            unsigned f = o->Flags;
            if (f & 0x3fffff) {
                o->Flags = f - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
            }
        }
    }
};
class TransformGestureEvent : public Event {
public:
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual void v4() throw();
    virtual void v5() throw();
    virtual void v6() throw();
    virtual void v7() throw();
    virtual void v8() throw();
    virtual void v9() throw();
    virtual void v10() throw();
    virtual void v11() throw();
    virtual void v12() throw();
    virtual void v13() throw();
    virtual void v14() throw();
    virtual void v15() throw();
    virtual void v16() throw();
    virtual void v17() throw();
    virtual void v18() throw();
    virtual void v19() throw();
    virtual void v20() throw();
    virtual void v21() throw();
    virtual TmpPtr<Event>* cloneImpl(TmpPtr<Event>* o) throw();
    char b[0x50];
    SPtr<Event> clone();
};
SPtr<Event> TransformGestureEvent::clone()
{
    SPtr<Event> result;
    result.pObject = 0;
    TmpPtr<Event> tmp;
    TmpPtr<Event>* r = cloneImpl(&tmp);
    Scaleform_GFx_AS3_SPtr_SetPtr_fl_events(&result, r->pObject);
    tmp.Rel();
    return result;
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_clone_AS3_Obj_Events_All

// @f4 0x142226c60  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:147
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_clone_SPtr {
// void Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::clone(SPtr<Event>& result)
// src: PC_PDB_2019 0x142226c60
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
private:
    void ReleaseInternal() const throw();
public:
    void Release() const throw()
    {
        if ((RefCount & 0x3FFFFF) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    char pad[0x20];
    mutable unsigned int RefCount;
};

namespace Instances { namespace fl_events { class Event; } }

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject && !((unsigned __int64)pObject & 1))
            ((RefCountBaseGC<328>*)pObject)->Release();
    }
    SPtr& SetPtr(T* p) throw();
    SPtr& operator=(const SPtr& other) { return SetPtr(other.pObject); }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const;
};

class TransformGestureEvent : public Event
{
public:
    void clone(SPtr<Event>& result);
};

// src: PC_PDB_2019 0x142226c60
void TransformGestureEvent::clone(SPtr<Event>& result)
{
    result = Clone();
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_clone_SPtr

// @f4 0x142226cb0  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:59
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeGet {
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct StatusEvent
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
    ASStringNode* target;
    void codeGet(ASStringNode** slot);
};
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void StatusEvent::codeGet(ASStringNode** result)
{
    ASStringNode* incoming = target;
    ++incoming->refCount;

    ASStringNode* previous = *result;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeGet

// @f4 0x142226cf0  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:66
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeSet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* node;
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

struct StatusEvent
{
    uint8_t unknown000[0x60];
    ASString Code;
    ASString Level;
};

}}}}}

void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeSet(Scaleform::GFx::AS3::Instances::fl_events::StatusEvent* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* node = value.node;
    ++node->refCount;

    Scaleform::GFx::ASStringNode* previous = object->Code.node;
    --previous->refCount;
    if (previous->refCount == 0)
        previous->ReleaseNode();

    object->Code.node = node;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeSet

// @f4 0x142226d20  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:106
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeyGet {
struct GestureEvent
{
    unsigned char unknown[0x63];
    unsigned char value;
    void commandKeyGet(unsigned char* result) const;
};

void GestureEvent::commandKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeyGet

// @f4 0x142226d30  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:110
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeyGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CommandKey = 0x02 };

    void commandKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "commandKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::commandKeyGet(bool& result)
{
    result = (flags & Flag_CommandKey) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeyGet

// @f4 0x142226d40  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:140
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeyGet {
struct MouseEvent
{
    unsigned char unknown[0x85];
    unsigned char value;
    void commandKeyGet(unsigned char* result) const;
};

void MouseEvent::commandKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeyGet

// @f4 0x142226d50  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:134
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeyGet {
struct TouchEvent
{
    unsigned char unknown[0x63];
    unsigned char value;
    void commandKeyGet(unsigned char* result) const;
};

void TouchEvent::commandKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeyGet

// @f4 0x142226d60  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:113
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeySet {
struct Record
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeySet

// @f4 0x142226d70  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:116
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeySet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CommandKey = 0x02 };

    void commandKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "commandKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::commandKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_CommandKey;
    else
        flags &= ~Flag_CommandKey;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeySet

// @f4 0x142226d80  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:147
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeySet {
struct Record
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeySet

// @f4 0x142226d90  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:141
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeySet {
struct Record
{
    unsigned char unknown[0x63];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeySet

// @f4 0x142226da0  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:120
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeyGet {
struct GestureEvent
{
    unsigned char unknown[0x64];
    unsigned char value;
    void controlKeyGet(unsigned char* result) const;
};

void GestureEvent::controlKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeyGet

// @f4 0x142226db0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeyGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ControlKey = 0x02 };

    void controlKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "controlKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::controlKeyGet(bool& result)
{
    result = (flags & Flag_ControlKey) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeyGet

// @f4 0x142226dc0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:154
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeyGet {
struct MouseEvent
{
    unsigned char unknown[0x85];
    unsigned char value;
    void controlKeyGet(unsigned char* result) const;
};

void MouseEvent::controlKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeyGet

// @f4 0x142226dd0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:148
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeyGet {
struct TouchEvent
{
    unsigned char unknown[0x64];
    unsigned char value;
    void controlKeyGet(unsigned char* result) const;
};

void TouchEvent::controlKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeyGet

// @f4 0x142226de0  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:127
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeySet {
struct Record
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeySet

// @f4 0x142226df0  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:129
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeySet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ControlKey = 0x02 };

    void controlKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "controlKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::controlKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ControlKey;
    else
        flags &= ~Flag_ControlKey;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeySet

// @f4 0x142226e00  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:161
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeySet {
struct Record
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeySet

// @f4 0x142226e10  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:155
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeySet {
struct Record
{
    unsigned char unknown[0x64];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeySet

// @f4 0x142226e20  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:134
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeyGet {
struct GestureEvent
{
    unsigned char unknown[0x61];
    unsigned char value;
    void ctrlKeyGet(unsigned char* result) const;
};

void GestureEvent::ctrlKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeyGet

// @f4 0x142226e30  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:136
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeyGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CtrlKey = 0x02 };

    void ctrlKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "ctrlKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::ctrlKeyGet(bool& result)
{
    result = (flags & Flag_CtrlKey) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeyGet

// @f4 0x142226e40  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:168
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeyGet {
struct MouseEvent
{
    unsigned char unknown[0x85];
    unsigned char value;
    void ctrlKeyGet(unsigned char* result) const;
};

void MouseEvent::ctrlKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeyGet

// @f4 0x142226e50  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeyGet {
struct TouchEvent
{
    unsigned char unknown[0x61];
    unsigned char value;
    void ctrlKeyGet(unsigned char* result) const;
};

void TouchEvent::ctrlKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeyGet

// @f4 0x142226e60  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:141
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeySet {
struct Record
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeySet

// @f4 0x142226e70  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:142
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeySet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_CtrlKey = 0x02 };

    void ctrlKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "ctrlKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::ctrlKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_CtrlKey;
    else
        flags &= ~Flag_CtrlKey;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeySet

// @f4 0x142226e80  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeySet {
struct Record
{
    unsigned char unknown[0x85];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeySet

// @f4 0x142226e90  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:169
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeySet {
struct Record
{
    unsigned char unknown[0x61];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeySet

// @f4 0x142226ea0  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:91
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_currentTargetGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class Event
{
public:
    void currentTargetGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    fl::Object* currentTarget;
};

// src: STRING "currentTarget" (property getter of the ActionScript class flash.events.Event)
void Event::currentTargetGet(SPtr<fl::Object>& result)
{
    result.SetPtr(currentTarget);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_currentTargetGet

// @f4 0x142226eb0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:182
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaGet {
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
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaGet(unsigned long& result);
};

void Vector_uint::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaGet

// @f4 0x142226ec0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:189
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaSet {
struct Record
{
    unsigned char unknown[0x60];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaSet(Record* self, void*, long value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaSet

// @f4 0x142226ed0  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:68
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionGet {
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
namespace fl_events {

class FocusEvent
{
public:
    void directionGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method FocusEvent::directionGet() is not implemented"
void FocusEvent::directionGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method FocusEvent::directionGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionGet

// @f4 0x142226f00  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:75
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionSet {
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
namespace fl_events {

class FocusEvent
{
public:
    void directionSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method FocusEvent::directionSet() is not implemented"
void FocusEvent::directionSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method FocusEvent::directionSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionSet

// @f4 0x1422273d0  Scaleform/gfx/as3/obj/events/as3_obj_events_errorevent.cpp:51
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_errorIDGet {
struct ErrorEvent
{
    unsigned char unknown[0x68];
    unsigned errorID;
    void errorIDGet(unsigned* result) const;
};

void ErrorEvent::errorIDGet(unsigned* result) const
{
    *result = errorID;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_errorIDGet

// @f4 0x1422273e0  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_eventPhaseGet {
struct Event
{
    unsigned char unknown[0x58];
    unsigned value;
    void eventPhaseGet(unsigned* result) const;
};

void Event::eventPhaseGet(unsigned* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_eventPhaseGet

// @f4 0x142227a80  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:95
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingGet {
struct GeolocationEvent
{
    unsigned char unknown[0x90];
    unsigned __int64 heading;
    void headingGet(unsigned __int64* result) const;
};

void GeolocationEvent::headingGet(unsigned __int64* result) const
{
    *result = heading;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingGet

// @f4 0x142227a90  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:102
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingSet {
struct Value { unsigned char unknown[0x10]; uint64_t value; };
    struct GeolocationEvent { unsigned char unknown[0x90]; uint64_t value;
    void headingSet(const Value* source);
};

void GeolocationEvent::headingSet(const Value* result)
{
    value = result->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingSet

// @f4 0x142227aa0  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:109
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracyGet {
struct GeolocationEvent
{
    unsigned char unknown[0x78];
    unsigned __int64 hAccuracy;
    void horizontalAccuracyGet(unsigned __int64* result) const;
};

void GeolocationEvent::horizontalAccuracyGet(unsigned __int64* result) const
{
    *result = hAccuracy;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracyGet

// @f4 0x142227ab0  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:116
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracySet {
struct Value { unsigned char unknown[0x10]; uint64_t value; };
    struct GeolocationEvent { unsigned char unknown[0x78]; uint64_t value;
    void horizontalAccuracySet(const Value* source);
};

void GeolocationEvent::horizontalAccuracySet(const Value* result)
{
    value = result->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracySet

// @f4 0x142227ac0  Scaleform/gfx/as3/obj/events/as3_obj_events_netstatusevent.cpp:54
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoGet {
namespace Scaleform
{
// src: PC_PDB_2019 Pickable
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace GFx
{

// src: reasoned names for the string node data and reference count
class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode() throw();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node)
    {
        ++pNode->RefCount;
    }

    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* text) throw();

    ASString CreateString(const char* text)
    {
        return ASString(CreateStringNode(text));
    }
};

namespace AS3
{

// src: PC_PDB_2019 RefCountBaseGC, Pickable and SPtr
template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }

    void Release() const
    {
        if (RefCount & 0x003FFFFF)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const throw();

    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    void* pCollector;
    mutable unsigned RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr(Pickable<T> other) : pObject(other.GetPtr()) {}
    ~SPtr() { Release(); }

    T* operator->() const { return pObject; }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }

private:
    void Release()
    {
        if (pObject)
        {
            const uintptr_t tagged = reinterpret_cast<uintptr_t>(pObject);
            if (tagged & 1)
                pObject = reinterpret_cast<T*>(tagged - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class Value;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

// src: PC_PDB_2019 Value; reasoned names for the ownership flags and value payload
class Value
{
public:
    Value(const ASString& value) throw();
    ~Value()
    {
        if (GetKind() > kNumber)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

private:
    enum Kind { kNumber = 9 };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void ReleaseWeakRef() throw();

    unsigned Flags;
    uintptr_t Bonus;
    uintptr_t ValueData;
    uintptr_t ClosureData;
};

// src: PC_PDB_2019 SlotInfo, Traits and Object
class SlotInfo
{
public:
    enum Attribute { aNone = 0 };
};

class VM;
class Traits : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return *pVM; }

private:
    std::aligned_storage<0x58, 8>::type SlotStorage;
    VM* pVM;
};

class Object : public RefCountBaseGC<328>
{
public:
    void AddDynamicSlotValuePair(const ASString& name, const Value& value, SlotInfo::Attribute attr) throw();

    VM& GetVM() const { return pTraits->GetVM(); }

private:
    Traits* pTraits;

protected:
    std::aligned_storage<0x18, 8>::type DynamicSlots;
};

namespace Instances
{
namespace fl
{

class Object : public AS3::Object {};

} // namespace fl
} // namespace Instances

// src: PC_PDB_2019 StringManager and VM; reasoned names for the builtin strings
class StringManager
{
public:
    ASStringNode* CreateStringNode(const char* text) const { return pManager->CreateStringNode(text); }

private:
    ASStringNode* BuiltinStrings[65];
    ASStringManager* pManager;
};

class FlashUI;

class VM
{
public:
    virtual ~VM();
    Pickable<Instances::fl::Object> MakeObject() const throw();
    StringManager& GetStringManager() const { return *pStringManager; }

private:
    FlashUI* pUI;
    StringManager* pStringManager;
};

namespace Instances
{
namespace fl_events
{

// src: PC_PDB_2019 Event and NetStatusEvent
class Event : public fl::Object
{
protected:
    std::aligned_storage<0x18, 8>::type EventState;
};

class NetStatusEvent : public Event
{
public:
    void infoGet(SPtr<fl::Object>& result);

private:
    ASString Code;
    ASString Level;
};

// src: PC_PDB_2019 0x142227ac0
void NetStatusEvent::infoGet(SPtr<fl::Object>& result)
{
    SPtr<fl::Object> pobj(GetVM().MakeObject());
    const StringManager& stringManager = GetVM().GetStringManager();
    {
        Value code(Code);
        pobj->AddDynamicSlotValuePair(ASString(stringManager.CreateStringNode("code")), code, SlotInfo::aNone);
    }
    {
        Value level(Level);
        pobj->AddDynamicSlotValuePair(ASString(stringManager.CreateStringNode("level")), level, SlotInfo::aNone);
    }
    result = pobj;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoGet

// @f4 0x142227ed0  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:182
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_isDefaultPrevented {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class Event
{
public:
    enum { Flag_IsDefaultPreventedValue = 0x04 };

    void isDefaultPrevented(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    uint8_t flags;
};

// src: STRING "isDefaultPrevented" (method of the ActionScript class flash.events.Event)
void Event::isDefaultPrevented(bool& result)
{
    result = (flags & Flag_IsDefaultPreventedValue) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_isDefaultPrevented

// @f4 0x142227ee0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:176
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointGet {
struct TouchEvent
{
    unsigned char unknown[0xac];
    unsigned char ShiftKey;
    void isPrimaryTouchPointGet(unsigned char* result) const;
};

void TouchEvent::isPrimaryTouchPointGet(unsigned char* result) const
{
    *result = ShiftKey;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointGet

// @f4 0x142227ef0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:183
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointSet {
struct Record
{
    unsigned char unknown[0xac];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointSet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointSet

// @f4 0x142227f00  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:190
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void isRelatedObjectInaccessibleGet(bool& result);
};

// src: STRING "isRelatedObjectInaccessible" (property getter of the ActionScript class flash.events.TouchEvent)
void TouchEvent::isRelatedObjectInaccessibleGet(bool& result)
{
    result = false;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleGet

// @f4 0x142227f10  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:197
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleSet()
{
}

// @f4 0x142227f20  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:82
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeGet {
struct FocusEvent
{
    unsigned char unknown[0x64];
    unsigned KeyCode;
    void keyCodeGet(unsigned* result) const;
};

void FocusEvent::keyCodeGet(unsigned* result) const
{
    *result = KeyCode;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeGet

// @f4 0x142227f30  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:149
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeGet {
struct KeyboardEvent
{
    unsigned char unknown[0x68];
    unsigned value;
    void keyCodeGet(unsigned* result) const;
};

void KeyboardEvent::keyCodeGet(unsigned* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeGet

// @f4 0x142227f40  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:89
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeSet {
struct Record
{
    unsigned char unknown[0x64];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeSet(Record* self, void*, unsigned long value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeSet

// @f4 0x142227f50  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:155
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeSet {
struct Record
{
    unsigned char unknown[0x68];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeSet(Record* self, void*, unsigned long value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeSet

// @f4 0x142227f60  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationGet {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Key_Shift = 0x01, Key_Ctrl = 0x02, Key_Alt = 0x04, Key_Extended = 0x40 };
    enum { Location_Standard, Location_Left, Location_Right };

    void keyLocationGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t modifiers;
    uint8_t unk73;
    SInt32 location;
};

// src: STRING "keyLocation" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::keyLocationGet(UInt32& result)
{
    if (location < 0)
    {
        // not asked for yet: derived from the modifier keys
        if (modifiers & (Key_Shift | Key_Ctrl | Key_Alt))
            location = (modifiers & Key_Extended) ? Location_Right : Location_Left;
        else
            location = Location_Standard;
    }
    result = location;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationGet

// @f4 0x142227f90  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:176
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationSet {
struct Record
{
    unsigned char unknown[0x74];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationSet(Record* self, void*, unsigned long value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationSet

// @f4 0x142227fa0  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeGet {
struct GeolocationEvent
{
    unsigned char unknown[0x60];
    unsigned __int64 latitude;
    void latitudeGet(unsigned __int64* result) const;
};

void GeolocationEvent::latitudeGet(unsigned __int64* result) const
{
    *result = latitude;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeGet

// @f4 0x142227fb0  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:130
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeSet {
struct Value { unsigned char unknown[0x10]; uint64_t value; };
    struct GeolocationEvent { unsigned char unknown[0x60]; uint64_t value;
    void latitudeSet(const Value* source);
};

void GeolocationEvent::latitudeSet(const Value* result)
{
    value = result->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeSet

// @f4 0x142227fc0  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:73
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelGet {
// src: PC_PDB_2019 0x142227fc0
namespace Scaleform { namespace GFx {
struct ASStringNode { int pad[6]; int RefCount; void ReleaseNode(); };
struct ASString { ASStringNode* pNode; };
namespace AS3 { namespace Instances { namespace fl_events {
struct Event { char b[96]; };
struct StatusEvent : Event {
    ASString Code;
    ASString Level;
    void levelGet(ASString& result);
};
void StatusEvent::levelGet(ASString& result) {
    ASStringNode* n = Level.pNode;
    n->RefCount++;
    ASStringNode* old = result.pNode;
    if (--old->RefCount == 0) old->ReleaseNode();
    result.pNode = n;
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelGet

// @f4 0x142228000  Scaleform/gfx/as3/obj/events/as3_obj_events_statusevent.cpp:80
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelSet {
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

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class Event
    {
    public:
        virtual ~Event();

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
    };

    class StatusEvent : public Event
    {
    public:
        void levelSet(Value const& result, ASString const& value);

        ASString Code;
        ASString Level;
    };

    // src: PC_PDB_2019 0x142228000
    void StatusEvent::levelSet(Value const& result, ASString const& value)
    {
        Level = value;
    }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelSet

// @f4 0x142228030  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:148
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXGet {
namespace Scaleform {
template <class T> inline T TwipsToPixels(T x) { return T(x * 0.05); }
namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
class GestureEvent {
public:
    char pad[0x68];
    double LocalX;
    void localXGet(double& result);
    void InitLocalCoords();
};
// src: PC_PDB_2019 0x142228030
void GestureEvent::localXGet(double& result)
{
    InitLocalCoords();
    result = TwipsToPixels(LocalX);
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXGet

// @f4 0x142228070  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:196
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double localX;
};

// src: STRING "localX" (property getter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localXGet(double& result)
{
    result = localX * 0.05;   // twips to pixels
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXGet

// @f4 0x142228090  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:204
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXGet {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl_events
				{
					class TouchEvent
					{
					public:
						void localXGet(double& result);

					protected:
						void InitLocalCoords();

					public:
						uint8_t unk00[0x70];
						double LocalX;  // 70
					};

					// src: PC_PDB_2019 0x142228090
					void TouchEvent::localXGet(double& result)
					{
						InitLocalCoords();
						result = LocalX * 0.05;
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXGet

// @f4 0x1422280d0  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:156
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXSet {
// src: PC_PDB_2019 0x1422280d0
// GFx AS3 GestureEvent: setter for the local X coordinate, which the event stores in twips.
// The 2019 PDB names the twin TouchEvent::localXSet; this build's function is GestureEvent's
// (it calls GestureEvent::InitLocalCoords and writes LocalX at +0x68).

namespace Scaleform { namespace GFx { namespace AS3 {

// AS3 value; only passed by reference here.
class Value
{
public:
    unsigned long Flags;        // +0x00
    unsigned long long Bonus;   // +0x08
    void* Data;                 // +0x10
};

namespace Instances { namespace fl_events {

// Event state shared by the AS3 event classes.
class Event
{
public:
    unsigned char State[0x60];
};

class GestureEvent : public Event
{
public:
    void InitLocalCoords();
    void localXSet(Value const& result, double value);

    bool AltKey;        // +0x60
    bool CtrlKey;       // +0x61
    bool ShiftKey;      // +0x62
    bool CommandKey;    // +0x63
    bool ControlKey;    // +0x64
    double LocalX;      // +0x68
};

void GestureEvent::localXSet(Value const& result, double value)
{
    InitLocalCoords();
    LocalX = value * 20.0;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXSet

// @f4 0x142228100  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:203
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXSet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double localX;
};

// src: STRING "localX" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localXSet(const Value&, double value)
{
    localX = value * 20.0;   // pixels to twips
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXSet

// @f4 0x142228110  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:212
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXSet {
// src: PC_PDB_2019 0x142228110
// TouchEvent::localXSet: refresh the local coordinates, then store the value scaled to twips.
void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_InitLocalCoords(void *self);

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXSet(char *self, const void *result, double value)
{
	Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_InitLocalCoords(self);
	*reinterpret_cast<double *>(self + 0x70) = value * 20.0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXSet

// @f4 0x142228140  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:164
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYGet {
// src: PC_PDB_2019 0x142228140 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class GestureEvent
                    {
                    public:
                        void localYGet(double& result);
                        // src: PC_PDB_2019 0x142222370
                        void InitLocalCoords();

                        uint8_t unknown000[0x70];
                        double LocalY;
                    };

                    void GestureEvent::localYGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYGet

// @f4 0x142228180  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:210
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYGet {
    struct MouseEvent { unsigned char unknown[0x78]; double value;
    void localYGet(double* result) const;
};

void MouseEvent::localYGet(double* result) const
{
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYGet

// @f4 0x1422281a0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:220
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYGet {
// src: PC_PDB_2019 0x1422281a0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                    public:
                        void localYGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x142222850
                        void InitLocalCoords();

                        uint8_t unknown000[0x78];
                        double LocalY;
                    };

                    void TouchEvent::localYGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYGet

// @f4 0x1422281e0  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:172
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYSet {
// Scaleform AS3 event objects live in the player's action-script object heap.
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An action-script value: a flag word, an 8-byte bonus slot and an 8-byte payload.
class Value
{
public:
    unsigned Flags;             // 0x00
    unsigned unk04;             // 0x04
    unsigned long long Bonus;   // 0x08
    unsigned long long v;       // 0x10
};

namespace Instances {
namespace fl_events {

// Gesture events own the helper that fills in the local coordinates from the
// stage coordinates; touch events call it instead of duplicating the maths.
class GestureEvent
{
public:
    void InitLocalCoords();
};

// src: PC_PDB_2019 0x1422281e0
class TouchEvent
{
public:
    unsigned long long unk00;   // 0x00
    unsigned long long unk08;   // 0x08
    unsigned long long unk10;   // 0x10
    unsigned long long unk18;   // 0x18
    unsigned long long unk20;   // 0x20
    unsigned long long unk28;   // 0x28
    unsigned long long unk30;   // 0x30
    unsigned long long unk38;   // 0x38
    unsigned long long unk40;   // 0x40
    unsigned long long unk48;   // 0x48
    unsigned long long unk50;   // 0x50
    unsigned long long unk58;   // 0x58
    unsigned long long unk60;   // 0x60
    unsigned long long unk68;   // 0x68
    double LocalY;              // 0x70
    double unk78;               // 0x78
    double unk80;               // 0x80
    double unk88;               // 0x88
    double unk90;               // 0x90
    double unk98;               // 0x98
    unsigned long long unkA0;   // 0xA0
    long TouchPointID;          // 0xA8
    bool PrimaryPoint;          // 0xAC
    bool LocalInitialized;      // 0xAD

    void localYSet(Value const& result, double value);
};

void TouchEvent::localYSet(Value const& result, double value)
{
    // Both classes derive from Event, so the shared helper operates on this object.
    reinterpret_cast<GestureEvent*>(this)->InitLocalCoords();

    // Action script works in pixels, the event records twips.
    LocalY = value * 20.0;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYSet

// @f4 0x142228210  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:217
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYSet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void localYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    double localY;
};

// src: STRING "localY" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::localYSet(const Value&, double value)
{
    localY = value * 20.0;   // pixels to twips
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYSet

// @f4 0x142228220  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:228
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYSet {
// src: PC_PDB_2019 0x142228220
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::localYSet
// The setter refreshes the cached local coordinates, then stores the Y value
// converted to twips (20 twips per pixel).

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    uint8_t pad[32];
};

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void localYSet(Value const& result, double value);

protected:
    void InitLocalCoords();

private:
    uint8_t pad[0x78];
    double LocalY;
};

void TouchEvent::localYSet(Value const& result, double value)
{
    InitLocalCoords();
    LocalY = value * 20.0;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYSet

// @f4 0x142228250  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:137
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeGet {
struct GeolocationEvent
{
    unsigned char unknown[0x68];
    unsigned __int64 longitude;
    void longitudeGet(unsigned __int64* result) const;
};

void GeolocationEvent::longitudeGet(unsigned __int64* result) const
{
    *result = longitude;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeGet

// @f4 0x142228260  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:144
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeSet {
struct Value { unsigned char unknown[0x10]; uint64_t value; };
    struct GeolocationEvent { unsigned char unknown[0x68]; uint64_t value;
    void longitudeSet(const Value* source);
};

void GeolocationEvent::longitudeSet(const Value* result)
{
    value = result->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeSet

// @f4 0x142228270  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:73
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXGet {
// src: PC_PDB_2019 0x142228270 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class TransformGestureEvent
                    {
                    public:
                        void offsetXGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x142222c50
                        void InitLocalCoords();

                        uint8_t unknown000[0xa0];
                        double LocalOffsetX;
                    };

                    void TransformGestureEvent::offsetXGet(double& result)
                    {
                        InitLocalCoords();
                        result = LocalOffsetX * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXGet

// @f4 0x1422282b0  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:81
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXSet {
struct TransformGestureEvent
{
    uint8_t unk00[0xa0];
    double LocalOffsetX;
    void offsetXSet(double x, double y);
};

void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_InitLocalCoords(TransformGestureEvent* object, double x, double y);

void TransformGestureEvent::offsetXSet(double result, double value)
{
    Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_InitLocalCoords(this, result, value);
    LocalOffsetX = value * 20.0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXSet

// @f4 0x1422282f0  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:89
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYGet {
struct TransformGestureEvent
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t Type;
    uint64_t CurrentTarget;
    uint64_t Target;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t LocalX;
    uint64_t LocalY;
    uint64_t StageX;
    uint64_t StageY;
    uint64_t unk88;
    uint64_t OffsetX;
    uint64_t OffsetY;
    uint64_t LocalOffsetX;
    double LocalOffsetY;
    void offsetYGet(double* out);
};

void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_InitLocalCoords(TransformGestureEvent* state, double* out);

void TransformGestureEvent::offsetYGet(double* result)
{
    Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_InitLocalCoords(this, result);
    *result = LocalOffsetY * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYGet

// @f4 0x142228330  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYSet {
struct TransformGestureEvent
{
    uint8_t unk00[0xa8];
    double LocalOffsetY;
    void offsetYSet(float weight, double seconds);
};

void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_InitLocalCoords(TransformGestureEvent* state, float weight, double seconds);

void TransformGestureEvent::offsetYSet(float result, double value)
{
    Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_InitLocalCoords(this, result, value);
    LocalOffsetY = value * 20.0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYSet

// @f4 0x142228370  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:180
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseGet {
extern "C" {
extern const char* phases[];
void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* creator, const char* name, size_t length, uint32_t flags);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint64_t unk00;
    void* manager;
    uint64_t unk10;
    int32_t refCount;
};

struct ASStringManager
{
    uint64_t unk00[13];
    ASStringNode emptyNode;
    uint64_t unk88[48];
    void* creator;
};

struct ASStringManagerHolder
{
    uint64_t unk00;
    uint64_t unk08;
    ASStringManager* manager;
};

struct ASStringData
{
    uint64_t unk00[16];
    ASStringManagerHolder* holder;
};

class ASString
{
public:
    ASStringNode* node;
};

namespace AS3 { namespace Instances { namespace fl_events {

class GestureEvent
{
    uint64_t unk00[5];
    ASStringData* data;
    uint64_t unk30[11];
    int32_t phase;

public:
    void phaseGet(ASString& result);
};

// src: PC_PDB_2019 0x142228370
void GestureEvent::phaseGet(ASString& result)
{
    const char* name = phases[static_cast<int64_t>(phase)];
    if (name != 0)
    {
        void* creator = data->holder->manager->creator;
        size_t length = strlen(name);
        ASStringNode* node = static_cast<ASStringNode*>(Scaleform_GFx_ASStringManager_CreateConstStringNode(creator, name, length, 0));
        node->refCount += 2;
        ASStringNode* oldNode = result.node;
        if (--oldNode->refCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
        }
        result.node = node;
        if (--node->refCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
    }
    else
    {
        ASStringNode* oldNode = result.node;
        ASStringManager* mgr = static_cast<ASStringManager*>(oldNode->manager);
        ASStringNode* node = &mgr->emptyNode;
        ++node->refCount;
        oldNode = result.node;
        if (--oldNode->refCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
        }
        result.node = node;
    }
}

}}} }}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseGet

// @f4 0x142228420  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:193
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseSet {
struct ASString { ASStringNode* pNode; };
class GestureEvent
{
public:
    char unk00[0x88];
    int Phase;
    void phaseSet(const void* result, const ASString& value);
};
// src: PC_PDB_2019 0x142228420
void GestureEvent::phaseSet(const void* result, const ASString& value)
{
    ASStringNode* n = value.pNode;
    if ((char*)n == (char*)n->pManager + 0x68) { Phase = 0; return; }
    const char* s = n->pData;
    if (!strcmp(s, "all")) Phase = 1;
    else if (!strcmp(s, "begin")) Phase = 2;
    else if (!strcmp(s, "end")) Phase = 3;
    else if (!strcmp(s, "update")) Phase = 4;
    else Phase = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseSet

// @f4 0x142228510  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:236
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureGet {
// src: PC_PDB_2019 0x142228510
//
// TouchEvent::pressureGet: hands the event's pressure value to the caller's
// out parameter. The event's base classes are not modelled here, so the value is
// reached by the offset it sits at.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class TouchEvent
{
public:
	void pressureGet(double& result);
};

void TouchEvent::pressureGet(double& result)
{
	double* pPressure = (double*)(this + 0xa0);
	result = *pPressure;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureGet

// @f4 0x142228520  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:243
struct Transform
{
    uint8_t unk00[0xa0];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureSet(Transform* self, double unused, double value)
{
    self->value = value;
}

// @f4 0x142228530  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:189
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_preventDefault {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

namespace Instances { namespace fl_events {

struct Event
{
    uint8_t unknown000[0x5c];
    uint8_t flags;
};

}}}}}

void Scaleform_GFx_AS3_Instances_fl_events_Event_preventDefault(Scaleform::GFx::AS3::Instances::fl_events::Event* object, const Scaleform::GFx::AS3::Value& result)
{
    if ((object->flags & 2) != 0)
        object->flags |= 4;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_preventDefault

// @f4 0x142228540  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:152
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_AS3_Obj_Events_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_AS3_Obj_Events_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_AS3_Obj_Events_All

// @f4 0x142228560  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:96
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr {
struct InteractiveObject
{
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint32_t RefCount;
};

struct SPtr
{
    InteractiveObject* pObject;
};

struct Event
{
    uint64_t field0;
    uint8_t pad8[0x50];
    uint64_t field58;
};

struct FocusEvent
{
    Event base;
    bool ShiftKey;
    uint32_t KeyCode;
    SPtr RelatedObj;

    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr(SPtr& result);
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(InteractiveObject*);

void FocusEvent::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr(SPtr& result)
{
    if (&RelatedObj != &result)
    {
        if (RelatedObj.pObject != 0)
        {
            RelatedObj.pObject->RefCount = (RelatedObj.pObject->RefCount + 1U) & 0x8fbfffffU;
        }
        if (result.pObject != 0)
        {
            if (((uintptr_t)result.pObject & 1U) != 0)
            {
                result.pObject = (InteractiveObject*)((uint8_t*)result.pObject - 1);
            }
            else if ((result.pObject->RefCount & 0x3fffffU) != 0)
            {
                InteractiveObject* oldObject = result.pObject;
                result.pObject->RefCount = result.pObject->RefCount - 1U;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldObject);
            }
        }
        result.pObject = RelatedObj.pObject;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr

// @f4 0x1422285e0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:338
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_AS3_Obj_Events_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_AS3_Obj_Events_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_AS3_Obj_Events_All

// @f4 0x142228600  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:224
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_SPtr {
struct InteractiveObject
{
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint32_t RefCount;
};

struct SPtr
{
    InteractiveObject* pObject;
};

struct Event
{
    uint64_t field0;
    uint8_t pad8[0x50];
    uint64_t field58;
};

struct MouseEvent
{
    Event base;
    bool ShiftKey;
    uint32_t KeyCode;
    SPtr RelatedObj;

    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr(SPtr& result);
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(InteractiveObject*);

void MouseEvent::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr(SPtr& result)
{
    if (&RelatedObj != &result)
    {
        if (RelatedObj.pObject != 0)
        {
            RelatedObj.pObject->RefCount = (RelatedObj.pObject->RefCount + 1U) & 0x8fbfffffU;
        }
        if (result.pObject != 0)
        {
            if (((uintptr_t)result.pObject & 1U) != 0)
            {
                result.pObject = (InteractiveObject*)((uint8_t*)result.pObject - 1);
            }
            else if ((result.pObject->RefCount & 0x3fffffU) != 0)
            {
                InteractiveObject* oldObject = result.pObject;
                result.pObject->RefCount = result.pObject->RefCount - 1U;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldObject);
            }
        }
        result.pObject = RelatedObj.pObject;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_SPtr

// @f4 0x142228680  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:387
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_AS3_Obj_Events_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_AS3_Obj_Events_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_AS3_Obj_Events_All

// @f4 0x1422286a0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:250
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_SPtr {
struct InteractiveObject
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint32_t RefCount;
};

struct TouchEvent
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t Type;
    uint64_t CurrentTarget;
    uint64_t Target;
    uint64_t unk58;
    uint64_t unk60;
    InteractiveObject* ptr;
    void relatedObjectGet(InteractiveObject** target);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(InteractiveObject* object);

void TouchEvent::relatedObjectGet(InteractiveObject** result)
{
    InteractiveObject* const* slot = &ptr;
    if (slot == result)
        return;

    InteractiveObject* old = ptr;
    if (old != 0)
        old->RefCount = (old->RefCount + 1) & 0x8fbfffff;

    InteractiveObject* incoming = *result;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *result = (InteractiveObject*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->RefCount & 0x3fffff) != 0)
        {
            incoming->RefCount = incoming->RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(incoming);
        }
    }

    *result = ptr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_SPtr

// @f4 0x142228720  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:103
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectSet {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectSet(Binding* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectSet
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228730  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:230
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectSet {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectSet(Binding* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectSet
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228740  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:257
#pragma push_macro("F4_GFX_SPTR_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectSet {
#ifndef F4_GFX_SPTR_DECL
#define F4_GFX_SPTR_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
template<class T> class SPtr { public: SPtr& SetPtr(T*); };
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display { class InteractiveObject; } } } } }
struct Binding { unsigned char unknown[0x68]; Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> value; };

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectSet(Binding* self, void*, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject* value)
{
    self->value.SetPtr(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectSet
#pragma pop_macro("F4_GFX_SPTR_DECL")

// @f4 0x142228750  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:310
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_removeEventListener {

struct ASString;
struct Element;
struct Object2;
struct Region;
struct EventDispatcher;

int64_t Scaleform_HashSetBase_findIndexCore_fl_events(Region** slots, ASString* context, uint64_t mask);
bool Scaleform_GFx_AS3_Value_IsValidWeakRef(uint64_t* value);
bool Scaleform_GFx_AS3_StrictEqual(uint64_t* value, void* arg);
void Scaleform_ArrayBase_RemoveAt_fl_events(Container*,uint64_t);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_OnRemoveEventListener(EventDispatcher* state, ASString* context, bool flag, uint64_t count);

struct ASStringNode {
    uint64_t pData;
    uint64_t pManager;
    uint64_t pLower;
    uint32_t unk18;
    uint32_t flags;
};

struct ASString {
    ASStringNode* filter;
};

struct Element {
    uint64_t unk00;
    uint64_t field08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Object2 {
    Element* elements;
    uint64_t count;
};

struct Object {
    uint64_t unk00;
    Object2* collection;
    uint64_t unk10;
};

struct Region {
    uint64_t unk00;
    uint64_t mask;
    uint64_t unk10;
    Object entries[1];
};

struct EventDispatcher {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t VMRef;
    Region** pImpl_pObject;
    void removeEventListener(void* unused, ASString* context, void* listener, bool flag);
};

void EventDispatcher::removeEventListener(void* result, ASString* type, void* listener, bool useCapture)
{
    Region** slot = pImpl_pObject;
    if (!slot)
        return;
    if (!useCapture)
        ++slot;
    Region* region = *slot;
    if (!region)
        return;

    uint64_t mask = type->filter->flags & region->mask;
    int64_t index = Scaleform_HashSetBase_findIndexCore_fl_events(slot, type, mask);
    if (index < 0)
        return;

    Object* entry = &region->entries[index];
    if (!entry)
        return;
    Object2** slot2 = &entry->collection;
    if (!slot2)
        return;
    Object2* collection = *slot2;

    uint64_t count = collection->count;
    for (uint64_t i = 0; i < count; ++i)
    {
        Element* element = &collection->elements[i];
        if (Scaleform_GFx_AS3_Value_IsValidWeakRef(&element->field08) && Scaleform_GFx_AS3_StrictEqual(&element->field08, listener))
        {
            Scaleform_ArrayBase_RemoveAt_fl_events((Container*)collection, i);
            Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_OnRemoveEventListener(this, type, useCapture, collection->count);
            break;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_removeEventListener

// @f4 0x142228870  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:105
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationGet {
struct TransformGestureEvent
{
    unsigned char unknown[0xc0];
    unsigned __int64 Rotation;
    void rotationGet(unsigned __int64* result) const;
};

void TransformGestureEvent::rotationGet(unsigned __int64* result) const
{
    *result = Rotation;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationGet

// @f4 0x142228880  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:112
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationSet {
struct Record
{
    unsigned char unknown[0xc0];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationSet

// @f4 0x142228890  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:119
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXGet {
struct TransformGestureEvent
{
    unsigned char unknown[0xb0];
    unsigned __int64 ScaleX;
    void scaleXGet(unsigned __int64* result) const;
};

void TransformGestureEvent::scaleXGet(unsigned __int64* result) const
{
    *result = ScaleX;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXGet

// @f4 0x1422288a0  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:126
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXSet {
struct Record
{
    unsigned char unknown[0xb0];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXSet

// @f4 0x1422288b0  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:133
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYGet {
struct TransformGestureEvent
{
    unsigned char unknown[0xb8];
    unsigned __int64 ScaleY;
    void scaleYGet(unsigned __int64* result) const;
};

void TransformGestureEvent::scaleYGet(unsigned __int64* result) const
{
    *result = ScaleY;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYGet

// @f4 0x1422288c0  Scaleform/gfx/as3/obj/events/as3_obj_events_transformgestureevent.cpp:140
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYSet {
struct Record
{
    unsigned char unknown[0xb8];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYSet

// @f4 0x1422288d0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_fl_events {
struct MemoryHeap {
    virtual void v0();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void* Alloc(uintptr_t size, const AllocInfo* info);
    virtual void TotalSize();
    virtual void Free(void* ptr);
    virtual void ShouldTrySmallBlockPools();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Alg_UpperBit(uintptr_t v);
struct ASStringNode; extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct ASStringNode { uint8_t unk00[0x18]; uint32_t refCount; uint32_t hashFlags; };
struct Val { ASStringNode* First; void* Second; };

struct Entry {
    intptr_t NextInChain;
    Val Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        ASStringNode* n = Value.First; if (--n->refCount == 0) { Scaleform_GFx_ASStringNode_ReleaseNode(n); }
        NextInChain = -2;
    }
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void Scaleform_HashSetBase_Clear_fl_events(HashSetBase* self);
extern void Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_Obj_Events_All(HashSetBase* self, void* pmemAddr, const Val& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x1422288d0
void HashSetBase::setRawCapacity(void* pheapAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear_fl_events(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);
    }

    HashSetBase newHash;
    newHash.pTable = 0;
    AllocInfo info;
    info.StatId = 0x144u;
    newHash.pTable = (TableType*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(Entry) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = (uintptr_t)e->Value.First->hashFlags;
                Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_Obj_Events_All(&newHash, pheapAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_fl_events

// @f4 0x142228a20  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:110
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeyGet {
struct FocusEvent
{
    unsigned char unknown[0x60];
    unsigned char ShiftKey;
    void shiftKeyGet(unsigned char* result) const;
};

void FocusEvent::shiftKeyGet(unsigned char* result) const
{
    *result = ShiftKey;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeyGet

// @f4 0x142228a30  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:211
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeyGet {
struct GestureEvent
{
    unsigned char unknown[0x62];
    unsigned char ShiftKey;
    void shiftKeyGet(unsigned char* result) const;
};

void GestureEvent::shiftKeyGet(unsigned char* result) const
{
    *result = ShiftKey;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeyGet

// @f4 0x142228a40  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:183
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeyGet {
struct KeyboardEvent
{
    unsigned char unknown[0x72];
    unsigned char value;
    void shiftKeyGet(unsigned char* result) const;
};

void KeyboardEvent::shiftKeyGet(unsigned char* result) const
{
    *result = value & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeyGet

// @f4 0x142228a50  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:237
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeyGet {
struct MouseEvent
{
    unsigned char unknown[0x86];
    unsigned char ShiftKey;
    void shiftKeyGet(unsigned char* result) const;
};

void MouseEvent::shiftKeyGet(unsigned char* result) const
{
    *result = ShiftKey;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeyGet

// @f4 0x142228a60  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:264
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeyGet {
struct TouchEvent
{
    unsigned char unknown[0x62];
    unsigned char value;
    void shiftKeyGet(unsigned char* result) const;
};

void TouchEvent::shiftKeyGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeyGet

// @f4 0x142228a70  Scaleform/gfx/as3/obj/events/as3_obj_events_focusevent.cpp:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeySet {
struct Record
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeySet

// @f4 0x142228a80  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:218
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeySet {
struct Record
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeySet

// @f4 0x142228a90  Scaleform/gfx/as3/obj/events/as3_obj_events_keyboardevent.cpp:189
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeySet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_ShiftKey = 0x01 };

    void shiftKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "shiftKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::shiftKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ShiftKey;
    else
        flags &= ~Flag_ShiftKey;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeySet

// @f4 0x142228aa0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:244
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeySet {
struct Record
{
    unsigned char unknown[0x86];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeySet

// @f4 0x142228ab0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:271
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeySet {
struct Record
{
    unsigned char unknown[0x62];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeySet(Record* self, void*, bool value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeySet

// @f4 0x142228ac0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:278
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXGet {
struct TouchEvent {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t Type;
    uint64_t CurrentTarget;
    uint64_t Target;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t RelatedObj;
    uint64_t LocalX;
    uint64_t LocalY;
    double SizeY;
    void sizeXGet(double* out);
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_InitLocalCoords(TouchEvent* self);

void TouchEvent::sizeXGet(double* result)
{
    Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_InitLocalCoords(this);
    double value = SizeY;
    value *= 0.05;
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXGet

// @f4 0x142228b00  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:286
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXSet {
// src: PC_PDB_2019 0x142228b00 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                    public:
                        void sizeXSet(const Value& result, double value);

                    protected:
                        // src: PC_PDB_2019 0x142222850
                        void InitLocalCoords();

                        uint8_t unknown000[0x80];
                        double SizeX;
                    };

                    void TouchEvent::sizeXSet(const Value& result, double value)
                    {
                        InitLocalCoords();
                        SizeX = value * 20.0;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXSet

// @f4 0x142228b40  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:294
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYGet {
struct TouchEvent {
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
    double value;
    void sizeYGet(double* out);
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_InitLocalCoords(TouchEvent* self, double* out);

void TouchEvent::sizeYGet(double* result)
{
    Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_InitLocalCoords(this, result);
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYGet

// @f4 0x142228b80  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:302
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYSet {
namespace Scaleform {
template <class T> inline T PixelsToTwips(T x) { return T(x * 20); }
namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl_events {
class TouchEvent {
public:
    char pad[0x88];
    double SizeY;
    void sizeYSet(const Value& result, double value);
protected:
    void InitLocalCoords();
};
// src: PC_PDB_2019 0x142228b80
void TouchEvent::sizeYSet(const Value& result, double value)
{
    InitLocalCoords();
    SizeY = PixelsToTwips(value);
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYSet

// @f4 0x142228bc0  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:151
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedGet {
struct GeolocationEvent
{
    unsigned char unknown[0x88];
    unsigned __int64 speed;
    void speedGet(unsigned __int64* result) const;
};

void GeolocationEvent::speedGet(unsigned __int64* result) const
{
    *result = speed;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedGet

// @f4 0x142228bd0  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:158
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedSet {
struct Value { unsigned char unknown[0x10]; uint64_t value; };
    struct GeolocationEvent { unsigned char unknown[0x88]; uint64_t value;
    void speedSet(const Value* source);
};

void GeolocationEvent::speedSet(const Value* result)
{
    value = result->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedSet

// @f4 0x142228be0  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:225
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageXGet {
    struct GestureEvent { unsigned char unknown[0x78]; double value;
    void stageXGet(double* result) const;
};

void GestureEvent::stageXGet(double* result) const
{
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageXGet

// @f4 0x142228d50  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:310
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageXGet {
    struct TouchEvent { unsigned char unknown[0x90]; double value;
    void stageXGet(double* result) const;
};

void TouchEvent::stageXGet(double* result) const
{
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageXGet

// @f4 0x142228d70  Scaleform/gfx/as3/obj/events/as3_obj_events_gestureevent.cpp:232
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageYGet {
    struct GestureEvent { unsigned char unknown[0x80]; double value;
    void stageYGet(double* result) const;
};

void GestureEvent::stageYGet(double* result) const
{
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageYGet

// @f4 0x142228ee0  Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent.cpp:317
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageYGet {
    struct TouchEvent { unsigned char unknown[0x98]; double value;
    void stageYGet(double* result) const;
};

void TouchEvent::stageYGet(double* result) const
{
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageYGet

// @f4 0x142228f00  Scaleform/gfx/as3/obj/events/as3_obj_events_applifecycleevent.cpp:52
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_statusGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances { namespace fl { class Object; } }
class Value
{
public:
    enum { Kind_Mask = 0x1F, Kind_FirstObject = 12, Kind_LastObject = 15 };

    bool IsObject() const
    {
        const uint32_t kind = flags & Kind_Mask;
        return kind >= Kind_FirstObject && kind <= Kind_LastObject;
    }
    Instances::fl::Object* GetObject() const { return pObject; }

    uint32_t flags;
    uint64_t unk08;
    Instances::fl::Object* pObject;     // 0x10
    uint64_t unk18;
};

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class AppLifecycleEvent
{
public:
    void statusGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    Value status;
};

// src: STRING "status" (property getter of the ActionScript class flash.events.AppLifecycleEvent)
void AppLifecycleEvent::statusGet(SPtr<fl::Object>& result)
{
    if (status.IsObject())
        result.SetPtr(status.GetObject());
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_statusGet

// @f4 0x142228f20  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:197
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_stopImmediatePropagation {
struct Event
{
    unsigned char unknown[0x5c];
    unsigned char value;
    void stopImmediatePropagation();
};

void Event::stopImmediatePropagation()
{
    value |= 0x10;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_stopImmediatePropagation

// @f4 0x142228f30  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:204
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_stopPropagation {
struct Event
{
    unsigned char unknown[0x5c];
    unsigned char value;
    void stopPropagation();
};

void Event::stopPropagation()
{
    value |= 8;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_stopPropagation

// @f4 0x142228f40  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:65
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXGet {
void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_InitLocalCoords(void* object, double* out);

struct PressAndTapGestureEvent {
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
    double value;
    void tapLocalXGet(double* out);
};

void PressAndTapGestureEvent::tapLocalXGet(double* result)
{
    Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_InitLocalCoords(this, result);
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXGet

// @f4 0x142228f80  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:73
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXSet {
struct PressAndTapGestureEvent {
    uint8_t unk00[0x90];
    double unk90;
    void tapLocalXSet(uint32_t result, double value);
};

void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_InitLocalCoords(PressAndTapGestureEvent* obj, uint32_t arg2, double value);

void PressAndTapGestureEvent::tapLocalXSet(uint32_t result, double value)
{
    Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_InitLocalCoords(this, result, value);
    unk90 = value * 20.0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXSet

// @f4 0x142228fc0  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:81
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYGet {
// src: PC_PDB_2019 0x142228fc0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    class PressAndTapGestureEvent
                    {
                    public:
                        void tapLocalYGet(double& result);

                    protected:
                        // src: PC_PDB_2019 0x1422225d0
                        void InitLocalCoords();

                        uint8_t unknown000[0x98];
                        double TapLocalY;
                    };

                    void PressAndTapGestureEvent::tapLocalYGet(double& result)
                    {
                        InitLocalCoords();
                        result = TapLocalY * 0.05;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYGet

// @f4 0x142229000  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:89
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYSet {

struct PressAndTapGestureEvent {
    uint8_t unk00[0x98];
    double TapLocalY;
    void tapLocalYSet(double first, double second);
};

void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_InitLocalCoords(PressAndTapGestureEvent* self, double first, double second);

void PressAndTapGestureEvent::tapLocalYSet(double result, double value)
{
    Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_InitLocalCoords(this, result, value);
    TapLocalY = value * 20.0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYSet

// @f4 0x142229040  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageXGet {
    struct PressAndTapGestureEvent { unsigned char unknown[0xa0]; double value;
    void tapStageXGet(double* result) const;
};

void PressAndTapGestureEvent::tapStageXGet(double* result) const
{
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageXGet

// @f4 0x142229060  Scaleform/gfx/as3/obj/events/as3_obj_events_pressandtapgestureevent.cpp:104
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageYGet {
    struct PressAndTapGestureEvent { unsigned char unknown[0xa8]; double value;
    void tapStageYGet(double* result) const;
};

void PressAndTapGestureEvent::tapStageYGet(double* result) const
{
    *result = value * 0.05;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageYGet

// @f4 0x142229080  Scaleform/gfx/as3/obj/events/as3_obj_events_event.cpp:103
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_targetGet {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class Event
{
public:
    void targetGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    fl::Object* target;
};

// src: STRING "target" (property getter of the ActionScript class flash.events.Event)
void Event::targetGet(SPtr<fl::Object>& result)
{
    result.SetPtr(target);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_targetGet

// @f4 0x142229090  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:54
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textGet {
// src: PC_PDB_2019 0x142229090
namespace Scaleform { namespace GFx {
struct ASStringNode { int pad[6]; int RefCount; void ReleaseNode(); };
struct ASString { ASStringNode* pNode; };
namespace AS3 { namespace Instances { namespace fl_events {
struct Event { char b[96]; };
struct TextEvent : Event {
    char pad2[16];
    ASString Text;
    void textGet(ASString& result);
};
void TextEvent::textGet(ASString& result) {
    ASStringNode* n = Text.pNode;
    n->RefCount++;
    ASStringNode* old = result.pNode;
    if (--old->RefCount == 0) old->ReleaseNode();
    result.pNode = n;
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textGet

// @f4 0x1422290d0  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:54
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textGet {
struct LocalRefCounted;


struct TextEvent
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t Type;
    uint64_t CurrentTarget;
    uint64_t Target;
    uint64_t unk58;
    ASStringNode* Text;
    void textGet(ASStringNode** slot);
};
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void TextEvent::textGet(ASStringNode** result)
{
    ASStringNode* incoming = Text;
    ++incoming->RefCount;

    ASStringNode* previous = *result;
    if (--previous->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textGet

// @f4 0x142229110  Scaleform/gfx/as3/obj/events/as3_obj_events_ioerrorevent.cpp:61
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textSet {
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

void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textSet(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* node = value.node;
    ++node->refCount;
    Scaleform::GFx::ASStringNode* previous = object->stringNode;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->stringNode = node;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textSet

// @f4 0x142229140  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.cpp:61
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textSet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* node;
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

struct StatusEvent
{
    uint8_t unknown000[0x60];
    ASString Code;
    ASString Level;
};

}}}}}

void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textSet(Scaleform::GFx::AS3::Instances::fl_events::StatusEvent* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* node = value.node;
    ++node->refCount;

    Scaleform::GFx::ASStringNode* previous = object->Code.node;
    --previous->refCount;
    if (previous->refCount == 0)
        previous->ReleaseNode();

    object->Code.node = node;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textSet

// @f4 0x142229170  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:107
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampGet {
struct AccelerometerEvent
{
    unsigned char unknown[0x78];
    unsigned __int64 timestamp;
    void timestampGet(unsigned __int64* result) const;
};

void AccelerometerEvent::timestampGet(unsigned __int64* result) const
{
    *result = timestamp;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampGet

// @f4 0x142229180  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:165
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampGet {
struct GeolocationEvent
{
    unsigned char unknown[0x98];
    unsigned __int64 timestamp;
    void timestampGet(unsigned __int64* result) const;
};

void GeolocationEvent::timestampGet(unsigned __int64* result) const
{
    *result = timestamp;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampGet

// @f4 0x142229190  Scaleform/gfx/as3/obj/events/as3_obj_events_accelerometerevent.cpp:114
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampSet {
struct Record
{
    unsigned char unknown[0x78];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampSet

// @f4 0x1422291a0  Scaleform/gfx/as3/obj/events/as3_obj_events_geolocationevent.cpp:172
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampSet {
struct Value { unsigned char unknown[0x10]; uint64_t value; };
    struct GeolocationEvent { unsigned char unknown[0x98]; uint64_t value;
    void timestampSet(const Value* source);
};

void GeolocationEvent::timestampSet(const Value* result)
{
    value = result->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampSet

// @f4 0x14222a810  Scaleform/gfx/as3/obj/events/as3_obj_events_imeevent.cpp:55
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_toString()
{
}
