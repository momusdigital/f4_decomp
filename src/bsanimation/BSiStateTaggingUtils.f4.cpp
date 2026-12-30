// Functions of bsanimation/BSiStateTaggingUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbEvent.h"
#include "types/hkbEventPayload.h"
#include "types/hkbNodeInfo.h"
#include "types/hkbStateListener.h"

// @f4 0x1418b1300  bsanimation/BSiStateTaggingUtils.cpp:35
class hkbEventPropertyArray;
class hkbGeneratorSyncInfo;

// src: Reasoned layouts from the binding cache, node metadata, and generator partition state.
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
};

class hkbNode : public hkbBindable
{
public:
    enum NodeType : unsigned char
    {
        NODE_TYPE_STATE_TAGGING_GENERATOR = 20
    };

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkUint8 m_cloneState;
    NodeType m_nodeType;
    hkBool m_isTemplate;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorSyncInfo* m_syncInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkReal m_localTime;
    hkBool m_isSyncInfoValid;
};


// src: PC_PDB_2019 0x1418b1300
class hkbStateMachine : public hkbGenerator
{
public:
    class TransitionInfoArray;
    class StateInfo : public hkbBindable
    {
    public:
        void setGenerator(hkbGenerator* generator);
        void addListener(class hkbStateListener* listener) throw(); // Q14: No unwind is needed for the local listener.

        hkArray<class hkbStateListener*, hkContainerHeapAllocator> m_listeners;
        hkRefPtr<hkbEventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<hkbEventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<class hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    signed char m_startStateMode;
    signed char m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;
};


class BSiStateTaggingStateListener : public hkbStateListener
{
public:
    BSiStateTaggingStateListener(int enterStateTag, int exitStateTag) throw(); // Q14: The listener constructor does not throw.

    int iEnterStateTag;
    int iExitStateTag;
};

// src: RTTI and reasoned names for the wrapped generator and listener tags.
class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    hkStringPtr sStateName;
    hkRefPtr<hkbGenerator> spGenerator;
    int iEnterStateTag;
    int iExitStateTag;
};

extern "C" const hkClass& BSiStateTaggingGenerator_staticClass();

namespace
{
class iStateTaggingFunctor
{
protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aStateIndex);
};

// src: PC_PDB_2019 0x1418b1300
hkbGenerator* iStateTaggingFunctor::CheckStateInfo(hkbStateMachine& arStateMachine, int aStateIndex)
{
    hkbGenerator* generator = nullptr;
    if (aStateIndex >= 0 && aStateIndex < arStateMachine.m_states.getSize()) {
        hkbStateMachine::StateInfo* state = arStateMachine.m_states[aStateIndex];
        generator = state->m_generator;
        if (generator && generator->m_nodeType == hkbNode::NODE_TYPE_STATE_TAGGING_GENERATOR) {
            BSiStateTaggingGenerator* taggingGenerator = static_cast<BSiStateTaggingGenerator*>(generator);
            bool needsListener = true;
            for (int listenerIndex = 0;
                 listenerIndex < state->m_listeners.getSize() && needsListener;
                 ++listenerIndex) {
                hkbStateListener* listener = state->m_listeners[listenerIndex];
                needsListener = !listener || listener->getClassType() != &BSiStateTaggingGenerator_staticClass();
            }

            if (needsListener) {
                hkRefPtr<hkbStateListener> newListener;
                newListener.setAndDontIncrementRefCount(
                    new BSiStateTaggingStateListener(taggingGenerator->iEnterStateTag,
                                                   taggingGenerator->iExitStateTag));
                state->addListener(newListener);
            }

            state->setGenerator(taggingGenerator->spGenerator);
            generator = taggingGenerator->spGenerator;
        }
    }
    return generator;
}
}
