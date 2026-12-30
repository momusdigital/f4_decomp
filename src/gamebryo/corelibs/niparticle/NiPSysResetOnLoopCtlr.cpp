// Functions of gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include "types/MemoryManager.h"
#include "types/NiRTTI.h"

// @f4 0x141c77d10  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:75
void NiTimeController_LoadBinary();

void NiPSysResetOnLoopCtlr_LoadBinary(void)
{
    NiTimeController_LoadBinary();
    return;
}

// @f4 0x141c77d20  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:80
void NiTimeController_LinkObject();

void NiPSysResetOnLoopCtlr_LinkObject(void)
{
    NiTimeController_LinkObject();
    return;
}

// @f4 0x141c77d30  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:85
void NiTimeController_RegisterStreamables();

void NiPSysResetOnLoopCtlr_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}

// @f4 0x141c77d40  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:90
void NiTimeController_SaveBinary();

void NiPSysResetOnLoopCtlr_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}

// @f4 0x141c77d50  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:95
void NiTimeController_IsEqual();

void NiPSysResetOnLoopCtlr_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}

// @f4 0x141c77d60  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:72
namespace ns_NiPSysResetOnLoopCtlr_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct TimeController
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t controllerId;
    uint16_t flags;
    float frequency;
    float phase;
    float startTime;
    float stopTime;
    float lastTime;
    float scaledTime;
    float currentTime;
    float previousTime;
    TimeController* next;
    void* target;
};

struct NiPSysResetOnLoopCtlr : TimeController
{
    float lastResetTime;
};

extern const void* NiPSysResetOnLoopCtlr_vftable[];
TimeController* NiTimeController_ctor(TimeController* controller);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

NiPSysResetOnLoopCtlr* NiPSysResetOnLoopCtlr_CreateObject()
{
    AllocationContextScope scope;
    scope.Enter(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiPSysResetOnLoopCtlr* controller = static_cast<NiPSysResetOnLoopCtlr*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysResetOnLoopCtlr), 0, false));
    if (controller)
    {
        NiTimeController_ctor(controller);
        controller->lastResetTime = -FLT_MAX;
        controller->vtable = NiPSysResetOnLoopCtlr_vftable;
    }
    scope.Leave();
    return controller;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_CreateObject

// @f4 0x141c77e10  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:25
namespace ns_NiPSysResetOnLoopCtlr_ctor {
struct NiPSysResetOnLoopCtlr
{
	void** pVtable;
	char pad08[0x40];
	unsigned int m_fLastScaledTime;
};
extern void* NiPSysResetOnLoopCtlr_vftable[];
void NiTimeController_ctor(NiPSysResetOnLoopCtlr* apThis);

NiPSysResetOnLoopCtlr* NiPSysResetOnLoopCtlr_ctor(NiPSysResetOnLoopCtlr* apThis)
{
	NiTimeController_ctor(apThis);
	apThis->pVtable = NiPSysResetOnLoopCtlr_vftable;
	apThis->m_fLastScaledTime = 0xff7fffff;
	return apThis;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_ctor

// @f4 0x141c77eb0  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:52
namespace ns_NiPSysResetOnLoopCtlr_TargetIsRequiredType {
struct Node;

struct NiObjectNET
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual Node* GetRTTI();
};

struct NiPSysResetOnLoopCtlr
{
    uint8_t unknown000[0x38];
    NiObjectNET* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiParticleSystem_ms_RTTI;

bool NiPSysResetOnLoopCtlr_TargetIsRequiredType(const NiPSysResetOnLoopCtlr* object)
{
    NiObjectNET* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiParticleSystem_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_TargetIsRequiredType

// @f4 0x141c77f00  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:72
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysResetOnLoopCtlr_CreateObject();

void CreateNS_NiPSysResetOnLoopCtlr_Create(void)
{
    NiPSysResetOnLoopCtlr_CreateObject();
    return;
}

// @f4 0x141c77f20
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*, int);

void* NiPSysResetOnLoopCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiTimeController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c77f80  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.h:26
namespace ns_NiPSysResetOnLoopCtlr_GetRTTI {
extern const NiRTTI NiPSysResetOnLoopCtlr_ms_RTTI;

class NiPSysResetOnLoopCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysResetOnLoopCtlr::GetRTTI() const
{
    return &NiPSysResetOnLoopCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_GetRTTI

// @f4 0x142af3be0  gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysResetOnLoopCtlr_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysResetOnLoopCtlr type by name.  src: STRING "NiPSysResetOnLoopCtlr"
void init_NiPSysResetOnLoopCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysResetOnLoopCtlr_ms_RTTI, "NiPSysResetOnLoopCtlr", &NiTimeController_ms_RTTI);
}
