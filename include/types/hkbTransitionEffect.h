// hkbTransitionEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbGenerator.h"

class hkbBehaviorGraph;
class hkbContext;
class hkbGenerator;
class hkbStateMachine;
struct hkbSyncVariableSetup;

class hkbTransitionEffect : public hkbGenerator
{
public:
    // src: PC_PDB_2019
    enum SelfTransitionMode
    {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC,
        SELF_TRANSITION_MODE_CONTINUE,
        SELF_TRANSITION_MODE_RESET,
        SELF_TRANSITION_MODE_BLEND,
    };

    virtual ~hkbTransitionEffect();
    virtual bool isDone();
    virtual float getFromGeneratorBlendOutTime();
    virtual float getToGeneratorBlendInTime();
    virtual void setParentStateMachine(const hkbContext &, const hkbStateMachine &);
    virtual void computePatchedBindings(const hkbContext &, const hkbBehaviorGraph &);
    void setFromGenerator(hkbGenerator *);
    void setToGenerator(hkbGenerator *);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
    int computeSelfTransitionMode(const hkbContext &, hkbGenerator *);
    void applySelfTransitionMode(const hkbContext &, hkbGenerator *, int);
    int getEventMode();

    uint8_t m_selfTransitionMode[0x1];   // hkEnum<enum hkbTransitionEffect::SelfTransitionMode,signed char>, 0x88
    uint8_t m_eventMode[0x1];   // hkEnum<enum hkbTransitionEffect::EventMode,signed char>, 0x89
    uint8_t m_defaultEventMode[0x1];   // hkEnum<enum hkbTransitionEffect::EventMode,signed char>, 0x8a
    __declspec(align(8)) uint8_t m_patchedBindingInfo[0x8];   // hkRefPtr<hkReferencedObject>, 0x90
    hkbGenerator *m_fromGenerator;   // 0x98
    hkbGenerator *m_toGenerator;   // 0xa0
};   // 0xa8
