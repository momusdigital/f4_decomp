// Functions of gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "shared/ConstructedObject.h"
#include "types/NiPSysModifierFloatCtlr.h"
#include "NiObjectNET.h"
#include "types/NiCamera.h"
#include "types/NiRTTI.h"
#include "types/NiUpdateData.h"
#include "types/NiInterpolator.h"

// @f4 0x141c7fec0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:110
void NiPSysModifierCtlr_CopyMembers();

void NiPSysModifierFloatCtlr_CopyMembers(void)
{
    NiPSysModifierCtlr_CopyMembers();
    return;
}

// @f4 0x141c7fed0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:119
// NiPSysModifierFloatCtlr::LoadBinary (vtable slot 27): loads the base modifier-controller
// data; files older than 10.1.0.104 also carry an interpolator link id.


struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
};

void NiPSysModifierCtlr_LoadBinary(NiPSysModifierFloatCtlr* self, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

void NiPSysModifierFloatCtlr_LoadBinary(NiPSysModifierFloatCtlr* self, NiStream* stream)
{
	NiPSysModifierCtlr_LoadBinary(self, stream);
	if (stream->fileVersion < 0x0A010068)
		NiStream_ReadLinkID(stream);
}

// @f4 0x141c7ff10  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:129
namespace ns_NiPSysModifierFloatCtlr_LinkObject {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
struct NiRefObject{virtual void v0();virtual void DeleteThis();long count;NiRefObject* NiFloatInterpolator_ctor_NiFloatData(void*);};struct NiStream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;unsigned version;void* NiStream_GetObjectFromLinkID();};struct NiPSysModifierFloatCtlr{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;NiRefObject* reference;void NiPSysModifierCtlr_LinkObject(NiStream*);void NiPSysModifierFloatCtlr_LinkObject(NiStream*);};void NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr_LinkObject(NiStream* kStream){NiPSysModifierCtlr_LinkObject(kStream);if(kStream->version>=0xa010068)return;void* source=kStream->NiStream_GetObjectFromLinkID();if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);NiRefObject* result=(NiRefObject*)MemoryManager_Instance_cbuffer.MemoryManager_Allocate(0x30,0,false);if(result)result=result->NiFloatInterpolator_ctor_NiFloatData(source);NiRefObject* old=reference;if(old!=result){if(result)_InterlockedIncrement(&result->count);reference=result;if(old && !_InterlockedDecrement(&old->count))old->DeleteThis();}}
}   // namespace ns_NiPSysModifierFloatCtlr_LinkObject

// @f4 0x141c7ffc0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:141
void NiPSysModifierCtlr_RegisterStreamables();

void NiPSysModifierFloatCtlr_RegisterStreamables(void)
{
    NiPSysModifierCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c7ffd0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:146
void NiPSysModifierCtlr_SaveBinary();

void NiPSysModifierFloatCtlr_SaveBinary(void)
{
    NiPSysModifierCtlr_SaveBinary();
    return;
}

// @f4 0x141c7ffe0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:151
void NiPSysModifierCtlr_IsEqual();

void NiPSysModifierFloatCtlr_IsEqual(void)
{
    NiPSysModifierCtlr_IsEqual();
    return;
}

// @f4 0x141c7fff0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:74
namespace ns_NiPSysModifierFloatCtlr_Update {
// src: PC_PDB_2019 0x141c7fff0
// Gamebryo/CoreLibs/NiParticle/NiPSysModifierFloatCtlr.cpp: samples the float interpolator at the scaled time and
// hands the value to the modifier.

// NiTimeController::INVALID_TIME (-FLT_MAX).
extern const float NiInterpController_INVALID_TIME;



// src: PC_PDB_2019 (NiInterpolator, reduced: vslots 44 and 57)
class NiInterpolator
{
public:
    virtual void Slot00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void Slot03();
    virtual void Slot04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);   // 44
    virtual void Slot45(); virtual void IsBoolValueSupported(); virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported(); virtual void IsPoint3ValueSupported(); virtual void IsColorAValueSupported(); virtual void IsTransformValueSupported();
    virtual void Collapse(); virtual void GuaranteeTimeRange(); virtual void GetSequenceInterpolator(); virtual void ResolveDependencies();
    virtual void SetUpDependencies();
    virtual bool AlwaysUpdate() const;                                                // 57
};

// src: PC_PDB_2019 (NiTimeController, reduced)
class NiTimeController
{
public:
    enum
    {
        MANAGERCONTROLLED_MASK = 0x0020,
        MANAGERCONTROLLED_POS = 5
    };

    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void Update(NiUpdateData& UpdateData);   // 42
    virtual void SetTarget();
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();
    virtual void IsStreamable();
    virtual void TargetIsRequiredType();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();

    bool GetManagerControlled() const
    {
        return ((m_uFlags & MANAGERCONTROLLED_MASK) >> MANAGERCONTROLLED_POS) != 0;
    }

    bool DontDoUpdate(float fTime);

    // src: PC_PDB_2019 (NiRefObject)
    volatile long m_uiRefCount;        // 08
    // src: PC_PDB_2019 (NiObject: 8-byte member slot)
    unsigned int m_uiNiObjectPad;      // 0c
    unsigned short m_uFlags;           // 10
    float m_fFrequency;                // 14
    float m_fPhase;                    // 18
    float m_fLoKeyTime;                // 1c
    float m_fHiKeyTime;                // 20
    float m_fStartTime;                // 24
    float m_fLastTime;                 // 28
    float m_fWeightedLastTime;         // 2c
    float m_fScaledTime;               // 30
    NiObjectNET* m_pkTarget;           // 38
    NiTimeController* m_spNext;        // 40
};

class NiInterpController : public NiTimeController
{
};

// src: PC_PDB_2019 (NiSingleInterpController, reduced)
class NiSingleInterpController : public NiInterpController
{
public:
    NiInterpolator* m_spInterpolator;  // 48
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
};

// src: PC_PDB_2019 (NiPSysModifierFloatCtlr)
class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr
{
public:
    virtual void Update(NiUpdateData& UpdateData);
    virtual void SetModifierValue(float fValue) = 0;   // 66
};

void NiPSysModifierFloatCtlr::Update(NiUpdateData& UpdateData)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = NiInterpController_INVALID_TIME;
    }
    else if (DontDoUpdate(UpdateData.fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, fValue))
        {
            SetModifierValue(fValue);
        }
    }
}
}   // namespace ns_NiPSysModifierFloatCtlr_Update

// @f4 0x141c800f0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:48
namespace ns_NiPSysModifierFloatCtlr_SynchronizePoseInterpolator {
// Gamebryo's run-time type information: a name and the base class's entry.
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkObjRTTI = GetRTTI();
        while (pkObjRTTI) {
            if (pkObjRTTI == pkRTTI)
                return true;
            pkObjRTTI = pkObjRTTI->GetBaseRTTI();
        }
        return false;
    }

    uint32_t m_uiRefCount;
};

class NiInterpolator : public NiObject {
public:
    float m_fLastTime;
};

// NiFloatInterpolator::ms_RTTI
extern const NiRTTI NiFloatInterpolator_ms_RTTI;

class NiFloatInterpolator : public NiInterpolator {
public:
    void SetPoseValue(float fPoseValue);

    static NiFloatInterpolator* DynamicCast(NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        bool bKind = pkObject->IsKindOf(&NiFloatInterpolator_ms_RTTI);
        return bKind ? (NiFloatInterpolator*)pkObject : 0;
    }
};

class NiPSysModifierCtlr {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
    virtual void CreateBlendInterpolator();
    virtual void GuaranteeTimeRange();
    virtual void InterpolatorIsCorrectType();
    virtual void InterpTargetIsCorrectType();
    virtual void HandleReset();
    virtual void GetTargetFloatValue(float& fValue);
};

// src: PC_PDB_2019 (96 bytes)
class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr {
public:
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// src: PC_PDB_2019 0x141c800f0
void NiPSysModifierFloatCtlr::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short)
{
    NiFloatInterpolator* pkFloatInterp = NiFloatInterpolator::DynamicCast(pkInterp);
    float fValue;
    GetTargetFloatValue(fValue);
    pkFloatInterp->SetPoseValue(fValue);
}
}   // namespace ns_NiPSysModifierFloatCtlr_SynchronizePoseInterpolator

// @f4 0x141c80180  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:65
namespace ns_NiPSysModifierFloatCtlr_CreateBlendInterpolator {
class NiPSysModifierFloatCtlr;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendFloatInterpolator_ctor_bool(void* slot, uint8_t flag, float value, uint8_t extra);

void NiPSysModifierFloatCtlr_CreateBlendInterpolator(const NiPSysModifierFloatCtlr* object, uint32_t usIndex, bool bManagerControlled, void* context, float fWeightThreshold, uint8_t ucArraySize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendFloatInterpolator_ctor_bool(slot, bManagerControlled, fWeightThreshold, ucArraySize);
}
}   // namespace ns_NiPSysModifierFloatCtlr_CreateBlendInterpolator

// @f4 0x141c801f0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:28
// addr: 0x141c801f0
// src: reasoned name (vtable ??_7NiPSysModifierFloatCtlr@@6B@, symbol map)

extern void* BSFixedString_ctor_char(void* p, const char* s);
extern void BSFixedString_dtor(void* p);
extern void NiPSysModifierCtlr_ctor_BSFixedString(void* self, void* str);
extern void* NiPSysModifierFloatCtlr_vftable;

void* NiPSysModifierFloatCtlr_ctor_char(void* self, const char* name)
{
    void* str;
    NiPSysModifierCtlr_ctor_BSFixedString(self, BSFixedString_ctor_char(&str, name));
    BSFixedString_dtor(&str);
    *(void**)self = &NiPSysModifierFloatCtlr_vftable;
    return self;
}

// @f4 0x141c80240  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:32
namespace ns_NiPSysModifierFloatCtlr_ctor {
// Base constructor of the object.
void NiPSysModifierCtlr_ctor(ConstructedObject* object);

extern const char NiPSysModifierFloatCtlr_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiPSysModifierFloatCtlr_ctor(ConstructedObject* object)
{
    NiPSysModifierCtlr_ctor(object);
    object->vtable = &NiPSysModifierFloatCtlr_vftable;
    return object;
}
}   // namespace ns_NiPSysModifierFloatCtlr_ctor

// @f4 0x141c80270  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:97
namespace ns_NiPSysModifierFloatCtlr_InterpolatorIsCorrectType {

struct NiPSysModifierFloatCtlr {
    uint64_t unk00;  // 00

    void NiPSysModifierFloatCtlr_InterpolatorIsCorrectType(NiInterpolator* a_object);
};

void NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr_InterpolatorIsCorrectType(NiInterpolator* pkInterpolator)
{
    pkInterpolator->IsFloatValueSupported();
}
}   // namespace ns_NiPSysModifierFloatCtlr_InterpolatorIsCorrectType

// @f4 0x141c80280
namespace ns_NiPSysModifierFloatCtlr_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Particle-system modifier float controller (NiPSysModifierFloatCtlr).
struct NiPSysModifierFloatCtlr
{
    NiPSysModifierFloatCtlr* NiPSysModifierFloatCtlr_scalar_deleting_dtor(uint32_t flags);
};

void NiPSysModifierCtlr_dtor(NiPSysModifierFloatCtlr* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
NiPSysModifierFloatCtlr* NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr_scalar_deleting_dtor(uint32_t flags)
{
    NiPSysModifierCtlr_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_NiPSysModifierFloatCtlr_scalar_deleting_dtor

// @f4 0x141c802e0  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.h:23
namespace ns_NiPSysModifierFloatCtlr_GetRTTI {
extern const NiRTTI NiPSysModifierFloatCtlr_ms_RTTI;

class NiPSysModifierFloatCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierFloatCtlr::GetRTTI() const
{
    return &NiPSysModifierFloatCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysModifierFloatCtlr_GetRTTI

// @f4 0x142af4070  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierFloatCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierFloatCtlr type by name.  src: STRING "NiPSysModifierFloatCtlr"
void init_NiPSysModifierFloatCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierFloatCtlr_ms_RTTI, "NiPSysModifierFloatCtlr", &NiPSysModifierCtlr_ms_RTTI);
}
