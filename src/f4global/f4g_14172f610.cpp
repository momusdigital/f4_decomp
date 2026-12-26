#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

#include <type_traits>

namespace BSStringPool
{
class Entry;
}

bool operator==(const BSFixedString& string, const char* text);
bool operator!=(const BSFixedString& string, const char* text);

class hkbEventPayload;
class hkbVariableBindingSet;
class hkbStateListener;
class hkbCustomIdSelector;
class hkbGenerator;

// src: StateInfo and generator layouts in the behavior graph and PC_PDB_2019
class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

// src: PC_PDB_2019, base extent inferred from the first hkbStateMachine member
class hkbGenerator
{
    std::aligned_storage<0x88, 8>::type m_generatorState;
};

// src: Havok behavior event data
class hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    const hkbGenerator* m_sender;
};

// src: PC_PDB_2019 0x14172f610 and the StateInfo constructor symbols
class hkbStateMachine : public hkbGenerator
{
public:
    class TransitionInfoArray;
    class EventPropertyArray;

    class StateInfo : public hkbBindable
    {
        hkArray<hkbStateListener*> m_listeners;
        hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<EventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;

    public:
        hkStringPtr m_name;
        int m_stateId;
    };

    int getStateIndex(int stateId) const;

private:
    enum StartStateMode { START_STATE_MODE_DEFAULT };
    enum StateMachineSelfTransitionMode { SELF_TRANSITION_MODE_DEFAULT };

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
    hkEnum<StartStateMode, signed char> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;
    hkBool m_isActive;

public:
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;
};

namespace
{
// src: PC_PDB_2019 0x14172f610
int GetIDFromIDAndName(const hkbStateMachine& arStateMachine, int aiStateID, const BSFixedString& arStateName)
{
    const int stateIndex = arStateMachine.getStateIndex(aiStateID);
    const int stateID = stateIndex != -1 ? aiStateID : -1;
    int foundID = -1;

    if (arStateName.QLength() != 0)
    {
        if (stateID != -1)
        {
            const int index = arStateMachine.getStateIndex(aiStateID);
            const hkbStateMachine::StateInfo& state = *arStateMachine.m_states[index];
            if (!(arStateName != state.m_name.cString()))
                return stateID;
        }

        int index = 0;
        if (index < arStateMachine.m_states.getSize())
        {
            // Q14: Test the matched ID before visiting the next state.
            do
            {
                if (foundID != -1)
                    break;
                const hkbStateMachine::StateInfo& state = *arStateMachine.m_states[index];
                if (arStateName == state.m_name.cString())
                    foundID = state.m_stateId;
                ++index;
            } while (index < arStateMachine.m_states.getSize());

            if (foundID == -1)
                return stateID;
            return foundID;
        }
    }

    return stateID;
}
}
