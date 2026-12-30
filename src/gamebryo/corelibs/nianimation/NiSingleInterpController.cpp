// Functions of gamebryo/corelibs/nianimation/NiSingleInterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiInterpolator.h"
#include "types/NiTimeController.h"
#include "types/NiStream.h"
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "types/NiInterpController.h"

// @f4 0x141c1f7e0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:101
uint64_t NiInterpController_CopyMembers();
uint64_t NiObject_CreateSharedClone(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1f7e0_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiSingleInterpController_CopyMembers(uint64_t self, uint64_t pkDest, uint64_t kCloning)
{
    const uint64_t callResult241 = NiInterpController_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    if (!(value291 == 0)) {
        const uint64_t callResult411 = NiObject_CreateSharedClone(value291, kCloning);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(pkDest + 0x48);
        if (!(value461 == callResult411)) {
            if (!(callResult411 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult411)->value);
            }
            *reinterpret_cast<uint64_t*>(pkDest + 0x48) = callResult411;
            if (!(value461 == 0)) {
                const uint32_t atomicValue731 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value461)->value));
                if (!(atomicValue731 != 0)) {
                    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value461);
                    const uint64_t callResult821 = reinterpret_cast<DispatchInterface141c1f7e0_52*>(value461)->Invoke();
                    return callResult821;
                } else {
                    return callResult411;
                }
            } else {
                return callResult411;
            }
        } else {
            return callResult411;
        }
    } else {
        return callResult241;
    }
}

// @f4 0x141c1f850  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:126
namespace ns_NiSingleInterpController_LoadBinary {
// Reads a single-interpolator controller: its base class's data, then the link to its interpolator.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;



class NiStream
{
public:
    NiObject* NiStream_ResolveLinkID();   // the next linked object of the stream being loaded
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiObject
{
public:
    void NiInterpController_LoadBinary(NiStream& stream);   // NiInterpController::LoadBinary, the base class's own
};


// src: RTTI (NiSingleInterpController); the field as the NIF format names it (NifTools nif.xml).
class NiSingleInterpController : public NiInterpController
{
public:
    void NiSingleInterpController_LoadBinary(NiStream& stream);

    unsigned char unknown010[0x38];
    NiPointer<NiInterpolator> interpolator;
};

void NiSingleInterpController::NiSingleInterpController_LoadBinary(NiStream& kStream)
{
    NiInterpController::NiInterpController_LoadBinary(kStream);
    interpolator = static_cast<NiInterpolator*>(kStream.NiStream_ResolveLinkID());
}
}   // namespace ns_NiSingleInterpController_LoadBinary

// @f4 0x141c1f8b0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:133
void NiInterpController_LinkObject();

void NiSingleInterpController_LinkObject(void)
{
    NiInterpController_LinkObject();
    return;
}

// @f4 0x141c1f8c0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:138
struct SceneObject;
struct UpdateContext;

typedef void (*UpdateCallback)(SceneObject* object, UpdateContext* context);

struct SceneDispatch
{
    void (*objectOperations[29])();
    UpdateCallback update;
};

struct SceneObject
{
    const SceneDispatch* dispatch;
    uint8_t objectState[0x40];
    SceneObject* attachedObject;
};

bool NiInterpController_RegisterStreamables(SceneObject* object, UpdateContext* context);

bool NiSingleInterpController_RegisterStreamables(SceneObject* object, UpdateContext* context)
{
    const bool updated = NiInterpController_RegisterStreamables(object, context);
    if (!updated)
    {
        return updated;
    }
    SceneObject* attached = object->attachedObject;
    if (attached)
    {
        attached->dispatch->update(attached, context);
    }
    return true;
}

// @f4 0x141c1f910  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:153
namespace ns_NiSingleInterpController_SaveBinary {
class NiStream
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual bool Process(void* object);   // 0x58
};

// src: RTTI (NiSingleInterpController, virtual slot 30)
class NiInterpolator;
class NiSingleInterpController
{
public:
    char pad00[0x48];
    NiInterpolator* interpolator;   // 0x48

    bool NiSingleInterpController_SaveBinary(NiStream& stream);
};

void NiInterpController_SaveBinary(NiSingleInterpController* controller, NiStream* stream);

// Runs the base step for the stream, then hands the interpolator to the stream.
bool NiSingleInterpController::NiSingleInterpController_SaveBinary(NiStream& kStream)
{
    NiInterpController_SaveBinary(this, &kStream);
    return kStream.Process(interpolator);
}
}   // namespace ns_NiSingleInterpController_SaveBinary

// @f4 0x141c1f950  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:160
namespace ns_NiSingleInterpController_IsEqual {

// src: RTTI (.?AVNiSingleInterpController@@); fields from this function, names from the modding community (Gamebryo)
class NiSingleInterpController {
public:
    virtual ~NiSingleInterpController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    NiInterpolator* interpolator;  // 48
};

bool NiInterpController_IsEqual(NiSingleInterpController* controller, NiSingleInterpController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiSingleInterpController) and RTTI. Equal when the base is equal and
// both hold an equal interpolator, or neither holds one.
bool IsEqual(NiSingleInterpController* controller, NiSingleInterpController* pkObject)
{
    if (!NiInterpController_IsEqual(controller, pkObject)) {
        return false;
    }
    if ((controller->interpolator && !pkObject->interpolator) || (!controller->interpolator && pkObject->interpolator)) {
        return false;
    }
    if (controller->interpolator && !controller->interpolator->IsEqual(pkObject->interpolator)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiSingleInterpController_IsEqual

// @f4 0x141c1f9c0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:29
// NiSingleInterpController virtual slot 50: reports a fixed affirmative result.
int NiSingleInterpController_GetInterpolatorCount()
{
    return 1;
}

// @f4 0x141c1f9d0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:53
// NiSingleInterpController virtual slot 51 (src: RTTI): default stub returning zero.
int NiSingleInterpController_GetInterpolatorID()
{
    return 0;
}

// @f4 0x141c1f9e0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:60
// src: RTTI — virtual slot 52 of NiSingleInterpController: returns 0.
int NiSingleInterpController_GetInterpolatorIndex(void) { return 0; }

// @f4 0x141c1f9f0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:207
namespace ns_NiSingleInterpController_GetInterpolatorIndexFx {
// The index of a single-interpolator controller's interpolator by name: 0 when the name is its target's, else the
// invalid index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern uint16_t NiInterpController_INVALID_INDEX;   // the invalid interpolator index

// Private stand-ins until include/ has the types; fields after CommonLibF4 BSFixedString.h, NiObjectNET.h and
// NiTimeController.h.
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return _data == other._data; }

    const char* _data;
};

// src: RTTI (NiObjectNET)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned char unknown008[0x8];
    BSFixedString name;
};

// src: RTTI (NiSingleInterpController)
class NiSingleInterpController
{
public:
    virtual ~NiSingleInterpController();
    uint16_t NiSingleInterpController_GetInterpolatorIndexFx(const BSFixedString& id) const;

    unsigned char unknown008[0x30];
    NiObjectNET* target;
};

uint16_t NiSingleInterpController::NiSingleInterpController_GetInterpolatorIndexFx(const BSFixedString& arName) const
{
    if (target->name == arName)
        return 0;
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_NiSingleInterpController_GetInterpolatorIndexFx

// @f4 0x141c1fa10  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:35
namespace ns_NiSingleInterpController_GetInterpolator {
// NiSingleInterpController virtual function slot 54; only the field read below is known.
class NiObjectNET;
class NiTimeController;
class NiInterpolator;
class NiSingleInterpController {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    NiInterpolator* m_spInterpolator_m_pObject;

    void* NiSingleInterpController_GetInterpolator();
};

static_assert(offsetof(NiSingleInterpController, m_spInterpolator_m_pObject) == 0x48, "field offset");

void* NiSingleInterpController::NiSingleInterpController_GetInterpolator()
{
    return m_spInterpolator_m_pObject;
}
}   // namespace ns_NiSingleInterpController_GetInterpolator

// @f4 0x141c1fa20  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:43
namespace ns_NiSingleInterpController_SetInterpolator {
// Sets the controller's interpolator (any index): a reference-counted pointer assignment.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;




// src: RTTI (NiSingleInterpController; bases NiInterpController, NiTimeController); the interpolator field as the
// NIF format names it (src: nif.xml (NifTools), Interpolator).
class NiSingleInterpController : public NiObject
{
public:
    void NiSingleInterpController_SetInterpolator(NiInterpolator* value, uint16_t index);

    unsigned char unknown010[0x38];
    NiPointer<NiInterpolator> interpolator;   // 048
};

void NiSingleInterpController::NiSingleInterpController_SetInterpolator(NiInterpolator* pkInterpolator, uint16_t usIndex)
{
    interpolator = pkInterpolator;
}
}   // namespace ns_NiSingleInterpController_SetInterpolator

// @f4 0x141c1fa60  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:81
namespace ns_NiSingleInterpController_ResetTimeExtrema {
struct Target_141c1fa60;

class NiSingleInterpController
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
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
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget();
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();
    virtual void IsStreamable();
    virtual void TargetIsRequiredType();
    virtual void GetInterpolatorCount();
    virtual void GetInterpolatorID();
    virtual void GetInterpolatorIndex();
    virtual void GetInterpolatorIndexFx();
    virtual void GetInterpolator();
    virtual void SetInterpolator();
    virtual void NiSingleInterpController_ResetTimeExtrema();           // slot 56

    bool IsFlagged() const { return flagged; }

    void NiInterpController_ResetTimeExtrema();

    char pad08[0x10 - 0x8];
    uint16_t flagBits : 5;          // 0x10
    uint16_t flagged : 1;
    uint16_t flagRest : 10;
    char pad12[0x1c - 0x12];
    float startTime;                // 0x1c
    float endTime;                  // 0x20
    char pad24[0x48 - 0x24];
    Target_141c1fa60* target;       // 0x48
};

void NiInterpolator_GetActiveTimeRange(Target_141c1fa60* target, float* start, float* end, bool flag);

void NiSingleInterpController::NiSingleInterpController_ResetTimeExtrema()
{
    if (!IsFlagged())
    {
        NiInterpController_ResetTimeExtrema();
        if (target)
            NiInterpolator_GetActiveTimeRange(target, &startTime, &endTime, true);
    }
}
}   // namespace ns_NiSingleInterpController_ResetTimeExtrema

// @f4 0x141c1fab0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:72
namespace ns_NiSingleInterpController_GuaranteeTimeRange {
// Makes the controller's interpolator cover a time range, when it has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;






// src: RTTI (NiSingleInterpController); the interpolator field as the NIF format names it (src: nif.xml (NifTools), Interpolator).
class NiSingleInterpController : public NiInterpController
{
public:
    void NiSingleInterpController_GuaranteeTimeRange(float start, float end);

    NiInterpolator* interpolator;   // 048
};

void NiSingleInterpController::NiSingleInterpController_GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (interpolator)
        interpolator->GuaranteeTimeRange(fStartTime, fEndTime);
}
}   // namespace ns_NiSingleInterpController_GuaranteeTimeRange

// @f4 0x141c1fad0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:112
namespace ns_NiSingleInterpController_ProcessClone {
// Finishes cloning a single-interpolator controller: its base class's part, then its interpolator.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;


// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void NiTimeController_ProcessClone(NiCloningProcess& cloning);   // NiTimeController::ProcessClone, the base class's own
};


// src: RTTI (NiSingleInterpController); the field as the NIF format names it (NifTools nif.xml).
class NiSingleInterpController : public NiTimeController
{
public:
    void NiSingleInterpController_ProcessClone(NiCloningProcess& cloning);

    unsigned char unknown010[0x38];
    NiInterpolator* interpolator;
};

void NiSingleInterpController::NiSingleInterpController_ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::NiTimeController_ProcessClone(kCloning);
    if (interpolator)
        interpolator->ProcessClone(kCloning);
}
}   // namespace ns_NiSingleInterpController_ProcessClone

// @f4 0x141c1fb10  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:25
struct Object
{
	void** pVtable;
	char pad08[0x40];
	volatile unsigned __int64 uiValue;
};
extern void* NiSingleInterpController_vftable[];
void NiInterpController_ctor(Object* apThis);

Object* NiSingleInterpController_ctor(Object* apThis)
{
	NiInterpController_ctor(apThis);
	apThis->pVtable = NiSingleInterpController_vftable;
	apThis->uiValue = 0;
	return apThis;
}

// @f4 0x141c1fb40  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:66
namespace ns_NiSingleInterpController_TargetIsRequiredType {
// Whether the controller's target is of a type it can control, by its virtual at +0x1F8.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;



// src: RTTI (NiSingleInterpController; bases NiInterpController, NiTimeController); slots after NiObject's
// by their vtable offset; the target field after CommonLibF4 NiTimeController.h
class NiSingleInterpController : public NiObject
{
public:
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget();
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();
    virtual void IsStreamable();
    virtual bool NiSingleInterpController_TargetIsRequiredType() const;
    virtual void GetInterpolatorCount();
    virtual void GetInterpolatorID();
    virtual void GetInterpolatorIndex();
    virtual void GetInterpolatorIndexFx();
    virtual void GetInterpolator();
    virtual void SetInterpolator();
    virtual void ResetTimeExtrema();
    virtual void GetCtlrID();
    virtual void CreatePoseInterpolator();
    virtual void SynchronizePoseInterpolator();
    virtual void CreateBlendInterpolator();
    virtual void GuaranteeTimeRange();
    virtual void InterpolatorIsCorrectType();
    virtual bool InterpTargetIsCorrectType(NiObjectNET* object) const;

    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
};

bool NiSingleInterpController::NiSingleInterpController_TargetIsRequiredType() const
{
    return InterpTargetIsCorrectType(target);
}
}   // namespace ns_NiSingleInterpController_TargetIsRequiredType

// @f4 0x141c1fb50
namespace ns_NiSingleInterpController_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct NiInterpolator
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct NiSingleInterpController
{
    uint8_t unknown000[0x48];
    NiInterpolator* m_spInterpolator;
};

void NiTimeController_dtor(NiSingleInterpController* object);

void NiSingleInterpController_dtor(NiSingleInterpController* object)
{
    NiInterpolator* refCounted = object->m_spInterpolator;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->m_uiRefCount) == 0)
        refCounted->DeleteThis();
    NiTimeController_dtor(object);
}
}   // namespace ns_NiSingleInterpController_dtor

// @f4 0x141c1fb80
namespace ns_NiSingleInterpController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiInterpolator {
public:
    virtual ~NiInterpolator();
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
    virtual bool IsEqual(NiInterpolator* other);
};

// src: RTTI (.?AVNiSingleInterpController@@); fields from this function, names from the modding community (Gamebryo)
class NiSingleInterpController {
public:
    virtual ~NiSingleInterpController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    NiInterpolator* interpolator;  // 48
};


void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: the reference count at +8)
struct InterpolatorRefCount {
    void* vtable;
    volatile long refCount;  // 08
};

// src: RTTI (slot 0 of NiSingleInterpController's vtable: its scalar deleting destructor, written out). Releases the
// interpolator (NiPointer at +0x48: DeleteThis, slot 1, at zero), runs NiInterpController's destructor, and returns
// the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiSingleInterpController* object, unsigned int flags)
{
    NiInterpolator* interpolator = object->interpolator;
    if (interpolator && _InterlockedDecrement(&reinterpret_cast<InterpolatorRefCount*>(interpolator)->refCount) == 0) {
        interpolator->DeleteThis();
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
}   // namespace ns_NiSingleInterpController_scalar_deleting_dtor

// @f4 0x141c1fbf0  gamebryo/corelibs/nianimation/NiSingleInterpController.h:27
namespace ns_NiSingleInterpController_GetRTTI {
extern const NiRTTI NiSingleInterpController_ms_RTTI;

class NiSingleInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSingleInterpController::GetRTTI() const
{
    return &NiSingleInterpController_ms_RTTI;
}
}   // namespace ns_NiSingleInterpController_GetRTTI

// @f4 0x142af0aa0  gamebryo/corelibs/nianimation/NiSingleInterpController.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSingleInterpController_ms_RTTI;
extern TypeInfo NiInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSingleInterpController type by name.  src: STRING "NiSingleInterpController"
void init_NiSingleInterpController_ms_RTTI()
{
    NiRTTI_ctor(&NiSingleInterpController_ms_RTTI, "NiSingleInterpController", &NiInterpController_ms_RTTI);
}
