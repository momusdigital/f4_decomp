// BSDirectAtModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class BSDirectAtModifier : public hkbModifier
{
public:
    virtual ~BSDirectAtModifier();
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    hkBool m_directAtOn;   // 0x58
    uint8_t m_target[0x1];   // hkEnum<enum BSDirectAtModifier::TARGET,signed char>, 0x59
    uint8_t m_context[0x1];   // hkEnum<enum BSDirectAtModifier::CONTEXT,signed char>, 0x5a
    short m_sourceBoneIndex;   // 0x5c
    hkBool m_offsetsCharacterRelative;   // 0x5e
    short m_startBoneIndex;   // 0x60
    short m_endBoneIndex;   // 0x62
    float m_limitHeadingDegreesCCW;   // 0x64
    float m_limitHeadingDegreesCW;   // 0x68
    float m_limitPitchDegreesUp;   // 0x6c
    float m_limitPitchDegreesDown;   // 0x70
    float m_onGain;   // 0x74
    float m_offGain;   // 0x78
    float m_onLeadIn;   // 0x7c
    float m_offLeadIn;   // 0x80
    float m_initialHeadingOffset;   // 0x84
    float m_initialPitchOffset;   // 0x88
    float m_initialGain;   // 0x8c
    hkBool m_allowSourceBonePoseCapture;   // 0x90
    float m_sourceBonePoseCaptureBlendGain;   // 0x94
    int m_useCurrentSourceBonePoseEventId;   // 0x98
    hkBool m_counteractSourceBoneWorldSpaceDelta;   // 0x9c
    int m_snapToTargetEventId;   // 0xa0
    float m_directAtCameraX;   // 0xa4
    float m_directAtCameraY;   // 0xa8
    float m_directAtCameraZ;   // 0xac
    hkBool m_drawDebugInfo;   // 0xb0
    hkBool m_active;   // 0xb1
    float m_currentHeadingOffset;   // 0xb4
    float m_currentPitchOffset;   // 0xb8
    float m_currentGain;   // 0xbc
    hkBool m_firstModify;   // 0xc0
    float m_headingOffset;   // 0xc4
    float m_pitchOffset;   // 0xc8
    hkBool m_buseSourceBonePoseCapture;   // 0xcc
    float m_sourceBonePoseGain;   // 0xd0
    hkQsTransformf m_sourceBonePoseCapture;   // 0xe0
    hkQsTransformf m_sourceBonePose;   // 0x110
    hkVector4f m_sourceBoneDirWS;   // 0x140
    hkBool m_snapToTarget;   // 0x150
    float m_timeStep;   // 0x154
    hkBool m_directAtTarget;   // 0x158
    hkVector4f m_targetLocation;   // 0x160
    hkQsTransformf m_worldTransform;   // 0x170
    __declspec(align(8)) uint8_t m_boneChainIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x1a0
};   // 0x1b0
