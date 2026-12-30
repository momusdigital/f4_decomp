// Functions of bsmain/BSPSysMultiTargetEmitterCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include "types/NiCamera.h"
#include "types/NiPSysModifier.h"
#include "types/NiTimeController.h"
#include "types/NiInterpolator.h"
#include "types/NiUpdateData.h"

// @f4 0x141ce5610  bsmain/BSPSysMultiTargetEmitterCtlr.cpp:69
namespace ns_BSPSysMultiTargetEmitterCtlr_Update {
// src: PC_PDB_2019 0x141ce5610


class NiObjectNET {
public:
    virtual ~NiObjectNET();

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    float fLastTime;
};

class BSMasterParticleSystem {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t m_kChildren_m_pBase;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t lEmitterObjList_pBuffer;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t ChildParticles_pBuffer;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint16_t usNumEmitters;
};

class NiFloatInterpolator {
public:
    virtual void vf00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf03();
    virtual void vf04();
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
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual bool Update(float afTime, NiObjectNET* apInterpTarget, float& arValue);
};


class NiPSysEmitterCtlr {
public:
    virtual ~NiPSysEmitterCtlr();
    virtual void Update(NiUpdateData& UpdateData);

    NiFloatInterpolator* GetBirthRateInterpolator() const;

    bool GetActive() const {
        return (static_cast<uint8_t>(usFlags >> 3) & 1) != 0;
    }

    bool GetForceUpdate() const {
        return (static_cast<uint8_t>(usFlags >> 7) & 1) != 0;
    }

    uint32_t uiRefCount;
    uint32_t uiPad0C;
    uint16_t usFlags;
    uint16_t usPad12;
    float fFrequency;
    float fPhase;
    float fLoKeyTime;
    float fHiKeyTime;
    float fStartTime;
    float fLastTime;
    float fWeightedLastTime;
    float fScaledTime;
    uint32_t uiPad34;
    NiObjectNET* pTarget;
    NiTimeController* pNext;
    NiInterpolator* pInterpolator;
    uint64_t kModifierName;
    NiPSysModifier* pModifier;
    uint64_t pVisibilityInterpolator;
    uint64_t pEmitterActiveInterpolator;
    float fLastScaledTime;
    uint32_t uiPad74;
    uint64_t unk78;
};

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    virtual void Update(NiUpdateData& UpdateData);

    BSMasterParticleSystem* pMasterParticleSystem;
    uint16_t usMaxFullEmitters;

protected:
    void EmitParticles(float afCurTime, float afStopTime, float afStartTime, float afEmitStart, float afEmitStop, float afBirthRate);
};

void BSPSysMultiTargetEmitterCtlr::Update(NiUpdateData& UpdateData) {
    if (pMasterParticleSystem->usNumEmitters == 0) {
        fLastTime = UpdateData.fTime;
        return;
    }

    if (UpdateData.fTime < fLastTime) {
        fLastScaledTime = -FLT_MAX;
    }

    if (!pTarget || !pModifier || !GetActive() || (fLastTime == UpdateData.fTime && !GetForceUpdate())) {
        return;
    }

    if (fStartTime == -FLT_MAX) {
        fStartTime = UpdateData.fTime;
    }

    float fDeltaTime;
    if (fLastTime == -FLT_MAX) {
        fDeltaTime = 0.0f;
    } else {
        fDeltaTime = UpdateData.fTime - fLastTime;
    }

    fWeightedLastTime += fDeltaTime * fFrequency;
    fScaledTime = fWeightedLastTime + fPhase;
    fLastTime = UpdateData.fTime;

    float fHi = fHiKeyTime;
    if (fHi != 0.0f) {
        fScaledTime = fmodf(fScaledTime, fHi);
        if (fScaledTime < 0.0f) {
            fScaledTime += fHi;
        }
    } else {
        fScaledTime = 0.0f;
    }

    if (fLastScaledTime == -FLT_MAX) {
        if (fScaledTime > 0.0f) {
            fLastScaledTime = 0.0f;
        } else {
            fLastScaledTime = fScaledTime;
            return;
        }
    }

    NiFloatInterpolator* pInterp = GetBirthRateInterpolator();
    float fTargetTime = pTarget->fLastTime;
    float fDelta;
    bool bLooped = false;
    if (fScaledTime > fLastScaledTime) {
        fDelta = fScaledTime - fLastScaledTime;
    } else {
        bLooped = true;
        fDelta = (fHiKeyTime - fLastScaledTime) + fScaledTime;
    }

    float fBirthRate;
    if (pInterp && pInterp->Update(0.0f, pTarget, fBirthRate)) {
        EmitParticles(fTargetTime + fDelta, bLooped ? fHiKeyTime : fScaledTime, fLastScaledTime, 0.0f, fHiKeyTime, fBirthRate);
    }

    fLastScaledTime = fScaledTime;
}
}   // namespace ns_BSPSysMultiTargetEmitterCtlr_Update
