// Functions of Havok/behavior/behavior/classes/reflections/hkbStateMachineReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"

// @f4 0x141de72d0  Havok/behavior/behavior/classes/reflections/hkbStateMachineReflection.cpp:455
namespace ns_finishLoadedObjecthkbStateMachineTransitionInfoArray {
// Flag Havok passes while it finishes loading an object.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbStateMachine
{
public:
    class TransitionInfoArray
    {
    public:
        TransitionInfoArray(hkFinishLoadedObjectFlag flag);
    };
};

// src: PC_PDB_2019 0x141de72d0
void finishLoadedObjecthkbStateMachineTransitionInfoArray(hkbStateMachine::TransitionInfoArray* p,
                                                          bool finishing)
{
    if (p)
        new (p) hkbStateMachine::TransitionInfoArray(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkbStateMachineTransitionInfoArray

// @f4 0x141de7360  Havok/behavior/behavior/classes/reflections/hkbStateMachineReflection.cpp:621
namespace ns_finishLoadedObjecthkbStateMachineStateInfo {
template <class T> class hkRefPtr { public: hkRefPtr(hkFinishLoadedObjectFlag) {} T* m_pntr; };
class hkbBindable : public hkReferencedObject {
public:
    hkbBindable(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_variableBindingSet(flag) {}
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;                // 18
    bool m_areBindablesCached;                              // 28
    bool m_hasEnableChanged;
};
class hkbStateMachine {
public:
    class StateInfo : public hkbBindable {
    public:
        StateInfo(hkFinishLoadedObjectFlag flag) : hkbBindable(flag), m_name(flag) {}
        virtual ~StateInfo();
        uint64_t m_listeners[2];      // 30
        uint64_t m_enterNotify;       // 40
        uint64_t m_exitNotify;        // 48
        uint64_t m_transitions;       // 50
        uint64_t m_generator;         // 58
        hkStringPtr m_name;           // 60
    };
};

// unnamed (anonymous) finishLoadedObject callback for hkbStateMachine::StateInfo
void finishLoadedObjecthkbStateMachineStateInfo(void* p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    ::new (p) hkbStateMachine::StateInfo(f);
}
}   // namespace ns_finishLoadedObjecthkbStateMachineStateInfo
