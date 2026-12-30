// Functions of gamebryo/corelibs/nianimation/NiPoint3InterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "types/NiRTTI.h"

// @f4 0x141c56140  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:80
void NiSingleInterpController_CopyMembers();

void NiPoint3InterpController_CopyMembers(void)
{
    NiSingleInterpController_CopyMembers();
    return;
}

// @f4 0x141c56150  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:89
void NiSingleInterpController_LoadBinary();

void NiPoint3InterpController_LoadBinary(void)
{
    NiSingleInterpController_LoadBinary();
    return;
}

// @f4 0x141c56160  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:94
void NiSingleInterpController_LinkObject();

void NiPoint3InterpController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}

// @f4 0x141c56170  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:99
void NiSingleInterpController_RegisterStreamables();

void NiPoint3InterpController_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}

// @f4 0x141c56180  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:104
void NiSingleInterpController_SaveBinary();

void NiPoint3InterpController_SaveBinary(void)
{
    NiSingleInterpController_SaveBinary();
    return;
}

// @f4 0x141c56190  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:109
void NiSingleInterpController_IsEqual();

void NiPoint3InterpController_IsEqual(void)
{
    NiSingleInterpController_IsEqual();
    return;
}

// @f4 0x141c561a0  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:32
namespace ns_NiPoint3InterpController_CreatePoseInterpolator {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct NiPoint3 {
    __forceinline NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    __forceinline NiPoint3() {}

    float x;
    float y;
    float z;
};

class NiInterpolator {
public:
    NiInterpolator* NiPoint3Interpolator_ctor_NiPoint3(NiPoint3 position);
};

__forceinline NiInterpolator* NewPositionedObject(const NiPoint3& position) {
    void* memory = GetMemoryManager()->Allocate(0x38, 0, false);
    return memory ? static_cast<NiInterpolator*>(memory)->NiPoint3Interpolator_ctor_NiPoint3(position) : 0;
}

class NiPoint3InterpController {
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
    virtual NiPoint3 GetPosition() const;

    NiInterpolator* NiPoint3InterpController_CreatePoseInterpolator() const;
};

// Creates an object at this source's position.
NiInterpolator* NiPoint3InterpController::NiPoint3InterpController_CreatePoseInterpolator() const {
    NiPoint3 kValue = GetPosition();
    return NewPositionedObject(kValue);
}
}   // namespace ns_NiPoint3InterpController_CreatePoseInterpolator

// @f4 0x141c56230  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:42
namespace ns_NiPoint3InterpController_SynchronizePoseInterpolator {
// src: PC_PDB_2019 0x141c56230 (function name)
// src: PDB 1.10.155 (class, method, parameter and local names, layouts, virtual slots)

// src: PDB 1.10.155 (members, GetBaseRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (virtual slots 0 to 2, IsKindOf and DynamicCast with their parameters); an object is of a kind
// when its class or one of its bases has that RTTI
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
        {
            if (rtti == pkRTTI)
            {
                return true;
            }
        }
        return false;
    }

    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        return IsKindOf(pkRTTI) ? const_cast<NiObject*>(this) : 0;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
        {
            return 0;
        }
        return pkObject->DynamicCast(pkRTTI);
    }
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// NiPoint3Interpolator::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI NiPoint3Interpolator_ms_RTTI;

// src: PDB 1.10.155 (base, SetPoseValue and its parameter)
class NiPoint3Interpolator : public NiInterpolator
{
public:
    void SetPoseValue(NiPoint3 kPoseValue);
};

// src: PDB 1.10.155 (base, slot 64 GetTargetPoint3Value, SynchronizePoseInterpolator and its parameters); the slots this
// function does not call are named by their vtable offsets
class NiPoint3InterpController : public NiObject
{
public:
    virtual void unknown018();
    virtual void unknown020();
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
    virtual void unknown1d8();
    virtual void CreateBlendInterpolator();
    virtual void GuaranteeTimeRange();
    virtual void InterpolatorIsCorrectType();
    virtual void InterpTargetIsCorrectType();
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

    void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// Sets the pose of the point interpolator pkInterp to the controller's present target value.
void NiPoint3InterpController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    NiPoint3Interpolator* point3Interpolator =
        static_cast<NiPoint3Interpolator*>(NiObject::DynamicCast(&NiPoint3Interpolator_ms_RTTI, pkInterp));

    NiPoint3 kValue;
    GetTargetPoint3Value(kValue);
    point3Interpolator->SetPoseValue(kValue);
}
}   // namespace ns_NiPoint3InterpController_SynchronizePoseInterpolator

// @f4 0x141c562e0  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:58
namespace ns_NiPoint3InterpController_CreateBlendInterpolator {
class NiPoint3InterpController;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct NiBlendInterpolator
{
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char data[0x58];
};

NiBlendInterpolator* NiBlendPoint3Interpolator_ctor(void* memory, uint8_t flag, float value, uint8_t other);

NiBlendInterpolator* NiPoint3InterpController_CreateBlendInterpolator(const NiPoint3InterpController* self, void* usIndex, bool bManagerControlled, void* bAccumulateAnimations, float fWeightThreshold, uint8_t ucArraySize)
{
    void* memory = new NiBlendInterpolator;
    if (memory)
        return NiBlendPoint3Interpolator_ctor(memory, bManagerControlled, fWeightThreshold, ucArraySize);
    return 0;
}
}   // namespace ns_NiPoint3InterpController_CreateBlendInterpolator

// @f4 0x141c56350  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:27
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPoint3InterpController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPoint3InterpController_ctor();
};
// Base class constructor.
void NiSingleInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPoint3InterpController_ctor()
{
    NiSingleInterpController_ctor(this);
    vftable = NiPoint3InterpController_vftable;
    return this;
}

// @f4 0x141c56380  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:68
// NiPoint3InterpController_InterpolatorIsCorrectType: calls virtual function 49 of the given object (this object is not used).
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
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();  // 188
};

struct Object {
    uint64_t unk00;  // 00

    void NiPoint3InterpController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiPoint3InterpController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk31();
}

// @f4 0x141c56390
namespace ns_NiPoint3InterpController_scalar_deleting_dtor {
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

// src: RTTI (.?AVNiPoint3InterpController@@); the reference it holds at +0x48
struct NiPoint3InterpControllerDtorView {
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

// src: RTTI (slot 0 of NiPoint3InterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPoint3InterpControllerDtorView* object, unsigned int flags)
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
}   // namespace ns_NiPoint3InterpController_scalar_deleting_dtor

// @f4 0x141c56400  gamebryo/corelibs/nianimation/NiPoint3InterpController.h:24
namespace ns_NiPoint3InterpController_GetRTTI {
extern const NiRTTI NiPoint3InterpController_ms_RTTI;

class NiPoint3InterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPoint3InterpController::GetRTTI() const
{
    return &NiPoint3InterpController_ms_RTTI;
}
}   // namespace ns_NiPoint3InterpController_GetRTTI

// @f4 0x142af2330  gamebryo/corelibs/nianimation/NiPoint3InterpController.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPoint3InterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPoint3InterpController type by name.  src: STRING "NiPoint3InterpController"
void init_NiPoint3InterpController_ms_RTTI()
{
    NiRTTI_ctor(&NiPoint3InterpController_ms_RTTI, "NiPoint3InterpController", &NiSingleInterpController_ms_RTTI);
}
