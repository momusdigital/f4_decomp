// Functions of gamebryo/corelibs/niparticle/NiPSysUpdateCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <float.h>
#include <cmath>
#include <math.h>
#include "types/NiCloningProcess.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiUpdateData.h"
#include "types/NiPSysModifier.h"
#include "types/NiInterpolator.h"

// @f4 0x141c67750  gamebryo/corelibs/niparticle/NiPSysUpdateCtlr.cpp:30
namespace ns_NiPSysUpdateCtlr_Update {
// src: Gamebryo 2.6 CoreLibs/NiMain/NiRTTI.h
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;

    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }
};

// src: Gamebryo 2.6 CoreLibs/NiMain/NiObject.h, NiRTTI.h
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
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
};

class NiTimeController;
class NiParticleSystem;

// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;

    NiTimeController* GetControllers() const { return m_spControllers; }
};


// src: PC_PDB_2019 NiTFlags<unsigned short,NiTimeController>, Gamebryo 2.6 CoreLibs/NiMain/NiFlags.h
template <class T, class Owner>
struct NiTFlags
{
    T Flags;
    void SetField(T uVal, T uMask, T uPos) { Flags = (Flags & ~uMask) | (uVal << uPos); }
    T GetField(T uMask, T uPos) const { return (Flags & uMask) >> uPos; }
    void SetBit(bool bVal, T uMask) { if (bVal) Flags |= uMask; else Flags &= ~uMask; }
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }
};

// src: PC_PDB_2019 NiTimeController, Gamebryo 2.6 CoreLibs/NiMain/NiTimeController.h, NiTimeController.inl
class NiTimeController : public NiObject
{
public:
    enum CycleType
    {
        LOOP,
        REVERSE,
        CLAMP,
        MAX_CYCLE_TYPES
    };

    enum
    {
        ANIMTYPE_MASK          = 0x0001,
        ANIMTYPE_POS           = 0,
        CYCLETYPE_MASK         = 0x0006,
        CYCLETYPE_POS          = 1,
        ACTIVE_MASK            = 0x0008,
        DIRECTION_MASK         = 0x0010,
        MANAGERCONTROLLED_MASK = 0x0020,
        COMPUTESCALEDTIME_MASK = 0x0040,
        FORCEUPDATE_MASK       = 0x0080
    };

    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(NiUpdateData& UpdateData) = 0;
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual bool TargetIsRequiredType() const = 0;

    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;

    NiTimeController* GetNext() const { return m_spNext; }
    CycleType GetCycleType() const { return (CycleType)m_uFlags.GetField(CYCLETYPE_MASK, CYCLETYPE_POS); }
    void SetCycleType(CycleType eType) { m_uFlags.SetField((unsigned short)eType, CYCLETYPE_MASK, CYCLETYPE_POS); }
    bool GetActive() const { return m_uFlags.GetBit(ACTIVE_MASK); }
    bool GetForceUpdate() const { return m_uFlags.GetBit(FORCEUPDATE_MASK); }
    void SetForceUpdate(bool bForceUpdate) { m_uFlags.SetBit(bForceUpdate, FORCEUPDATE_MASK); }
    bool GetComputeScaledTime() const { return m_uFlags.GetBit(COMPUTESCALEDTIME_MASK); }

    bool DontDoUpdate(float fTime)
    {
        if (!GetActive() || (m_fLastTime == fTime && !GetForceUpdate()))
            return true;

        if (GetComputeScaledTime())
        {
            float fScaledTime = ComputeScaledTime(fTime);
            if (m_fScaledTime == fScaledTime && !GetForceUpdate())
                return true;

            m_fScaledTime = fScaledTime;
        }

        SetForceUpdate(false);
        return false;
    }
};


// src: PC_PDB_2019 NiPSysEmitter
class NiPSysEmitter : public NiPSysModifier
{
public:
    float fEmissionRemainder;
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    float m_kInitialColor[4];
    float m_fInitialRadius;
    float m_fRadiusVar;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fScale;

    float GetLifeSpan() const { return m_fLifeSpan; }
};

// src: PC_PDB_2019 NiPSysEmitterCtlr
class NiPSysEmitterCtlr : public NiTimeController
{
public:
    NiInterpolator* m_spInterpolator;
    BSFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;

    NiPSysModifier* GetModifier() const { return m_pkModifier; }
};

// src: PC_PDB_2019 NiParticleSystem
class NiParticleSystem : public NiObjectNET
{
public:
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData();
    virtual void SetSegmentData();
    virtual void GetCustomIndexBuffer();
    virtual void IsBSCombinedTriShape();
    virtual void IsBSMergeInstancedTriShape();
    virtual void IsMultiIndexTriShape();
    virtual void GetRenderableTris();
    virtual void UpdateSystem(float fTime);
};

extern const NiRTTI NiPSysEmitterCtlr_ms_RTTI;  // NiPSysEmitterCtlr::ms_RTTI

// src: PC_PDB_2019 0x141c67750
class NiPSysUpdateCtlr : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);
};

// src: PC_PDB_2019 0x141c67750, Gamebryo 2.6 CoreLibs/NiParticle/_Deprecated/NiPSysUpdateCtlr.cpp:28, fnv_decomp src/gamebryo2.2/corelibs/niparticle/nipsysupdatectlr.cpp:516
void NiPSysUpdateCtlr::Update(NiUpdateData& UpdateData)
{
    m_fLoKeyTime = -FLT_MAX;
    m_fHiKeyTime = FLT_MAX;
    SetCycleType(CLAMP);

    NiPSysEmitterCtlr* pemitterCtlr = 0;
    NiPSysEmitter* pemitter = 0;
    for (NiTimeController* ptc = m_pkTarget->GetControllers(); ptc; ptc = ptc->GetNext())
    {
        if (NiObject::IsKindOf(&NiPSysEmitterCtlr_ms_RTTI, ptc))
        {
            pemitterCtlr = static_cast<NiPSysEmitterCtlr*>(ptc);
            pemitter = static_cast<NiPSysEmitter*>(pemitterCtlr->GetModifier());
            break;
        }
    }

    if (m_fLastTime != -FLT_MAX && pemitterCtlr && pemitterCtlr->GetCycleType() == LOOP)
    {
        if (UpdateData.fTime - m_fLastTime > pemitter->GetLifeSpan())
        {
            m_fLastTime = UpdateData.fTime;
        }
    }

    bool bDontDoUpdate = DontDoUpdate(UpdateData.fTime);
    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;

    NiParticleSystem* pparticleSystem = static_cast<NiParticleSystem*>(m_pkTarget);
    if (pparticleSystem && !bDontDoUpdate)
    {
        pparticleSystem->UpdateSystem(m_fScaledTime);
    }
}
}   // namespace ns_NiPSysUpdateCtlr_Update

// @f4 0x142af2d00  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysUpdateCtlr;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysUpdateCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysUpdateCtlr = result;
}

// @f4 0x142af2d20  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysUpdateCtlr;

void init_ISQRT_FACTOR_NiPSysUpdateCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysUpdateCtlr = result;
}
