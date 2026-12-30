// Functions of gamebryo/corelibs/nianimation/NiFloatInterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "types/NiRTTI.h"
#include "types/NiFloatInterpController.h"

// @f4 0x141c56410  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:80
void NiSingleInterpController_CopyMembers();

void NiFloatInterpController_CopyMembers(void)
{
    NiSingleInterpController_CopyMembers();
    return;
}

// @f4 0x141c56420  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:89
void NiSingleInterpController_LoadBinary();

void NiFloatInterpController_LoadBinary(void)
{
    NiSingleInterpController_LoadBinary();
    return;
}

// @f4 0x141c56430  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:94
void NiSingleInterpController_LinkObject();

void NiFloatInterpController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}

// @f4 0x141c56440  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:99
void NiSingleInterpController_RegisterStreamables();

void NiFloatInterpController_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}

// @f4 0x141c56450  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:104
void NiSingleInterpController_SaveBinary();

void NiFloatInterpController_SaveBinary(void)
{
    NiSingleInterpController_SaveBinary();
    return;
}

// @f4 0x141c56460  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:109
void NiSingleInterpController_IsEqual();

void NiFloatInterpController_IsEqual(void)
{
    NiSingleInterpController_IsEqual();
    return;
}

// @f4 0x141c56470  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:32
namespace ns_NiFloatInterpController_CreatePoseInterpolator {
class NiFloatInterpController {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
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
    virtual void ResetTimeExtrema();
    virtual void GetCtlrID();
    virtual void CreatePoseInterpolator();
    virtual void SynchronizePoseInterpolator();
    virtual void CreateBlendInterpolator();
    virtual void GuaranteeTimeRange();
    virtual void InterpolatorIsCorrectType();
    virtual void InterpTargetIsCorrectType();
    virtual void ReadIntensity(float* value);
};

class NiInterpolator {
public:
    explicit NiInterpolator(float value) throw();
    char data[0x30];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

NiInterpolator* NiFloatInterpController_CreatePoseInterpolator(NiFloatInterpController* controller)
{
    float intensity;
    controller->ReadIntensity(&intensity);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(NiInterpolator), 0, false);
    if (memory)
        return new (memory) NiInterpolator(intensity);

    return NULL;
}
}   // namespace ns_NiFloatInterpController_CreatePoseInterpolator

// @f4 0x141c56570  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:58
namespace ns_NiFloatInterpController_CreateBlendInterpolator {
class NiFloatInterpController;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendFloatInterpolator_ctor_bool(void* slot, uint8_t flag, float value, uint8_t extra);

void NiFloatInterpController_CreateBlendInterpolator(const NiFloatInterpController* object, uint32_t usIndex, bool bManagerControlled, void* bAccumulateAnimations, float fWeightThreshold, uint8_t ucArraySize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendFloatInterpolator_ctor_bool(slot, bManagerControlled, fWeightThreshold, ucArraySize);
}
}   // namespace ns_NiFloatInterpController_CreateBlendInterpolator

// @f4 0x141c565e0  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:27
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiFloatInterpController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiFloatInterpController_ctor();
};
// Base class constructor.
void NiSingleInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiFloatInterpController_ctor()
{
    NiSingleInterpController_ctor(this);
    vftable = NiFloatInterpController_vftable;
    return this;
}

// @f4 0x141c56610  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:68
// NiFloatInterpController_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object {
    uint64_t unk00;  // 00

    void NiFloatInterpController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiFloatInterpController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk2F();
}

// @f4 0x141c56620
namespace ns_NiFloatInterpController_scalar_deleting_dtor {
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

// src: RTTI (.?AVNiFloatInterpController@@); the reference it holds at +0x48
struct NiFloatInterpControllerDtorView {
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

// src: RTTI (slot 0 of NiFloatInterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFloatInterpControllerDtorView* object, unsigned int flags)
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
}   // namespace ns_NiFloatInterpController_scalar_deleting_dtor

// @f4 0x141c56690  gamebryo/corelibs/nianimation/NiFloatInterpController.h:23
extern const NiRTTI NiFloatInterpController_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatInterpController::GetRTTI() const
{
    return &NiFloatInterpController_ms_RTTI;
}

// @f4 0x142af2350  gamebryo/corelibs/nianimation/NiFloatInterpController.cpp:23
namespace ns_init_NiFloatInterpController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatInterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatInterpController type by name.  src: STRING "NiFloatInterpController"
void init_NiFloatInterpController_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatInterpController_ms_RTTI, "NiFloatInterpController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace ns_init_NiFloatInterpController_ms_RTTI
