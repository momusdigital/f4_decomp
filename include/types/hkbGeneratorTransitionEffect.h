// hkbGeneratorTransitionEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbTransitionEffect.h"

class hkbContext;
class hkbGenerator;

class hkbGeneratorTransitionEffect : public hkbTransitionEffect
{
public:
    virtual ~hkbGeneratorTransitionEffect();
    void setTransitionGenerator(hkbGenerator *);
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void updateSync(const hkbContext &);
    void SetTimeInTransition(float);
    void updateInternal(const hkbContext &);
    void computeStage();

    __declspec(align(8)) uint8_t m_transitionGenerator[0x8];   // hkRefPtr<hkbGenerator>, 0xa8
    float m_blendInDuration;   // 0xb0
    float m_blendOutDuration;   // 0xb4
    hkBool m_syncToGeneratorStartTime;   // 0xb8
    uint8_t m_childState[0x2];   // hkEnum<enum hkbGeneratorTransitionEffect::ChildState,signed char>[2], 0xb9
    float m_timeInTransition;   // 0xbc
    float m_duration;   // 0xc0
    float m_effectiveBlendInDuration;   // 0xc4
    float m_effectiveBlendOutDuration;   // 0xc8
    uint8_t m_toGeneratorState[0x1];   // hkEnum<enum hkbGeneratorTransitionEffect::ToGeneratorState,signed char>, 0xcc
    hkBool m_echoTransitionGenerator;   // 0xcd
    uint8_t m_toGeneratorSelfTransitionMode[0x1];   // hkEnum<enum hkbTransitionEffect::SelfTransitionMode,signed char>, 0xce
    hkBool m_justActivated;   // 0xcf
    hkBool m_updateActiveNodes;   // 0xd0
    uint8_t m_stage[0x1];   // hkEnum<enum hkbGeneratorTransitionEffect::Stage,signed char>, 0xd1
};   // 0xd8
