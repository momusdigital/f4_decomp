// Functions of Havok/behavior/behavior/statemachine/hkbStateMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkaRaycastInterface.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbVariableValue.h"
#include "shared/Alloc.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/Visitor.h"
#include "hkbContext.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbVariableBounds.h"
#include "fields/hkbStateMachine.h"
#include "fields/hkbBehaviorGraph.h"
#include "types/hkbCondition.h"
#include "types/hkbEventPayload.h"
#include "types/hkbGeneratorOutputUtils.h"
#include "types/hkbStateListener.h"
#include "types/hkbEventQueue.h"
#include "types/hkbGeneratorOutputListener.h"
#include "types/hkbSymbolIdMap.h"

// @f4 0x141898ab0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:203
namespace ns_hkbStateMachine_collectBindables {

struct VisitorVtable {
    void (*accept)(void* self, void* arg);
};

struct hkbBindableCollector {
    VisitorVtable* vtable;
};

struct StateInfo {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void accept(hkbBindableCollector* visitor);
};

struct hkbStateMachine {
    uint8_t unk000[0xd0];
    StateInfo** m_states_m_data;
    int m_states_m_size;
};

void hkbStateMachine_collectBindables(hkbStateMachine* container, hkbBindableCollector& collector)
{
    collector.vtable->accept(&collector, container);

    int count = container->m_states_m_size;
    for (int i = 0; i < count; ++i) {
        StateInfo* child = container->m_states_m_data[i];
        child->accept(&collector);
    }
}
}   // namespace ns_hkbStateMachine_collectBindables

// @f4 0x141898b30  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1289
namespace ns_hkbStateMachine_activate {
class hkbContext;
class hkbStateMachine;
class IStateMachineCallbackSingleton {
public:
  virtual ~IStateMachineCallbackSingleton();
  virtual void activate(const hkbContext &, hkbStateMachine *);
};
extern IStateMachineCallbackSingleton *IStateMachineCallbackSingleton_pInstance;
class hkbStateMachine {
public:
  struct TransitionInfo;
  struct TransitionInfoArray : hkReferencedObject {
    hkArray<TransitionInfo> m_transitions;
    bool hasEventlessTransitions() const;
  };
  struct StateInfo {
    char m_bindingAndEventState[80];
    hkRefPtr<TransitionInfoArray> m_transitions;
    void *m_generator;
    hkStringPtr m_name;
    int m_stateId;
    float m_probability;
    hkBool m_enable, m_hasEventlessTransitions;
  };
  virtual void activate(const hkbContext &context);
  char m_bindableState[40];
  hkUlong m_userData;
  char m_generatorAndSettings[144];
  hkBool m_isActive;
  hkArray<StateInfo *> m_states;
  TransitionInfoArray *m_wildcardTransitions;
  void *m_stateIdToIndexMap;
  hkArray<void *> m_activeTransitions;
  hkArray<hkUint8> m_transitionFlags, m_wildcardTransitionFlags;
  hkArray<void *> m_delayedTransitions;
  float m_timeInState, m_lastLocalTime;
  int m_previousStateId, m_nextStartStateIndexOverride;
  hkBool m_stateOrTransitionChanged, m_echoNextUpdate,
      m_hasEventlessWildcardTransitions;

private:
  int getStartStateId(const hkbContext &);
  void setStateInternal(int, bool, const hkbContext &, bool);
  void setSyncVariable(const hkbContext &, int);
};
// src: PC_PDB_2019 0x141898b30
void hkbStateMachine::activate(const hkbContext &context) {
  if (m_isActive)
    return;
  if (m_userData && IStateMachineCallbackSingleton_pInstance)
    IStateMachineCallbackSingleton_pInstance->activate(context, this);
  if (m_wildcardTransitions) {
    int count = m_wildcardTransitions->m_transitions.getSize();
    m_wildcardTransitionFlags.reserveExactly(count);
    m_wildcardTransitionFlags.setSize(count);
    m_hasEventlessWildcardTransitions =
        m_wildcardTransitions->hasEventlessTransitions();
  }
  int maximum = 0;
  const int numStates = m_states.getSize();
  for (int i = 0; i < numStates; ++i) {
    StateInfo *state = m_states[i];
    TransitionInfoArray *transitions = state->m_transitions.val();
    int count = !transitions ? 0 : transitions->m_transitions.getSize();
    maximum = hkMath::max2(maximum, count);
    state->m_hasEventlessTransitions =
        count > 0 ? transitions->hasEventlessTransitions() : false;
  }
  if (maximum > 0) {
    m_transitionFlags.reserveExactly(maximum);
    m_transitionFlags.setSize(maximum, 0);
  }
  int stateId = getStartStateId(context);
  setStateInternal(stateId, true, context, false);
  setSyncVariable(context, stateId);
  m_isActive = true;
  m_echoNextUpdate = false;
}
}   // namespace ns_hkbStateMachine_activate

// @f4 0x1418990d0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1875
namespace ns_hkbStateMachine_handleEvent {
class hkbNode;

// src: PC_PDB_2019 (hkbEvent, 0x18 bytes)
class hkbEvent : public hkbEventBase {
public:
    hkbNode* m_sender;
};

// src: PC_PDB_2019 (hkbStateMachine)
class hkbStateMachine {
public:
    virtual void handleEvent(const hkbContext& context, hkbEvent e);

    // Reacts to the event with the given id.
    void processEvent(const hkbContext& context, int eventId);
};

// Passes the event's id on to the state machine's event handling.
// src: PC_PDB_2019 0x1418990d0
void hkbStateMachine::handleEvent(const hkbContext& context, hkbEvent e)
{
    processEvent(context, e.m_id);
}
}   // namespace ns_hkbStateMachine_handleEvent

// @f4 0x1418990e0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1466
namespace ns_hkbStateMachine_deactivate {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbStateMachine;
struct IStateMachineCallbackSingleton;
struct Object3;
struct Object4;

struct hkbStateMachine
{
    void deactivate(void* context);
    uint8_t pad0[0x30];
    void* m_userData; // +0x30
    uint8_t pad38[0x90];
    unsigned char m_isActive_m_bool; // +0xc8
    uint8_t padc9[0x2f];
    int m_activeTransitions_m_size; // +0xf8
    uint8_t padfc[0x4];
    unsigned char m100; // +0x100
    uint8_t pad101[0xf];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    int m_delayedTransitions_m_size; // +0x128
};

struct IStateMachineCallbackSingleton
{
    virtual void vf0();
    virtual void OnActivateImpl();
    virtual void* OnDeactivateImpl(void*, hkbStateMachine*);
};

struct Object3
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object4
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

extern IStateMachineCallbackSingleton* IStateMachineCallbackSingleton_pInstance;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, void*, int, int);
void* hkbStateMachine_endTransition(hkbStateMachine*, int, void*, int);
void* hkbStateMachine_sendCurrentStateOnExit(hkbStateMachine*, void*);

// src: PC_PDB_2019 0x1418990e0
void hkbStateMachine::deactivate(void* context)
{
    __int64 tmp;
    if (this->m_isActive_m_bool != 0)
    {
        if (this->m_userData != 0 && IStateMachineCallbackSingleton_pInstance != 0)
        {
            IStateMachineCallbackSingleton_pInstance->OnDeactivateImpl(context, this);
        }
        hkbStateMachine_endTransition(this, this->m_activeTransitions_m_size - 1, context, 0);
        this->m_delayedTransitions_m_size = 0;
        hkbStateMachine_sendCurrentStateOnExit(this, context);
        Object3* sub = (Object3*)&this->m100;
        if ((int)(sub->mc & 0x3fffffff) < 0)
        {
            hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, sub, 0, 1);
        }
        Object4* sub2 = (Object4*)&this->m110;
        if ((int)(sub2->mc & 0x3fffffff) < 0)
        {
            hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, sub2, 0, 1);
        }
        this->m_isActive_m_bool = 0;
    }
}
}   // namespace ns_hkbStateMachine_deactivate

// @f4 0x1418991c0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:217
namespace ns_hkbStateMachine_getMaxNumChildren {
typedef int8_t hkInt8;
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;


class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbTransitionEffect;
class hkbCondition;
class hkbStateListener;
class hkbStateMachineEventPropertyArray;
enum hkbNodeType {};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState {};

    virtual int getMaxNumChildren(int flags);

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4]; // the Havok header's own member
};


class hkbStateMachine : public hkbGenerator
{
public:
    enum StartStateMode {};
    enum StateMachineSelfTransitionMode {};

    enum GetChildrenFlagBits
    {
        FLAG_ACTIVE_ONLY = 1
    };

    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    struct TransitionInfo
    {
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkInt16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo, hkContainerHeapAllocator> m_transitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkbStateListener*, hkContainerHeapAllocator> m_listeners;
        hkbStateMachineEventPropertyArray* m_enterNotifyEvents;
        hkbStateMachineEventPropertyArray* m_exitNotifyEvents;
        TransitionInfoArray* m_transitions;
        hkbGenerator* m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
    };

    virtual int getMaxNumChildren(int flags);

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, hkInt8> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;
    TransitionInfoArray* m_wildcardTransitions;
};

// All states, plus every transition (per state and wildcard) that carries an effect; only one when just the active
// child is asked for.
// src: PC_PDB_2019 0x1418991c0
int hkbStateMachine::getMaxNumChildren(int flags)
{
    if (flags & FLAG_ACTIVE_ONLY)
        return 1;

    int numChildren = m_states.getSize();
    for (int i = 0; i < m_states.getSize(); i++)
    {
        const TransitionInfoArray* transitions = m_states[i]->m_transitions;
        if (transitions)
        {
            for (int j = 0; j < transitions->m_transitions.getSize(); j++)
            {
                if (transitions->m_transitions[j].m_transition)
                    numChildren++;
            }
        }
    }
    if (m_wildcardTransitions)
    {
        for (int j = 0; j < m_wildcardTransitions->m_transitions.getSize(); j++)
        {
            if (m_wildcardTransitions->m_transitions[j].m_transition)
                numChildren++;
        }
    }
    return numChildren;
}
}   // namespace ns_hkbStateMachine_getMaxNumChildren

// @f4 0x141899260  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:284
namespace ns_hkbStateMachine_getChildren {
class hkbEventPropertyArray;
class hkbGenerator;
class hkbStateListener;
class hkbVariableBindingSet;
class hkbCondition;
struct hkbNodeChildInfo;

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum
    {
        ACTIVE_ONLY = 1
    };

    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>* m_children;
    };

    virtual ~hkbNode();
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

private:
    unsigned char m_nodeData[0x20];
};

class hkbGenerator : public hkbNode
{
public:
    virtual ~hkbGenerator();

private:
    unsigned char m_generatorData[0x38];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual ~hkbTransitionEffect();
};

struct hkbNodeChildInfo
{
    hkbNodeChildInfo()
        : m_node(nullptr), m_generator(nullptr), m_childFlags(0), m_isActive(false), m_auxiliaryFlags(0)
    {
    }

    const hkbNode* m_node;
    const hkbGenerator* m_generator;
    hkUint16 m_childFlags;
    hkBool m_isActive;
    hkUint8 m_auxiliaryFlags;
};

class hkbStateMachine : public hkbGenerator
{
public:
    virtual ~hkbStateMachine();
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

private:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    class TransitionInfo
    {
    public:
        ~TransitionInfo();

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        virtual ~TransitionInfoArray();
        hkArray<TransitionInfo> m_transitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        virtual ~StateInfo();

        hkArray<hkRefPtr<hkbStateListener>> m_listeners;
        hkRefPtr<hkbEventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<hkbEventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
    };

    const hkbGenerator* getCurrentActiveChild() const;

    unsigned char m_stateMachineSettings[0x48];
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;

    static_assert(sizeof(TransitionInfo) == 0x48, "TransitionInfo layout");
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbNodeChildInfo) == 0x18, "hkbNodeChildInfo layout");

// src: shared symbol map
void hkbStateMachine::getChildren(int flags, ChildrenInfo& childrenInfo)
{
    if (flags & ACTIVE_ONLY) {
        childrenInfo.m_children->setSize(1);
        const hkbGenerator* activeChild = getCurrentActiveChild();
        (*childrenInfo.m_children)[0].m_node = activeChild;
        (*childrenInfo.m_children)[0].m_isActive = true;
        return;
    }

    int numChildren = 0;
    for (; numChildren < m_states.getSize(); ++numChildren) {
        childrenInfo.m_children->setSize(numChildren + 1);
        (*childrenInfo.m_children)[numChildren].m_node = m_states[numChildren]->m_generator;
    }

    const int numStates = m_states.getSize();
    for (int stateIndex = 0; stateIndex < numStates; ++stateIndex) {
        if (const TransitionInfoArray* transitions = m_states[stateIndex]->m_transitions) {
            const hkArray<TransitionInfo>& stateTransitions = transitions->m_transitions;
            hkLong remaining = stateTransitions.getSize();
            if (remaining > 0) {
                hkLong transitionOffset = 0;
                do {
                    if (hkAddByteOffsetConst(stateTransitions.begin(), transitionOffset)->m_transition) {
                        childrenInfo.m_children->setSize(numChildren + 1);
                        (*childrenInfo.m_children)[numChildren].m_node =
                            hkAddByteOffsetConst(stateTransitions.begin(), transitionOffset)->m_transition;
                        ++numChildren;
                    }
                    transitionOffset += sizeof(TransitionInfo);
                } while (--remaining != 0);
            }
        }
    }

    const TransitionInfoArray* wildcardTransitions = m_wildcardTransitions;
    if (wildcardTransitions) {
        const int numTransitions = wildcardTransitions->m_transitions.getSize();
        for (int transitionIndex = 0; transitionIndex < numTransitions; ++transitionIndex) {
            if (wildcardTransitions->m_transitions[transitionIndex].m_transition) {
                childrenInfo.m_children->setSize(numChildren + 1);
                (*childrenInfo.m_children)[numChildren].m_node =
                    wildcardTransitions->m_transitions[transitionIndex].m_transition;
                ++numChildren;
            }
        }
    }
}
}   // namespace ns_hkbStateMachine_getChildren

// @f4 0x141899d70  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:485
namespace ns_hkbStateMachine_setInternalStateUser {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbNodeInternalStateInfo;
class hkbStateMachine;
class hkbTransitionEffect;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;

typedef hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator> hkbNodeStateMap;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual hkUint32 copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    char m_otherBindableMembers[0x18];
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void reservedInternalStateHook(const hkbContext& context, const hkReferencedObject& state, hkbNodeStateMap& states);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& behavior) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& behavior, hkReferencedObject& state) const;
    virtual void setInternalState(const hkReferencedObject& state);
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state, hkbNodeStateMap& states);
    virtual void getActiveEvents(hkPointerMap<int, bool>& events) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    char m_otherNodeMembers[0x0E];
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate();
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& context);
    virtual void setLocalTime(const hkbContext& context, hkReal localTime);
    virtual void updateGenerator(const hkbContext& context, hkReal timestep);
    virtual void preUpdate(const hkbContext& context, hkReal timestep);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);

    char m_otherGeneratorMembers[0x38];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual void setFromGenerator(hkbGenerator* generator) = 0;
    virtual void setToGenerator(hkbGenerator* generator) = 0;
    virtual bool isDone() const = 0;
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& stateMachine);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behavior);

    char m_otherTransitionMembers[0x10];
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct TransitionInfo
    {
        char m_intervals[0x20];
        hkRefPtr<hkbTransitionEffect> m_transition;
        char m_otherTransitionMembers[0x20];
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    class StateInfo : public hkReferencedObject
    {
    public:
        char m_otherStateMembers[0x40];
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    struct ActiveTransitionInfo
    {
        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    virtual void setInternalStateUser(
        const hkbContext& context, const hkReferencedObject& state, hkbNodeStateMap& states) override;
    int getStateIndex(int stateId) const;
    inline TransitionInfo* getTransitionInfo(
        const hkbBehaviorGraph& behavior, const TransitionInfoReference& reference) const;

    char m_otherStateMachineMembers[0x48];
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct StateMachineInfo
    {
        hkbStateMachine* m_stateMachine;
        hkbBehaviorGraph* m_behavior;
        char m_otherStateMachineInfoMembers[0x20];
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        char m_otherGlobalTransitionMembers[0x10];
        hkPointerMap<const hkbNode*, int> m_stateMachineToIndex;
        char m_transitionsByStateMachine[0x10];
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachine;
    };

    hkbNode* getNodeTemplate(const hkbNode* node) const;
    hkUint16 getUniqueIdForTransitionEffect();

    char m_otherBehaviorGraphMembers[0x60];
    GlobalTransitionData* m_globalTransitionData;
};

class hkbCharacter
{
public:
    char m_otherCharacterMembers[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

inline hkbStateMachine::TransitionInfo* hkbStateMachine::getTransitionInfo(
    const hkbBehaviorGraph& behavior, const TransitionInfoReference& reference) const
{
    if (reference.m_fromStateIndex == -1) {
        const hkbStateMachine* stateMachine =
            reference.m_stateMachineId == -1
                ? this
                : behavior.m_globalTransitionData->m_idToStateMachine.getWithDefault(
                      static_cast<hkUint16>(reference.m_stateMachineId), nullptr);
        return &stateMachine->m_wildcardTransitions->m_transitions[reference.m_transitionIndex];
    }
    return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions[reference.m_transitionIndex];
}

// src: PC_PDB_2019 0x141899d70
void hkbStateMachine::setInternalStateUser(
    const hkbContext& context, const hkReferencedObject& _internalState, hkbNodeStateMap& nodeIdToInternalState)
{
    const hkbStateMachineInternalState& internalState = static_cast<const hkbStateMachineInternalState&>(_internalState);
    const int numTransitions = m_activeTransitions.getSize();
    for (int i = 0; i < numTransitions; ++i) {
        ActiveTransitionInfo& activeTransition = m_activeTransitions[i];
        hkbBehaviorGraph* rootBehavior = context.m_rootBehavior;
        if (!rootBehavior) {
            rootBehavior = context.m_character->m_behaviorGraph;
        }
        const TransitionInfoReference& transitionReference = activeTransition.m_transitionInfoReferenceForTE;
        hkbTransitionEffect* effect = static_cast<hkbTransitionEffect*>(
            getTransitionInfo(*rootBehavior, transitionReference)->m_transition->cloneNode(*rootBehavior));
        effect->setParentStateMachine(context, *this);

        if (transitionReference.m_stateMachineId != -1 && effect->m_variableBindingSet.val()) {
            const hkbNode* stateMachineTemplate = rootBehavior->getNodeTemplate(this);
            const int stateMachineIndex =
                rootBehavior->m_globalTransitionData->m_stateMachineToIndex.getWithDefault(stateMachineTemplate, -1);
            const hkbBehaviorGraph::GlobalTransitionData& globalTransitions = *rootBehavior->m_globalTransitionData;
            const hkbBehaviorGraph* stateMachineBehavior =
                globalTransitions.m_stateMachineInfos[stateMachineIndex].m_behavior;
            const hkbStateMachine* transitionMachine = globalTransitions.m_idToStateMachine.getWithDefault(
                static_cast<hkUint16>(transitionReference.m_stateMachineId), nullptr);
            const int transitionMachineIndex =
                rootBehavior->m_globalTransitionData->m_stateMachineToIndex.getWithDefault(transitionMachine, -1);
            const hkbBehaviorGraph* transitionBehavior =
                rootBehavior->m_globalTransitionData->m_stateMachineInfos[transitionMachineIndex].m_behavior;
            if (transitionBehavior != stateMachineBehavior) {
                effect->computePatchedBindings(context, *transitionBehavior);
            }
        }

        effect->addReference();
        effect->m_id = rootBehavior->getUniqueIdForTransitionEffect();
        activeTransition.m_transitionEffect = effect;
        const hkbNodeInternalStateInfo* transitionState =
            internalState.m_activeTransitions[i].m_transitionEffectInternalStateInfo;
        if (transitionState) {
            nodeIdToInternalState.insert(effect->m_id, transitionState);
            activeTransition.m_transitionEffectInternalStateInfo = nullptr;
        }

        effect->m_toGenerator = m_states[getStateIndex(activeTransition.m_toStateId)]->m_generator.val();
        if (i == 0) {
            effect->m_fromGenerator = m_states[getStateIndex(activeTransition.m_fromStateId)]->m_generator.val();
        } else {
            effect->m_fromGenerator = m_activeTransitions[i - 1].m_transitionEffect;
        }
    }
}
}   // namespace ns_hkbStateMachine_setInternalStateUser

// @f4 0x14189a020  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:575
namespace ns_hkbStateMachine_getActiveEvents {
typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;
typedef unsigned short hkUint16;

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1416dca50
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <typename KEY, typename VAL, typename ALLOCATOR>
class hkPointerMap
{
public:
    void insert(KEY key, VAL val) { m_map.insert(ALLOCATOR::get(), hkUlong(key), hkUlong(val)); }

    hkMapBase<hkUlong, hkUlong, hkMapOperations<hkUlong> > m_map;
};

class hkbStateMachine
{
public:
    class TransitionInfoArray;

    struct StateInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkUint64 unk20;
        hkUint64 unk28;
        hkUint64 unk30;
        hkUint64 unk38;
        hkUint64 unk40;
        hkUint64 unk48;
        TransitionInfoArray* m_transitions;
    };

    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const;

private:
    // src: PC_PDB_2019 0x1418a0830
    static void insertActiveEvents(const TransitionInfoArray* transitions, hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents);

public:
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0A0;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    hkUint64 unk0C0;
    hkUint64 unk0C8;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkUint64 unk0E8;
    hkUint64 unk0F0;
    hkUint64 unk0F8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    unsigned int unk140;
    hkUint16 m_currentStateIndexAndEntered;
};

// src: PC_PDB_2019 0x14189a020
void hkbStateMachine::getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const
{
    insertActiveEvents(m_states.m_data[m_currentStateIndexAndEntered >> 1]->m_transitions, activeEvents);
    insertActiveEvents(m_wildcardTransitions, activeEvents);

    if (m_returnToPreviousStateEventId >= 0)
    {
        activeEvents.insert(m_returnToPreviousStateEventId, true);
    }
    if (m_randomTransitionEventId >= 0)
    {
        activeEvents.insert(m_randomTransitionEventId, true);
    }
    if (m_transitionToNextHigherStateEventId >= 0)
    {
        activeEvents.insert(m_transitionToNextHigherStateEventId, true);
    }
    if (m_transitionToNextLowerStateEventId >= 0)
    {
        activeEvents.insert(m_transitionToNextLowerStateEventId, true);
    }
}
}   // namespace ns_hkbStateMachine_getActiveEvents

// @f4 0x14189a100  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:593
namespace ns_hkbStateMachine_getActiveVariablesSpecial {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hkbGenerator { public: virtual ~hkbGenerator(); };
class hkbStateMachine : public hkbGenerator {
public:
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t m_eventToSendWhenStateOrTransitionChanges_m_payload;
    uint64_t m_eventToSendWhenStateOrTransitionChanges_m_sender;
    uint64_t m_startStateIdSelector_m_pntr;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;   // bc
};

// src: PC_PDB_2019 0x14189a100
void hkbStateMachine::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const {
    if (m_syncVariableIndex >= 0)
        activeVariables.insert(m_syncVariableIndex, true);
}
}   // namespace ns_hkbStateMachine_getActiveVariablesSpecial

// @f4 0x14189a130  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1390
namespace ns_hkbStateMachine_generate {
// src: PC_PDB_2019 0x14189a130


class hkbStateMachine
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput,
                          hkbGeneratorOutput& output, float timeOffset) const;

    unsigned char m_unk000[0xc0];  // 0x008
    bool m_hasStateToGenerate;     // 0x0c8
};

void hkbStateMachine::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput,
                               hkbGeneratorOutput& output, float timeOffset) const
{
    if (!m_hasStateToGenerate)
        return;

    const hkbGeneratorOutput* childrenOutput = *activeChildrenOutput;
    if (&output == childrenOutput)
        return;

    hkbGeneratorOutputUtils::copyGeneratorOutput(*childrenOutput, output);
}
}   // namespace ns_hkbStateMachine_generate

// @f4 0x14189a160  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:598
struct Obj
{
    bool hkbStateMachine_canRecycleOutput();
};

bool Obj::hkbStateMachine_canRecycleOutput()
{
    return true;
}

// @f4 0x14189a220  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1500
namespace ns_hkbStateMachine_startEcho {
struct hkbStateMachine;

struct hkbStateMachine
{
    uint8_t pad0[0x141];
    unsigned char m_echoNextUpdate; // +0x141
};


void hkbStateMachine_startEcho(hkbStateMachine* apArg1)
{
    apArg1->m_echoNextUpdate = 1;
}
}   // namespace ns_hkbStateMachine_startEcho

// @f4 0x14189a230  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2854
namespace ns_hkbStateMachine_ActiveTransitionInfo_dtor {
// addr: 0x14189a230
// src: reasoned

struct hkbNodeInternalStateInfo {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void DeleteThis();

    union {
        struct {
            uint16_t refCount;
            uint16_t flags;
        };
        volatile long rawRefCount;
    };
};

struct ActiveTransitionInfo {
    void* unk00;
    hkbNodeInternalStateInfo* value;
};

void hkbStateMachine_ActiveTransitionInfo_dtor(ActiveTransitionInfo* holder)
{
    hkbNodeInternalStateInfo* object = holder->value;
    if (!object || object->flags == 0) {
        return;
    }

    long count;
    long next;
    do {
        count = object->rawRefCount;
        next = (((count - 1) ^ count) & 0xFFFF) ^ count;
    } while (_InterlockedCompareExchange(&object->rawRefCount, next, count) != count);

    if ((uint16_t)next == 0) {
        object->DeleteThis();
    }
}
}   // namespace ns_hkbStateMachine_ActiveTransitionInfo_dtor

// @f4 0x14189a280  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:35
namespace ns_hkbStateMachine_TransitionInfoArray_ctor {
// src: PC_PDB_2019 0x14189a280 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


struct hkArray_hkbStateMachine_TransitionInfo_hkContain_e898
{
    hkArray_hkbStateMachine_TransitionInfo_hkContain_e898() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_21
{
    hkBool_21() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x6];
};

namespace hkbStateMachine {
class TransitionInfoArray : public hkReferencedObject
{
public:
    TransitionInfoArray();

    hkArray_hkbStateMachine_TransitionInfo_hkContain_e898 m_transitions;   // 10 hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator>
    hkBool m_hasEventlessTransitions;   // 20 hkBool
    hkBool_21 m_hasTimeBoundedTransitions;   // 21 hkBool
};
}


hkbStateMachine::TransitionInfoArray::TransitionInfoArray()
    : m_transitions(), m_hasEventlessTransitions(), m_hasTimeBoundedTransitions()
{
}
}   // namespace ns_hkbStateMachine_TransitionInfoArray_ctor

// @f4 0x14189a2c0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2862
namespace ns_hkbStateMachine_TransitionInfoArray_hasEventlessTransitions {
struct TransitionInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int32_t flag;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

struct TransitionInfoArray
{
    uint64_t unk00;
    uint64_t unk08;
    TransitionInfo* items;
    int32_t count;
    bool hasEventlessTransitions();
};

bool TransitionInfoArray::hasEventlessTransitions()
{
    bool result = false;
    int32_t count = this->count;
    for (int32_t i = 0; i < count; ++i)
    {
        result |= (items[i].flag == -1);
    }
    return result;
}
}   // namespace ns_hkbStateMachine_TransitionInfoArray_hasEventlessTransitions

// @f4 0x14189a430  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:41
namespace ns_hkbStateMachine_TransitionInfoArray_ctor_hkFinishLoadedObjectFlag {
class hkbCondition;
class hkbTransitionEffect;

class hkbStateMachine
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        hkReal m_enterTime;
        hkReal m_exitTime;
    };

    struct TransitionInfo
    {
        enum FlagBits
        {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        explicit TransitionInfoArray(hkFinishLoadedObjectFlag flag);
        virtual ~TransitionInfoArray();

        hkArray<TransitionInfo> m_transitions;
        hkBool m_hasEventlessTransitions;
        hkBool m_hasTimeBoundedTransitions;
    };
};

// src: PC_PDB_2019 0x14189a430
hkbStateMachine::TransitionInfoArray::TransitionInfoArray(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_transitions(flag)
{
    if (flag.m_finishing) {
        m_hasEventlessTransitions = false;
        m_hasTimeBoundedTransitions = false;
        const hkLong numTransitions = m_transitions.getSize();
        for (hkLong i = 0; i < numTransitions; ++i) {
            const TransitionInfo& transition = m_transitions.begin()[i];
            m_hasEventlessTransitions = m_hasEventlessTransitions || transition.m_eventId == -1;
            m_hasTimeBoundedTransitions =
                m_hasTimeBoundedTransitions ||
                ((transition.m_flags & TransitionInfo::FLAG_USE_INITIATE_INTERVAL) != 0 &&
                 transition.m_initiateInterval.m_enterEventId == -1 && transition.m_initiateInterval.m_exitEventId == -1) ||
                ((transition.m_flags & TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) != 0 &&
                 transition.m_triggerInterval.m_enterEventId == -1 && transition.m_triggerInterval.m_exitEventId == -1);
        }
    }
}
}   // namespace ns_hkbStateMachine_TransitionInfoArray_ctor_hkFinishLoadedObjectFlag

// @f4 0x14189a9e0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2153
namespace ns_hkbStateMachine_StateInfo_setGenerator {
class hkbGenerator;
struct StateInfo;

struct StateInfo
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    void setGenerator(hkbGenerator* apArg2);
};

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    int m_memSizeAndRefCount; // +0x8
};

static inline void HkAddReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if ((((&o->m_memSizeAndRefCount)[0] >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

void StateInfo::setGenerator(hkbGenerator* generator)
{
    if (generator != 0)
    {
        HkAddReference(generator);
    }
    if (m58 != 0)
    {
        HkRemoveReference(m58);
    }
    m58 = generator;
}
}   // namespace ns_hkbStateMachine_StateInfo_setGenerator

// @f4 0x14189aa70  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2041
namespace ns_hkbStateMachine_StateInfo_addListener {
// src: PC_PDB_2019 0x14189aa70
class hkMemoryAllocator;
class hkContainerHeapAllocator_x;
struct hkArrayUtil { static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkArrayL {
    hkbStateListener** data;
    int size;
    int capAndFlags;
};
class StateInfo {
public:
    void addListener(hkbStateListener* listener);
    char pad[0x30];
    hkArrayL m_listeners;
};
void hkbStateMachine_StateInfo_addListener(StateInfo* self, hkbStateListener* listener)
{
    listener->addReference();
    hkArrayL* a = &self->m_listeners;
    if (a->size == (a->capAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, a, 8);
    a->data[a->size++] = listener;
}
}   // namespace ns_hkbStateMachine_StateInfo_addListener

// @f4 0x14189af80  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2059
namespace ns_hkbStateMachine_StateInfo_onUpdate {
struct hkbStateListener {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void onEnterImplementation();
    virtual void onUpdateImplementation(void* arg2, float value, void* arg4);
};

struct StateInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    hkbStateListener** listeners;
    int32_t listenerCount;
    void onUpdate(void* context, float value, void* sm);
};

void StateInfo::onUpdate(void* context, float timestep, void* sm)
{
    for (int32_t i = 0; i < listenerCount; ++i) {
        hkbStateListener* listener = listeners[i];
        listener->onUpdateImplementation(context, timestep, sm);
    }
}
}   // namespace ns_hkbStateMachine_StateInfo_onUpdate

// @f4 0x14189b010  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2067
namespace ns_hkbStateMachine_StateInfo_onEnter {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

template<class T0> class hkQueue;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkClass;
class hkCriticalSection;
struct hkJob;
class hkaBoneAttachment;
class hkbAnimationBindingSet;
struct hkbAttachmentInstance;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbBindableCollector;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbCondition;
class hkbContext;
class hkbCustomIdSelector;
class hkbDockingDriver;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbEventProperty;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbReferencedGeneratorSyncInfo;
class hkbSharedEventQueue;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbTransitionEffect;
class hkbVariableInfo;
class hkbVariableValueSet;
class hkbWorld;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// havok/source/behavior/behavior/node/hkbbindable.h:30  (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbBindable();   // slot 0 (+0x0)
    virtual void collectBindables(hkbBindableCollector & collector);   // slot 4 (+0x20)
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior, bool reverse);   // slot 5 (+0x28)
    virtual void copyVariableToEnable(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior);   // slot 6 (+0x30)
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
// havok/source/behavior/behavior/event/hkbevent.h:22  (size 0x10)
class hkbEventBase
{
public:
    hkbEventBase(int id, hkbEventPayload* payload);
    hkbEventBase(const hkbEventBase& e);
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
// havok/source/behavior/behavior/event/hkbevent.h:82  (size 0x18)
class hkbEvent : public hkbEventBase
{
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender);
    hkbEvent(const hkbEvent& e);
    hkbNode* m_sender;   // 0x10
};
// havok/source/behavior/behavior/node/hkbnode.h:191  (size 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    // virtual list not emitted: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
// havok/source/behavior/behavior/generator/hkbgenerator.h:25  (size 0x88)
class hkbGenerator : public hkbNode
{
public:
    // virtual list not emitted: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
// Havok/behavior/behavior/statemachine/hkbstatemachine.h:44  (size 0x148)
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class EventPropertyArray;
    struct ProspectiveTransitionInfo;
    class StateInfo;
    struct TimeInterval;
    class TransitionInfo;
    class TransitionInfoArray;
    struct TransitionInfoReference;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:485  (size 0x78)
    class StateInfo : public hkbBindable
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~StateInfo();   // slot 0 (+0x0)
        void onEnter(hkbContext const & context, hkbStateMachine & sm);   // the target
        hkArray<hkbStateListener *,hkContainerHeapAllocator> m_listeners;   // 0x30
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_enterNotifyEvents;   // 0x40
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_exitNotifyEvents;   // 0x48
        hkRefPtr<hkbStateMachine::TransitionInfoArray> m_transitions;   // 0x50
        hkRefPtr<hkbGenerator> m_generator;   // 0x58
        hkStringPtr m_name;   // 0x60
        int m_stateId;   // 0x68
        float m_probability;   // 0x6c
        hkBool m_enable;   // 0x70
        hkBool m_hasEventlessTransitions;   // 0x71
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:435  (size 0x28)
    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~TransitionInfoArray();   // slot 0 (+0x0)
        hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator> m_transitions;   // 0x10
        hkBool m_hasEventlessTransitions;   // 0x20
        hkBool m_hasTimeBoundedTransitions;   // 0x21
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:150  (size 0x10)
    struct TimeInterval
    {
        int m_enterEventId;   // 0x0
        int m_exitEventId;   // 0x4
        float m_enterTime;   // 0x8
        float m_exitTime;   // 0xc
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:173  (size 0x48)
    class TransitionInfo
    {
    public:
        enum TransitionFlags {};   // enumerators are not in the PDB facts
        hkbStateMachine::TimeInterval m_triggerInterval;   // 0x0
        hkbStateMachine::TimeInterval m_initiateInterval;   // 0x10
        hkbTransitionEffect* m_transition;   // 0x20
        hkbCondition* m_condition;   // 0x28
        int m_eventId;   // 0x30
        int m_toStateId;   // 0x34
        int m_fromNestedStateId;   // 0x38
        int m_toNestedStateId;   // 0x3c
        short m_priority;   // 0x40
        hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags,short> m_flags;   // 0x42
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:325  (size 0x6)
    struct TransitionInfoReference
    {
        short m_fromStateIndex;   // 0x0
        short m_transitionIndex;   // 0x2
        short m_stateMachineId;   // 0x4
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:368  (size 0x28)
    struct ActiveTransitionInfo
    {
        hkbTransitionEffect* m_transitionEffect;   // 0x0
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;   // 0x8
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;   // 0x10
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x16
        int m_fromStateId;   // 0x1c
        int m_toStateId;   // 0x20
        hkBool m_isReturnToPreviousState;   // 0x24
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:409  (size 0x10)
    struct ProspectiveTransitionInfo
    {
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;   // 0x0
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x6
        int m_toStateId;   // 0xc
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:1087  (size 0x18)
    struct DelayedTransitionInfo
    {
        hkbStateMachine::ProspectiveTransitionInfo m_delayedTransition;   // 0x0
        float m_timeDelayed;   // 0x10
        hkBool m_isDelayedTransitionReturnToPreviousState;   // 0x14
        hkBool m_wasInAbutRangeLastFrame;   // 0x15
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:466  (size 0x20)
    class EventPropertyArray : public hkReferencedObject
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~EventPropertyArray();   // slot 0 (+0x0)
        hkArray<hkbEventProperty,hkContainerHeapAllocator> m_events;   // 0x10
    };
    // virtual list not emitted: base hkbGenerator: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:52  (size 0x40)
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:40  (size 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:244  (size 0x60)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    // virtual list not emitted: base hkbGenerator: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    hkbNode * getNodeTemplate(hkbNode const * nodeClone) const;   // callee 0x14173dbe0
    hkbSymbolIdMap* getEventIdMap() const;
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:17  (size 0x18)
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};
// havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:23  (size 0xa8)
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:57  (size 0x8)
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:78  (size 0x14)
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
// havok/source/behavior/behavior/event/hkbeventpayload.h:32  (size 0x10)
class hkbEventPayload : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbEventPayload();   // slot 0 (+0x0)
};
// Havok/behavior/behavior/utils/hkbcustomidselector.h:18  (size 0x10)
class hkbCustomIdSelector : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkbCustomIdSelector member (folded code or pure virtual)
};
// havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h:26  (size 0xa8)
class hkbTransitionEffect : public hkbGenerator
{
public:
    enum EventMode {};   // enumerators are not in the PDB facts
    enum SelfTransitionMode {};   // enumerators are not in the PDB facts
    hkEnum<hkbTransitionEffect::SelfTransitionMode,signed char> m_selfTransitionMode;   // 0x88
    hkEnum<hkbTransitionEffect::EventMode,signed char> m_eventMode;   // 0x89
    hkEnum<hkbTransitionEffect::EventMode,signed char> m_defaultEventMode;   // 0x8a
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;   // 0x90
    hkbGenerator* m_fromGenerator;   // 0x98
    hkbGenerator* m_toGenerator;   // 0xa0
};
// Havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h:20  (size 0x30)
class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;   // 0x10
    hkStringPtr m_name;   // 0x18
    hkRefPtr<hkReferencedObject> m_internalState;   // 0x20
    unsigned short m_nodeId;   // 0x28
    hkBool m_hasActivateBeenCalled;   // 0x2a
    hkBool m_isModifierEnabled;   // 0x2b
};
// Havok/behavior/behavior/statemachine/hkbstatelistener.h:25  (size 0x10)
class hkbStateListener : public hkReferencedObject
{
public:
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& sm);
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm);
    virtual void onExitImplementation(const hkbContext& context, hkbStateMachine& sm);
};
// havok/source/behavior/behavior/event/hkbevent.h:122  (size 0x10)
class hkbEventProperty : public hkbEventBase
{
public:
};
// Havok/behavior/behavior/condition/hkbcondition.h:21  (size 0x10)
class hkbCondition : public hkReferencedObject
{
public:
};
// havok/source/behavior/behavior/context/hkbcontext.h:45  (size 0x60)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const;
    hkbBehaviorGraph* getBehavior() const;
    hkbEventQueue* getEventQueue() const;
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58
};
// havok/source/behavior/behavior/character/hkbcharacter.h:37  (size 0xd8)
class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const;
    hkbEventQueue* getEventQueue() const;
    hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;   // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;   // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;   // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;   // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;   // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
    hkRefPtr<hkbProjectData> m_projectData;   // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;   // 0x98
    hkbWorld* m_world;   // 0xa0
    hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
    hkbEventQueue* m_eventQueue;   // 0xb8
    void* m_characterLuaState;   // 0xc0
    hkbProjectAssetManager* m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4
};
// Havok/common/base/container/queue/hkqueue.h:20  (size 0x18)
template<> class hkQueue<hkbEvent>
{
public:
    void setCapacity(int n);   // callee 0x14164a9d0
    void enqueue(const hkbEvent& element);
    inline void increaseCapacity()   // SDK hkQueue.inl:137-148
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }
    hkbEvent* m_data;   // 0x0
    int m_capacity;   // 0x8
    int m_head;   // 0xc
    int m_tail;   // 0x10
    int m_elementsInUse;   // 0x14
};
// Havok/behavior/behavior/event/hkbeventqueue.h:25  (size 0x18)
class hkbEventQueue
{
public:
    void enqueueWithInternalId(hkbEvent event, const hkbSymbolIdMap* eventIdMap);
    void enqueueWithInternalId(const hkbEventProperty& ep, hkbNode* sender, const hkbSymbolIdMap* eventIdMap);
    hkQueue<hkbEvent> m_queue;   // 0x0
};
// winnt.h:17231  (size 0x28)
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
// havok/source/common/base/thread/criticalsection/hkcriticalsection.h:56  (size 0x28)
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
// Havok/behavior/behavior/event/hkbsharedeventqueue.h:21  (size 0x38)
class hkbSharedEventQueue
{
public:
    struct QueueEntry;
    hkArray<hkbSharedEventQueue::QueueEntry,hkContainerHeapAllocator> m_queue;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x10
};
// Havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h:21  (size 0x10)
class hkbGeneratorOutputListener : public hkReferencedObject
{
public:
};
// Havok/behavior/behavior/variables/hkbvariablebindingsetutils.h:23  (size 0x50)
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;   // 0x0
    hkbVariableValueSet* m_characterPropertyValues;   // 0x8
    const int* m_variableIdMap;   // 0x10
    const int* m_characterPropertyIdMap;   // 0x18
    hkbVariableInfo* m_variableInfos;   // 0x20
    hkbVariableInfo* m_characterPropertyInfos;   // 0x28
    hkbVariableBounds* m_variableBounds;   // 0x30
    int m_numVariableInfos;   // 0x38
    int m_numCharacterPropertyInfos;   // 0x3c
    int m_numMinMaxVariableValues;   // 0x40
    bool m_hasEnableChanged;   // 0x44
    unsigned char pad_0045[0xb];
};
// havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h:24  (size 0x18)
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
};
// Havok/behavior/behavior/attachment/hkbattachmentmanager.h:25  (size 0x20)
class hkbAttachmentManager
{
public:
    hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator> m_attachments;   // 0x0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;   // 0x18
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h:25  (size 0x70)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
// havok/source/behavior/behavior/linker/hkbsymbolidmap.h:18  (size 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int id) const;
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
// havok/source/behavior/behavior/variables/hkbvariablevalueset.h:17  (size 0x40)
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
// Havok/behavior/behavior/multithreaded/cpu/hkbcpuutils.h:22  (size 0x10)
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:60  (size 0x10)
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:25  (size 0x20)
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:127  (size 0x80)
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};

// Inline helpers ported literally from Project Anarchy 2013 (ext\projectanarchy_2013, approved; cited like the SDK).
// Every one is HK_FORCE_INLINE there (HK_FORCE_INLINE = __forceinline); paths under Source/Behavior/Behavior/:
//   hkbEventBase::hkbEventBase(Id, hkbEventPayload*)        Event/hkbEvent.inl:25-29
//   hkbEventBase::hkbEventBase(const hkbEventBase&)         Event/hkbEvent.inl:31-35
//   hkbEvent::hkbEvent(Id, hkbEventPayload*, hkbNode*)      Event/hkbEvent.inl:87-91
//   hkbEvent::hkbEvent(const hkbEvent&)                     Event/hkbEvent.inl:93-97
//   hkbCharacter::getBehavior                               Character/hkbCharacter.inl:87-90
//   hkbCharacter::getEventQueue                             Character/hkbCharacter.inl:112-115
//   hkbContext::getRootBehavior / getBehavior / getEventQueue   Context/hkbContext.inl:19-22, 24-27, 34-44
//   hkbBehaviorGraph::getEventIdMap                         BehaviorGraph/hkbBehaviorGraph.inl:123-126
//   hkbEventQueue::enqueueWithInternalId (both overloads)   Event/hkbEventQueue.inl:28-44, 46-50 (asserts dropped: release)
// hkQueue<T>::enqueue (plain inline): 2014 SDK Common/Base/Container/Queue/hkQueue.inl:151-168;
// hkQueue<T>::increaseCapacity: hkQueue.inl:136-148 (already in the layout above).
__forceinline hkbEventBase::hkbEventBase(int id, hkbEventPayload* payload)
:	m_id(id),
	m_payload(payload)
{
}
__forceinline hkbEventBase::hkbEventBase(const hkbEventBase& e)
:	m_id(e.m_id),
	m_payload(e.m_payload)
{
}
__forceinline hkbEvent::hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
:	hkbEventBase(id, payload),
	m_sender(sender)
{
}
__forceinline hkbEvent::hkbEvent(const hkbEvent& e)
:	hkbEventBase(e),
	m_sender(e.m_sender)
{
}
__forceinline hkbBehaviorGraph* hkbCharacter::getBehavior() const
{
	return m_behaviorGraph;
}
__forceinline hkbEventQueue* hkbCharacter::getEventQueue() const
{
	return m_eventQueue;
}
__forceinline hkbBehaviorGraph* hkbContext::getRootBehavior() const
{
	return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior();
}
__forceinline hkbBehaviorGraph* hkbContext::getBehavior() const
{
	return m_behavior;
}
__forceinline hkbEventQueue* hkbContext::getEventQueue() const
{
	if (m_eventQueue != 0)
	{
		return m_eventQueue;
	}
	else
	{
		return m_character->getEventQueue();
	}
}
__forceinline hkbSymbolIdMap* hkbBehaviorGraph::getEventIdMap() const
{
	return m_eventIdMap;
}
inline void hkQueue<hkbEvent>::enqueue(const hkbEvent& element)
{
	if (m_elementsInUse >= m_capacity)
	{
		increaseCapacity();
	}
	if (m_tail == m_capacity)
	{
		m_tail = 0;
	}
	m_data[m_tail++] = element;
	m_elementsInUse++;
}
__forceinline void hkbEventQueue::enqueueWithInternalId(hkbEvent event, const hkbSymbolIdMap* eventIdMap)
{
	if (eventIdMap != 0)
	{
		int externalEventId = eventIdMap->getExternal(event.m_id);
		event.m_id = externalEventId;
	}
	m_queue.enqueue(event);
}
__forceinline void hkbEventQueue::enqueueWithInternalId(const hkbEventProperty& ep, hkbNode* sender, const hkbSymbolIdMap* eventIdMap)
{
	hkbEvent e(ep.m_id, ep.m_payload, sender);
	enqueueWithInternalId(e, eventIdMap);
}
void hkbStateMachine::StateInfo::onEnter(const hkbContext& context, hkbStateMachine& sm)
{
	if (m_enterNotifyEvents != 0)
	{
		const hkArray<hkbEventProperty,hkContainerHeapAllocator>& events = m_enterNotifyEvents->m_events;
		const int numEvents = events.getSize();
		for (int i = 0; i < numEvents; i++)
		{
			if (events[i].m_id != -1)
			{
				context.getEventQueue()->enqueueWithInternalId(events[i], context.getRootBehavior()->getNodeTemplate(&sm), context.getBehavior()->getEventIdMap());
			}
		}
	}
	for (int i = 0; i < m_listeners.getSize(); i++)
	{
		m_listeners[(int)i]->onEnterImplementation(context, sm);
	}
}
}   // namespace ns_hkbStateMachine_StateInfo_onEnter

// @f4 0x14189b1b0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2089
namespace ns_hkbStateMachine_StateInfo_onExit {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

template<class T0> class hkQueue;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkClass;
class hkCriticalSection;
struct hkJob;
class hkaBoneAttachment;
class hkbAnimationBindingSet;
struct hkbAttachmentInstance;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbBindableCollector;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbCondition;
class hkbContext;
class hkbCustomIdSelector;
class hkbDockingDriver;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbEventProperty;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbReferencedGeneratorSyncInfo;
class hkbSharedEventQueue;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbTransitionEffect;
class hkbVariableInfo;
class hkbVariableValueSet;
class hkbWorld;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// havok/source/behavior/behavior/node/hkbbindable.h:30  (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbBindable();   // slot 0 (+0x0)
    virtual void collectBindables(hkbBindableCollector & collector);   // slot 4 (+0x20)
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior, bool reverse);   // slot 5 (+0x28)
    virtual void copyVariableToEnable(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior);   // slot 6 (+0x30)
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
// havok/source/behavior/behavior/event/hkbevent.h:22  (size 0x10)
class hkbEventBase
{
public:
    hkbEventBase(int id, hkbEventPayload* payload);
    hkbEventBase(const hkbEventBase& e);
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
// havok/source/behavior/behavior/event/hkbevent.h:82  (size 0x18)
class hkbEvent : public hkbEventBase
{
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender);
    hkbEvent(const hkbEvent& e);
    hkbNode* m_sender;   // 0x10
};
// havok/source/behavior/behavior/node/hkbnode.h:191  (size 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    // virtual list not emitted: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
// havok/source/behavior/behavior/generator/hkbgenerator.h:25  (size 0x88)
class hkbGenerator : public hkbNode
{
public:
    // virtual list not emitted: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
// Havok/behavior/behavior/statemachine/hkbstatemachine.h:44  (size 0x148)
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class EventPropertyArray;
    struct ProspectiveTransitionInfo;
    class StateInfo;
    struct TimeInterval;
    class TransitionInfo;
    class TransitionInfoArray;
    struct TransitionInfoReference;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:485  (size 0x78)
    class StateInfo : public hkbBindable
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~StateInfo();   // slot 0 (+0x0)
        void onExit(hkbContext const & context, hkbStateMachine & sm);   // the target
        hkArray<hkbStateListener *,hkContainerHeapAllocator> m_listeners;   // 0x30
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_enterNotifyEvents;   // 0x40
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_exitNotifyEvents;   // 0x48
        hkRefPtr<hkbStateMachine::TransitionInfoArray> m_transitions;   // 0x50
        hkRefPtr<hkbGenerator> m_generator;   // 0x58
        hkStringPtr m_name;   // 0x60
        int m_stateId;   // 0x68
        float m_probability;   // 0x6c
        hkBool m_enable;   // 0x70
        hkBool m_hasEventlessTransitions;   // 0x71
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:435  (size 0x28)
    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~TransitionInfoArray();   // slot 0 (+0x0)
        hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator> m_transitions;   // 0x10
        hkBool m_hasEventlessTransitions;   // 0x20
        hkBool m_hasTimeBoundedTransitions;   // 0x21
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:150  (size 0x10)
    struct TimeInterval
    {
        int m_enterEventId;   // 0x0
        int m_exitEventId;   // 0x4
        float m_enterTime;   // 0x8
        float m_exitTime;   // 0xc
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:173  (size 0x48)
    class TransitionInfo
    {
    public:
        enum TransitionFlags {};   // enumerators are not in the PDB facts
        hkbStateMachine::TimeInterval m_triggerInterval;   // 0x0
        hkbStateMachine::TimeInterval m_initiateInterval;   // 0x10
        hkbTransitionEffect* m_transition;   // 0x20
        hkbCondition* m_condition;   // 0x28
        int m_eventId;   // 0x30
        int m_toStateId;   // 0x34
        int m_fromNestedStateId;   // 0x38
        int m_toNestedStateId;   // 0x3c
        short m_priority;   // 0x40
        hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags,short> m_flags;   // 0x42
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:325  (size 0x6)
    struct TransitionInfoReference
    {
        short m_fromStateIndex;   // 0x0
        short m_transitionIndex;   // 0x2
        short m_stateMachineId;   // 0x4
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:368  (size 0x28)
    struct ActiveTransitionInfo
    {
        hkbTransitionEffect* m_transitionEffect;   // 0x0
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;   // 0x8
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;   // 0x10
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x16
        int m_fromStateId;   // 0x1c
        int m_toStateId;   // 0x20
        hkBool m_isReturnToPreviousState;   // 0x24
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:409  (size 0x10)
    struct ProspectiveTransitionInfo
    {
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;   // 0x0
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x6
        int m_toStateId;   // 0xc
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:1087  (size 0x18)
    struct DelayedTransitionInfo
    {
        hkbStateMachine::ProspectiveTransitionInfo m_delayedTransition;   // 0x0
        float m_timeDelayed;   // 0x10
        hkBool m_isDelayedTransitionReturnToPreviousState;   // 0x14
        hkBool m_wasInAbutRangeLastFrame;   // 0x15
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:466  (size 0x20)
    class EventPropertyArray : public hkReferencedObject
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~EventPropertyArray();   // slot 0 (+0x0)
        hkArray<hkbEventProperty,hkContainerHeapAllocator> m_events;   // 0x10
    };
    // virtual list not emitted: base hkbGenerator: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:52  (size 0x40)
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:40  (size 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:244  (size 0x60)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    // virtual list not emitted: base hkbGenerator: base hkbNode: slot 9 (+0x48) holds hkbStateListener::onEnterImplementation, not a hkbNode member (folded code or pure virtual)
    hkbNode * getNodeTemplate(hkbNode const * nodeClone) const;   // callee 0x14173dbe0
    hkbSymbolIdMap* getEventIdMap() const;
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:17  (size 0x18)
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};
// havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:23  (size 0xa8)
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:57  (size 0x8)
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:78  (size 0x14)
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
// havok/source/behavior/behavior/event/hkbeventpayload.h:32  (size 0x10)
class hkbEventPayload : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbEventPayload();   // slot 0 (+0x0)
};
// Havok/behavior/behavior/utils/hkbcustomidselector.h:18  (size 0x10)
class hkbCustomIdSelector : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkbCustomIdSelector member (folded code or pure virtual)
};
// havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h:26  (size 0xa8)
class hkbTransitionEffect : public hkbGenerator
{
public:
    enum EventMode {};   // enumerators are not in the PDB facts
    enum SelfTransitionMode {};   // enumerators are not in the PDB facts
    hkEnum<hkbTransitionEffect::SelfTransitionMode,signed char> m_selfTransitionMode;   // 0x88
    hkEnum<hkbTransitionEffect::EventMode,signed char> m_eventMode;   // 0x89
    hkEnum<hkbTransitionEffect::EventMode,signed char> m_defaultEventMode;   // 0x8a
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;   // 0x90
    hkbGenerator* m_fromGenerator;   // 0x98
    hkbGenerator* m_toGenerator;   // 0xa0
};
// Havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h:20  (size 0x30)
class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;   // 0x10
    hkStringPtr m_name;   // 0x18
    hkRefPtr<hkReferencedObject> m_internalState;   // 0x20
    unsigned short m_nodeId;   // 0x28
    hkBool m_hasActivateBeenCalled;   // 0x2a
    hkBool m_isModifierEnabled;   // 0x2b
};
// Havok/behavior/behavior/statemachine/hkbstatelistener.h:25  (size 0x10)
class hkbStateListener : public hkReferencedObject
{
public:
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& sm);
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm);
    virtual void onExitImplementation(const hkbContext& context, hkbStateMachine& sm);
};
// havok/source/behavior/behavior/event/hkbevent.h:122  (size 0x10)
class hkbEventProperty : public hkbEventBase
{
public:
};
// Havok/behavior/behavior/condition/hkbcondition.h:21  (size 0x10)
class hkbCondition : public hkReferencedObject
{
public:
};
// havok/source/behavior/behavior/context/hkbcontext.h:45  (size 0x60)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const;
    hkbBehaviorGraph* getBehavior() const;
    hkbEventQueue* getEventQueue() const;
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58
};
// havok/source/behavior/behavior/character/hkbcharacter.h:37  (size 0xd8)
class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const;
    hkbEventQueue* getEventQueue() const;
    hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;   // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;   // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;   // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;   // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;   // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
    hkRefPtr<hkbProjectData> m_projectData;   // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;   // 0x98
    hkbWorld* m_world;   // 0xa0
    hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
    hkbEventQueue* m_eventQueue;   // 0xb8
    void* m_characterLuaState;   // 0xc0
    hkbProjectAssetManager* m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4
};
// Havok/common/base/container/queue/hkqueue.h:20  (size 0x18)
template<> class hkQueue<hkbEvent>
{
public:
    void setCapacity(int n);   // callee 0x14164a9d0
    void enqueue(const hkbEvent& element);
    inline void increaseCapacity()   // SDK hkQueue.inl:137-148
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }
    hkbEvent* m_data;   // 0x0
    int m_capacity;   // 0x8
    int m_head;   // 0xc
    int m_tail;   // 0x10
    int m_elementsInUse;   // 0x14
};
// Havok/behavior/behavior/event/hkbeventqueue.h:25  (size 0x18)
class hkbEventQueue
{
public:
    void enqueueWithInternalId(hkbEvent event, const hkbSymbolIdMap* eventIdMap);
    void enqueueWithInternalId(const hkbEventProperty& ep, hkbNode* sender, const hkbSymbolIdMap* eventIdMap);
    hkQueue<hkbEvent> m_queue;   // 0x0
};
// winnt.h:17231  (size 0x28)
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
// havok/source/common/base/thread/criticalsection/hkcriticalsection.h:56  (size 0x28)
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
// Havok/behavior/behavior/event/hkbsharedeventqueue.h:21  (size 0x38)
class hkbSharedEventQueue
{
public:
    struct QueueEntry;
    hkArray<hkbSharedEventQueue::QueueEntry,hkContainerHeapAllocator> m_queue;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x10
};
// Havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h:21  (size 0x10)
class hkbGeneratorOutputListener : public hkReferencedObject
{
public:
};
// Havok/behavior/behavior/variables/hkbvariablebindingsetutils.h:23  (size 0x50)
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;   // 0x0
    hkbVariableValueSet* m_characterPropertyValues;   // 0x8
    const int* m_variableIdMap;   // 0x10
    const int* m_characterPropertyIdMap;   // 0x18
    hkbVariableInfo* m_variableInfos;   // 0x20
    hkbVariableInfo* m_characterPropertyInfos;   // 0x28
    hkbVariableBounds* m_variableBounds;   // 0x30
    int m_numVariableInfos;   // 0x38
    int m_numCharacterPropertyInfos;   // 0x3c
    int m_numMinMaxVariableValues;   // 0x40
    bool m_hasEnableChanged;   // 0x44
    unsigned char pad_0045[0xb];
};
// havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h:24  (size 0x18)
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
};
// Havok/behavior/behavior/attachment/hkbattachmentmanager.h:25  (size 0x20)
class hkbAttachmentManager
{
public:
    hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator> m_attachments;   // 0x0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;   // 0x18
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h:25  (size 0x70)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
// havok/source/behavior/behavior/linker/hkbsymbolidmap.h:18  (size 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int id) const;
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
// havok/source/behavior/behavior/variables/hkbvariablevalueset.h:17  (size 0x40)
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
// Havok/behavior/behavior/multithreaded/cpu/hkbcpuutils.h:22  (size 0x10)
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:60  (size 0x10)
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:25  (size 0x20)
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:127  (size 0x80)
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};

// Inline helpers ported literally from Project Anarchy 2013 (ext\projectanarchy_2013, approved; cited like the SDK).
// Every one is HK_FORCE_INLINE there (HK_FORCE_INLINE = __forceinline); paths under Source/Behavior/Behavior/:
//   hkbEventBase::hkbEventBase(Id, hkbEventPayload*)        Event/hkbEvent.inl:25-29
//   hkbEventBase::hkbEventBase(const hkbEventBase&)         Event/hkbEvent.inl:31-35
//   hkbEvent::hkbEvent(Id, hkbEventPayload*, hkbNode*)      Event/hkbEvent.inl:87-91
//   hkbEvent::hkbEvent(const hkbEvent&)                     Event/hkbEvent.inl:93-97
//   hkbCharacter::getBehavior                               Character/hkbCharacter.inl:87-90
//   hkbCharacter::getEventQueue                             Character/hkbCharacter.inl:112-115
//   hkbContext::getRootBehavior / getBehavior / getEventQueue   Context/hkbContext.inl:19-22, 24-27, 34-44
//   hkbBehaviorGraph::getEventIdMap                         BehaviorGraph/hkbBehaviorGraph.inl:123-126
//   hkbEventQueue::enqueueWithInternalId (both overloads)   Event/hkbEventQueue.inl:28-44, 46-50 (asserts dropped: release)
// hkQueue<T>::enqueue (plain inline): 2014 SDK Common/Base/Container/Queue/hkQueue.inl:151-168;
// hkQueue<T>::increaseCapacity: hkQueue.inl:136-148 (already in the layout above).
__forceinline hkbEventBase::hkbEventBase(int id, hkbEventPayload* payload)
:	m_id(id),
	m_payload(payload)
{
}
__forceinline hkbEventBase::hkbEventBase(const hkbEventBase& e)
:	m_id(e.m_id),
	m_payload(e.m_payload)
{
}
__forceinline hkbEvent::hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
:	hkbEventBase(id, payload),
	m_sender(sender)
{
}
__forceinline hkbEvent::hkbEvent(const hkbEvent& e)
:	hkbEventBase(e),
	m_sender(e.m_sender)
{
}
__forceinline hkbBehaviorGraph* hkbCharacter::getBehavior() const
{
	return m_behaviorGraph;
}
__forceinline hkbEventQueue* hkbCharacter::getEventQueue() const
{
	return m_eventQueue;
}
__forceinline hkbBehaviorGraph* hkbContext::getRootBehavior() const
{
	return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior();
}
__forceinline hkbBehaviorGraph* hkbContext::getBehavior() const
{
	return m_behavior;
}
__forceinline hkbEventQueue* hkbContext::getEventQueue() const
{
	if (m_eventQueue != 0)
	{
		return m_eventQueue;
	}
	else
	{
		return m_character->getEventQueue();
	}
}
__forceinline hkbSymbolIdMap* hkbBehaviorGraph::getEventIdMap() const
{
	return m_eventIdMap;
}
inline void hkQueue<hkbEvent>::enqueue(const hkbEvent& element)
{
	if (m_elementsInUse >= m_capacity)
	{
		increaseCapacity();
	}
	if (m_tail == m_capacity)
	{
		m_tail = 0;
	}
	m_data[m_tail++] = element;
	m_elementsInUse++;
}
__forceinline void hkbEventQueue::enqueueWithInternalId(hkbEvent event, const hkbSymbolIdMap* eventIdMap)
{
	if (eventIdMap != 0)
	{
		int externalEventId = eventIdMap->getExternal(event.m_id);
		event.m_id = externalEventId;
	}
	m_queue.enqueue(event);
}
__forceinline void hkbEventQueue::enqueueWithInternalId(const hkbEventProperty& ep, hkbNode* sender, const hkbSymbolIdMap* eventIdMap)
{
	hkbEvent e(ep.m_id, ep.m_payload, sender);
	enqueueWithInternalId(e, eventIdMap);
}
void hkbStateMachine::StateInfo::onExit(const hkbContext& context, hkbStateMachine& sm)
{
	if (m_exitNotifyEvents != 0)
	{
		const hkArray<hkbEventProperty,hkContainerHeapAllocator>& events = m_exitNotifyEvents->m_events;
		const int numEvents = events.getSize();
		for (int i = 0; i < numEvents; i++)
		{
			if (events[i].m_id != -1)
			{
				context.getEventQueue()->enqueueWithInternalId(events[i], context.getRootBehavior()->getNodeTemplate(&sm), context.getBehavior()->getEventIdMap());
			}
		}
	}
	for (int i = 0; i < m_listeners.getSize(); i++)
	{
		m_listeners[(int)i]->onExitImplementation(context, sm);
	}
}
}   // namespace ns_hkbStateMachine_StateInfo_onExit

// @f4 0x14189b610  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:635
namespace ns_hkbStateMachine_removeState {
class hkbEventPayload;
class hkbGeneratorSyncInfo;
class hkbNodeInfo;
class hkbStateListener;
class hkbStateMachineStateIdSelector;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};


class hkbStateMachine : public hkbGenerator
{
    class EventPropertyArray;
    class TransitionInfoArray;
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;

    class StateInfo : public hkbBindable
    {
        hkArray<hkbStateListener*> m_listeners;
        hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<EventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;

    public:
        int m_stateId;
    };

    enum StartStateMode : int;
    enum StateMachineSelfTransitionMode : int;
    enum { ON_ENTER_EVENT_SENT = 1, CURRENT_STATE_INDEX_SHIFT = 1 };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbStateMachineStateIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, hkInt8> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    float m_timeInTransition;
    int m_previousStateId;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessTransitions;
    hkUint16 m_currentStateIndexAndOnEnterEventSent;

    void removeTransitionsToState(int stateId);

public:
    int getStateIndex(int stateId) const;
    void removeState(int stateId);
};

// src: reasoned name, hkbStateMachine state removal
void hkbStateMachine::removeState(int stateId)
{
    const int stateIndex = getStateIndex(stateId);
    if (stateIndex == -1)
        return;

    removeTransitionsToState(stateId);
    m_states[stateIndex]->removeReference();
    m_states.removeAt(stateIndex);

    if (stateId != 0)
        m_stateIdToIndexMap->remove(m_stateIdToIndexMap->findKey(stateId));

    if (stateIndex < m_states.getSize()) {
        m_stateIdToIndexMap->insert(m_states[stateIndex]->m_stateId, stateIndex);
        if (m_isActive && (m_currentStateIndexAndOnEnterEventSent >> CURRENT_STATE_INDEX_SHIFT) == m_states.getSize()) {
            m_currentStateIndexAndOnEnterEventSent = static_cast<hkUint16>(
                (m_currentStateIndexAndOnEnterEventSent & ON_ENTER_EVENT_SENT) | (stateIndex << CURRENT_STATE_INDEX_SHIFT));
        }
    }
}
}   // namespace ns_hkbStateMachine_removeState

// @f4 0x14189b920  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:793
int hkbStateMachine_getStateIndex(void* collection, int index);

int hkbStateMachine_getUnusedStateId(void* collection)
{
    int index = 0;
    while (hkbStateMachine_getStateIndex(collection, index) != -1)
        ++index;
    return index;
}

// @f4 0x14189b970  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:811
namespace ns_hkbStateMachine_changeStateId {
typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkbStateMachine
{
public:
    // src: Havok (class name)
    struct TransitionInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkUint64 unk20;
        hkUint64 unk28;
        int unk30;
        int m_toStateId;
        hkUint64 unk38;
        hkUint64 unk40;
    };

    // src: Havok (class name)
    class TransitionInfoArray
    {
    public:
        hkUint64 unk00;
        hkUint64 unk08;
        hkArray<TransitionInfo> m_transitions;
    };

    // src: Havok (class name)
    struct StateInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkUint64 unk20;
        hkUint64 unk28;
        hkUint64 unk30;
        hkUint64 unk38;
        hkUint64 unk40;
        hkUint64 unk48;
        TransitionInfoArray* m_transitions;
        hkUint64 unk58;
        hkUint64 unk60;
        int m_stateId;
    };

    // src: PC_PDB_2019 0x14189b970
    void changeStateId(int oldStateId, int newStateId);

    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0A0;
    hkUint64 unk0A8;
    hkUint64 unk0B0;
    hkUint64 unk0B8;
    hkUint64 unk0C0;
    hkUint64 unk0C8;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
};

// Gives a state a new id. If another state already has that id, the two states trade ids, and every transition
// that targets either id is updated. State id 0 is always kept at index 0.
// src: PC_PDB_2019 0x14189b970
void hkbStateMachine::changeStateId(int oldId, int newId)
{
    if (oldId == newId)
    {
        return;
    }

    int oldStateIndex = (oldId == 0) ? 0 : m_stateIdToIndexMap->getWithDefault(oldId, -1);
    if (oldStateIndex == -1)
    {
        return;
    }

    int newStateIndex = (newId == 0) ? 0 : m_stateIdToIndexMap->getWithDefault(newId, -1);

    if (oldId != 0)
    {
        m_stateIdToIndexMap->remove(oldId);
    }
    if (newId != 0)
    {
        m_stateIdToIndexMap->remove(newId);
    }

    TransitionInfoArray* wildcardTransitions = m_wildcardTransitions;
    if (wildcardTransitions)
    {
        const int numTransitions = wildcardTransitions->m_transitions.getSize();
        for (int i = 0; i < numTransitions; i++)
        {
            TransitionInfo& transition = wildcardTransitions->m_transitions[i];
            if (transition.m_toStateId == oldId)
            {
                transition.m_toStateId = newId;
            }
            else if (transition.m_toStateId == newId)
            {
                transition.m_toStateId = oldId;
            }
        }
    }

    const int numStates = m_states.getSize();
    for (int i = 0; i < numStates; i++)
    {
        StateInfo* state = m_states[i];
        const int numTransitions = (state->m_transitions == 0) ? 0 : state->m_transitions->m_transitions.getSize();
        for (int j = 0; j < numTransitions; j++)
        {
            TransitionInfo& transition = state->m_transitions->m_transitions[j];
            if (transition.m_toStateId == oldId)
            {
                transition.m_toStateId = newId;
            }
            else if (transition.m_toStateId == newId)
            {
                transition.m_toStateId = oldId;
            }
        }
    }

    StateInfo* oldState = m_states[oldStateIndex];
    oldState->m_stateId = newId;

    StateInfo* newState = 0;
    if (newStateIndex != -1)
    {
        newState = m_states[newStateIndex];
        newState->m_stateId = oldId;
    }

    // the state with id 0 must stay at index 0
    if ((newId == 0 || oldId == 0) && newState)
    {
        m_states[newStateIndex] = oldState;
        m_states[oldStateIndex] = newState;
        int temp = newStateIndex;
        newStateIndex = oldStateIndex;
        oldStateIndex = temp;
    }

    if (newId != 0)
    {
        m_stateIdToIndexMap->insert(newId, oldStateIndex);
    }
    if (oldId != 0 && newState)
    {
        m_stateIdToIndexMap->insert(oldId, newStateIndex);
    }
}
}   // namespace ns_hkbStateMachine_changeStateId

// @f4 0x14189bb90  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2475
namespace ns_hkbStateMachine_getStateIndex {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbStateMachine;
struct Object2;
struct Object3;

struct hkbStateMachine
{
    int getStateIndex(int stateId) const;
    uint8_t pad0[0xd0];
    Object2* m_states_m_data; // +0xd0
    int m_states_m_size; // +0xd8
    uint8_t paddc[0xc];
    void* m_stateIdToIndexMap; // +0xe8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68; // +0x68
};

int hkMapBase_getWithDefault_uint64(void*, __int64, __int64);

// src: PC_PDB_2019 0x14189bb90
int hkbStateMachine::getStateIndex(int stateId) const
{
    if (stateId == 0)
    {
        if (this->m_states_m_size != stateId && this->m_states_m_data->m0->m68 == stateId)
        {
            return 0;
        }
        return -1;
    }
    return hkMapBase_getWithDefault_uint64(this->m_stateIdToIndexMap, (__int64)stateId, -1);
}
}   // namespace ns_hkbStateMachine_getStateIndex

// @f4 0x14189bbd0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2510
namespace ns_hkbStateMachine_beginGlobalTransition {
struct hkbStateMachine;
struct TransitionInfoReference { short state, index; short machine; };
struct ProspectiveTransitionInfo { TransitionInfoReference transition, effect; int destination; };
struct Info { char intervals[0x30]; int event; char condition[12]; short priority; char flags[6]; };
struct TransitionInfoArray { char referencedObject[16]; Info* entries; };
struct StateInfo { char properties[0x50]; TransitionInfoArray* transitions; };
struct GraphData { char properties[0x50]; char nodeMap[16]; };
struct Graph { char properties[0xe8]; GraphData* data; };
struct hkbCharacter { char properties[0x80]; Graph* behavior; };
struct hkbContext { hkbCharacter* character; Graph* root; };
struct Allocator;
struct AllocatorVTable {
    void* allocationMethods[4];
    void (*freeBuffer)(Allocator*, void*, int);
};
struct Allocator { AllocatorVTable* methods; };
extern Allocator hkContainerHeapAllocator_s_alloc;
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct StackAllocator { char base[16]; int slabSize; char* top; char* end; char* firstNonLifo; };
extern char* hkLifoAllocator_allocateFromNewSlab(StackAllocator*, int);
extern void hkLifoAllocator_slowBlockFree(StackAllocator*, void*, int);
extern void hkArrayUtil_reserveMore(Allocator*, void*, int);
extern hkbStateMachine* hkMapBase_getWithDefault_uint64(const void*, unsigned __int64, unsigned __int64);

template<class T> struct Array {
    T* data;
    int size, capacity;
    Array() : data(0), size(0), capacity(0x80000000) {}
    void clear() {
        size = 0;
        if (capacity >= 0) hkContainerHeapAllocator_s_alloc.methods->freeBuffer(&hkContainerHeapAllocator_s_alloc, data, (capacity & 0x3fffffff) * sizeof(T));
        data = 0;
        capacity = 0x80000000;
    }
};
struct LocalArray : Array<ProspectiveTransitionInfo> { ProspectiveTransitionInfo* local; int count; };
extern void hkbStateMachine_findBestTransitions(hkbStateMachine*, const hkbStateMachine*, short, int, int, bool, bool, bool, const hkbContext&, Array<TransitionInfoReference>&);
extern void hkbStateMachine_requestTransitions(hkbStateMachine*, const hkbContext&, Array<ProspectiveTransitionInfo>&, int, bool, bool, bool);

struct hkbStateMachine {
    char generatorAndSettings[0xd0];
    StateInfo** m_states_m_data;
    int stateCount, stateCapacity;
    TransitionInfoArray* m_wildcardTransitions;
    char runtimeState[0x5c];
    unsigned short m_sCurrentStateIndexAndEntered;

    void beginGlobalTransition(const hkbContext& context, ProspectiveTransitionInfo& transition);
};
void hkbStateMachine::beginGlobalTransition(const hkbContext& context, ProspectiveTransitionInfo& pti) {
    Array<TransitionInfoReference> gTif1s;
    hkbStateMachine_findBestTransitions(this, 0, m_sCurrentStateIndexAndEntered >> 1, -1, pti.destination, true, false, false, context, gTif1s);
    Array<TransitionInfoReference> gTif2s;
    hkbStateMachine_findBestTransitions(this, 0, -1, -1, pti.destination, true, false, true, context, gTif2s);
    Graph* root = context.root ? context.root : context.character->behavior;
    Info* localInfo;
    if (!gTif1s.size) localInfo = 0;
    else {
        const TransitionInfoReference& candidate = gTif1s.data[0];
        if (candidate.state == -1) {
            hkbStateMachine* owner = candidate.machine == -1 ? this : hkMapBase_getWithDefault_uint64(root->data->nodeMap, (unsigned short)candidate.machine, 0);
            localInfo = &owner->m_wildcardTransitions->entries[candidate.index];
        } else {
            localInfo = &m_states_m_data[candidate.state]->transitions->entries[candidate.index];
        }
    }
    Info* globalInfo;
    if (!gTif2s.size) globalInfo = 0;
    else {
        const TransitionInfoReference& candidate = gTif2s.data[0];
        if (candidate.state == -1) {
            hkbStateMachine* owner = candidate.machine == -1 ? this : hkMapBase_getWithDefault_uint64(root->data->nodeMap, (unsigned short)candidate.machine, 0);
            globalInfo = &owner->m_wildcardTransitions->entries[candidate.index];
        } else {
            globalInfo = &m_states_m_data[candidate.state]->transitions->entries[candidate.index];
        }
    }
    Info* active;
    {
        const TransitionInfoReference& candidate = pti.transition;
        if (candidate.state == -1) {
            hkbStateMachine* owner = candidate.machine == -1 ? this : hkMapBase_getWithDefault_uint64(root->data->nodeMap, (unsigned short)candidate.machine, 0);
            active = &owner->m_wildcardTransitions->entries[candidate.index];
        } else {
            active = &m_states_m_data[candidate.state]->transitions->entries[candidate.index];
        }
    }
    if (globalInfo && (!localInfo || globalInfo->priority > localInfo->priority)) {
        if (globalInfo->priority > active->priority) pti.effect = gTif2s.data[0];
    } else if (localInfo && localInfo->priority > active->priority) pti.effect = gTif1s.data[0];

    LocalArray ptis;
    ptis.count = 1;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    char* buffer = stack->top;
    char* next = buffer + 128;
    if (128 <= stack->slabSize && next <= stack->end) stack->top = next;
    else buffer = hkLifoAllocator_allocateFromNewSlab(stack, 128);
    ptis.data = reinterpret_cast<ProspectiveTransitionInfo*>(buffer);
    ptis.capacity = 0x80000001;
    ptis.local = ptis.data;
    if (ptis.size == 1) hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &ptis, sizeof(ProspectiveTransitionInfo));
    ProspectiveTransitionInfo* slot = ptis.data + ptis.size;
    if (slot) *slot = pti;
    ++ptis.size;
    hkbStateMachine_requestTransitions(this, context, ptis, active->event, false, false, true);

    char* start = reinterpret_cast<char*>(ptis.local);
    if (start == reinterpret_cast<char*>(ptis.data)) ptis.size = 0;
    int bytes = (ptis.count * sizeof(ProspectiveTransitionInfo) + 127) & ~127;
    stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (bytes + 15) & ~15;
    if (bytes <= stack->slabSize && start + aligned == stack->top && stack->firstNonLifo != start) stack->top = start;
    else hkLifoAllocator_slowBlockFree(stack, start, aligned);
    ptis.clear();
    gTif2s.clear();
    gTif1s.clear();
}
}   // namespace ns_hkbStateMachine_beginGlobalTransition

// @f4 0x14189c060  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2407
namespace ns_hkbStateMachine_isThereNextClosestStateId {
// src: PC_PDB_2019 0x14189c060
// Minimal stand-ins for the state machine and its state records.
struct StateInfo {
    char reserved[0x68];
    int m_stateId;
};

class hkbStateMachine {
public:
    char reserved0[0xb4];
    int m_transitionToNextLowerStateEventId;
    char reserved1[8];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    char reserved2[0xb];
    StateInfo** m_states;
    int m_numStates;

private:
    bool isThereNextClosestStateId(int stateId, int eventId, int& nextClosestStateId);
};

bool hkbStateMachine::isThereNextClosestStateId(int stateId, int eventId, int& nextClosestStateId)
{
    int minStateId = m_states[0]->m_stateId;
    int maxStateId = minStateId;
    nextClosestStateId = m_currentStateId;

    const bool goToHigher = (m_transitionToNextLowerStateEventId != eventId);

    for (int i = 0; i < m_numStates; ++i)
    {
        const int candidateId = m_states[i]->m_stateId;
        if (candidateId < minStateId) minStateId = candidateId;
        if (candidateId > maxStateId) maxStateId = candidateId;

        if (goToHigher)
        {
            if (candidateId < m_currentStateId &&
                (m_currentStateId == nextClosestStateId || candidateId > nextClosestStateId))
            {
                nextClosestStateId = candidateId;
            }
        }
        else
        {
            if (candidateId > m_currentStateId &&
                (m_currentStateId == nextClosestStateId || candidateId < nextClosestStateId))
            {
                nextClosestStateId = candidateId;
            }
        }
    }

    if (m_currentStateId == nextClosestStateId)
    {
        nextClosestStateId = goToHigher ? maxStateId : minStateId;
    }

    if (m_wrapAroundStateId)
        return true;

    if (!goToHigher)
    {
        if (nextClosestStateId > m_currentStateId)
            return true;
    }
    else if (nextClosestStateId < m_currentStateId)
    {
        return true;
    }
    return false;
}
}   // namespace ns_hkbStateMachine_isThereNextClosestStateId

// @f4 0x14189c170  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2461
namespace ns_hkbStateMachine_canTransition {


template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T& operator[](int index) const {
        return m_data[index];
    }
};


class hkbStateMachine;

struct GlobalTransitionData {
    uint64_t f00, f08, m_variableBindingSet_m_pntr, m_cachedBindables_m_data, f20, f28, f30, f38, f40, f48;
    hkPointerMap<uint16_t, hkbStateMachine*> m_stateMachineIdToTemplateMap;
};

class hkbBehaviorGraph {
public:
    uint64_t f00, f08, m_variableBindingSet_m_pntr, m_cachedBindables_m_data, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8, fD0, fD8, fE0;
    GlobalTransitionData* m_globalTransitionData;
};

class hkbStateMachine {
public:
    struct TransitionInfoReference {
        int16_t m_fromStateIndex;
        int16_t m_transitionIndex;
        int16_t m_stateMachineId;
    };

    struct TransitionInfo {
        uint64_t f00, f08, m_variableBindingSet_m_pntr, m_cachedBindables_m_data, f20, f28, f30, f38;
        uint16_t m_eventId;
        int16_t m_flags;
        uint32_t m_pad44;
    };

    struct TransitionInfoArray {
        uint64_t f00;
        uint64_t f08;
        hkArray<TransitionInfo> m_transitions;
    };

    struct StateInfo {
        uint64_t f00, f08, m_variableBindingSet_m_pntr, m_cachedBindables_m_data, f20, f28, f30, f38, f40, f48;
        TransitionInfoArray* m_transitions;
    };

    struct ActiveTransitionInfo {
        uint64_t f00;
        uint64_t f08;
        TransitionInfoReference m_transitionInfoReference;
        uint16_t m_pad16;
        uint64_t m_cachedBindables_m_data;
        uint64_t f20;
    };

    struct DelayedTransitionInfo {
        TransitionInfoReference m_delayedTransition;
        uint16_t m_pad06;
        uint64_t f08;
        uint64_t m_variableBindingSet_m_pntr;
    };

    uint64_t f00, f08, m_variableBindingSet_m_pntr, m_cachedBindables_m_data, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    void* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<uint8_t> m_transitionFlags;
    hkArray<uint8_t> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;

private:
    bool canTransition(const hkbBehaviorGraph& rootBehavior) const;
};

// src: PC_PDB_2019 0x14189c170
bool hkbStateMachine::canTransition(const hkbBehaviorGraph& rootBehavior) const {
    const ActiveTransitionInfo* active =
        (m_activeTransitions.m_size > 0) ? &m_activeTransitions[m_activeTransitions.m_size - 1] : 0;
    bool canTrans = (active == 0) ||
        ((((active->m_transitionInfoReference.m_fromStateIndex == -1)
            ? &((active->m_transitionInfoReference.m_stateMachineId == -1)
                ? this
                : rootBehavior.m_globalTransitionData->m_stateMachineIdToTemplateMap.getWithDefault(
                      static_cast<uint16_t>(active->m_transitionInfoReference.m_stateMachineId), 0))
                   ->m_wildcardTransitions->m_transitions[active->m_transitionInfoReference.m_transitionIndex]
            : &m_states[active->m_transitionInfoReference.m_fromStateIndex]
                   ->m_transitions->m_transitions[active->m_transitionInfoReference.m_transitionIndex])->m_flags & 4) == 0);

    for (int i = 0; i < m_delayedTransitions.m_size; ++i) {
        const TransitionInfoReference& ref = m_delayedTransitions[i].m_delayedTransition;
        const TransitionInfo* info;
        if (ref.m_fromStateIndex == -1) {
            const hkbStateMachine* sm = (ref.m_stateMachineId == -1)
                ? this
                : rootBehavior.m_globalTransitionData->m_stateMachineIdToTemplateMap.getWithDefault(
                      static_cast<uint16_t>(ref.m_stateMachineId), 0);
            info = &sm->m_wildcardTransitions->m_transitions[ref.m_transitionIndex];
        } else {
            info = &m_states[ref.m_fromStateIndex]->m_transitions->m_transitions[ref.m_transitionIndex];
        }
        canTrans &= ((info->m_flags & 8) == 0);
    }

    return canTrans;
}
}   // namespace ns_hkbStateMachine_canTransition

// @f4 0x14189e280  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1510
namespace ns_hkbStateMachine_beginTransition {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbCondition;
class hkbContext;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbStateListener;
class hkbStateMachine;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    virtual ~hkbNodeInternalStateInfo();
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior, bool force);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);

    hkbVariableBindingSet* getVariableBindingSet() const { return m_variableBindingSet.val(); }

protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;
    typedef hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*> NodeStateMap;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timeStep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void restoreInternalState(const hkbContext& context, const hkReferencedObject& state, NodeStateMap& states);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& behavior) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& behavior, hkReferencedObject& state) const;
    virtual void setInternalState(const hkbContext& context, const hkReferencedObject& state);
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state, NodeStateMap& states);
    virtual void getActiveEvents(hkPointerMap<int, bool>& events) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    void setId(hkUint16 id) { m_id = id; }

protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    struct hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** children,
        hkbGeneratorOutput& output, float timeOffset) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& context);
    virtual void setLocalTime(const hkbContext& context, float time);
    virtual void startEcho(float duration);
    virtual void preUpdate(const hkbContext& context, float timeStep);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);

protected:
    hkUint8 m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual bool isDone() = 0;
    virtual void setFromGenerator(hkbGenerator* generator) = 0;
    virtual void setToGenerator(hkbGenerator* generator) = 0;
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& stateMachine);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behavior);

    hkInt8 m_selfTransitionMode;
    hkInt8 m_eventMode;
    hkInt8 m_defaultEventMode;
    struct hkbPatchedBindingInfo* m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct StateMachineInfo
    {
        const hkbStateMachine* m_stateMachineTemplate;
        hkbBehaviorGraph* m_behavior;
        hkUint8 m_nestedStateInfo[0x20];
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkUint8 m_transitionTables[0x10];
        hkPointerMap<const hkbNode*, int> m_stateMachineTemplateToIndex;
        hkUint8 m_stateMachineLinks[0x10];
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachineTemplate;
    };

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
    hkbNode* getOrCreateNodeClone(const hkbContext& context, hkbNode* nodeTemplate, bool createIfInactive);
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;
    hkUint16 getUniqueIdForTransitionEffect();
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool stateOrTransitionChanged);
    static void traverseActiveStates(const hkbContext& context, hkbNode* node, bool entering);

    hkbStateMachine* getStateMachineTemplate(hkUint16 id) const
    {
        return m_globalTransitionData->m_idToStateMachineTemplate.getWithDefault(id, nullptr);
    }

    int getStateMachineIndex(const hkbNode* stateMachineTemplate) const
    {
        return m_globalTransitionData->m_stateMachineTemplateToIndex.getWithDefault(stateMachineTemplate, -1);
    }

    const StateMachineInfo& getStateMachineInfo(int index) const
    {
        return m_globalTransitionData->m_stateMachineInfos[index];
    }

private:
    friend class hkbStateMachine;
    hkUint8 m_behaviorConfiguration[0x60];
    GlobalTransitionData* m_globalTransitionData;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph.val(); }

private:
    hkUint8 m_characterConfiguration[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph& getRootBehavior() const
    {
        return *(m_rootBehavior.val() ? m_rootBehavior.val() : m_character->getBehaviorGraph());
    }

    hkbCharacter* m_character;
    hkRefPtr<hkbBehaviorGraph> m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    mutable bool m_eventTriggeredTransition;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    enum TransitionFlags
    {
        FLAG_DELAY_STATE_CHANGE = 0x10,
        FLAG_TO_NESTED_STATE_ID_IS_VALID = 0x2000
    };

    class TransitionInfo
    {
    public:
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkRefPtr<hkbNodeInternalStateInfo> m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        bool m_isReturnToPreviousState;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        float m_timeDelayed;
        bool m_isDelayedTransitionReturnToPreviousState;
        bool m_wasInAbutRangeLastFrame;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
        bool m_hasEventlessTransitions;
        bool m_hasTimeBoundedTransitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkbStateListener*> m_listeners;
        class EventPropertyArray* m_enterNotifyEvents;
        class EventPropertyArray* m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    int getStateIndex(int stateId) const;

    __forceinline TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& behavior,
        const TransitionInfoReference& reference) const
    {
        if (reference.m_fromStateIndex == -1) {
            const hkbStateMachine* stateMachine = reference.m_stateMachineId == -1
                ? this
                : behavior.getStateMachineTemplate(static_cast<hkUint16>(reference.m_stateMachineId));
            return &stateMachine->m_wildcardTransitions->m_transitions.begin()[reference.m_transitionIndex];
        }
        return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions.begin()[reference.m_transitionIndex];
    }

    __forceinline hkbTransitionEffect* createTransitionEffect(const hkbContext& context,
        const TransitionInfoReference& reference) const
    {
        hkbBehaviorGraph& behavior = context.getRootBehavior();
        hkbTransitionEffect* effect = static_cast<hkbTransitionEffect*>(
            getTransitionInfo(behavior, reference)->m_transition->cloneNode(behavior));
        effect->setParentStateMachine(context, *this);
        if (reference.m_stateMachineId != -1 && effect->getVariableBindingSet()) {
            const int ownIndex = behavior.getStateMachineIndex(behavior.getNodeTemplate(this));
            const hkbBehaviorGraph::GlobalTransitionData& transitions = *behavior.m_globalTransitionData;
            const hkUint16 effectStateMachineId = static_cast<hkUint16>(reference.m_stateMachineId);
            hkbBehaviorGraph* ownBehavior = transitions.m_stateMachineInfos[ownIndex].m_behavior;
            const hkbStateMachine* effectTemplate =
                transitions.m_idToStateMachineTemplate.getWithDefault(effectStateMachineId, nullptr);
            const int effectIndex = behavior.getStateMachineIndex(effectTemplate);
            hkbBehaviorGraph* effectBehavior = behavior.getStateMachineInfo(effectIndex).m_behavior;
            if (effectBehavior != ownBehavior) {
                effect->computePatchedBindings(context, *effectBehavior);
            }
        }
        effect->addReference();
        effect->setId(behavior.getUniqueIdForTransitionEffect());
        return effect;
    }

private:
    void beginTransition(const hkbContext& context, ProspectiveTransitionInfo& prospectiveTransition,
        bool isReturnToPreviousState, bool suppressStateTraversal);
    void endTransition(int transitionIndex, const hkbContext& context, bool force);
    void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext& context, bool inTransition);
    void setSyncVariable(const hkbContext& context, int stateId);
    hkbStateMachine* getNestedStateMachineTemplate(const hkbBehaviorGraph& behavior, int stateIndex);

    hkUint8 m_stateMachineConfiguration[0x38];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    bool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    bool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbNode) == 0x50, "hkbNode layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbTransitionEffect) == 0xa8, "hkbTransitionEffect layout");
static_assert(sizeof(hkbBehaviorGraph::StateMachineInfo) == 0x30, "StateMachineInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfoReference) == 6, "TransitionInfoReference layout");
static_assert(sizeof(hkbStateMachine::ProspectiveTransitionInfo) == 0x10, "ProspectiveTransitionInfo layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "ActiveTransitionInfo layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "DelayedTransitionInfo layout");

// src: PC_PDB_2019 0x14189e280
void hkbStateMachine::beginTransition(const hkbContext& context, ProspectiveTransitionInfo& pti,
    bool isReturnToPreviousState, bool isGlobal)
{
    hkbBehaviorGraph& behavior = context.getRootBehavior();
    if (getTransitionInfo(behavior, pti.m_transitionInfoReference)
            ->m_flags.anyIsSet(FLAG_TO_NESTED_STATE_ID_IS_VALID)) {
        hkbStateMachine* stateMachine;
        int stateIndex;
        if (pti.m_transitionInfoReference.m_stateMachineId == -1) {
            stateMachine = this;
            stateIndex = getStateIndex(pti.m_toStateId);
        } else {
            stateMachine = static_cast<hkbStateMachine*>(behavior.getNodeClone(behavior.getStateMachineTemplate(
                static_cast<hkUint16>(pti.m_transitionInfoReference.m_stateMachineId))));
            stateIndex = stateMachine->m_nextStartStateIndexOverride;
        }
        hkbStateMachine* nestedTemplate = stateMachine->getNestedStateMachineTemplate(behavior, stateIndex);
        if (nestedTemplate) {
            hkbStateMachine* nestedClone = static_cast<hkbStateMachine*>(
                behavior.getOrCreateNodeClone(context, nestedTemplate, true));
            nestedClone->m_nextStartStateIndexOverride = nestedClone->getStateIndex(
                getTransitionInfo(behavior, pti.m_transitionInfoReference)->m_toNestedStateId);
        }
    }

    if (m_isActive && !isGlobal) {
        hkbBehaviorGraph::traverseActiveStates(context, this, false);
    }
    setSyncVariable(context, pti.m_toStateId);

    if (getTransitionInfo(behavior, pti.m_transitionInfoReferenceForTE)->m_transition.val() == nullptr) {
        endTransition(m_activeTransitions.getSize() - 1, context, true);
        setStateInternal(pti.m_toStateId, isReturnToPreviousState, context, false);
    } else {
        if (m_activeTransitions.getSize() == m_maxSimultaneousTransitions) {
            endTransition(0, context, true);
        }
        hkbTransitionEffect* effect = createTransitionEffect(context, pti.m_transitionInfoReferenceForTE);
        const int transitionIndex = m_activeTransitions.getSize();
        m_activeTransitions.setSize(transitionIndex + 1);
        ActiveTransitionInfo& activeTransition = m_activeTransitions[transitionIndex];
        activeTransition.m_fromStateId = m_currentStateId;
        activeTransition.m_transitionInfoReference = pti.m_transitionInfoReference;
        activeTransition.m_transitionInfoReferenceForTE = pti.m_transitionInfoReferenceForTE;
        activeTransition.m_transitionEffect = effect;
        activeTransition.m_isReturnToPreviousState = isReturnToPreviousState;
        activeTransition.m_toStateId = pti.m_toStateId;
        effect->m_toGenerator = m_states[getStateIndex(activeTransition.m_toStateId)]->m_generator.val();
        if (transitionIndex == 0) {
            effect->m_fromGenerator = m_states[getStateIndex(activeTransition.m_fromStateId)]->m_generator.val();
        } else {
            effect->m_fromGenerator = m_activeTransitions[transitionIndex - 1].m_transitionEffect;
        }
        if (getTransitionInfo(behavior, pti.m_transitionInfoReference)
                ->m_flags.noneIsSet(FLAG_DELAY_STATE_CHANGE)) {
            setStateInternal(activeTransition.m_toStateId, isReturnToPreviousState, context, true);
        }
    }

    m_delayedTransitions.clear();
    m_stateOrTransitionChanged = true;
    context.getRootBehavior().requestUpdateActiveNodes(context, this, true);
    if (!isGlobal) {
        hkbBehaviorGraph::traverseActiveStates(context, this, true);
    }
    context.m_eventTriggeredTransition = true;
}
}   // namespace ns_hkbStateMachine_beginTransition

// @f4 0x14189e970  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1884
namespace ns_hkbStateMachine_endTransition {
class hkbBehaviorGraph;
class hkbContext;
class hkbStateMachine;
class hkbStateListener;
class hkbEventPropertyArray;
struct hkbNodeInfo;
struct hkbGeneratorSyncInfo;

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    virtual ~hkbNodeInternalStateInfo();
};

class hkbBindable : public hkReferencedObject
{
protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
protected:
    hkUint8 m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    hkInt8 m_selfTransitionMode;
    hkInt8 m_eventMode;
    hkInt8 m_defaultEventMode;
    struct hkbPatchedBindingInfo* m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbStateMachine* getStateMachineTemplate(hkUint16 id) const
    {
        return m_globalTransitionData->m_idToStateMachineTemplate.getWithDefault(id, nullptr);
    }

    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool stateOrTransitionChanged);

private:
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkUint8 m_stateMachineTables[0x40];
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachineTemplate;
    };

    hkUint8 m_behaviorConfiguration[0x60];
    GlobalTransitionData* m_globalTransitionData;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph.val(); }

private:
    hkUint8 m_characterConfiguration[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph& getRootBehavior() const
    {
        return *(m_rootBehavior.val() ? m_rootBehavior.val() : m_character->getBehaviorGraph());
    }

private:
    hkbCharacter* m_character;
    hkRefPtr<hkbBehaviorGraph> m_rootBehavior;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    enum TransitionFlags
    {
        FLAG_DELAY_STATE_CHANGE = 0x10
    };

    class TransitionInfo
    {
    public:
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkRefPtr<hkbNodeInternalStateInfo> m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct DelayedTransitionInfo;

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
        bool m_hasEventlessTransitions;
        bool m_hasTimeBoundedTransitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkbStateListener*> m_listeners;
        hkbEventPropertyArray* m_enterNotifyEvents;
        hkbEventPropertyArray* m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    int getStateIndex(int stateId) const;

private:
    __forceinline TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& behavior,
        const TransitionInfoReference& reference) const
    {
        if (reference.m_fromStateIndex == -1) {
            const hkbStateMachine* stateMachine = reference.m_stateMachineId == -1
                ? this
                : behavior.getStateMachineTemplate(static_cast<hkUint16>(reference.m_stateMachineId));
            return &stateMachine->m_wildcardTransitions->m_transitions[reference.m_transitionIndex];
        }
        return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions[reference.m_transitionIndex];
    }

    void endTransition(int transitionIndex, const hkbContext& context, bool updateActiveNodes);
    void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext& context, bool inTransition);

    hkUint8 m_stateMachineConfiguration[0x38];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    bool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    bool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "ActiveTransitionInfo layout");

// src: PC_PDB_2019 0x14189e970
void hkbStateMachine::endTransition(int activeTransitionIndex, const hkbContext& context, bool callRequestUpdateActiveNodes)
{
    if (activeTransitionIndex < 0) {
        return;
    }

    hkbBehaviorGraph& behavior = context.getRootBehavior();
    const int numActiveTransitions = m_activeTransitions.getSize();
    const int lastTransition = numActiveTransitions - 1;
    const ActiveTransitionInfo* currentTransition = &m_activeTransitions[activeTransitionIndex];
    const int toStateId = currentTransition->m_toStateId;
    while (activeTransitionIndex < lastTransition && currentTransition[1].m_toStateId == toStateId) {
        ++activeTransitionIndex;
        ++currentTransition;
    }

    const ActiveTransitionInfo& transition = m_activeTransitions[activeTransitionIndex];
    if (activeTransitionIndex == lastTransition &&
        getTransitionInfo(behavior, transition.m_transitionInfoReference)->m_flags.anyIsSet(FLAG_DELAY_STATE_CHANGE)) {
        setStateInternal(transition.m_toStateId, transition.m_isReturnToPreviousState, context, false);
    }

    if (activeTransitionIndex < lastTransition) {
        const int stateIndex = getStateIndex(transition.m_toStateId);
        m_activeTransitions[activeTransitionIndex + 1].m_transitionEffect->m_fromGenerator = m_states[stateIndex]->m_generator.val();
        m_activeTransitions[activeTransitionIndex + 1].m_fromStateId = transition.m_toStateId;
    }

    for (int index = 0; index <= activeTransitionIndex; ++index) {
        m_activeTransitions[index].m_transitionEffect->removeReference();
    }

    const int numEndedTransitions = activeTransitionIndex + 1;
    for (int index = numEndedTransitions; index < numActiveTransitions; ++index) {
        memcpy(&m_activeTransitions[index - numEndedTransitions], &m_activeTransitions[index],
            sizeof(ActiveTransitionInfo));
    }
    m_activeTransitions.setSize(numActiveTransitions - numEndedTransitions);
    m_stateOrTransitionChanged = true;

    if (callRequestUpdateActiveNodes) {
        hkbNode* activeNode = this;
        if (m_activeTransitions.getSize() != 0) {
            activeNode = m_activeTransitions[0].m_transitionEffect;
        }
        behavior.requestUpdateActiveNodes(context, activeNode, true);
    }
}
}   // namespace ns_hkbStateMachine_endTransition

// @f4 0x14189ed00  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1637
void hkbStateMachine_updateTransitions(void*, void*, int, int);
void hkbStateMachine_updateTransitionIntervalsForEvent(void*, int, int);

void hkbStateMachine_processEvent(void* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 != -1)
    {
        hkbStateMachine_updateTransitionIntervalsForEvent(apArg1, apArg3, apArg3);
    }
    hkbStateMachine_updateTransitions(apArg1, apArg2, apArg3, 0);
}

// @f4 0x14189ed50  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1795
namespace ns_hkbStateMachine_updateTransitions {
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
};
class hkbCharacter {
public:
  char m_characterData[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
  hkbBehaviorGraph *root() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }
};
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbStateMachine : public hkbNode {
public:
  struct TransitionInfoReference {
    short m_fromStateIndex, m_transitionIndex, m_stateMachineId;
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
  char m_pad0[0xb4 - sizeof(hkbNode)];
  int m_transitionToNextHigherStateEventId;
  int m_transitionToNextLowerStateEventId;
  int m_syncVariableIndex;
  int m_currentStateId;
  hkBool m_wrapAroundStateId;
  hkInt8 m_maxSimultaneousTransitions;
  hkInt8 m_startStateMode;
  hkInt8 m_selfTransitionMode;
  hkBool m_isActive;
  char m_pad1[0xd0 - 0xc9];
  hkArray<void *> m_states;
  void *m_wildcardTransitions;
  void *m_stateIdToIndexMap;
  hkArray<char[0x30]> m_activeTransitions;
  hkArray<hkUint8> m_transitionFlags;
  hkArray<hkUint8> m_wildcardTransitionFlags;
  hkArray<DelayedTransitionInfo> m_delayedTransitions;
  char m_pad2[0x141 - 0x130];
  hkBool m_pendingStartState;

  void setState(int stateId, const hkbContext &context, bool ignoreTransitions, bool forceTransition,
                bool clearStateHistory) throw();
  void updateTransitions(const hkbContext &context, int eventId, bool startDelayedAbuttedTransition);

private:
  int getStartStateId(const hkbContext &context) throw();
  bool canTransition(const hkbBehaviorGraph &rootBehavior) const throw();
  void findBestTransitions(const hkbBehaviorGraph &behaviorGraph, int eventId, int fromStateId, int toStateId,
                           bool ignoreEvents, bool ignoreToState, hkbSymbolIdMap *eventIdMap,
                           const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis) throw();
  void requestTransitions(const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis, int eventId,
                          bool setClearHistory, bool clearHistoryValue, bool isGlobal) throw();
  void beginTransition(const hkbContext &context, ProspectiveTransitionInfo &pti, bool isReturnToPreviousState,
                       bool isGlobal) throw();
  bool isThereNextClosestStateId(int stateId, int eventId, int &nextClosestStateId) throw();
};

// src: PC_PDB_2019 0x14189ed50
void hkbStateMachine::updateTransitions(const hkbContext &context, int eventId, bool startDelayedAbuttedTransition) {
  if (m_pendingStartState && eventId == -1) {
    int startStateId = getStartStateId(context);
    if (startStateId != m_currentStateId && m_selfTransitionMode != 0) {
      setState(startStateId, context, false, m_selfTransitionMode == 2, false);
    }
    m_pendingStartState = false;
  }
  const int numDelayed = m_delayedTransitions.getSize();
  for (int i = 0; i < numDelayed; i++) {
    bool begin = startDelayedAbuttedTransition;
    if (!begin && m_delayedTransitions[i].m_delayedTransition.m_transitionInfoReference.m_stateMachineId == -1) {
      const TransitionInfoReference &ref = m_delayedTransitions[i].m_delayedTransition.m_transitionInfoReference;
      hkUint8 *flags;
      if (ref.m_fromStateIndex == -1)
        flags = &m_wildcardTransitionFlags[ref.m_transitionIndex];
      else
        flags = &m_transitionFlags[ref.m_transitionIndex];
      if (*flags & 2) begin = true;
    }
    if (begin) {
      beginTransition(context, m_delayedTransitions[i].m_delayedTransition,
                      m_delayedTransitions[i].m_isDelayedTransitionReturnToPreviousState, false);
      m_delayedTransitions.clear();
      break;
    }
  }
  if (eventId == -1) return;
  if (m_transitionToNextHigherStateEventId == eventId || m_transitionToNextLowerStateEventId == eventId) {
    if (m_states.getSize() > 1) {
      int nextClosestStateId;
      if (isThereNextClosestStateId(m_currentStateId, eventId, nextClosestStateId)) {
        setState(nextClosestStateId, context, false, true, false);
      }
    }
  } else if (canTransition(*context.root())) {
    hkArray<ProspectiveTransitionInfo> ptis;
    hkbSymbolIdMap *eventIdMap = context.m_behavior->m_eventIdMap;
    findBestTransitions(*context.root(), eventId, m_currentStateId, 0, false, true, eventIdMap, context, ptis);
    if (ptis.getSize() > 0) {
      requestTransitions(context, ptis, eventId, false, false, false);
    }
  }
}
}   // namespace ns_hkbStateMachine_updateTransitions

// @f4 0x14189efc0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1999
namespace ns_hkbStateMachine_removeTransitionsToState {
struct StateInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* target;
};

struct hkbStateMachine {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t m_eventToSendWhenStateOrTransitionChanges_m_payload;
    uint64_t m_eventToSendWhenStateOrTransitionChanges_m_sender;
    uint64_t m_startStateIdSelector;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    StateInfo** m_states_m_data;
    int32_t m_states_m_size;
    uint32_t m_states_m_capacityAndFlags;
    void* m_wildcardTransitions;
    void removeTransitionsToState(int mode);
};

void hkbStateMachine_removeTransitionsToState_TransitionInfoArray(uint32_t mode, void* target);

void hkbStateMachine::removeTransitionsToState(int stateId)
{
    for (int32_t i = 0; i < m_states_m_size; ++i) {
        StateInfo* entry = m_states_m_data[i];
        hkbStateMachine_removeTransitionsToState_TransitionInfoArray(stateId, entry->target);
    }

    if (m_wildcardTransitions != 0)
        hkbStateMachine_removeTransitionsToState_TransitionInfoArray(stateId, m_wildcardTransitions);
}
}   // namespace ns_hkbStateMachine_removeTransitionsToState

// @f4 0x14189f050  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:1969
namespace ns_hkbStateMachine_removeTransitionsToState_TransitionInfoArray {
class hkbTransitionEffect : public hkReferencedObject {};

class hkbStateMachine {
    struct TimeInterval {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    class TransitionInfo {
    public:
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    static void removeTransitionsToState(int stateId, TransitionInfoArray* transitions);
};

// src: PC_PDB_2019 0x14189f050
void hkbStateMachine::removeTransitionsToState(int stateId, TransitionInfoArray* transitions)
{
    if (transitions) {
        for (int i = 0; i < transitions->m_transitions.getSize();) {
            const TransitionInfo& transition = transitions->m_transitions[i];
            if (transition.m_toStateId == stateId) {
                if (transition.m_transition)
                    transition.m_transition->removeReference();
                if (transition.m_condition)
                    transition.m_condition->removeReference();
                transitions->m_transitions.removeAt(i);
            } else {
                ++i;
            }
        }
    }
}
}   // namespace ns_hkbStateMachine_removeTransitionsToState_TransitionInfoArray

// @f4 0x14189f1b0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2160
namespace ns_hkbStateMachine_setStateInternal {
struct hkbStateMachine;
struct StateInfo;

struct hkbStateMachine
{
    uint8_t pad0[0xc0];
    int m_currentStateId;
    uint8_t padc4[0x4];
    unsigned char m_isActive;
    uint8_t padc9[0x7];
    StateInfo** m_states_m_data;
    uint8_t padd8[0x8];
    void* m_wildcardTransitions;
    uint8_t pade8[0x18];
    unsigned char m100;
    uint8_t pad101[0xf];
    unsigned char m110;
    uint8_t pad111[0x1f];
    int m_timeInState;
    uint8_t pad134[0x4];
    int m_previousStateId;
    void setStateInternal(int apArg2, unsigned char apArg3, void* apArg4);
};

struct StateInfo
{
    uint8_t pad0[0x50];
    void* m50;
};

int hkbStateMachine_getStateIndex(void*, int);
void hkbStateMachine_initTransitionIntervals(void*, void*, void*);
void hkbStateMachine_sendCurrentStateOnEnter(void*, void*);
void hkbStateMachine_sendCurrentStateOnExit(void*, void*);
void hkbStateMachine_setCurrentStateID(void*, int);

void hkbStateMachine::setStateInternal(int stateId, unsigned char isReturnToPreviousState, void* context)
{
    int idx = hkbStateMachine_getStateIndex(this, stateId);
    hkbStateMachine_initTransitionIntervals(this, m_states_m_data[idx]->m50, &m100);
    if (m_wildcardTransitions != 0)
    {
        hkbStateMachine_initTransitionIntervals(this, m_wildcardTransitions, &m110);
    }
    if (m_isActive != 0)
    {
        hkbStateMachine_sendCurrentStateOnExit(this, context);
    }
    if (isReturnToPreviousState != 0)
    {
        m_previousStateId = stateId;
    }
    else
    {
        m_previousStateId = m_currentStateId;
    }
    hkbStateMachine_setCurrentStateID(this, stateId);
    m_timeInState = 0;
    hkbStateMachine_sendCurrentStateOnEnter(this, context);
}
}   // namespace ns_hkbStateMachine_setStateInternal

// @f4 0x14189f280  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:738
struct Rec72 {
  int m_a0, m_a1;
  int m_b0, m_b1;
  int m_c0, m_c1;
  int m_d0, m_d1;
  hkReferencedObject *m_p;
  hkReferencedObject *m_q;
  int m_i;
  int m_j;
  long long m_e;
  int m_f;
};
// src: PC_PDB_2019 0x14189f280
Rec72 *hkbStateMachine_addTransitionInternal(void *unused, int i, int j, hkReferencedObject *p, hkReferencedObject *q,
                     hkArray<Rec72> &arr) {
  Rec72 t;
  t.m_p = p;
  t.m_q = q;
  t.m_i = i;
  t.m_e = 0;
  t.m_j = j;
  t.m_f = 0;
  t.m_d0 = t.m_d1 = 0;
  t.m_b0 = t.m_b1 = 0;
  t.m_c0 = t.m_c1 = -1;
  t.m_a0 = t.m_a1 = -1;
  arr.pushBack(t);
  Rec72 &r = arr[arr.getSize() - 1];
  if (p) p->addReference();
  if (q) q->addReference();
  return &r;
}

// @f4 0x14189f3c0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:760
namespace ns_hkbStateMachine_removeTransitionInternal {
// src: PDB 1.10.155

class hkbStateMachine
{
public:
    struct TransitionInfo
    {
        hkUint32 m_eventId;               // 0x00
        hkUint32 m_toStateId;             // 0x04
        hkUint32 m_fromStateId;           // 0x08
        hkUint32 m_flags;                 // 0x0C
        hkUint32 m_toNestedStateId;       // 0x10
        hkUint32 m_fromNestedStateId;     // 0x14
        hkUint32 m_priority;              // 0x18
        hkUint32 m_unused1C;              // 0x1C
        hkReferencedObject* m_transition; // 0x20
        hkReferencedObject* m_condition;  // 0x28
        hkUint32 m_fromId;                // 0x30
        hkUint32 m_toId;                  // 0x34
        hkUint32 m_unused38;              // 0x38
        hkUint32 m_unused3C;              // 0x3C
        hkUint32 m_unused40;              // 0x40
        hkUint32 m_unused44;              // 0x44
    };

    void removeTransitionInternal(int fromStateId, int toStateId, bool preserveOrder,
                                  hkArray<TransitionInfo>& transitions);
};

void hkbStateMachine::removeTransitionInternal(int eventId, int toStateId, bool ripple,
                                               hkArray<TransitionInfo>& transitions)
{
    for (int i = 0; i < transitions.getSize(); ++i)
    {
        TransitionInfo& transitionInfo = transitions[i];
        if (transitionInfo.m_fromId == eventId && transitionInfo.m_toId == toStateId)
        {
            if (transitionInfo.m_transition)
            {
                transitionInfo.m_transition->removeReference();
            }
            if (transitionInfo.m_condition)
            {
                transitionInfo.m_condition->removeReference();
            }

            if (ripple)
            {
                transitions.removeAtAndCopy(i);
            }
            else
            {
                transitions.removeAt(i);
            }
            break;
        }
    }
}
}   // namespace ns_hkbStateMachine_removeTransitionInternal

// @f4 0x14189f530  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2211
namespace ns_hkbStateMachine_initTransitionIntervals {
struct TimeInterval {
    int enterEventId, exitEventId;
    float enterTime, exitTime;
};

struct TransitionInfo {
    TimeInterval triggerInterval, initiateInterval;
    void* transitionEffect;
    void* condition;
    int eventId, toStateId, fromNestedStateId, toNestedStateId;
    short priority;
    unsigned short flags;
};

template<class T> struct StateArray {
    T* data;
    int size, capacityAndFlags;
};

struct TransitionInfoArray {
    void* vtable;
    unsigned short memorySize, referenceCount;
    StateArray<TransitionInfo> transitions;
    bool hasEventlessTransitions, hasTimeBoundedTransitions;
};

class hkbStateMachine {
public:
    void initTransitionIntervals(const TransitionInfoArray*, StateArray<unsigned char>&);
};

// src: PC_PDB_2019 0x14189f530
void hkbStateMachine::initTransitionIntervals(const TransitionInfoArray* transitions, StateArray<unsigned char>& flags)
{
    if (!transitions)
        return;
    const int count = transitions->transitions.size;
    for (int i = 0; i < count; ++i) {
        const TransitionInfo& entry = transitions->transitions.data[i];
        unsigned char active = 0;
        if (entry.flags & 2) {
            active &= ~2;
            if (entry.initiateInterval.enterEventId == -1) {
                if (entry.initiateInterval.exitEventId != -1) active |= 2;
                else if (entry.initiateInterval.enterTime <= 0.0f) active |= 2;
            }
        }
        if (entry.flags & 1) {
            active &= ~1;
            if (entry.triggerInterval.enterEventId == -1) {
                if (entry.triggerInterval.exitEventId != -1) active |= 1;
                else if (entry.triggerInterval.enterTime <= 0.0f) active |= 1;
            }
        }
        flags.data[i] = active;
    }
}
}   // namespace ns_hkbStateMachine_initTransitionIntervals

// @f4 0x14189f8a0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2239
namespace ns_hkbStateMachine_updateTransitionIntervalsForTime {
struct StateInfo
{
    char pad00[0x50];
    void* value50;
};

struct hkbStateMachine
{
    char pad00[0xd0];
    StateInfo** m_states_m_data;
    char padD8[0x8];
    void* m_wildcardTransitions;
    char padE8[0x18];
    char first100[0x10];
    char second110[0x10];
    char pad120[0x24];
    uint16_t m_sCurrentStateIndexAndEntered;
    void updateTransitionIntervalsForTime(float value);
};

void hkbStateMachine_updateTransitionIntervalsForTime_TransitionInfoArray(hkbStateMachine* table, float value, void* entry, void* target);

void hkbStateMachine::updateTransitionIntervalsForTime(float timestep)
{
    uint16_t index = m_sCurrentStateIndexAndEntered >> 1;
    StateInfo* entry = m_states_m_data[index];
    hkbStateMachine_updateTransitionIntervalsForTime_TransitionInfoArray(this, timestep, entry->value50, first100);

    if (m_wildcardTransitions != 0)
        hkbStateMachine_updateTransitionIntervalsForTime_TransitionInfoArray(this, timestep, m_wildcardTransitions, second110);
}
}   // namespace ns_hkbStateMachine_updateTransitionIntervalsForTime

// @f4 0x14189f910  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2261
struct hkbStateMachineTransitionInfo
{
    int enterEventId0;
    int exitEventId0;
    uint8_t pad08[8];
    int enterEventId1;
    int exitEventId1;
    uint8_t pad18[0x2a];
    uint8_t flags;
    uint8_t pad43[5];
};

struct hkbStateMachineTransitionInfoArray
{
    uint8_t pad00[0x10];
    hkbStateMachineTransitionInfo* data;
    int size;
};

struct hkByteArray
{
    uint8_t* data;
    int size;
    int capacityAndFlags;
};

class hkbStateMachine_89f910
{
public:
    void updateTransitionIntervalsForEvent(int eventId, hkbStateMachineTransitionInfoArray const* transitions, hkByteArray& flags);
};

// src: PC_PDB_2019 0x14189f910
void hkbStateMachine_89f910::updateTransitionIntervalsForEvent(int eventId, hkbStateMachineTransitionInfoArray const* transitions, hkByteArray& flags)
{
    if (!transitions)
        return;

    int count = transitions->size;
    for (int index = 0; index < count; ++index)
    {
        const hkbStateMachineTransitionInfo& transition = transitions->data[index];
        uint8_t& flag = flags.data[index];

        if (transition.flags & 2)
        {
            uint8_t mask = static_cast<uint8_t>(transition.enterEventId1 != eventId);
            flag |= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) & 2);

            mask = static_cast<uint8_t>(transition.exitEventId1 == eventId);
            flag &= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) | 0xfd);
        }

        if (transition.flags & 1)
        {
            uint8_t mask = static_cast<uint8_t>(transition.enterEventId0 != eventId);
            flag |= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) & 1);

            mask = static_cast<uint8_t>(transition.exitEventId0 == eventId);
            flag &= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) | 0xfe);
        }
    }
}

// @f4 0x14189f9b0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2274
namespace ns_hkbStateMachine_updateTransitionIntervalsForEvent {
struct StateInfo
{
    char pad00[0x50];
    void* value50;
};

struct hkbStateMachine
{
    char pad000[0xd0];
    StateInfo** m_states_m_data;
    char pad0d8[0x8];
    void* m_wildcardTransitions;
    char pad0e8[0x18];
    char payload100[0x10];
    char payload110[0x10];
    char pad120[0x24];
    uint16_t m_sCurrentStateIndexAndEntered;
    void updateTransitionIntervalsForEvent(int value);
};

void hkbStateMachine_updateTransitionIntervalsForEvent_TransitionInfoArray(void* owner, int value, void* entry, void* target);

void hkbStateMachine::updateTransitionIntervalsForEvent(int eventId)
{
    uint32_t index = m_sCurrentStateIndexAndEntered >> 1;
    StateInfo* entry = m_states_m_data[index];
    hkbStateMachine_updateTransitionIntervalsForEvent_TransitionInfoArray(this, eventId, entry->value50, &payload100);

    if (m_wildcardTransitions != 0)
        hkbStateMachine_updateTransitionIntervalsForEvent_TransitionInfoArray(this, eventId, m_wildcardTransitions, &payload110);
}
}   // namespace ns_hkbStateMachine_updateTransitionIntervalsForEvent

// @f4 0x14189fcc0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2497
namespace ns_hkbStateMachine_setSyncVariable {
class hkbBehaviorGraphData;
class hkbCharacterSetup;
class hkbEventPayload;
class hkbGeneratorSyncInfo;
class hkbSymbolIdMap;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

// Member names and extents follow the executable's class reflection.
class hkPseudoRandomGenerator;
class hkbNodePartitionInfo;
class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*> m_recentlyCreatedClones;
    hkbNodePartitionInfo* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<int> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
};

class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkbRagdollInterface* m_ragdollInterface;
    hkbCharacterControllerDriver* m_characterControllerDriver;
    hkbFootIkDriver* m_footIkDriver;
    hkbHandIkDriver* m_handIkDriver;
    hkbDockingDriver* m_dockingDriver;
    hkReferencedObject* m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

static_assert(sizeof(hkbGenerator) == 0x88, "Generator layout");
static_assert(offsetof(hkbVariableValueSet, m_wordVariableValues) == 0x10, "Word variable array");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");
static_assert(offsetof(hkbBehaviorGraph, m_internalToRootVariableIdMap) == 0x178, "Root variable ID map");
static_assert(offsetof(hkbCharacter, m_behaviorGraph) == 0x80, "Character behavior graph");

class hkbStateMachineStateIdSelector;


class hkbStateMachine : public hkbGenerator
{
    void setSyncVariable(const hkbContext& context, int stateId);

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbStateMachineStateIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
};

// src: PC_PDB_2019 0x14189fcc0
void hkbStateMachine::setSyncVariable(const hkbContext& context, int stateId)
{
    if (m_syncVariableIndex == -1)
        return;

    const int rootId = context.m_behavior->m_internalToRootVariableIdMap[m_syncVariableIndex];
    hkbBehaviorGraph* root = context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph.val();
    root->m_variableValueSet->m_wordVariableValues[rootId].m_value = stateId;
}
}   // namespace ns_hkbStateMachine_setSyncVariable

// @f4 0x14189fd10  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2366
namespace ns_hkbStateMachine_getNestedStateMachineTemplate {
// src: PC_PDB_2019 0x14189fd10
// hkbStateMachine::getNestedStateMachineTemplate

class hkbStateMachine;

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        hkbStateMachine* m_stateMachine;    // 0x00
    };
};

class hkbStateMachine
{
private:
    hkbStateMachine* getNestedStateMachineTemplate(const hkbBehaviorGraph& behaviorGraph, int stateIndex);
    const hkbBehaviorGraph::StateMachineInfo* getNestedStateMachineInfo(const hkbBehaviorGraph& behaviorGraph, int stateIndex);
};

hkbStateMachine* hkbStateMachine::getNestedStateMachineTemplate(const hkbBehaviorGraph& behaviorGraph, int stateIndex)
{
    const hkbBehaviorGraph::StateMachineInfo* info = getNestedStateMachineInfo(behaviorGraph, stateIndex);
    if (info)
        return info->m_stateMachine;
    return 0;
}
}   // namespace ns_hkbStateMachine_getNestedStateMachineTemplate

// @f4 0x14189fd40  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2373
namespace ns_hkbStateMachine_getNestedStateMachineInfo {
typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkbNode
{
public:
    void* vtable;
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkArray<int>* unk20;
        hkUint64 unk28;
    };

    class GlobalTransitionData
    {
    public:
        hkUint64 unk00;
        hkUint64 unk08;
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkUint64 unk20;
        hkUint64 unk28;
        hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> > m_nodeToIndexMap;
    };

    // src: PC_PDB_2019 0x14173df20
    const GlobalTransitionData* getGlobalTransitionData() const;
    // src: PC_PDB_2019 0x14173dbe0
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

class hkbStateMachine : public hkbGenerator
{
private:
    const hkbBehaviorGraph::StateMachineInfo* getNestedStateMachineInfo(const hkbBehaviorGraph& graph, int stateIndex);
};

// src: PC_PDB_2019 0x14189fd40
const hkbBehaviorGraph::StateMachineInfo* hkbStateMachine::getNestedStateMachineInfo(const hkbBehaviorGraph& behaviorGraph, int stateIndex)
{
    if (behaviorGraph.getGlobalTransitionData())
    {
        const hkbBehaviorGraph::GlobalTransitionData* data = behaviorGraph.getGlobalTransitionData();
        int index = (int)data->m_nodeToIndexMap.getWithDefault((hkUlong)behaviorGraph.getNodeTemplate(this), (hkUint64)-1);
        if (index >= 0)
        {
            const hkArray<int>* stateIndices = data->m_stateMachineInfos.m_data[index].unk20;
            if (stateIndices)
            {
                int nestedIndex = stateIndices->m_data[stateIndex];
                if (nestedIndex != -1)
                {
                    return &data->m_stateMachineInfos.m_data[nestedIndex];
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_hkbStateMachine_getNestedStateMachineInfo

// @f4 0x14189fdf0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:266
// src: PC_PDB_2019 0x14189fdf0 (declaration types; members are read and written at byte offsets)

uint8_t* hkbStateMachine_getCurrentActiveChild(uint8_t* self)
{
    if (((int32_t)*(uint32_t *)&((fields::hkbStateMachine *)self)->m_activeTransitions_m_size > 0)) {
        return (uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::hkbStateMachine *)self)->m_activeTransitions_m_data + ((uint64_t)(int64_t)(int32_t)(*(uint32_t *)&((fields::hkbStateMachine *)self)->m_activeTransitions_m_size - 1) + ((uint64_t)(int64_t)(int32_t)(*(uint32_t *)&((fields::hkbStateMachine *)self)->m_activeTransitions_m_size - 1) * (uint64_t)4)) * 8));
    } else {
        return (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::hkbStateMachine *)self)->m_states_m_data + ((uint64_t)(uint32_t)((fields::hkbStateMachine *)self)->m_sCurrentStateIndexAndEntered >> (uint8_t)0x1) * 8)) + 0x58);
    }
}

// @f4 0x1418a04f0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2774
namespace ns_hkbStateMachine_getRandomState {
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() throw() { hkDeallocateStack(begin(), getSize()); }
};

class hkPseudoRandomGenerator {
public:
  float getRandReal01() throw();
};

class hkbBehaviorGraph {
public:
  char m_pad[0xb8];
  hkPseudoRandomGenerator *m_randomGenerator;
};

class hkbStateMachine {
public:
  struct StateInfo {
    char m_pad[0x6c];
    float m_probability;
  };
  char m_pad[0xd0];
  hkArray<StateInfo *> m_states;
  int getRandomState(const int *const stateIndices, int numStates, const hkbBehaviorGraph &behaviorGraph);
};

// src: PC_PDB_2019 0x1418a04f0
int hkbStateMachine::getRandomState(const int *const stateIndices, int numStates,
                                    const hkbBehaviorGraph &behaviorGraph) {
  float zero = 0.0f;
  float total = zero;
  hkLocalBuffer<float> probs(numStates);
  for (int i = 0; i < numStates; i++) {
    const int &index = stateIndices[i];
    probs[i] = m_states[index]->m_probability;
    total += probs[i];
  }
  float r = behaviorGraph.m_randomGenerator->getRandReal01();
  const int last = numStates - 1;
  int chosen = 0;
  float cumulative = zero;
  for (; chosen < last; chosen++) {
    cumulative += (1.0f / total) * probs[chosen];
    if (!(r > cumulative)) {
      return chosen;
    }
  }
  return last;
}
}   // namespace ns_hkbStateMachine_getRandomState

// @f4 0x1418a0700  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2801
namespace ns_hkbStateMachine_finish {
// src: PC_PDB_2019 0x1418a0700

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;
}

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename K, typename V, typename Ops>
struct hkMapBase {
    struct Pair;
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    hkMapBase() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    void reserve(hkMemoryAllocator& alloc, int numElements);
    uint32_t insert(hkMemoryAllocator& alloc, K key, V val);
};


template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkbNodeInfo;
class hkbVariableBindingSet;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbNode;
class hkbCustomIdSelector;
class hkbStateMachine {
public:
    struct StateInfo : public hkReferencedObject {
        void* m_unk10;
        void* m_unk18;
        void* m_unk20;
        void* m_unk28;
        void* m_unk30;
        void* m_unk38;
        void* m_unk40;
        hkbNodeInfo* m_unk48;
        void* m_unk50;
        void* m_unk58;
        void* m_unk60;
        int m_id;
    };

    void* m_vptr;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    int32_t m_pad0C;
    hkbVariableBindingSet* m_userData;
    const char* m_name;
    int32_t m_id;
    int8_t m_cloneState;
    int8_t m_pad25[3];
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    void* m_unk40;
    hkbNodeInfo* m_unk48;
    void* m_unk50;
    void* m_unk58;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    hkbGeneratorSyncInfo* m_unk78;
    void* m_unk80;
    void* m_unk88;
    hkbEventPayload* m_unk90;
    hkbNode* m_unk98;
    hkbCustomIdSelector* m_unkA0;
    int m_startStateId;
    int m_startStateMode;
    void* m_unkB0;
    void* m_unkB8;
    void* m_unkC0;
    void* m_unkC8;
    hkArray<StateInfo*> m_states;
    void* m_unkE0;
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >* m_stateIdToIndexMap;
    void* m_unkF0;
    void* m_unkF8;
    void* m_unk100;
    void* m_unk108;
    void* m_unk110;
    void* m_unk118;
    void* m_unk120;
    void* m_unk128;
    void* m_unk130;
    int m_unk138;

    void finish();
private:
    void setCurrentStateID(int stateId);
};

void hkbStateMachine::finish() {
    void** tls = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* lifo = (hkMemoryAllocator*)tls[11];
    void* mem = lifo->blockAlloc(sizeof(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >));
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >* map =
        new (mem) hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >();
    m_stateIdToIndexMap = map;
    if (m_states.m_size != 0) {
        map->reserve(hkContainerHeapAllocator_s_alloc, m_states.m_size);
        if (m_states.m_data[0]->m_id != 0) {
            m_stateIdToIndexMap->insert(hkContainerHeapAllocator_s_alloc, m_states.m_data[0]->m_id, 0);
        }
        for (int i = 1; i < m_states.m_size; ++i) {
            if (m_states.m_data[i]->m_id == 0) {
                m_states.m_data[i]->m_id = i;
            }
            m_stateIdToIndexMap->insert(hkContainerHeapAllocator_s_alloc, m_states.m_data[i]->m_id, i);
        }
    }
    setCurrentStateID(m_startStateId);
    m_unk138 = m_startStateId;
}
}   // namespace ns_hkbStateMachine_finish

// @f4 0x1418a0830  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:543
namespace ns_hkbStateMachine_insertActiveEvents {
class hkbTransitionEffect;
class hkbCondition;

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

static void InsertActiveEvent(hkPointerMap<int, bool>& activeEvents, int eventId) {
    if (eventId >= 0) {
        // The map implementation is the pointer map's sole data member.
        typedef hkPointerMap<int, bool>::Storage Storage;
        hkMap<Storage, Storage>& map = reinterpret_cast<hkMap<Storage, Storage>&>(activeEvents);
        map.hkMapBase<Storage, Storage>::insert(hkContainerHeapAllocator_s_alloc, eventId, true);
    }
}

class hkbStateMachine {
    struct TimeInterval {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    struct TransitionInfo {
        enum Flag {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        int16_t m_priority;
        uint16_t m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    static void insertActiveEvents(const TransitionInfoArray* transitions, hkPointerMap<int, bool>& activeEvents);
};

// src: PC_PDB_2019 0x1418a0830
void hkbStateMachine::insertActiveEvents(const TransitionInfoArray* transitions, hkPointerMap<int, bool>& activeEvents) {
    if (!transitions)
        return;

    const int count = transitions->m_transitions.getSize();
    for (int index = 0; index < count; ++index) {
        const TransitionInfo& transition = transitions->m_transitions[index];
        InsertActiveEvent(activeEvents, transition.m_eventId);

        const uint16_t flags = transition.m_flags;
        if (flags & TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) {
            InsertActiveEvent(activeEvents, transition.m_triggerInterval.m_enterEventId);
            InsertActiveEvent(activeEvents, transition.m_triggerInterval.m_exitEventId);
        }
        if (flags & TransitionInfo::FLAG_USE_INITIATE_INTERVAL) {
            InsertActiveEvent(activeEvents, transition.m_initiateInterval.m_enterEventId);
            InsertActiveEvent(activeEvents, transition.m_initiateInterval.m_exitEventId);
        }
    }
}
}   // namespace ns_hkbStateMachine_insertActiveEvents

// @f4 0x1418a0960  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2880
struct hkbStateMachine
{
    uint8_t unk00[0xd0];
    void** m_states_m_data;
    uint8_t unk0d8[0x6c];
    uint16_t m_sCurrentStateIndexAndEntered;
    void sendCurrentStateOnEnter(void* arg);
};

void hkbStateMachine_StateInfo_onEnter(void* element, void* arg, hkbStateMachine* self);

void hkbStateMachine::sendCurrentStateOnEnter(void* arg)
{
    uint16_t flags = m_sCurrentStateIndexAndEntered;
    if (flags & 1)
        return;

    void** elements = m_states_m_data;
    uint64_t index = flags;
    hkbStateMachine_StateInfo_onEnter(elements[index >> 1], arg, this);
    m_sCurrentStateIndexAndEntered |= 1;
}

// @f4 0x1418a09b0  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2893
namespace ns_hkbStateMachine_sendCurrentStateOnExit {
struct hkbStateMachine
{
    uint8_t unk00[0xd0];
    void** m_states_m_data;
    uint8_t unkd8[0x6c];
    uint16_t m_sCurrentStateIndexAndEntered;
    void sendCurrentStateOnExit(void* arg);
};

void hkbStateMachine_StateInfo_onExit(void* entry, void* arg, hkbStateMachine* owner);

void hkbStateMachine::sendCurrentStateOnExit(void* arContext)
{
    uint16_t handle = m_sCurrentStateIndexAndEntered;
    if (handle & 1) {
        void* entry = m_states_m_data[static_cast<size_t>(handle) >> 1];
        hkbStateMachine_StateInfo_onExit(entry, arContext, this);
        m_sCurrentStateIndexAndEntered &= 0xfffe;
    }
}
}   // namespace ns_hkbStateMachine_sendCurrentStateOnExit

// @f4 0x1418a0a00  Havok/behavior/behavior/statemachine/hkbStateMachine.cpp:2875
extern uint64_t hkbStateMachine_getStateIndex(void);

void hkbStateMachine_setCurrentStateID(int64_t self,uint32_t aiStateIDToSet)
{
  short stateIndex;

  *(uint32_t *)&((fields::hkbStateMachine *)self)->m_currentStateId = aiStateIDToSet;
  stateIndex = (short)hkbStateMachine_getStateIndex();
  *(short *)&((fields::hkbStateMachine *)self)->m_sCurrentStateIndexAndEntered = stateIndex * 2;
  return;
}

// @f4 0x1418a0b30  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbStateListener {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbStateListener(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbStateListener

// @f4 0x1418a0d10  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkbEventProperty {
namespace hkTrait {

template <int N>
struct TraitBool {
};

}  // namespace hkTrait

struct hkReferencedObject {
    void* m_vtable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

struct hkbEventBase {
    int m_id;
};

struct hkbEventProperty : hkbEventBase {
    hkReferencedObject* m_payload;
};

class hkArrayUtil {
public:
    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418a0d10
template <>
void hkArrayUtil::constructWithCopy<hkbEventProperty>(hkbEventProperty* t, int n, const hkbEventProperty& tcopy,
                                                      hkTrait::TraitBool<0>) {
    for (long long i = 0; i < n; ++i) {
        hkbEventProperty* p = t + i;
        if (p) {
            int id = tcopy.m_id;
            p->m_payload = nullptr;
            p->m_id = id;
            hkReferencedObject* incoming = tcopy.m_payload;
            if (incoming && incoming->m_memSizeAndFlags != 0) {
                long old;
                long next;
                do {
                    old = *reinterpret_cast<long*>(&incoming->m_referenceCount);
                    next = old ^ (((old + 1) ^ old) & 0xFFFF);
                } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&incoming->m_referenceCount), next, old) !=
                         old);
            }
            hkReferencedObject* previous = p->m_payload;
            if (previous && previous->m_memSizeAndFlags != 0) {
                long old;
                long next;
                do {
                    old = *reinterpret_cast<long*>(&previous->m_referenceCount);
                    next = old ^ (((old - 1) ^ old) & 0xFFFF);
                } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&previous->m_referenceCount), next, old) !=
                         old);
                if ((next & 0xFFFF) == 0) {
                    void** vtable = reinterpret_cast<void**>(previous->m_vtable);
                    reinterpret_cast<void (*)(void*)>(vtable[3])(previous);
                }
            }
            p->m_payload = incoming;
        }
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkbEventProperty

// @f4 0x1418a0de0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:290
namespace ns_hkbBehaviorGraph_copySyncInfo_1_1 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index


class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char pad00[0x8e];
    bool m_isSyncing;       // 0x8e
    char pad8f[0x19];
};

void hkString_memCpy(void* dst, const void* src, int size) throw();

class hkbGenerator
{
public:
    char pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char pad80[8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <int A, int B>
    void copySyncInfo(const hkbGenerator* from, const hkbGenerator* to);
    char pad88[0x1b0 - 0x88];
};

// src: PC_PDB_2019 0x1418a0de0
template <>
void hkbBehaviorGraph::copySyncInfo<1, 1>(const hkbGenerator* from, const hkbGenerator* to)
{
    hkbGeneratorSyncInfo* source = from->m_syncInfo;
    hkbGenerator* dst = const_cast<hkbGenerator*>(to);
    if (!dst->m_syncInfo)
        dst->m_syncInfo = new hkbGeneratorSyncInfo();
    hkbGeneratorSyncInfo* dest = dst->m_syncInfo;
    hkString_memCpy(dest, source, 0xa8);
    dest->m_isSyncing = false;
}
}   // namespace ns_hkbBehaviorGraph_copySyncInfo_1_1

// @f4 0x1418a0ea0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbEventProperty {
// src: PC_PDB_2019 0x1418a0ea0

namespace hkTrait
{
    template <int N>
    struct TraitBool
    {
    };
}

struct RefCount
{
    signed short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    unsigned int &value()
    {
        return *reinterpret_cast<unsigned int *>(this);
    }
    unsigned int value() const
    {
        return *reinterpret_cast<const unsigned int *>(this);
    }
};

struct hkbEventPayload;

struct hkbEventPayloadVtbl
{
    void *m_unknown00;
    void *m_unknown08;
    void *m_unknown10;
    void (*m_deleteThis)(const hkbEventPayload *self);
};

struct hkbEventPayload
{
    hkbEventPayloadVtbl *m_vtbl;
    mutable RefCount m_referenceCount;

    __forceinline void removeReference() const
    {
        if (m_referenceCount.m_memSizeAndFlags != 0)
        {
            unsigned int oldValue = m_referenceCount.value();
            unsigned int newValue;
            do
            {
                oldValue = m_referenceCount.value();
                newValue = (oldValue - 1) ^ oldValue;
                newValue = (newValue & 0xFFFF) ^ oldValue;
            }
            while (_InterlockedCompareExchange((long *)&m_referenceCount.value(), (long)newValue, (long)oldValue) != (long)oldValue);

            if ((newValue & 0xFFFF) == 0)
                m_vtbl->m_deleteThis(this);
        }
    }
};

template <typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = 0;
    }

    T *m_ptr;
};

class hkbEventBase
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkArrayUtil
{
public:
    template <typename T>
    static void destruct(T *t, int n, hkTrait::TraitBool<0> trait);
};

template <typename T>
void hkArrayUtil::destruct(T *t, int n, hkTrait::TraitBool<0> trait)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hkbEventProperty>(hkbEventProperty *t, int n, hkTrait::TraitBool<0> trait);
}   // namespace ns_hkArrayUtil_destruct_hkbEventProperty

// @f4 0x1418a1220  Havok/common/base/container/pointermap/hklocalpointermap.h:21
namespace ns_hkLocalPointerMap_ctor_hkbStateMachine {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void* blockAlloc(int numBytes)
	{
		char* cur = static_cast<char*>(m_cur);
		char* next = cur + numBytes;
		if (numBytes <= m_slabSize && next <= m_end) {
			m_cur = next;
			return cur;
		}
		return allocateFromNewSlab(numBytes);
	}

	uint64_t unk00;   // 00
	uint64_t m_impl;   // 08
	int m_slabSize;   // 10
	int pad14;
	void* m_cur;      // 18
	char* m_end;      // 20

protected:
	void* allocateFromNewSlab(int nbytes);
};

struct hkMemoryRouter
{
	static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
	hkLifoAllocator& stack() { return m_stack; }
	hkLifoAllocator m_stack;
};

template <class T> T* hkAllocateStack(int n)
{
	hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
	const int bytes = (n * static_cast<int>(sizeof(T)) + 127) & ~127;
	return static_cast<T*>(stack.blockAlloc(bytes));
}


template <class K, class V, class Ops>
class hkMapBase
{
public:
	static int getSizeInBytesFor(int numElements);
	void init(void* mem, int sizeInBytes);
	void* m_elem;
	int m_numElems;
	int m_hashMod;
};

class hkbStateMachine { public: struct TransitionInfo; };

template <class K, class V, class Allocator>
class hkLocalPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
	hkLocalPointerMap(int numKeys);
	char* m_mem;     // 10
	int m_memSize;   // 18
};

// src: PC_PDB_2019 0x1418a1220
template <>
hkLocalPointerMap<hkbStateMachine::TransitionInfo*, int, hkContainerHeapAllocator>::hkLocalPointerMap(int numKeys)
{
	m_memSize = getSizeInBytesFor(numKeys);
	m_mem = hkAllocateStack<char>(m_memSize);
	init(m_mem, m_memSize);
}
}   // namespace ns_hkLocalPointerMap_ctor_hkbStateMachine

// @f4 0x1418a1560  Havok/behavior/behavior/event/hkbEvent.inl:151
namespace ns_hkbEventProperty_ctor_hkbEventBase {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


template <class T>
class hkRefPtr
{
public:
    hkRefPtr& operator=(T* e)
    {
        if (e != 0)
        {
            e->addReference();
        }
        if (m_pntr != 0)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};

class hkbEventBase
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    hkbEventProperty(const hkbEventBase& e);
};

// src: PC_PDB_2019 0x1418a1560
hkbEventProperty::hkbEventProperty(const hkbEventBase& e)
{
    int id = e.m_id;
    m_payload.m_pntr = 0;
    m_id = id;
    hkbEventPayload* payload = e.m_payload.m_pntr;
    if (payload != 0)
    {
        payload->addReference();
    }
    if (m_payload.m_pntr != 0)
    {
        m_payload.m_pntr->removeReference();
    }
    m_payload.m_pntr = payload;
}
}   // namespace ns_hkbEventProperty_ctor_hkbEventBase

// @f4 0x1418a1600  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbStateMachine_StateInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418a1600)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbStateMachine_StateInfo_hkContainerHeapAllocator_dtor

// @f4 0x1418a1660  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418a1660)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_dtor

// @f4 0x1418a16c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_ActiveTransitionInfo {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkbStateMachine
{
public:
	struct ActiveTransitionInfo
	{
		~ActiveTransitionInfo();

		uint64_t unk00;
		uint64_t unk08;
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
	};
};


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
	~hkArray();
};

// src: PC_PDB_2019 0x1418a16c0
template <>
hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::~hkArray()
{
	hkbStateMachine::ActiveTransitionInfo* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		data[i].~ActiveTransitionInfo();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkMemoryAllocator* alloc = &hkContainerHeapAllocator::get();
		alloc->bufFree(m_data, getCapacity() * static_cast<int>(sizeof(hkbStateMachine::ActiveTransitionInfo)));
	}
	m_data = 0;
	m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArray_dtor_ActiveTransitionInfo

// @f4 0x1418a1740  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_DelayedTransitionInfo {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418a1740)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_DelayedTransitionInfo

// @f4 0x1418a17a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_TransitionInfoReference {
// src: PC_PDB_2019 0x1418a17a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1418a17a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_TransitionInfoReference

// @f4 0x1418a1800  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418a1800)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[9];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_dtor

// @f4 0x1418a1860  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418a1860
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	char m_head[8];
	hkReferencedObject* m_ref;
	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1418a1860
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_dtor

// @f4 0x1418a19a0  Havok/common/base/container/pointermap/hklocalpointermap.h:28
namespace ns_hkLocalPointerMap_dtor_hkbStateMachine {
// src: PC_PDB_2019 0x1418a19a0
extern "C" void hkMapBase_clearAndDeallocate_uint64(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor_uint64(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
namespace hkbStateMachine { class TransitionInfo; }
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<hkbStateMachine::TransitionInfo*, int, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate_uint64(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(this);
}
}   // namespace ns_hkLocalPointerMap_dtor_hkbStateMachine

// @f4 0x1418a1a30  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_TransitionInfo(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1418a1a60  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_dtor {

class hkbStateMachine {
public:
    class EventPropertyArray : public hkReferencedObject {};
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    ~hkRefPtr();
};

// src: PC_PDB_2019 0x1418a1a60
template <>
hkRefPtr<hkbStateMachine::EventPropertyArray>::~hkRefPtr() {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_dtor

// @f4 0x1418a1ac0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbStateMachine_TransitionInfoArray_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbStateMachine_TransitionInfoArray_dtor

// @f4 0x1418a1b20  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbCustomIdSelector_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbCustomIdSelector_dtor

// @f4 0x1418a1b80  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbVariableBindingSet_dtor {
// src: PC_PDB_2019 0x1418a1b80

// The base every referenced Havok object shares: its virtual table reaches the
// reference helpers, and the dword at +8 packs the 16-bit count above the
// memory size and flags word.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();          // +0x00
    virtual const void* getClassType() const; // +0x08
    virtual int getReferenceCount() const;  // +0x10
    virtual void deleteThis();              // +0x18

    union
    {
        uint32_t m_referenceCountWord;      // +0x08
        struct
        {
            uint16_t m_referenceCount;      // low half: the count
            uint16_t m_memSizeAndFlags;     // high half: zero for objects that are not counted
        };
    };
};

class hkbVariableBindingSet : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr();

private:
    T* m_pntr;
};

template <typename T>
hkRefPtr<T>::~hkRefPtr()
{
    T* owned = m_pntr;
    if (owned != nullptr && owned->m_memSizeAndFlags != 0)
    {
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = owned->m_referenceCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange((long*)&owned->m_referenceCountWord,
                                           (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            owned->deleteThis();
    }
    m_pntr = nullptr;
}

template class hkRefPtr<hkbVariableBindingSet>;
}   // namespace ns_hkRefPtr_hkbVariableBindingSet_dtor

// @f4 0x1418a1be0
namespace ns_hkbStateMachine_EventPropertyArray_dtor {
class hkbEventPayload : public hkReferencedObject {};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  void setPayload(hkbEventPayload *p) {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  ~hkbEventProperty() throw() { setPayload(0); }
};

class hkbStateMachine {
public:
  class EventPropertyArray : public hkReferencedObject {
  public:
    hkArray<hkbEventProperty> m_events;
  };
};

// src: PC_PDB_2019 0x1418a1be0
void hkbStateMachine_EventPropertyArray_dtor(hkbStateMachine::EventPropertyArray *self) {
  self->m_events.hkArray<hkbEventProperty>::~hkArray();
  self->hkReferencedObject::~hkReferencedObject();
}
}   // namespace ns_hkbStateMachine_EventPropertyArray_dtor

// @f4 0x1418a1cc0  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void* hkPointerMap_int_int_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_operator_new

// @f4 0x1418a1cf0  Havok/behavior/behavior/statemachine/hkbStateMachine.h:471
namespace ns_hkbStateMachine_EventPropertyArray_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbStateMachine_EventPropertyArray_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbStateMachine_EventPropertyArray_operator_new

// @f4 0x1418a1d20  Havok/behavior/behavior/statemachine/hkbStateMachine.h:491
namespace ns_hkbStateMachine_StateInfo_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbStateMachine_StateInfo_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbStateMachine_StateInfo_operator_new

// @f4 0x1418a1d50  Havok/behavior/behavior/statemachine/hkbStateMachine.h:49
namespace ns_hkbStateMachine_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbStateMachine_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbStateMachine_operator_new

// @f4 0x1418a1d80  Havok/behavior/behavior/statemachine/hkbStateMachine.h:471
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStateMachine_EventPropertyArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418a1dd0  Havok/behavior/behavior/statemachine/hkbStateMachine.h:491
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStateMachine_StateInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418a1e20  Havok/behavior/behavior/statemachine/hkbStateMachine.h:440
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStateMachine_TransitionInfoArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418a1e70  Havok/behavior/behavior/node/hkbBindable.h:35
namespace ns_hkbBindable_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkbBindable : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418a1e70 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkbBindable::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkbBindable_operator_delete

// @f4 0x1418a1ec0  Havok/behavior/behavior/event/hkbEvent.h:127
namespace ns_hkbEventProperty_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbEventProperty_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkbEventProperty_operator_delete

// @f4 0x1418a1f00  Havok/behavior/behavior/statemachine/hkbStateMachine.h:49
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStateMachine_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418a1f50  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1418a1f50
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_operator_assign

// @f4 0x1418a2000  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a2000)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbStateMachine_EventPropertyArray_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbStateMachine_EventPropertyArray_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_operator_assign

// @f4 0x1418a20a0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbStateMachine_TransitionInfoArray_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a20a0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbStateMachine_TransitionInfoArray_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbStateMachine_TransitionInfoArray_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbStateMachine_TransitionInfoArray_operator_assign

// @f4 0x1418a2140  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbCustomIdSelector_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a2140)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbCustomIdSelector_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbCustomIdSelector_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbCustomIdSelector_operator_assign

// @f4 0x1418a22c0
namespace ns_hkbStateMachine_EventPropertyArray_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


extern void hkbStateMachine_EventPropertyArray_dtor(hkReferencedObject* self);

void* hkbStateMachine_EventPropertyArray_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbStateMachine_EventPropertyArray_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkbStateMachine_EventPropertyArray_scalar_deleting_dtor

// @f4 0x1418a2320
namespace ns_hkbStateMachine_StateInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachine_StateInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbStateMachine_StateInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateMachine_StateInfo_scalar_deleting_dtor

// @f4 0x1418a2380
namespace ns_hkbStateMachine_TransitionInfoArray_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachine_TransitionInfoArray_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbStateMachine_TransitionInfoArray_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateMachine_TransitionInfoArray_scalar_deleting_dtor

// @f4 0x1418a23e0
namespace ns_hkbBindable_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBindable_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbBindable_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBindable_scalar_deleting_dtor

// @f4 0x1418a2440
namespace ns_hkbEventProperty_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)


// src: Havok (hkbEventBase / hkbEventProperty)
class hkbEventBase
{
public:
    int m_id;                              // 00
    hkRefPtr<hkbEventPayload> m_payload;   // 08
};

// src: PC_PDB_2019 (hkbEventProperty)
class hkbEventProperty : public hkbEventBase
{
public:
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    hkbEventProperty* ScalarDeletingDestructor(unsigned int flags);
};

// src: PC_PDB_2019 0x1418a2440 (scalar deleting destructor)
hkbEventProperty* hkbEventProperty::ScalarDeletingDestructor(unsigned int flags)
{
    this->hkbEventProperty::~hkbEventProperty();
    if (flags & 1)
        operator delete(this, sizeof(hkbEventProperty));
    return this;
}
}   // namespace ns_hkbEventProperty_scalar_deleting_dtor

// @f4 0x1418a24d0
namespace ns_hkbStateMachine_scalar_deleting_dtor {
// Destructor and deletion of one state machine: it is released and its
// block returned to the thread's scrap memory.

// Windows thread-local storage, and the slot the engine's thread state lives in.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

// Memory router the engine allocates and frees through.
class hkMemoryRouter
{
public:
    virtual ~hkMemoryRouter();
    virtual void* Allocate(int numBytes);
    virtual void Deallocate(void* p, int numBytes);
};

// Header every reference-counted Havok object carries.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    short m_referenceCount;            // 0x08
    unsigned short m_memSizeAndFlags;  // 0x0a
};

class hkbStateMachine : public hkReferencedObject
{
public:
    virtual ~hkbStateMachine();

    // Block size the allocator reserves for one state machine.
    static const unsigned int kBlockSize = 328;
};

// src: PC_PDB_2019 0x1418a24d0
void* hkbStateMachine_scalar_deleting_dtor(hkbStateMachine* pThis, unsigned int flags)
{
    pThis->hkbStateMachine::~hkbStateMachine();

    if (flags & 1)
    {
        unsigned int size = hkbStateMachine::kBlockSize;
        if (pThis->m_memSizeAndFlags != 0xffff)
            size = pThis->m_memSizeAndFlags;

        void* pThreadState = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter* pRouter = *(hkMemoryRouter**)((char*)pThreadState + 0x58);
        pRouter->Deallocate(pThis, size);
    }
    return pThis;
}
}   // namespace ns_hkbStateMachine_scalar_deleting_dtor

// @f4 0x1418a2580  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbStateMachine_StateInfo_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkbStateMachine_StateInfo_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkbStateMachine_StateInfo_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_StateInfo_clearAndDeallocate

// @f4 0x1418a25e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbBindable_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkbBindable_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkbBindable_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbBindable_clearAndDeallocate

// @f4 0x1418a2640  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

struct ActiveTransitionInfo { char data[0x28]; };

void hkbStateMachine_ActiveTransitionInfo_dtor(ActiveTransitionInfo* e);

struct hkArray {
    ActiveTransitionInfo* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clearAndDeallocate(hkMemoryAllocator* allocator);
};

void hkArray::hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clearAndDeallocate(hkMemoryAllocator* alloc) {
    ActiveTransitionInfo* base = data;
    for (int i = size - 1; i >= 0; --i)
        hkbStateMachine_ActiveTransitionInfo_dtor(&base[i]);
    size = 0;
    if (capacityAndFlags >= 0)
        alloc->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(ActiveTransitionInfo));
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clearAndDeallocate

// @f4 0x1418a26d0  Havok/common/base/container/array/hkarray.inl:169

// A 24-byte array element; its fields are not used here.
struct hkArrayElement {
    void* first;
    void* second;
    void* third;
};


// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}

// @f4 0x1418a2720  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbStateMachine_TransitionInfoReference_clearAndDeallocate {

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct TransitionInfoReference {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbStateMachine::TransitionInfoReference>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbStateMachine::TransitionInfoReference)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_TransitionInfoReference_clearAndDeallocate

// @f4 0x1418a2770  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbStateMachine_TransitionInfo_clearAndDeallocate {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct TransitionInfo {
        uint8_t data[0x48];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbStateMachine::TransitionInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbStateMachine::TransitionInfo)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_TransitionInfo_clearAndDeallocate

// @f4 0x1418a27c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbEventProperty_clearAndDeallocate {


// class key unknown (no RTTI)
class hkbEventProperty {
public:
    uint8_t pad00[0x8];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbEventProperty>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkbEventProperty* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbEventProperty();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbEventProperty)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbEventProperty_clearAndDeallocate

// @f4 0x1418a28a0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_expandOne {
struct TransitionInfoReference
{
    int16_t x;
    int16_t y;
    int16_t z;

    TransitionInfoReference() : x(-2), y(-1), z(-1) {}
};

struct ProspectiveTransitionInfo
{
    TransitionInfoReference minimum;
    TransitionInfoReference maximum;
    uint32_t key;
};

struct BoundsArray
{
    ProspectiveTransitionInfo* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct HavokAllocator;
void hkArrayUtil_reserveMore(HavokAllocator* allocator, BoundsArray* array, int32_t elementSize);

ProspectiveTransitionInfo* hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_expandOne(BoundsArray* array, HavokAllocator* alloc)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(ProspectiveTransitionInfo));

    new (array->entries + array->size) ProspectiveTransitionInfo;
    return array->entries + array->size++;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_expandOne

// @f4 0x1418a2910  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbStateMachine_TransitionInfoReference_expandOne {
// src: Havok (hkArrayBase<T>::_expandOne(alloc): grows the array when full (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore),
// default-constructs the new last element and returns it.

class hkMemoryAllocator;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element
{
    Element() : kind(-2), first(-1), second(-1) {}

    int16_t kind;     // 00
    int16_t first;    // 02
    int16_t second;   // 04
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class LocalHkArrayBase<Element>;
}   // namespace ns_hkArrayBase_hkbStateMachine_TransitionInfoReference_expandOne

// @f4 0x1418a2980  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbStateMachine_StateInfo_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkbStateMachine_StateInfo_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkbStateMachine_StateInfo_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_StateInfo_pushBack

// @f4 0x1418a29d0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_pushBack {

// State machine types the queue is instantiated for.
struct hkbStateMachine // src: PDB 1.10.155
{
	// Identifies a transition by state index, transition index and state machine id.
	struct TransitionInfoReference
	{
		__int16 m_fromStateIndex;
		__int16 m_transitionIndex;
		__int16 m_stateMachineId;
	};

	// A transition the state machine is about to take, queued until it fires.
	struct ProspectiveTransitionInfo
	{
		TransitionInfoReference m_transitionInfoReference;
		TransitionInfoReference m_transitionInfoReferenceForTE;
		int m_toStateId;
	};
};

// Growable array of Havok objects: data pointer, live count, capacity with flag bits on top.
template <typename T>
struct hkArrayBase // src: PDB 1.10.155
{
	T* m_data;             // +0x00
	int m_size;            // +0x08
	int m_capacityAndFlags; // +0x0C, top two bits carry flags

	void _pushBack(hkMemoryAllocator* alloc, const T* t);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator* alloc, const void** arrayData, int numBytesPerElem);

// Appends a prospective transition to the array, growing it when it is full.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator* alloc, const T* t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil_reserveMore(alloc, (const void**)&m_data, sizeof(T));

	T* dst = &m_data[m_size];
	if (dst != nullptr)
		*dst = *t;
	++m_size;
}

template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::_pushBack(
	hkMemoryAllocator* alloc, const hkbStateMachine::ProspectiveTransitionInfo* t);
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_pushBack

// @f4 0x1418a2a40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbStateMachine_TransitionInfo_pushBack {
// Reference: saved FNV hkaabbtreequeryutils.cpp pushBack. Target record has nine qword fields, exact stride72; concrete entry type unknown.
struct TransitionInfo {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
TransitionInfo(const TransitionInfo& other):field0(other.field0),field8(other.field8),field10(other.field10),field18(other.field18),field20(other.field20),field28(other.field28),field30(other.field30),field38(other.field38),field40(other.field40){}};
struct Heap;struct Array;extern void hkArrayUtil_reserveMore(Heap*,Array*,int);
struct Array {TransitionInfo* data;int count,capacity;void hkArrayBase_hkbStateMachine_TransitionInfo_pushBack(Heap&,const TransitionInfo&);};
void Array::hkArrayBase_hkbStateMachine_TransitionInfo_pushBack(Heap& alloc,const TransitionInfo& t){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&alloc,this,sizeof(TransitionInfo));::new(data+count)TransitionInfo(t);++count;}
}   // namespace ns_hkArrayBase_hkbStateMachine_TransitionInfo_pushBack

// @f4 0x1418a2ae0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbEventProperty_pushBack {
struct Object;
struct hkbEventProperty;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

class hkbEventPayload;
struct hkbEventProperty
{
    int m_id;
    uint8_t pad4[0x4];
    hkbEventPayload* m_payload;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

extern "C" void hkArrayUtil_reserveMore(void*, Object*, int);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkArrayBase_hkbEventProperty_pushBack(Object* apArg1, void* alloc, hkbEventProperty* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x10);
    }
    Object3* value7 = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 << 4));
    if (value7 != 0)
    {
        int value3 = t->m_id;
        (&value7->m8)[0] = 0;
        (&value7->m0)[0] = value3;
        void* value5 = t->m_payload;
        if (t->m_payload != 0)
        {
            void* value4 = t->m_payload;
            HkAddReference(t->m_payload);
            value5 = value4;
        }
        if (value7->m8 != 0)
        {
            HkRemoveReference(value7->m8);
        }
        value7->m8 = value5;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkbEventProperty_pushBack

// @f4 0x1418a2bb0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbStateListener_reserve {
// src: modding community (Havok hkResult)
struct LocalHkResult
{
    LocalHkResult(int32_t value) : result(value) {}

    int32_t result; // 0 for success
};

struct Allocator;

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
struct Array
{
    LocalHkResult hkArrayBase_hkbStateListener_reserve(Allocator* allocator, int32_t count);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Reallocates the array's storage to the capacity, keeping its items.
LocalHkResult hkArrayUtil_reserve(Allocator* allocator, Array* array, int32_t capacity, int32_t itemSize);

// Makes room for count 8-byte items, at least doubling the capacity when it grows.
LocalHkResult Array::hkArrayBase_hkbStateListener_reserve(Allocator* alloc, int32_t n)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n)
    {
        int32_t doubled = capacity * 2;
        return hkArrayUtil_reserve(alloc, this, n < doubled ? doubled : n, 8);
    }
    return LocalHkResult(0);
}
}   // namespace ns_hkArrayBase_hkbStateListener_reserve

// @f4 0x1418a2c00  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_reserve {
extern "C" void hkArrayUtil_reserve(void* self, void* a, void* b, uint32_t count, uint32_t itemSize);

struct Cls {
    uint8_t unk00[0xc];
    uint32_t flags;
};

extern "C" Cls* hkArrayBase_hkbStateMachine_ActiveTransitionInfo_reserve(Cls* self, uint32_t* out, void* alloc, uint32_t n)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (static_cast<int32_t>(cap) < static_cast<int32_t>(n)) {
        uint32_t doubled = cap + cap;
        if (static_cast<int32_t>(n) < static_cast<int32_t>(doubled)) {
            n = doubled;
        }
        hkArrayUtil_reserve(out, alloc, self, n, 0x28);
        return reinterpret_cast<Cls*>(out);
    }
    *out = 0;
    return reinterpret_cast<Cls*>(out);
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_reserve

// @f4 0x1418a2c50  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbStateMachine_DelayedTransitionInfo_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_reserve

// @f4 0x1418a2ca0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_reserve

// @f4 0x1418a2cf0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_unsigned_char_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_unsigned_char_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        hkArrayUtil_reserve(res, alloc, self, n, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_unsigned_char_reserveExactly

// @f4 0x1418a2d40  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkbStateMachine_StateInfo_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkbStateMachine_StateInfo_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        hkArrayUtil_reserve(res, alloc, self, n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_StateInfo_reserveExactly

// @f4 0x1418a2d90  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbStateListener_setSize {


struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* alloc, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_hkbStateListener_setSize

// @f4 0x1418a2df0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple {short a,b,c;Triple():a(-2),b(-1),c(-1){} };
struct ActiveTransitionInfo {void* unknown;void* pointer;Triple first,second;char rest[12];ActiveTransitionInfo():pointer(0){}~ActiveTransitionInfo();};
struct Array_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize;void hkArrayUtil_reserve(int*,Allocator*,Array_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize*,int,int);
struct Array_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize {ActiveTransitionInfo* data;int count,capacity;void hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize(Allocator*,int);};
void Array_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize::hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize(Allocator* alloc,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,alloc,this,next,40);}int removed=count-n;ActiveTransitionInfo* end=data+n;while(--removed>=0)end[removed].~ActiveTransitionInfo();int added=n-count;ActiveTransitionInfo* first=data+count;for(int i=0;i<added;++i)new(first+i)ActiveTransitionInfo;count=n;}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_setSize

// @f4 0x1418a2ee0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_setSize {
struct GrowResult {
    GrowResult() : failed(0) {}
    int failed;
};

struct HeapAllocator;

struct Triple6 {
    Triple6() : a(-2), b(-1), c(-1) {}
    short a;
    short b;
    short c;
};

struct DelayedTransitionInfo {
    Triple6 m_delayedTransition;
    Triple6 m_delayedTransition_m_transitionInfoReferenceForTE;
    int m_delayedTransition_m_toStateId;
    int m_timeDelayed;
    int unk14;
};

struct EntryArray18;

GrowResult hkArrayUtil_reserve(HeapAllocator* heap, EntryArray18* array, int capacity, int itemSize);

// Array of 0x18-byte entries: data, size, capacity (top two bits are flags).
struct EntryArray18 {
    void hkArrayBase_hkbStateMachine_DelayedTransitionInfo_setSize(HeapAllocator* heap, int newSize);

    DelayedTransitionInfo* data;
    int size;
    int capacity;
};

// Grows the array to newSize, default-constructing the new entries.
void EntryArray18::hkArrayBase_hkbStateMachine_DelayedTransitionInfo_setSize(HeapAllocator* alloc, int newSize)
{
    if ((capacity & 0x3fffffff) < newSize) {
        int grow = (capacity & 0x3fffffff) * 2;
        hkArrayUtil_reserve(alloc, this, newSize < grow ? grow : newSize, sizeof(DelayedTransitionInfo));
    }
    int n = newSize - size;
    DelayedTransitionInfo* p = data + size;
    for (int i = 0; i < n; ++i) {
        new (&p[i]) DelayedTransitionInfo;
    }
    size = newSize;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_setSize

// @f4 0x1418a2f80  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_setSize {
struct Allocator;
struct Triple{short a,b,c;Triple(){a=-2;b=-1;c=-1;}};struct ProspectiveTransitionInfo{Triple first,second;unsigned field0c;ProspectiveTransitionInfo(){}};
struct Array;void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{ProspectiveTransitionInfo* data;int count,capacity;void hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_setSize(Allocator&,int);};
void Array::hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_setSize(Allocator& alloc,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&alloc,this,next,16);}int added=n-count;ProspectiveTransitionInfo* first=data+count;for(int i=0;i<added;++i)new(first+i)ProspectiveTransitionInfo;count=n;}
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_setSize

// @f4 0x1418a3090  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbEventProperty_clear {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// class key unknown (no RTTI)
class hkbEventProperty {
public:
    uint8_t pad00[0x8];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbEventProperty>::clear()
{
    hkbEventProperty* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbEventProperty();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkbEventProperty_clear

// @f4 0x1418a3180  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_StateInfo {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_StateInfo();
};

void BufferStub::hkArray_clearAndDeallocate_StateInfo()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_StateInfo

// @f4 0x1418a31e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbBindable_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkbBindable_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418a3240  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ActiveTransitionInfo {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct ActiveTransitionInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ListArray {
    ActiveTransitionInfo* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkbStateMachine_ActiveTransitionInfo_dtor(ActiveTransitionInfo* item);

void hkArray_clearAndDeallocate_ActiveTransitionInfo(ListArray* array)
{
    ActiveTransitionInfo* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkbStateMachine_ActiveTransitionInfo_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, (capacity & 0x3fffffff) * 40);
    }
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_ActiveTransitionInfo

// @f4 0x1418a32c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DelayedTransitionInfo {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_DelayedTransitionInfo(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_DelayedTransitionInfo

// @f4 0x1418a3320  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TransitionInfoReference {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_TransitionInfoReference(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_TransitionInfoReference

// @f4 0x1418a3380  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TransitionInfo {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x48);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_clearAndDeallocate_TransitionInfo

// @f4 0x1418a33e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_clearAndDeallocate {
typedef volatile long hkAtomicCount;


class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkbEventProperty {
    uint64_t name;
    hkRefPtr<hkReferencedObject> ref;
};

template<class T> __forceinline void destructElements(T* elements, int32_t count) {
    for (int64_t i = count - 1; i >= 0; --i) {
        elements[i].~T();
    }
}

struct NamedRefArray {
    void hkArray_hkbEventProperty_hkContainerHeapAllocator_clearAndDeallocate();

    hkbEventProperty* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// src: Havok hkArray<T>::clearAndDeallocate
void NamedRefArray::hkArray_hkbEventProperty_hkContainerHeapAllocator_clearAndDeallocate() {
    destructElements(data, size);
    size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkbEventProperty)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418a34e0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkbStateListener_copyFromArray {
struct hkMemoryAllocator;struct Vtable {void* slots[3];void* (*Allocate)(hkMemoryAllocator*,int&);void (*Free)(hkMemoryAllocator*,void*,int);};struct hkMemoryAllocator{Vtable* vtable;void* Allocate(int& n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};
struct Array{unsigned long long* data;int count,capacity;Array& hkArrayBase_hkbStateListener_copyFromArray(hkMemoryAllocator&,const Array&);};
Array& Array::hkArrayBase_hkbStateListener_copyFromArray(hkMemoryAllocator& alloc,const Array& a){
 int cap=capacity&0x3fffffff;
 if(cap<a.count){if(capacity>=0)alloc.Free(data,cap*8);int bytes=a.count*8;data=(unsigned long long*)alloc.Allocate(bytes);capacity=bytes/8;}
 int n=a.count;count=n;
 unsigned long long* destination=data;const unsigned long long* source=a.data;
 for(int i=0;i<n;++i)destination[i]=source[i];
 return *this;
}
}   // namespace ns_hkArrayBase_hkbStateListener_copyFromArray

// @f4 0x1418a35a0  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:537
namespace ns_hkbStateMachine_createTransitionEffect {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbNodeInternalStateInfo;
class hkbStateMachine;
class hkbTransitionEffect;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;

class hkbCharacter : public hkReferencedObject
{
public:
    char m_characterData[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getBehavior() const
    {
        hkbBehaviorGraph* behavior = m_behavior;
        if (!behavior) {
            behavior = m_character->m_behaviorGraph;
        }
        return behavior;
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool copyAll);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void updateInternal(const hkbContext& context, float timestep);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*>& nodeStates);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& graph) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void setInternalState(const hkReferencedObject& state);
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;
    virtual void getChildrenInternal(int flags, ChildrenInfo& children);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    char m_nodeData[0x28];
    unsigned short m_id;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** inputs, hkbGeneratorOutput& output,
                          float timeOffset) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& context);
    virtual void setLocalTime(const hkbContext& context, float time);
    virtual void startEcho(const hkbContext& context, float duration);
    virtual void preUpdate(const hkbContext& context, float timestep);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual bool isDone();
    virtual float getTimeRemaining() const;
    virtual float getDuration() const;
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& parent);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& graph);
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TransitionInfoReference
    {
        short m_fromStateIndex;
        short m_transitionIndex;
        short m_stateMachineId;
    };

    class TransitionInfo
    {
    public:
        char m_intervals[0x20];
        hkbTransitionEffect* m_transition;
        char m_transitionData[0x20];
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    class StateInfo : public hkReferencedObject
    {
    public:
        char m_stateData[0x40];
        hkRefPtr<TransitionInfoArray> m_transitions;
    };

    TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& graph, const TransitionInfoReference& reference) const;
    hkbTransitionEffect* createTransitionEffect(const hkbContext& context, const TransitionInfoReference& reference) const;

    char m_stateMachineData[0x88];
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct StateMachineInfo
    {
        const hkbStateMachine* m_stateMachine;
        const hkbBehaviorGraph* m_behavior;
        char m_stateMachineData[0x20];
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        char m_globalTransitionState[0x10];
        hkPointerMap<const hkbNode*, int> m_nodeToStateMachineIndex;
        char m_stateMachineIdState[0x10];
        hkPointerMap<hkUlong, hkbStateMachine*> m_idToStateMachine;
    };

    hkbNode* getNodeTemplate(const hkbNode* node) const;
    unsigned short getUniqueIdForTransitionEffect();

    char m_graphData[0xa0];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
};

__forceinline hkbStateMachine::TransitionInfo* hkbStateMachine::getTransitionInfo(
    const hkbBehaviorGraph& graph, const TransitionInfoReference& reference) const
{
    if (reference.m_fromStateIndex == -1) {
        const hkbStateMachine* machine = reference.m_stateMachineId == -1 ? this :
            graph.m_globalTransitionData->m_idToStateMachine.getWithDefault(
                static_cast<unsigned short>(reference.m_stateMachineId), 0);
        return &machine->m_wildcardTransitions->m_transitions.begin()[reference.m_transitionIndex];
    }
    return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions.begin()[reference.m_transitionIndex];
}

// src: PC_PDB_2019 0x1418a35a0
hkbTransitionEffect* hkbStateMachine::createTransitionEffect(const hkbContext& context,
                                                             const TransitionInfoReference& transitionInfoReference) const
{
    hkbBehaviorGraph& graph = *context.getBehavior();
    hkbTransitionEffect* effect = static_cast<hkbTransitionEffect*>(getTransitionInfo(graph, transitionInfoReference)->m_transition->cloneNode(graph));
    effect->setParentStateMachine(context, *this);
    if (transitionInfoReference.m_stateMachineId != -1 && effect->m_variableBindingSet) {
        const hkbNode* parentTemplate = graph.getNodeTemplate(this);
        int parentIndex = graph.m_globalTransitionData->m_nodeToStateMachineIndex.getWithDefault(parentTemplate, -1);
        const hkbBehaviorGraph* parentGraph = graph.m_globalTransitionData->m_stateMachineInfos[parentIndex].m_behavior;
        const hkbStateMachine* source = graph.m_globalTransitionData->m_idToStateMachine.getWithDefault(
            static_cast<unsigned short>(transitionInfoReference.m_stateMachineId), 0);
        int transitionIndex = graph.m_globalTransitionData->m_nodeToStateMachineIndex.getWithDefault(source, -1);
        const hkbBehaviorGraph* sourceGraph = graph.m_globalTransitionData->m_stateMachineInfos[transitionIndex].m_behavior;
        if (sourceGraph != parentGraph) {
            effect->computePatchedBindings(context, *sourceGraph);
        }
    }
    effect->addReference();
    effect->m_id = graph.getUniqueIdForTransitionEffect();
    return effect;
}
}   // namespace ns_hkbStateMachine_createTransitionEffect

// @f4 0x1418a3770  Havok/behavior/behavior/event/hkbEventQueue.inl:51
extern "C" void hkQueue_hkbEvent_enqueue(void* self, void* value);

struct hkbEventQueue_enqueueWithInternalId_hkbEventProperty_Value {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
};

struct hkbEventQueue_enqueueWithInternalId_hkbEventProperty_VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t (*func20)(void* self, uint32_t value);
};

struct hkbEventQueue_enqueueWithInternalId_hkbEventProperty_Obj {
    hkbEventQueue_enqueueWithInternalId_hkbEventProperty_VTable* vtable;
};

extern "C" void hkbEventQueue_enqueueWithInternalId_hkbEventProperty(void* self, hkbEventQueue_enqueueWithInternalId_hkbEventProperty_Value* value, void* sender, hkbEventQueue_enqueueWithInternalId_hkbEventProperty_Obj* obj)
{
    uint32_t v0 = value->unk00;
    uint64_t v8 = value->unk08;
    uint8_t local[0x18];
    *reinterpret_cast<void**>(local + 0x10) = sender;
    *reinterpret_cast<uint32_t*>(local + 0x00) = v0;
    *reinterpret_cast<uint64_t*>(local + 0x08) = v8;
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(local + 0x00) = obj->vtable->func20(obj, v0);
    }
    hkQueue_hkbEvent_enqueue(self, local);
}

// @f4 0x1418a37c0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_ProspectiveTransitionInfo {
struct ProspectiveTransitionInfo
{
    ProspectiveTransitionInfo() throw() : a(-2), b(-1), c(-1), d(-2), e(-1), f(-1) {}
    int16_t a, b, c, d, e, f;
    char pad0c[4];
};

struct Array
{
    ProspectiveTransitionInfo* data;        // 0x00
    int size;                       // 0x08
    uint32_t capacityAndFlags;      // 0x0c

    ProspectiveTransitionInfo* hkArray_expandOne_ProspectiveTransitionInfo();
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(const void* allocator, Array* array, uint32_t itemSize);

ProspectiveTransitionInfo* Array::hkArray_expandOne_ProspectiveTransitionInfo()
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(ProspectiveTransitionInfo));
    new (&data[size]) ProspectiveTransitionInfo();
    return &data[size++];
}
}   // namespace ns_hkArray_expandOne_ProspectiveTransitionInfo

// @f4 0x1418a3830  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_TransitionInfoReference {
// hkArray<6-byte element>::expandOne: grows the array when full, default-constructs a new element at the end
// (-2, -1, -1) and returns it.

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct TransitionInfoReference
{
	TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

	int16_t m_fromStateIndex;  // 00
	int16_t m_transitionIndex;  // 02
	int16_t m_stateMachineId;  // 04
};

struct hkArray6
{
	TransitionInfoReference* hkArray_expandOne_TransitionInfoReference();

	TransitionInfoReference* data;            // 00
	int32_t size;              // 08
	int32_t capacityAndFlags;  // 0C
};

void hkArrayUtil_reserveMore(hkContainerHeapAllocator* a_allocator, hkArray6* a_array, int32_t a_elementSize);

TransitionInfoReference* hkArray6::hkArray_expandOne_TransitionInfoReference()
{
	if (size == (capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(TransitionInfoReference));
	new (&data[size]) TransitionInfoReference();
	return &data[size++];
}
}   // namespace ns_hkArray_expandOne_TransitionInfoReference

// @f4 0x1418a38a0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:327
uint64_t hkMapBase_getWithDefault_uint64(uint64_t, uint64_t, uint64_t);

uint64_t hkbBehaviorGraph_getBehaviorTemplateFromStateMachineTemplate(int64_t self,uint64_t stateMachineTemplate)

{
  int uint;

  uint = (int)(hkMapBase_getWithDefault_uint64((uint64_t)(*(int64_t *)&((fields::hkbBehaviorGraph *)self)->m_globalTransitionData_m_pntr + 0x30),(uint64_t)(stateMachineTemplate),(uint64_t)(0xffffffffffffffff)));
  return *(uint64_t *)
          (*(int64_t *)(*(int64_t *)&((fields::hkbBehaviorGraph *)self)->m_globalTransitionData_m_pntr + 0x10) + 8 + (int64_t)uint * 0x30);
}

// @f4 0x1418a3c10  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbStateMachine_StateInfo_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbStateMachine_StateInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1418a3c70  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkbStateMachine {
// hkArray_pushBack_hkbStateMachine: appends a 16-byte record to a growable array, growing it through the array
// allocator when it is full.

struct ArrayAllocator
{
    unsigned char pad00[0x8];
};

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ProspectiveTransitionInfo
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int m_toStateId;
};

struct RecordArray
{
    void hkArray_pushBack_hkbStateMachine(const ProspectiveTransitionInfo& a_value);

    ProspectiveTransitionInfo* data;
    int size;
    unsigned int capacity;
};

void hkArrayUtil_reserveMore(ArrayAllocator* a_allocator, RecordArray* a_array, unsigned int a_elementSize);

void RecordArray::hkArray_pushBack_hkbStateMachine(const ProspectiveTransitionInfo& e)
{
    if (size == static_cast<int>(capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x10);
    }
    new (data + size) ProspectiveTransitionInfo(e);
    ++size;
}
}   // namespace ns_hkArray_pushBack_hkbStateMachine

// @f4 0x1418a3ce0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_pushBack {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;struct TransitionInfo{void* field0;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;TransitionInfo(const TransitionInfo& e){field0=e.field0;field08=e.field08;field10=e.field10;field18=e.field18;field20=e.field20;field28=e.field28;field30=e.field30;field38=e.field38;field40=e.field40;}};struct Array;void hkArrayUtil_reserveMore(Allocator*,Array*,int);struct Array{TransitionInfo* data;int count,capacity;void hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_pushBack(const TransitionInfo&);};void Array::hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_pushBack(const TransitionInfo& e){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc,this,72);new(data+count)TransitionInfo(e);++count;}
}   // namespace ns_hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1418a3d80  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_pushBack {
extern char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void*, void*, int);

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

struct hkRefPtr
{
    hkReferencedObject* m_pntr;
};

struct hkbEventBase
{
    int m_id;
    hkRefPtr m_payload;
};

struct hkbEventProperty : hkbEventBase
{
};

struct hkArrayBase
{
    hkbEventProperty* m_data;
    int m_size;
    int m_capacityAndFlags;
};

static inline void HkAddReference(hkReferencedObject* p)
{
    if (((p->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&p->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(hkReferencedObject* p)
{
    if (((p->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&p->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            p->deleteThisReferencedObject();
        }
    }
}

// src: PC_PDB_2019 0x1418a3d80
void hkArray_hkbEventProperty_hkContainerHeapAllocator_pushBack(hkArrayBase* arr, const hkbEventProperty& e)
{
    int capacity = arr->m_capacityAndFlags & 0x3fffffff;
    if (arr->m_size == capacity)
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, 16);
    }
    hkbEventProperty* dst = arr->m_data + (int64_t)arr->m_size;
    if (dst != 0)
    {
        int id = e.m_id;
        dst->m_payload.m_pntr = 0;
        dst->m_id = id;
        hkReferencedObject* payload = e.m_payload.m_pntr;
        if (payload != 0)
        {
            HkAddReference(payload);
        }
        if (dst->m_payload.m_pntr != 0)
        {
            HkRemoveReference(dst->m_payload.m_pntr);
        }
        dst->m_payload.m_pntr = payload;
    }
    arr->m_size++;
}
}   // namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_pushBack

// @f4 0x1418a3f90  Havok/common/base/container/array/hkarray.inl:215
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_removeAtAndCopy {
// src: PC_PDB_2019 0x1418a3f90

#define HK_FORCE_INLINE __forceinline

typedef unsigned long long hkUint64;

namespace hkMemUtil {
    // Copies nbytes forward in 8-byte units (source and destination may overlap when dst < src).
    HK_FORCE_INLINE void memCpy8(void* dst, const void* src, int nbytes) {
        hkUint64* d = static_cast<hkUint64*>(dst);
        const hkUint64* s = static_cast<const hkUint64*>(src);
        for (int i = 0, j = 0; i < nbytes; i += sizeof(hkUint64), ++j) {
            d[j] = s[j];
        }
    }
}

class hkbStateMachine {
public:
    struct ActiveTransitionInfo {
        ~ActiveTransitionInfo();

        void* m_transitionEffect;
        void* m_transitionEffectInternalStateInfo;
        void* m_transitionInfoReference;
        void* m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
    };
};

template <class T>
class hkArrayBase {
public:
    void removeAtAndCopy(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys the element at index and shifts the following elements down one place, keeping their order.
template <>
void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::removeAtAndCopy(int index) {
    (m_data + index)->~ActiveTransitionInfo();
    m_size--;
    hkMemUtil::memCpy8(m_data + index, m_data + index + 1, (m_size - index) * sizeof(hkbStateMachine::ActiveTransitionInfo));
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_removeAtAndCopy
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418a4080  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_reserveExactly {
// Havok success/failure code (hkResult); returned in memory because it has constructors.
struct HavokResult
{
    HavokResult() {}
    HavokResult(int value) : result(value) {}

    int result;  // 0 = success
};

struct HavokAllocator;

// Havok dynamic array of bytes (hkArray layout): data, size, capacity with flags in the top two bits.
struct HavokByteArray
{
    uint8_t* data;
    int size;
    int capacityAndFlags;

    HavokResult hkArray_unsigned_char_hkContainerHeapAllocator_reserveExactly(int count);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

HavokResult hkArrayUtil_reserve(HavokAllocator* allocator, void* array, int count, int elementSize);

// Makes room for count bytes, growing the storage only when the capacity is too small.
HavokResult HavokByteArray::hkArray_unsigned_char_hkContainerHeapAllocator_reserveExactly(int size)
{
    if ((capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil_reserve(&hkContainerHeapAllocator_s_alloc, this, size, 1);
    return HavokResult(0);
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_reserveExactly

// @f4 0x1418a40d0  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hkbStateMachine {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserveExactly_hkbStateMachine(hkArray64* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, size, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_reserveExactly_hkbStateMachine

// @f4 0x1418a4120  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbStateMachine_EventPropertyArray_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x1418a4190  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkbStateListener_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_setSize

// @f4 0x1418a41f0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_ActiveTransitionInfo {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple {short a,b,c;Triple():a(-2),b(-1),c(-1){} };
struct ActiveTransitionInfo {void* unknown;void* pointer;Triple first,second;char rest[12];ActiveTransitionInfo():pointer(0){}~ActiveTransitionInfo();};
struct Array_hkArray_setSize_ActiveTransitionInfo;void hkArrayUtil_reserve(int*,Allocator*,Array_hkArray_setSize_ActiveTransitionInfo*,int,int);
struct Array_hkArray_setSize_ActiveTransitionInfo {ActiveTransitionInfo* data;int count,capacity;void hkArray_setSize_ActiveTransitionInfo(int);};
void Array_hkArray_setSize_ActiveTransitionInfo::hkArray_setSize_ActiveTransitionInfo(int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,40);}int removed=count-n;ActiveTransitionInfo* end=data+n;while(--removed>=0)end[removed].~ActiveTransitionInfo();int added=n-count;ActiveTransitionInfo* first=data+count;for(int i=0;i<added;++i)new(first+i)ActiveTransitionInfo;count=n;}
}   // namespace ns_hkArray_setSize_ActiveTransitionInfo

// @f4 0x1418a42f0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_DelayedTransitionInfo {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple{short a,b,c;Triple(){a=-2;b=-1;c=-1;}};struct DelayedTransitionInfo{Triple first,second;unsigned field0c,field10,field14;DelayedTransitionInfo(){}};
struct Array;void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{DelayedTransitionInfo* data;int count,capacity;void hkArray_setSize_DelayedTransitionInfo(int);};
void Array::hkArray_setSize_DelayedTransitionInfo(int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,24);}int added=n-count;DelayedTransitionInfo* first=data+count;for(int i=0;i<added;++i)new(first+i)DelayedTransitionInfo;count=n;}
}   // namespace ns_hkArray_setSize_DelayedTransitionInfo

// @f4 0x1418a43a0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_ProspectiveTransitionInfo {
struct TransitionInfoReference
{
    int16_t x, y, z;

    TransitionInfoReference(int16_t first, int16_t other) throw() : x(first), y(other), z(other) {}
};

struct ProspectiveTransitionInfo
{
    TransitionInfoReference minimum;
    TransitionInfoReference maximum;
    uint32_t m_toStateId;

    ProspectiveTransitionInfo() throw() : minimum(-2, -1), maximum(-2, -1) {}
};

struct BoundsArray
{
    ProspectiveTransitionInfo* data;
    int32_t size;
    int32_t capacityAndFlags;
};
struct Allocator;
struct Result
{
    int32_t status;
};
extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(Result* result, Allocator* allocator, BoundsArray* array, int32_t capacity, int32_t elementSize);

void hkArray_setSize_ProspectiveTransitionInfo(BoundsArray* bounds, int32_t size)
{
    int32_t capacity = bounds->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int32_t doubledCapacity = capacity * 2;
        int32_t newCapacity = size < doubledCapacity ? doubledCapacity : size;
        Result result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, bounds, newCapacity, sizeof(ProspectiveTransitionInfo));
    }

    int32_t count = size - bounds->size;
    ProspectiveTransitionInfo* entry = bounds->data + bounds->size;
    for (int32_t index = 0; index < count; ++index)
        new (&entry[index]) ProspectiveTransitionInfo();
    bounds->size = size;
}
}   // namespace ns_hkArray_setSize_ProspectiveTransitionInfo
