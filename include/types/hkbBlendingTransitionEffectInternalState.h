// hkbBlendingTransitionEffectInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hkbBlendingTransitionEffectInternalState : public hkReferencedObject
{
public:
    virtual ~hkbBlendingTransitionEffectInternalState();

    hkVector4f m_fromPos;   // 0x10
    hkQuaternionf m_fromRot;   // 0x20
    hkVector4f m_toPos;   // 0x30
    hkQuaternionf m_toRot;   // 0x40
    hkVector4f m_lastPos;   // 0x50
    hkQuaternionf m_lastRot;   // 0x60
    __declspec(align(8)) uint8_t m_characterPoseAtBeginningOfTransition[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x70
    float m_timeRemaining;   // 0x80
    float m_timeInTransition;   // 0x84
    uint8_t m_toGeneratorSelfTranstitionMode[0x1];   // hkEnum<enum hkbTransitionEffect::SelfTransitionMode,signed char>, 0x88
    hkBool m_initializeCharacterPose;   // 0x89
    hkBool m_alignThisFrame;   // 0x8a
    hkBool m_alignmentFinished;   // 0x8b
};   // 0x90
