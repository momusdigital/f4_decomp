// Functions of gamebryo/corelibs/nianimation/NiFloatExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "types/NiRTTI.h"
#include "types/NiFloatExtraData.h"

// @f4 0x141c257b0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:110
namespace ns_NiFloatExtraDataController_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiFloatExtraDataController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiExtraDataController_ctor(void* mem);
void NiExtraDataController_CopyMembers(void* self, void* prop, void* arg);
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
void* CreateGuardedProperty(void* self, void* kCloning) {
    Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (obj) {
        NiExtraDataController_ctor(obj);
        obj->vtbl = NiFloatExtraDataController_vftable;
    } else {
        obj = 0;
    }
    NiExtraDataController_CopyMembers(self, obj, kCloning);
    return obj;
}
}   // namespace ns_NiFloatExtraDataController_CreateClone

// @f4 0x141c25890  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:125
void NiExtraDataController_LoadBinary();

void NiFloatExtraDataController_LoadBinary(void)
{
    NiExtraDataController_LoadBinary();
    return;
}

// @f4 0x141c258a0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:130
void NiExtraDataController_LinkObject();

void NiFloatExtraDataController_LinkObject(void)
{
    NiExtraDataController_LinkObject();
    return;
}

// @f4 0x141c258b0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:135
void NiExtraDataController_RegisterStreamables();

void NiFloatExtraDataController_RegisterStreamables(void)
{
    NiExtraDataController_RegisterStreamables();
    return;
}

// @f4 0x141c258c0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:140
void NiExtraDataController_SaveBinary();

void NiFloatExtraDataController_SaveBinary(void)
{
    NiExtraDataController_SaveBinary();
    return;
}

// @f4 0x141c258d0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:145
void NiExtraDataController_IsEqual();

void NiFloatExtraDataController_IsEqual(void)
{
    NiExtraDataController_IsEqual();
    return;
}

// @f4 0x141c258e0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:122
namespace ns_NiFloatExtraDataController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiFloatExtraDataController_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiExtraDataController_ctor(void* obj);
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

// Allocates and initializes a NiFloatExtraDataController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiFloatExtraDataController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x60, 0, false);
    if (obj) {
        NiExtraDataController_ctor(obj);
        obj->vtbl = NiFloatExtraDataController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiFloatExtraDataController_CreateObject

// @f4 0x141c25990  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:30
namespace ns_NiFloatExtraDataController_ctor_BSFixedString {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiFloatExtraDataController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiFloatExtraDataController_ctor_BSFixedString();
};
// Base class constructor.
void NiExtraDataController_ctor_BSFixedString(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiFloatExtraDataController_ctor_BSFixedString()
{
    NiExtraDataController_ctor_BSFixedString(this);
    vftable = NiFloatExtraDataController_vftable;
    return this;
}
}   // namespace ns_NiFloatExtraDataController_ctor_BSFixedString

// @f4 0x141c259c0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:72
namespace ns_NiFloatExtraDataController_Update {
class NiObjectNET;

// src: Gamebryo (NiInterpolator: slot 44 Update for a float, slot 57 IsFloatValueSupported)
class NiInterpolator {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual bool v44(float time, NiObjectNET* target, float* value);
    virtual void v45();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void GuaranteeTimeRange();
    virtual void GetSequenceInterpolator();
    virtual void ResolveDependencies();
    virtual void SetUpDependencies();
    virtual bool AlwaysUpdate();
};

// src: modding community (NiFloatExtraData: the value at +0x18)
struct NiFloatExtraDataView {
    uint8_t unk00[0x18];
    float value;   // 18
};

// src: RTTI (.?AVNiFloatExtraDataController@@, an NiTimeController); the fields this function uses
struct NiFloatExtraDataController {
    uint8_t unk00[0x10];
    uint16_t m_uFlags;                         // 10 (bit 5: use the fixed time)
    uint8_t unk12[0x1e];
    float m_fScaledTime;                         // 30
    uint8_t unk34[4];
    NiObjectNET* m_pkTarget;                    // 38
    uint8_t unk40[8];
    NiInterpolator* m_spInterpolator; // 48
    uint8_t unk50[8];
    NiFloatExtraDataView* m_spExtraData;             // 58

    bool TestFlag(uint32_t bit) const throw() { return (m_uFlags >> bit) & 1; }
};

extern float NiInterpController_INVALID_TIME;   // the fixed time
bool NiTimeController_DontDoUpdate(NiFloatExtraDataController* controller, float time);   // NiTimeController::DontDoUpdate

// src: RTTI (slot 42 of NiFloatExtraDataController's vtable) and Gamebryo (Update): updates the extra data's float
// from the interpolator at the controller's time.
void Update(NiFloatExtraDataController* controller, const float& UpdateData)
{
    if (controller->TestFlag(5)) {
        controller->m_fScaledTime = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(controller, UpdateData)) {
        if (!controller->m_spInterpolator || !controller->m_spInterpolator->AlwaysUpdate()) {
            return;
        }
    }
    if (controller->m_spInterpolator) {
        float value;
        if (controller->m_spInterpolator->v44(controller->m_fScaledTime, controller->m_pkTarget, &value) && controller->m_spExtraData) {
            controller->m_spExtraData->value = value;
        }
    }
}
}   // namespace ns_NiFloatExtraDataController_Update

// @f4 0x141c25a50  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:39
namespace ns_NiFloatExtraDataController_CreatePoseInterpolator {
struct NiFloatExtraDataController;
struct Type1_58;

struct NiFloatExtraDataController
{
	char pad00[0x58];
	Type1_58* m_spExtraData;
};

struct Type1_58
{
	char pad00[0x18];
	float f18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void NiFloatInterpolator_ctor_float(unsigned __int64, float);

void NiFloatExtraDataController_CreatePoseInterpolator(NiFloatExtraDataController* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
	if (r1)
	{
	NiFloatInterpolator_ctor_float(r1, apThis->m_spExtraData->f18);
	return;
	}
}
}   // namespace ns_NiFloatExtraDataController_CreatePoseInterpolator

// @f4 0x141c25ac0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:48
namespace ns_NiFloatExtraDataController_SynchronizePoseInterpolator {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

extern const NiRTTI NiFloatInterpolator_ms_RTTI;

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

__forceinline bool IsKindOf(const NiRTTI* rtti, const NiRTTI* target) {
    for (; rtti; rtti = rtti->baseRTTI) {
        if (rtti == target) {
            return true;
        }
    }
    return false;
}

__forceinline NiObject* DynamicCast(NiObject* object) {
    if (!object) {
        return 0;
    }
    bool isKind = IsKindOf(object->GetRTTI(), &NiFloatInterpolator_ms_RTTI);
    return isKind ? object : 0;
}

void NiFloatInterpolator_SetPoseValue(NiObject* extraData, float value);

struct FloatInterpolatorData {
    uint8_t unk00[0x18];
    float value;
};

struct NiFloatExtraDataController {
    void NiFloatExtraDataController_SynchronizePoseInterpolator(NiObject* target);

    uint8_t unk00[0x58];
    FloatInterpolatorData* data;
};

// Applies the controller's value to the target's float extra data.
void NiFloatExtraDataController::NiFloatExtraDataController_SynchronizePoseInterpolator(NiObject* pkInterp) {
    NiFloatInterpolator_SetPoseValue(DynamicCast(pkInterp), data->value);
}
}   // namespace ns_NiFloatExtraDataController_SynchronizePoseInterpolator

// @f4 0x141c25b30  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:63
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendFloatInterpolator_ctor_bool(void* slot, uint8_t flag, float value, uint8_t extra);

void NiFloatExtraDataController_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendFloatInterpolator_ctor_bool(slot, flag, value, extra);
}

// @f4 0x141c25ba0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:34
namespace ns_NiFloatExtraDataController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiFloatExtraDataController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiFloatExtraDataController_ctor();
};
// Base class constructor.
void NiExtraDataController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiFloatExtraDataController_ctor()
{
    NiExtraDataController_ctor(this);
    vftable = NiFloatExtraDataController_vftable;
    return this;
}
}   // namespace ns_NiFloatExtraDataController_ctor

// @f4 0x141c25bd0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:100
namespace ns_NiFloatExtraDataController_InterpolatorIsCorrectType {
// NiFloatExtraDataController_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class NiInterpolator {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();  // 178
};

struct NiFloatExtraDataController {
    uint64_t unk00;  // 00

    void NiFloatExtraDataController_InterpolatorIsCorrectType(NiInterpolator* a_object);
};

void NiFloatExtraDataController::NiFloatExtraDataController_InterpolatorIsCorrectType(NiInterpolator* pkInterpolator)
{
    pkInterpolator->IsFloatValueSupported();
}
}   // namespace ns_NiFloatExtraDataController_InterpolatorIsCorrectType

// @f4 0x141c25bf0  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:122
void NiFloatExtraDataController_CreateObject();

void CreateNS_NiFloatExtraDataController_Create(void)
{
    NiFloatExtraDataController_CreateObject();
    return;
}

// @f4 0x141c25c00
void NiExtraDataController_dtor();

void NiFloatExtraDataController_dtor(void)
{
    NiExtraDataController_dtor();
    return;
}

// @f4 0x141c25c10
namespace ns_NiFloatExtraDataController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraDataController_dtor(void*, int);

void* NiFloatExtraDataController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiExtraDataController_dtor(apArg1, apArg2);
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
}   // namespace ns_NiFloatExtraDataController_scalar_deleting_dtor

// @f4 0x141c25d00  gamebryo/corelibs/nianimation/NiFloatExtraDataController.h:23
namespace ns_NiFloatExtraDataController_GetRTTI {
extern const NiRTTI NiFloatExtraDataController_ms_RTTI;

class NiFloatExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatExtraDataController::GetRTTI() const
{
    return &NiFloatExtraDataController_ms_RTTI;
}
}   // namespace ns_NiFloatExtraDataController_GetRTTI

// @f4 0x141c25d10  gamebryo/corelibs/nimain/NiFloatExtraData.inl:32
namespace ns_NiFloatExtraData_GetValue {
struct NiFloatExtraData {
    void* f000; void* f008; void* f010;
    float m_fValue;
    float GetValue();
};

// src: reasoned - float accessor at offset 0x18
float NiFloatExtraData::GetValue()
{
    return m_fValue;
}
}   // namespace ns_NiFloatExtraData_GetValue

// @f4 0x141c25d20  gamebryo/corelibs/nimain/NiFloatExtraData.inl:37

// src: reasoned - float accessor at offset 0x18
void NiFloatExtraData::SetValue(float value)
{
    m_fValue = value;
}

// @f4 0x141c25d30  gamebryo/corelibs/nimain/nismartpointer.h:191
namespace ns_NiPointer_NiExtraData_getPtr {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t NiPointer_NiExtraData_getPtr(const Object* object)
{
    return object->value;
}
}   // namespace ns_NiPointer_NiExtraData_getPtr

// @f4 0x142af0c30  gamebryo/corelibs/nianimation/NiFloatExtraDataController.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatExtraDataController_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatExtraDataController type by name.  src: STRING "NiFloatExtraDataController"
void init_NiFloatExtraDataController_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatExtraDataController_ms_RTTI, "NiFloatExtraDataController", &NiExtraDataController_ms_RTTI);
}
