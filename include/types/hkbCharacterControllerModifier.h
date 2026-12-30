// hkbCharacterControllerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbCharacterControllerModifierControlData.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    virtual ~hkbCharacterControllerModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    hkbCharacterControllerModifierControlData m_controlData;   // 0x58
    hkVector4f m_initialVelocity;   // 0x70
    uint8_t m_initialVelocityCoordinates[0x1];   // hkEnum<enum hkbCharacterControllerModifier::InitialVelocityCoordinates,signed char>, 0x80
    uint8_t m_motionMode[0x1];   // hkEnum<enum hkbCharacterControllerModifier::MotionMode,signed char>, 0x81
    hkBool m_forceDownwardMomentum;   // 0x82
    hkBool m_applyGravity;   // 0x83
    hkBool m_setInitialVelocity;   // 0x84
    hkBool m_isTouchingGround;   // 0x85
    hkVector4f m_gravity;   // 0x90
    hkBool m_isInitialVelocityAdded;   // 0xa0
};   // 0xb0
