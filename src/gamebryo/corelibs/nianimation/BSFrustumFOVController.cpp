// Functions of gamebryo/corelibs/nianimation/BSFrustumFOVController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "shared/NiFrustum.h"
#include "types/NiStream.h"
#include "types/NiFloatInterpController.h"
#include "types/BSFrustumFOVController.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"
#include "types/NiRTTI.h"

// @f4 0x141c4a720  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:70
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* BSFrustumFOVController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~Tls() {
        etMemContextS = prev;
    }
};

struct Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = BSFrustumFOVController_vftable;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}

// @f4 0x141c4a800  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:86
// src: PC_PDB_2019 0x141c4a800



// src: PC_PDB_2019 0x141c4a800
void BSFrustumFOVController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);
}

// @f4 0x141c4a810  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:91
void NiFloatInterpController_LinkObject();

void BSFrustumFOVController_LinkObject(void)
{
    NiFloatInterpController_LinkObject();
    return;
}

// @f4 0x141c4a820  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:96
void NiFloatInterpController_RegisterStreamables();

void BSFrustumFOVController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}

// @f4 0x141c4a830  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:101
void NiFloatInterpController_SaveBinary();

void BSFrustumFOVController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}

// @f4 0x141c4a840  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:106
void NiFloatInterpController_IsEqual();

void BSFrustumFOVController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}

// @f4 0x141c4a850  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:82
namespace ns_BSFrustumFOVController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* BSFrustumFOVController_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a BSFrustumFOVController instance under TLS tag 0x74.
// src: reasoned name
void* Create_BSFrustumFOVController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = BSFrustumFOVController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_BSFrustumFOVController_CreateObject

// @f4 0x141c4a900  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:24
namespace ns_BSFrustumFOVController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSFrustumFOVController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSFrustumFOVController_ctor();
};
// Base class constructor.
void NiFloatInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSFrustumFOVController_ctor()
{
    NiFloatInterpController_ctor(this);
    vftable = BSFrustumFOVController_vftable;
    return this;
}
}   // namespace ns_BSFrustumFOVController_ctor

// @f4 0x141c4a930  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:39
namespace ns_BSFrustumFOVController_Update {
extern const float NiInterpController_INVALID_TIME;

class NiInterpolator;
struct InterpolatorMethods {
    void* objectAndInterpolation[44];
    bool (*UpdateFloat)(NiInterpolator*, float, NiCamera*, float&);
    void* channelOperations[12];
    bool (*AlwaysUpdate)(NiInterpolator*);
};
class NiInterpolator {
public:
    InterpolatorMethods* methods;
};
class NiTimeController {
public:
    virtual ~NiTimeController();
    unsigned refCount, objectFlags;
    unsigned short m_uFlags;
    float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
    float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
    NiCamera* m_pkTarget;
    NiTimeController* m_spNext;
};
class BSFrustumFOVController : public NiTimeController {
    NiInterpolator* m_spInterpolator;
public:
    virtual void Update(NiUpdateData& UpdateData);
};
extern bool NiTimeController_DontDoUpdate(NiTimeController *self, float fTime);
extern void NiCamera_SetViewFrustum(NiCamera *self, NiFrustum const& kFrustum);

// src: PC_PDB_2019 0x141c4a930
void BSFrustumFOVController::Update(NiUpdateData& UpdateData)
{
    if (static_cast<unsigned char>(m_uFlags >> 5) & 1)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (NiTimeController_DontDoUpdate(this, UpdateData.fTime) &&
             (!m_spInterpolator || !m_spInterpolator->methods->AlwaysUpdate(m_spInterpolator)))
        return;

    float ftanFOV;
    if (m_spInterpolator && m_spInterpolator->methods->UpdateFloat(
            m_spInterpolator, m_fScaledTime, m_pkTarget, ftanFOV)) {
        NiCamera* camera = m_pkTarget;
        NiFrustum newFrustum = camera->m_kViewFrustum;
        newFrustum.m_fLeft = -ftanFOV;
        newFrustum.m_fRight = ftanFOV;
        newFrustum.m_fTop = ftanFOV * 0.75f;
        newFrustum.m_fBottom = ftanFOV * -0.75f;
        NiCamera_SetViewFrustum(camera, newFrustum);
    }
}
}   // namespace ns_BSFrustumFOVController_Update

// @f4 0x141c4aa70  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:28
namespace ns_BSFrustumFOVController_InterpTargetIsCorrectType {
class BSFrustumFOVController;
// addr: 0x141c4aa70
// src: reasoned from disassembly - RTTI base-class chain membership test

struct Rtti {
    void* name;
    Rtti* base;
};

struct NiObjectNET {
    virtual void vf0() = 0;
    virtual void DeleteThis() = 0;
    virtual Rtti* rtti() = 0;
};

extern Rtti NiCamera_ms_RTTI;

bool BSFrustumFOVController_InterpTargetIsCorrectType(const BSFrustumFOVController* self, NiObjectNET* pkTarget)
{
    if (!pkTarget)
        return false;
    Rtti* t = pkTarget->rtti();
    while (t) {
        if (t == &NiCamera_ms_RTTI)
            return true;
        t = t->base;
    }
    return false;
}
}   // namespace ns_BSFrustumFOVController_InterpTargetIsCorrectType

// @f4 0x141c4aac0  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:33
namespace ns_BSFrustumFOVController_GetTargetFloatValue {
// The camera object holding the field of view.  src: reasoned name
struct Camera {
    uint8_t m_pad000[0x164];
    float m_fField164;   // +0x164
};

// The controller that owns the camera.  src: RTTI (BSFrustumFOVController)
struct BSFrustumFOVController {
    uint8_t m_pad00[0x38];
    Camera* m_pField38;  // +0x38
};

// The angle scale.  src: data in the executable
extern "C" float real_40000000;

// Writes the controller's vertical half-angle.  src: RTTI (BSFrustumFOVController,
// virtual function slot 64)
void BSFrustumFOVController_GetTargetFloatValue(BSFrustumFOVController* self, float* fValue)
{
    Camera* pCamera = self->m_pField38;
    *fValue = atanf(pCamera->m_fField164) * real_40000000;
}
}   // namespace ns_BSFrustumFOVController_GetTargetFloatValue

// @f4 0x141c4ab00  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:82
// Same code as 0x14019c020 (matched). Original name unknown.
void BSFrustumFOVController_CreateObject();

void CreateNS_BSFrustumFOVController_Create(void)
{
    BSFrustumFOVController_CreateObject();
    return;
}

// @f4 0x141c4ab10
namespace ns_BSFrustumFOVController_dtor {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiTimeController_dtor(void* apThis);

void BSFrustumFOVController_dtor(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace ns_BSFrustumFOVController_dtor

// @f4 0x141c4ab40
namespace ns_BSFrustumFOVController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVBSFrustumFOVController@@); the reference it holds at +0x48
struct BSFrustumFOVControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiRefObject* member;  // 48
};

// src: RTTI (slot 0 of BSFrustumFOVController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSFrustumFOVControllerDtorView* object, unsigned int flags)
{
    NiRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSFrustumFOVController_scalar_deleting_dtor

// @f4 0x141c4abb0  gamebryo/corelibs/nianimation/BSFrustumFOVController.h:22
namespace ns_BSFrustumFOVController_GetRTTI {
extern const NiRTTI BSFrustumFOVController_ms_RTTI;

class BSFrustumFOVController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFrustumFOVController::GetRTTI() const
{
    return &BSFrustumFOVController_ms_RTTI;
}
}   // namespace ns_BSFrustumFOVController_GetRTTI

// @f4 0x142af1eb0  gamebryo/corelibs/nianimation/BSFrustumFOVController.cpp:16
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFrustumFOVController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFrustumFOVController type by name.  src: STRING "BSFrustumFOVController"
void init_BSFrustumFOVController_ms_RTTI()
{
    NiRTTI_ctor(&BSFrustumFOVController_ms_RTTI, "BSFrustumFOVController", &NiFloatInterpController_ms_RTTI);
}
