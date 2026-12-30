// Functions of gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "shared/RefCounted.h"
#include "types/NiBoolTimelineInterpolator.h"
#include "types/NiRTTI.h"

// @f4 0x141c348d0  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:152
void NiBoolInterpolator_LoadBinary();

void NiBoolTimelineInterpolator_LoadBinary(void)
{
    NiBoolInterpolator_LoadBinary();
    return;
}

// @f4 0x141c348e0  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:157
void NiBoolInterpolator_LinkObject();

void NiBoolTimelineInterpolator_LinkObject(void)
{
    NiBoolInterpolator_LinkObject();
    return;
}

// @f4 0x141c348f0  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:162
void NiBoolInterpolator_RegisterStreamables();

void NiBoolTimelineInterpolator_RegisterStreamables(void)
{
    NiBoolInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c34900  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:167
void NiBoolInterpolator_SaveBinary();

void NiBoolTimelineInterpolator_SaveBinary(void)
{
    NiBoolInterpolator_SaveBinary();
    return;
}

// @f4 0x141c34910  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:172
void NiBoolInterpolator_IsEqual();

void NiBoolTimelineInterpolator_IsEqual(void)
{
    NiBoolInterpolator_IsEqual();
    return;
}

// @f4 0x141c34920  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:148
namespace ns_NiBoolTimelineInterpolator_CreateObject {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};


extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiBoolTimelineInterpolator_vftable[];
extern __declspec(thread) int etMemContextS;
void NiBoolInterpolator_ctor_NiBoolData(void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_CreateObject()
{
    ContextGuard guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiBoolTimelineInterpolator* obj = (NiBoolTimelineInterpolator*)MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
    if (obj)
    {
        NiBoolInterpolator_ctor_NiBoolData(obj, 0);
        ((void**)obj)[0] = NiBoolTimelineInterpolator_vftable;
        obj->m_uiPreviousIdx = 0;
        obj->m_bPreviousValue = 0;
        return obj;
    }
    return obj;
}
}   // namespace ns_NiBoolTimelineInterpolator_CreateObject

// @f4 0x141c349e0  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:26
namespace ns_NiBoolTimelineInterpolator_ctor_NiBoolData {
extern "C" uint8_t NiBoolTimelineInterpolator_vftable[];

extern "C" void NiBoolInterpolator_ctor_NiBoolData(void* self);

// src: RTTI (??_7NiBoolTimelineInterpolator@@6B@)
struct NiBoolTimelineInterpolator
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[0x28];
    uint32_t m_uField30;  // 0x30
    uint8_t m_uField34;   // 0x34
};

// src: reasoned name — initialises the interpolator.
NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_ctor_NiBoolData(NiBoolTimelineInterpolator* self)
{
    NiBoolInterpolator_ctor_NiBoolData(self);
    self->m_pVtable = NiBoolTimelineInterpolator_vftable;
    self->m_uField30 = 0;
    self->m_uField34 = 0;
    return self;
}
}   // namespace ns_NiBoolTimelineInterpolator_ctor_NiBoolData

// @f4 0x141c34a20  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:32
namespace ns_NiBoolTimelineInterpolator_ctor_bool {
struct NiBoolTimelineInterpolator
{
	void** pVtable;
	char pad08[0x28];
	unsigned int m_uiPreviousIdx;
	unsigned char m_bPreviousValue;
};
extern void* NiBoolTimelineInterpolator_vftable[];
void NiBoolInterpolator_ctor_bool(NiBoolTimelineInterpolator* apThis);

NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_ctor_bool(NiBoolTimelineInterpolator* apThis)
{
	NiBoolInterpolator_ctor_bool(apThis);
	apThis->pVtable = NiBoolTimelineInterpolator_vftable;
	apThis->m_uiPreviousIdx = 0;
	apThis->m_bPreviousValue = 0;
	return apThis;
}
}   // namespace ns_NiBoolTimelineInterpolator_ctor_bool

// @f4 0x141c34c20  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:148
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolTimelineInterpolator_CreateObject();

void CreateNS_NiBoolTimelineInterpolator_Create(void)
{
    NiBoolTimelineInterpolator_CreateObject();
    return;
}

// @f4 0x141c34c30
extern "C" {
    void NiKeyBasedInterpolator_dtor(void* param);
}


struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void NiBoolTimelineInterpolator_dtor(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    NiKeyBasedInterpolator_dtor(self);
}

// @f4 0x141c34c60
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiKeyBasedInterpolator_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiBoolTimelineInterpolator_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiKeyBasedInterpolator_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141c34cd0  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.h:22
namespace ns_NiBoolTimelineInterpolator_GetRTTI {
extern const NiRTTI NiBoolTimelineInterpolator_ms_RTTI;

class NiBoolTimelineInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolTimelineInterpolator::GetRTTI() const
{
    return &NiBoolTimelineInterpolator_ms_RTTI;
}
}   // namespace ns_NiBoolTimelineInterpolator_GetRTTI

// @f4 0x141c34ce0  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.h:35
void NiInterpolator_Update();

void NiBoolTimelineInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c34cf0  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.h:38
void NiInterpolator_Update_NiColorA();

void NiBoolTimelineInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c34d00  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.h:37
void NiInterpolator_Update_NiPoint3();

void NiBoolTimelineInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c34d10  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.h:39
void NiInterpolator_Update_NiQuatTransform();

void NiBoolTimelineInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c34d20  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.h:36
void NiInterpolator_Update_NiQuaternion();

void NiBoolTimelineInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x142af15b0  gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolTimelineInterpolator_ms_RTTI;
extern TypeInfo NiBoolInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolTimelineInterpolator type by name.  src: STRING "NiBoolTimelineInterpolator"
void init_NiBoolTimelineInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolTimelineInterpolator_ms_RTTI, "NiBoolTimelineInterpolator", &NiBoolInterpolator_ms_RTTI);
}
