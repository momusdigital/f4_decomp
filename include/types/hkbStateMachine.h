// hkbStateMachine: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEvent.h"
#include "types/hkBool.h"
#include "types/hkbGenerator.h"

class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbTransitionEffect;

class hkClass;
class hkbStateMachine : public hkbGenerator
{
public:
    // src: PC_PDB_2019
    enum StartStateMode
    {
        START_STATE_MODE_DEFAULT,
        START_STATE_MODE_SYNC,
        START_STATE_MODE_RANDOM,
        START_STATE_MODE_CHOOSER,
    };

    virtual ~hkbStateMachine();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void deactivate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    void addState(int, hkbGenerator *, const char *);
    void removeState(int);
    void setState(int, const hkbContext &, bool, bool, bool);
    int getCurrentStateId(bool) const;
    int getCurrentStateId() const;
    void *getTransitionsFromAnyState() const;
    void changeStateId(int, int);
    int getStateIndex(int) const;
    bool isThereNextClosestStateId(const int, int, int &);
    bool canTransition(const hkbBehaviorGraph &) const;
    void endTransition(int, const hkbContext &, bool);
    void processEvent(const hkbContext &, int);
    void updateTransitions(const hkbContext &, int, bool);
    static void removeTransitionsToState(int, void *);
    void removeTransitionsToState(int);
    void setStateInternal(int, bool, const hkbContext &, bool);
    void updateTransitionIntervalsForTime(float);
    void updateActiveTransitions(const hkbContext &);
    void setSyncVariable(const hkbContext &, int);
    hkbStateMachine *getNestedStateMachineTemplate(const hkbBehaviorGraph &, int);
    void *getNestedStateMachineInfo(const hkbBehaviorGraph &, int);
    const hkbGenerator *getCurrentActiveChild() const;
    bool allowDelayedAbuttedTransition(const hkbBehaviorGraph &, float);
    bool isTransitionInAbutmentRange(const hkbGeneratorSyncInfo &, hkbTransitionEffect *) const;
    int getStartStateId(const hkbContext &);
    int getRandomState(const int *, int, const hkbBehaviorGraph &);
    void finish();
    void sendCurrentStateOnEnter(const hkbContext &);
    void sendCurrentStateOnExit(const hkbContext &);
    void setCurrentStateID(int);
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    __declspec(align(8)) uint8_t m_startStateIdSelector[0x8];   // hkRefPtr<hkbCustomIdSelector>, 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    signed char m_maxSimultaneousTransitions;   // 0xc5
    uint8_t m_startStateMode[0x1];   // hkEnum<enum hkbStateMachine::StartStateMode,signed char>, 0xc6
    uint8_t m_selfTransitionMode[0x1];   // hkEnum<enum hkbStateMachine::StateMachineSelfTransitionMode,signed char>, 0xc7
    hkBool m_isActive;   // 0xc8
    __declspec(align(8)) uint8_t m_states[0x10];   // hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator>, 0xd0
    void *m_wildcardTransitions;   // hkbStateMachine::TransitionInfoArray *, 0xe0
    void *m_stateIdToIndexMap;   // hkPointerMap<int,int,hkContainerHeapAllocator> *, 0xe8
    __declspec(align(8)) uint8_t m_activeTransitions[0x10];   // hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>, 0xf0
    __declspec(align(8)) uint8_t m_transitionFlags[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x100
    __declspec(align(8)) uint8_t m_wildcardTransitionFlags[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x110
    __declspec(align(8)) uint8_t m_delayedTransitions[0x10];   // hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>, 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    int getNumStates() const;
    bool isInTransition() const;
    int getUnusedStateId() const;
    void updateTransitionIntervalsForEvent(int);
};   // 0x148
