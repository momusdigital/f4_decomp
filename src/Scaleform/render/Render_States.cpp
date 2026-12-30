// Functions of Scaleform/render/Render_States in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ConstructedObject.h"
#include "enums/Scaleform_Render.h"

// @f4 0x142326220  Scaleform/render/Render_States.cpp:108
namespace ns_Scaleform_Render_FilterState_ctor {
extern "C" void* Scaleform_Render_FilterState_InterfaceImpl;
extern "C" void Scaleform_Render_FilterSet_Freeze(void* self);

struct FilterState {
    void* pInterface;
    void* pData;
};

extern "C" FilterState* Scaleform_Render_FilterState_ctor(FilterState* self, void* filters)
{
    self->pInterface = &Scaleform_Render_FilterState_InterfaceImpl;
    self->pData = filters;
    void** vtbl = reinterpret_cast<void**>(Scaleform_Render_FilterState_InterfaceImpl);
    typedef void (*VFunc)(void*, void*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[1]);
    func(&Scaleform_Render_FilterState_InterfaceImpl, filters, nullptr);
    Scaleform_Render_FilterSet_Freeze(filters);
    return self;
}
}   // namespace ns_Scaleform_Render_FilterState_ctor

// @f4 0x142326270  Scaleform/render/Render_States.h:122
namespace ns_Scaleform_Render_MaskNodeState_Interface_ctor {
struct Interface;

struct Interface
{
	char* p0;
};

extern char Scaleform_Render_MaskNodeState_Interface_vftable[];
void Scaleform_Render_StateData_Interface_ctor(Interface*, unsigned int);

Interface* Scaleform_Render_MaskNodeState_Interface_ctor(Interface* apThis)
{
	Scaleform_Render_StateData_Interface_ctor(apThis, Scaleform::Render::State_MaskNode);
	apThis->p0 = Scaleform_Render_MaskNodeState_Interface_vftable;
	return apThis;
}
}   // namespace ns_Scaleform_Render_MaskNodeState_Interface_ctor

// @f4 0x1423262a0  Scaleform/render/Render_States.h:204
namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_ctor {
struct Interface;

struct Interface
{
	char* p0;
};

extern char Scaleform_Render_OrigScale9ParentState_Interface_vftable[];
void Scaleform_Render_StateData_Interface_ctor(Interface*, unsigned int);

Interface* Scaleform_Render_OrigScale9ParentState_Interface_ctor(Interface* apThis)
{
	Scaleform_Render_StateData_Interface_ctor(apThis, Scaleform::Render::State_OrigScale9Parent);
	apThis->p0 = Scaleform_Render_OrigScale9ParentState_Interface_vftable;
	return apThis;
}
}   // namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_ctor

// @f4 0x1423262d0  Scaleform/render/Render_StateBag.h:114
namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_ctor {
// Base constructor of the object.
void Scaleform_Render_StateData_Interface_ctor(ConstructedObject* object);

extern const char Scaleform_Render_StateData_Interface_RefCountImpl_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_Render_StateData_Interface_RefCountImpl_ctor(ConstructedObject* object)
{
    Scaleform_Render_StateData_Interface_ctor(object);
    object->vtable = &Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    return object;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_ctor

// @f4 0x142326300  Scaleform/render/Render_StateBag.h:103
namespace ns_Scaleform_Render_StateData_Interface_Value_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_Render_StateData_Interface_Value_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_Render_StateData_Interface_Value_ctor();
};
// Base class constructor.
void Scaleform_Render_StateData_Interface_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_Render_StateData_Interface_Value_ctor()
{
    Scaleform_Render_StateData_Interface_ctor(this);
    vftable = Scaleform_Render_StateData_Interface_Value_vftable;
    return this;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_Value_ctor

// @f4 0x142326330  Scaleform/render/Render_StateBag.h:206
struct Scaleform_Render_State_ctor_Struct {
    void* unk00;
    void* unk08;
};

extern "C" Scaleform_Render_State_ctor_Struct* Scaleform_Render_State_ctor(Scaleform_Render_State_ctor_Struct* self, void* i, void* data)
{
    void* r10 = data;
    void* r9 = i;
    self->unk00 = i;
    self->unk08 = data;
    if (i != nullptr) {
        void** vtable = *reinterpret_cast<void***>(i);
        typedef void (*VFunc)(void*, void*, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[1]);
        func(r9, r10, nullptr);
    }
    return self;
}

// @f4 0x1423263d0
namespace ns_Scaleform_Render_MaskNodeState_Interface_scalar_deleting_dtor {
extern void* Scaleform_Render_StateData_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_MaskNodeState_Interface_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_StateData_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_MaskNodeState_Interface_scalar_deleting_dtor

// @f4 0x142326400
namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_scalar_deleting_dtor {
extern void* Scaleform_Render_StateData_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_OrigScale9ParentState_Interface_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_StateData_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_scalar_deleting_dtor

// @f4 0x142326430
namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_scalar_deleting_dtor {
extern void* Scaleform_Render_StateData_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_StateData_Interface_RefCountImpl_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_StateData_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_scalar_deleting_dtor

// @f4 0x142326460
namespace ns_Scaleform_Render_StateData_Interface_Value_scalar_deleting_dtor {
extern void* Scaleform_Render_StateData_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_StateData_Interface_Value_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_StateData_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_Value_scalar_deleting_dtor

// @f4 0x142326490  Scaleform/render/Render_States.cpp:87
void Scaleform_Render_MaskNodeState_Interface_AddRef(uint64_t self, uint64_t data, uint64_t b)
{
    if (!(static_cast<uint32_t>(b) == 1)) {
        *reinterpret_cast<uint64_t*>(data + 0x8) = (*reinterpret_cast<const uint64_t*>(data + 0x8) + 1);
    }
}

// @f4 0x1423264a0  Scaleform/render/Render_States.cpp:71
void Scaleform_Render_OrigScale9ParentState_Interface_AddRef(uint64_t self, uint64_t data, uint64_t b)
{
    if (!(static_cast<uint32_t>(b) == 1)) {
        *reinterpret_cast<uint64_t*>(data + 0x8) = (*reinterpret_cast<const uint64_t*>(data + 0x8) + 1);
    }
}

// @f4 0x1423264b0  Scaleform/render/Render_StateBag.h:117
extern void Scaleform_RefCountImpl_AddRef(void* value);

void Scaleform_Render_StateData_Interface_RefCountImpl_AddRef(void*, void* value)
{
    Scaleform_RefCountImpl_AddRef(value);
}

// @f4 0x1423264c0  Scaleform/render/Render_StateBag.h:105
// Does nothing (an empty override or callback).
void Scaleform_Render_StateData_Interface_Value_AddRef()
{
}

// @f4 0x1423264d0  Scaleform/render/Render_States.cpp:123
class PinnedArrayAllocator;
void Scaleform_Render_FilterSet_GetFilter(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void Scaleform_Render_FilterState_GetFilter();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::Scaleform_Render_FilterState_GetFilter()
{
    Scaleform_Render_FilterSet_GetFilter(allocator);
}

// @f4 0x1423264e0  Scaleform/render/Render_States.cpp:118
uint32_t Scaleform_Render_FilterSet_GetFilterCount(void* object);

// Reasoned: Scaleform_Render_FilterSet_GetFilterCount of the object at 0x08, widened.
struct Scaleform_Render_FilterState_GetFilterCount_Owner
{
    uint64_t Scaleform_Render_FilterState_GetFilterCount() const;

    uint64_t unk00;
    void*    object; // 0x08
};

uint64_t Scaleform_Render_FilterState_GetFilterCount_Owner::Scaleform_Render_FilterState_GetFilterCount() const
{
    return Scaleform_Render_FilterSet_GetFilterCount(object);
}

// @f4 0x142326500  Scaleform/render/Render_States.cpp:113
// Stand-in for the object whose pointer field at offset 8 this accessor returns.
struct Unk {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored at offset 8 of the object.
void* Scaleform_Render_FilterState_GetFilters(Unk* obj) {
    return obj->unk08;
}

// @f4 0x142326510  Scaleform/render/Render_States.cpp:27
// Does nothing (an empty override or callback).
void Scaleform_Render_StateData_InitDefaultStates_ForceLink()
{
}

// @f4 0x142326520  Scaleform/render/Render_States.cpp:36
// True for the values 2, 7, 13 and 14.  src: reasoned name
// What the values stand for is not known yet.
bool IsInValueSet2_7_13_14(unsigned int value)
{
    switch (value) {
    case 2:
    case 7:
    case 13:
    case 14:
        return true;
    default:
        return false;
    }
}

// @f4 0x142326540  Scaleform/render/Render_States.cpp:92
namespace ns_Scaleform_Render_MaskNodeState_Interface_Release {
struct Object
{
    uint8_t unknown000[8];
    uint64_t refCount;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(Object* object);

void Scaleform_Render_MaskNodeState_Interface_Release(void* owner, Object* data, uint32_t b)
{
    if (b != 1)
    {
        if (--data->refCount == 0)
            Scaleform_Render_ContextImpl_Entry_destroyHelper(data);
    }
}
}   // namespace ns_Scaleform_Render_MaskNodeState_Interface_Release

// @f4 0x142326560  Scaleform/render/Render_States.cpp:76
namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_Release {
void Scaleform_Render_ContextImpl_Entry_destroyHelper(void *object);

void Scaleform_Render_OrigScale9ParentState_Interface_Release(void *, void *data, int b) {
  if (b == 1) {
    return;
  }
  uint64_t *count =
      reinterpret_cast<uint64_t *>(static_cast<char *>(data) + 8);
  --*count;
  if (*count == 0) {
    Scaleform_Render_ContextImpl_Entry_destroyHelper(data);
  }
}
}   // namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_Release

// @f4 0x142326580  Scaleform/render/Render_StateBag.h:121
void Scaleform_RefCountImpl_Release(void* object); // releases a reference

// Reasoned: releases the object unless the mode is 2 (the owner is not used).
struct Scaleform_Render_StateData_Interface_RefCountImpl_Release_Owner
{
    void Scaleform_Render_StateData_Interface_RefCountImpl_Release(void* object, int32_t mode);
};

void Scaleform_Render_StateData_Interface_RefCountImpl_Release_Owner::Scaleform_Render_StateData_Interface_RefCountImpl_Release(void* object, int32_t mode)
{
    if (mode != 2)
        Scaleform_RefCountImpl_Release(object);
}

// @f4 0x142326590  Scaleform/render/Render_StateBag.h:106
// Does nothing (an empty override or callback).
void Scaleform_Render_StateData_Interface_Value_Release()
{
}

// @f4 0x142b24670  Scaleform/render/Render_States.cpp:33
namespace ns_init_Scaleform_Render_BlendState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_Value_vftable[];
extern void* Scaleform_Render_BlendState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_BlendState_InterfaceImpl();

void init_Scaleform_Render_BlendState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_BlendState_InterfaceImpl, Scaleform::Render::State_BlendMode);
    Scaleform_Render_BlendState_InterfaceImpl = Scaleform_Render_StateData_Interface_Value_vftable;
    atexit_atonexit(atexit_Scaleform_Render_BlendState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_BlendState_InterfaceImpl

// @f4 0x142b246b0  Scaleform/render/Render_States.cpp:102
namespace ns_init_Scaleform_Render_FilterState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_FilterState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_FilterState_InterfaceImpl();

void init_Scaleform_Render_FilterState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_FilterState_InterfaceImpl, Scaleform::Render::State_Filter);
    Scaleform_Render_FilterState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_FilterState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_FilterState_InterfaceImpl

// @f4 0x142b246f0  Scaleform/render/Render_States.cpp:98
extern unsigned char Scaleform_Render_StateData_Interface_Value_vftable[];
extern void* Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl();

void init_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl, Scaleform::Render::State_Internal_MaskOwner);
    Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl = Scaleform_Render_StateData_Interface_Value_vftable;
    atexit_atonexit(atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl);
}

// @f4 0x142b24730  Scaleform/render/Render_States.cpp:84
namespace ns_init_Scaleform_Render_MaskNodeState_InterfaceImpl {
extern unsigned char Scaleform_Render_MaskNodeState_Interface_vftable[];
extern void* Scaleform_Render_MaskNodeState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_MaskNodeState_InterfaceImpl();

void init_Scaleform_Render_MaskNodeState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_MaskNodeState_InterfaceImpl, Scaleform::Render::State_MaskNode);
    Scaleform_Render_MaskNodeState_InterfaceImpl = Scaleform_Render_MaskNodeState_Interface_vftable;
    atexit_atonexit(atexit_Scaleform_Render_MaskNodeState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_MaskNodeState_InterfaceImpl

// @f4 0x142b24770  Scaleform/render/Render_States.cpp:105
namespace ns_init_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_OrigNodeBoundsState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl();

void init_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_OrigNodeBoundsState_InterfaceImpl, Scaleform::Render::State_OrigNodeBounds);
    Scaleform_Render_OrigNodeBoundsState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl

// @f4 0x142b247b0  Scaleform/render/Render_States.cpp:81
namespace ns_init_Scaleform_Render_OrigScale9ParentState_InterfaceImpl {
extern unsigned char Scaleform_Render_OrigScale9ParentState_Interface_vftable[];
extern void* Scaleform_Render_OrigScale9ParentState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl();

void init_Scaleform_Render_OrigScale9ParentState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_OrigScale9ParentState_InterfaceImpl, Scaleform::Render::State_OrigScale9Parent);
    Scaleform_Render_OrigScale9ParentState_InterfaceImpl = Scaleform_Render_OrigScale9ParentState_Interface_vftable;
    atexit_atonexit(atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_OrigScale9ParentState_InterfaceImpl

// @f4 0x142b247f0  Scaleform/render/Render_States.cpp:64
namespace ns_init_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl();

void init_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl, Scaleform::Render::State_ProjectionMatrix3D);
    Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl

// @f4 0x142b24830  Scaleform/render/Render_States.cpp:58
namespace ns_init_Scaleform_Render_Scale9State_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_Scale9State_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_Scale9State_InterfaceImpl();

void init_Scaleform_Render_Scale9State_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_Scale9State_InterfaceImpl, Scaleform::Render::State_Scale9);
    Scaleform_Render_Scale9State_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_Scale9State_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_Scale9State_InterfaceImpl

// @f4 0x142b24870  Scaleform/render/Render_States.cpp:67
namespace ns_init_Scaleform_Render_UserDataState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_UserDataState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_UserDataState_InterfaceImpl();

void init_Scaleform_Render_UserDataState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_UserDataState_InterfaceImpl, Scaleform::Render::State_UserData);
    Scaleform_Render_UserDataState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_UserDataState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_UserDataState_InterfaceImpl

// @f4 0x142b248b0  Scaleform/render/Render_States.cpp:61
namespace ns_init_Scaleform_Render_ViewMatrix3DState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_ViewMatrix3DState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl();

void init_Scaleform_Render_ViewMatrix3DState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_ViewMatrix3DState_InterfaceImpl, Scaleform::Render::State_ViewMatrix3D);
    Scaleform_Render_ViewMatrix3DState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_ViewMatrix3DState_InterfaceImpl

// @f4 0x142b248f0  Scaleform/render/Render_States.cpp:24
extern unsigned char Scaleform_Render_StateData_Interface_Value_vftable[];
extern void* Scaleform_Render_StateNone_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_StateNone_InterfaceImpl();

void init_Scaleform_Render_StateNone_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_StateNone_InterfaceImpl, Scaleform::Render::State_None);
    Scaleform_Render_StateNone_InterfaceImpl = Scaleform_Render_StateData_Interface_Value_vftable;
    atexit_atonexit(atexit_Scaleform_Render_StateNone_InterfaceImpl);
}

// @f4 0x142c01850
namespace ns_atexit_Scaleform_Render_BlendState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_BlendState_InterfaceImpl;

void atexit_Scaleform_Render_BlendState_InterfaceImpl()
{
    Scaleform_Render_BlendState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_BlendState_InterfaceImpl

// @f4 0x142c01860
namespace ns_atexit_Scaleform_Render_FilterState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_FilterState_InterfaceImpl;

void atexit_Scaleform_Render_FilterState_InterfaceImpl()
{
    Scaleform_Render_FilterState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_FilterState_InterfaceImpl

// @f4 0x142c01870
namespace ns_atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl;

void atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl()
{
    Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl

// @f4 0x142c01880
namespace ns_atexit_Scaleform_Render_MaskNodeState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_MaskNodeState_InterfaceImpl;

void atexit_Scaleform_Render_MaskNodeState_InterfaceImpl()
{
    Scaleform_Render_MaskNodeState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_MaskNodeState_InterfaceImpl

// @f4 0x142c01890
namespace ns_atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_OrigNodeBoundsState_InterfaceImpl;

void atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl()
{
    Scaleform_Render_OrigNodeBoundsState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl

// @f4 0x142c018a0
namespace ns_atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_OrigScale9ParentState_InterfaceImpl;

void atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl()
{
    Scaleform_Render_OrigScale9ParentState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl

// @f4 0x142c018b0
namespace ns_atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl;

void atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl()
{
    Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl

// @f4 0x142c018c0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_Scale9State_InterfaceImpl;

void atexit_Scaleform_Render_Scale9State_InterfaceImpl()
{
    Scaleform_Render_Scale9State_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}

// @f4 0x142c018d0
namespace ns_atexit_Scaleform_Render_UserDataState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_UserDataState_InterfaceImpl;

void atexit_Scaleform_Render_UserDataState_InterfaceImpl()
{
    Scaleform_Render_UserDataState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_UserDataState_InterfaceImpl

// @f4 0x142c018e0
namespace ns_atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_ViewMatrix3DState_InterfaceImpl;

void atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl()
{
    Scaleform_Render_ViewMatrix3DState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl

// @f4 0x142c018f0
namespace ns_atexit_Scaleform_Render_StateNone_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_StateNone_InterfaceImpl;

void atexit_Scaleform_Render_StateNone_InterfaceImpl()
{
    Scaleform_Render_StateNone_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_StateNone_InterfaceImpl
