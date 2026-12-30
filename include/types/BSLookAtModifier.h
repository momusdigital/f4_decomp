// BSLookAtModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/BSLookAtModifierBoneData.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

struct BSLookAtModifierBoneData;
class hkStringPtr;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;

class BSLookAtModifier : public hkbModifier
{
public:
    virtual ~BSLookAtModifier();
    virtual void activate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    void ResetGains();
    void BlendBoneRefPoseData(BSLookAtModifierBoneData &);

    hkBool m_additive;   // 0x58
    hkBool m_clampAdditive;   // 0x59
    uint8_t m_target[0x1];   // hkEnum<enum BSLookAtModifier::TARGET,signed char>, 0x5a
    hkBool m_HeadTrackingOn1;   // 0x5b
    hkBool m_HeadTrackingOn2;   // 0x5c
    uint8_t m_characterType[0x1];   // hkEnum<enum BSLookAtModifier::CHARACTER_TYPE,signed char>, 0x5d
    BSLookAtModifierBoneData m_rootBone;   // 0x60
    __declspec(align(8)) uint8_t m_bones[0x10];   // hkArray<BSLookAtModifierBoneData,hkContainerHeapAllocator>, 0x270
    __declspec(align(8)) uint8_t m_eyeBones[0x10];   // hkArray<BSLookAtModifierBoneData,hkContainerHeapAllocator>, 0x280
    hkBool m_useIndividualLimitAngles;   // 0x290
    float m_limitAngleThresholdDegrees;   // 0x294
    hkBool m_continueLookOutsideOfLimit;   // 0x298
    float m_onGain;   // 0x29c
    float m_offGain;   // 0x2a0
    float m_onLeadIn;   // 0x2a4
    float m_offLeadIn;   // 0x2a8
    hkBool m_useBoneGains;   // 0x2ac
    float m_refPoseBlendGain;   // 0x2b0
    int m_restoreDefaultRefPosEventId;   // 0x2b4
    hkVector4f m_targetLocation;   // 0x2c0
    hkBool m_targetOutsideLimits;   // 0x2d0
    hkbEventProperty m_targetOutOfLimitEvent;   // 0x2d8
    int m_snapToTargetEventId;   // 0x2e8
    hkBool m_lookActive;   // 0x2ec
    hkBool m_modificationActive;   // 0x2ed
    float m_lookAtCameraX;   // 0x2f0
    float m_lookAtCameraY;   // 0x2f4
    float m_lookAtCameraZ;   // 0x2f8
    hkBool m_drawDebugInfo;   // 0x2fc
    hkBool m_prevLookAtTarget;   // 0x2fd
    hkBool m_targetOutsideLimitsPrev;   // 0x2fe
    hkBool m_buseCustomRefPose;   // 0x2ff
    float m_refPoseGain;   // 0x300
    hkBool m_snapToTarget;   // 0x304
    float m_timeStep;   // 0x308
    hkBool m_curLookAtTarget;   // 0x30c
    hkVector4f m_curTargetLocation;   // 0x310
    hkBool m_ballBonesValid;   // 0x320
};   // 0x330
