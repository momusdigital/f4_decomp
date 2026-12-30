// hkbGeneratorTransitionEffectInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbGeneratorTransitionEffectInternalState : public hkReferencedObject
{
public:
    virtual ~hkbGeneratorTransitionEffectInternalState();

    float m_timeInTransition;   // 0x10
    float m_duration;   // 0x14
    float m_effectiveBlendInDuration;   // 0x18
    float m_effectiveBlendOutDuration;   // 0x1c
    uint8_t m_toGeneratorState[0x1];   // hkEnum<enum hkbGeneratorTransitionEffect::ToGeneratorState,signed char>, 0x20
    hkBool m_echoTransitionGenerator;   // 0x21
    uint8_t m_toGeneratorSelfTransitionMode[0x1];   // hkEnum<enum hkbTransitionEffect::SelfTransitionMode,signed char>, 0x22
    hkBool m_justActivated;   // 0x23
    hkBool m_updateActiveNodes;   // 0x24
    uint8_t m_stage[0x1];   // hkEnum<enum hkbGeneratorTransitionEffect::Stage,signed char>, 0x25
};   // 0x28
