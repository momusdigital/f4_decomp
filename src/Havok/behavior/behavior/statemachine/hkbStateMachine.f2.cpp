// Functions of Havok/behavior/behavior/statemachine/hkbStateMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbBindableCollector.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"

// @f4 0x14189f7a0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2226
namespace ns_hkbStateMachine_updateTransitionIntervalsForTime_TransitionInfoArray {
struct TransitionInfo {
    int32_t iFromEventId;
    int32_t iFromEventId2;
    float fFromTimeMin;
    float fFromTimeMax;
    int32_t iToEventId;
    int32_t iToEventId2;
    float fToTimeMin;
    float fToTimeMax;
    uint8_t ucPad20[0x22];
    uint8_t ucFlags;
    uint8_t ucPad43[5];
};

struct TransitionInfoArray {
    uint8_t ucPad00[0x10];
    TransitionInfo* pData;
    int32_t iSize;
    uint8_t ucPad1c[5];
    bool bHasTimeBounded;
};

struct ByteArray {
    uint8_t* pData;
    int32_t iSize;
    int32_t iCapacityAndFlags;
};

struct hkbStateMachine {
    uint8_t ucPad00[0x130];
    float fTimeInState;

    void updateTransitionIntervalsForTime(float afTimestep, const TransitionInfoArray* apTransitions, ByteArray& arFlags);
};

void hkbStateMachine::updateTransitionIntervalsForTime(
    float timestep,
    const TransitionInfoArray* transitions,
    ByteArray& flags) {
    if (transitions && transitions->bHasTimeBounded) {
        int32_t iCount = transitions->iSize;
        for (int32_t i = 0; i < iCount; ++i) {
            const TransitionInfo& rkInfo = transitions->pData[i];
            uint8_t& rucFlag = flags.pData[i];

            if ((rkInfo.ucFlags & 2) && rkInfo.iToEventId == -1 && rkInfo.iToEventId2 == -1) {
                if (fTimeInState + timestep >= rkInfo.fToTimeMin &&
                    (rkInfo.fToTimeMax <= 0.0f || fTimeInState <= rkInfo.fToTimeMax)) {
                    rucFlag |= 2;
                } else {
                    rucFlag &= ~2;
                }
            }

            if ((rkInfo.ucFlags & 1) && rkInfo.iFromEventId == -1 && rkInfo.iFromEventId2 == -1) {
                if (fTimeInState + timestep >= rkInfo.fFromTimeMin &&
                    (rkInfo.fFromTimeMax <= 0.0f || fTimeInState <= rkInfo.fFromTimeMax)) {
                    rucFlag |= 1;
                } else {
                    rucFlag &= ~1;
                }
            }
        }
    }
}
}   // namespace ns_hkbStateMachine_updateTransitionIntervalsForTime_TransitionInfoArray

// @f4 0x14189fe40  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2577
namespace ns_hkbStateMachine_allowDelayedAbuttedTransition {
class hkbGeneratorSyncInfo {
public:
    char m_syncPoints[128];
    float m_duration, m_localTime;
};
class hkbStateMachine;
class hkbTransitionEffect;
class hkbBehaviorGraph {
public:
    struct GlobalTransitionData {
        char m_transitionData[80];
        hkPointerMap<unsigned short, hkbStateMachine *> m_idToStateMachineTemplateMap;
    };
    char m_generatorData[232];
    GlobalTransitionData *m_globalTransitionData;
};
class hkbStateMachine {
public:
    struct TransitionInfo {
        char m_intervals[32];
        hkbTransitionEffect *m_transition;
        void *m_condition;
        int m_eventId, m_toStateId, m_fromNestedStateId, m_toNestedStateId;
        short m_priority, m_flags;
    };
    struct TransitionInfoArray {
        char m_referenceInfo[16];
        hkArray<TransitionInfo> m_transitions;
    };
    struct StateInfo {
        char m_bindableAndEvents[80];
        TransitionInfoArray *m_transitions;
    };
    struct TransitionInfoReference {
        short m_fromStateIndex, m_transitionIndex, m_stateMachineId;
        const TransitionInfo &get(const hkbStateMachine &machine, const hkbBehaviorGraph &graph) const {
            if (m_fromStateIndex == -1) {
                const hkbStateMachine *owner;
                if (m_stateMachineId == -1)
                    owner = &machine;
                else
                    owner = graph.m_globalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(static_cast<unsigned short>(m_stateMachineId), 0);
                return owner->m_wildcardTransitions->m_transitions[m_transitionIndex];
            }
            return machine.m_states[m_fromStateIndex]->m_transitions->m_transitions[m_transitionIndex];
        }
    };
    struct ProspectiveTransitionInfo {
        TransitionInfoReference m_transitionInfoReference, m_transitionInfoReferenceForTE;
        int m_toStateId;
    };
    struct DelayedTransitionInfo {
        ProspectiveTransitionInfo m_delayedTransition;
        float m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState, m_wasInAbutRangeLastFrame;
    };
    char m_generatorState[120];
    hkbGeneratorSyncInfo *m_syncInfo;
    char m_stateConfiguration[80];
    hkArray<StateInfo *> m_states;
    TransitionInfoArray *m_wildcardTransitions;
    void *m_stateIdToIndexMap;
    hkArray<void *> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags, m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState, m_lastLocalTime;
private:
    bool isTransitionInAbutmentRange(const hkbGeneratorSyncInfo &, hkbTransitionEffect *) const;
    bool allowDelayedAbuttedTransition(const hkbBehaviorGraph &, float);
};

// src: PC_PDB_2019 0x14189fe40
bool hkbStateMachine::allowDelayedAbuttedTransition(const hkbBehaviorGraph &rootBehavior, float timestep) {
    const hkbGeneratorSyncInfo &syncInfo = *m_syncInfo;
    float localTime = syncInfo.m_localTime;
    bool looped = localTime < m_lastLocalTime;
    bool found = false;
    for (int i = 0; i < m_delayedTransitions.getSize(); ++i) {
        DelayedTransitionInfo &delayed = m_delayedTransitions[i];
        const ProspectiveTransitionInfo &transition = delayed.m_delayedTransition;
        if (!(transition.m_transitionInfoReference.get(*this, rootBehavior).m_flags & 0x4000))
            continue;
        bool allow = syncInfo.m_duration == 0;
        if (!allow) {
            bool inRange = isTransitionInAbutmentRange(syncInfo, transition.m_transitionInfoReferenceForTE.get(*this, rootBehavior).m_transition);
            allow = syncInfo.m_duration == 0 || (!delayed.m_wasInAbutRangeLastFrame && inRange) ||
                (!delayed.m_wasInAbutRangeLastFrame && looped) || (looped && inRange) || delayed.m_timeDelayed > syncInfo.m_duration;
            if (!allow) {
                delayed.m_timeDelayed += timestep;
                delayed.m_wasInAbutRangeLastFrame = inRange;
            }
        }
        if (allow) {
            if (i > 0) {
                DelayedTransitionInfo tmp = m_delayedTransitions[i];
                m_delayedTransitions[i] = m_delayedTransitions[0];
                m_delayedTransitions[0] = tmp;
            }
            found = true;
            break;
        }
    }
    m_lastLocalTime = localTime;
    return found;
}
}   // namespace ns_hkbStateMachine_allowDelayedAbuttedTransition

// @f4 0x1418a0100  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2639
namespace ns_hkbStateMachine_isTransitionInAbutmentRange {
class hkbGeneratorSyncInfo
{
public:
    struct SyncPoint
    {
        int m_id;
        float m_time;
    };

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
};

class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
struct hkbNodeChildInfo;
class hkbNodeInternalStateInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, float);
    virtual void handleEvent(const hkbContext&, hkbEvent);
    virtual void deactivate(const hkbContext&);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, ChildrenInfo&);
    virtual bool isValid(const hkbCharacter*, hkStringPtr&) const;
    virtual void precompute(const hkbContext&);
    virtual hkbNode* cloneNode(hkbBehaviorGraph&) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject&) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph&, hkReferencedObject&) const;
    virtual void setInternalState(const hkReferencedObject&);
    virtual void setInternalStateUser(const hkbContext&, const hkReferencedObject&,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*>&);
    virtual void getActiveEvents(hkPointerMap<int, bool>&) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>&) const;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext&, const hkbGeneratorOutput**, hkbGeneratorOutput&, float) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext&);
    virtual void setLocalTime(const hkbContext&, float);
    virtual void startEcho(float);
    virtual void preUpdate(const hkbContext&, float);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>&, const hkbContext&);
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual bool isDone() = 0;
    virtual float getBlendInDuration() const = 0;
};

class hkbStateMachine
{
    bool isTransitionInAbutmentRange(const hkbGeneratorSyncInfo& syncInfo, hkbTransitionEffect* transition) const;
};

// src: PC_PDB_2019 0x1418a0100
bool hkbStateMachine::isTransitionInAbutmentRange(const hkbGeneratorSyncInfo& mySyncInfo,
                                                  hkbTransitionEffect* transitionEffect) const
{
    if (mySyncInfo.m_duration != 0.0f)
    {
        const float blendInDuration = transitionEffect ? transitionEffect->getBlendInDuration() : 0.0f;
        return mySyncInfo.m_duration - blendInDuration <= mySyncInfo.m_localTime;
    }
    return true;
}
}   // namespace ns_hkbStateMachine_isTransitionInAbutmentRange
