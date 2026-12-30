// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "hkbContext.h"

// @f4 0x141740b60  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1871
namespace ns_hkbBehaviorGraph_collectStateMachinesRootFirstInternal {
class hkbBehaviorGraph;
class IBehaviorGraphSymbolSwapSingleton {
public:
    static int GetExternalEventID(hkbBehaviorGraph&, hkbBehaviorGraph&, int);
};
template<class T> class hkLocalArray : public hkArray<T> {
    T* local;
    int capacity;
public:
    inline hkLocalArray(int n) : capacity(n) {
        m_data = n ? hkAllocateStack<T>(n) : 0;
        local = m_data;
        m_capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    }
    inline ~hkLocalArray() {
        if (local == m_data) m_size = 0;
        hkDeallocateStack(local, capacity);
    }
};
class hkbGenerator {
public:
    struct ChildInfo { hkbGenerator* generator; void* parent; int index, flags; };
    struct ChildrenInfo { hkArray<ChildInfo>* children; };
    virtual void destroy();
    virtual void getClassType();
    virtual void getStatistics();
    virtual void activate();
    virtual void deactivate();
    virtual void update();
    virtual void handleEvent();
    virtual void cloneNode();
    virtual void getMaxChildren();
    virtual void isValid();
    virtual void getNodeType();
    virtual int getNumChildren(int) const;
    virtual void getChildren(int, ChildrenInfo&) const;
    char nodeData[0x3b];
    unsigned char type;
};
class hkbStateMachine : public hkbGenerator {
public:
    struct TransitionInfo {
        char intervalAndEffect[0x30];
        int eventId, toStateId, fromNestedStateId, toNestedStateId;
        short priority;
        unsigned short flags;
        unsigned int internalFlags;
        inline bool nested() const { return (flags & 0x1000) || (flags & 0x2000); }
    };
    struct TransitionArray : hkReferencedObject { hkArray<TransitionInfo> transitions; };
    struct StateInfo {
        char stateData[0x50];
        TransitionArray* transitions;
    };
    char stateMachineData[0x88];
    hkArray<StateInfo*> states;
    TransitionArray* wildcard;
    inline const hkArray<TransitionInfo>* wildcards() const {
        if (!wildcard) return 0;
        return &wildcard->transitions;
    }
};
class hkbBehaviorGraph : public hkbGenerator {
    typedef hkPointerMap<hkbGenerator*, int> IndexMap;
    typedef hkbStateMachine::TransitionInfo Transition;
    struct StateMachineInfo {
        hkbStateMachine* machine;
        hkbBehaviorGraph* behavior;
        hkArray<short>* anonymous;
        hkPointerMap<int, short>* events;
        hkArray<int>* nested;
        int parent, child;
    };
    struct GlobalTransitionData : hkReferencedObject {
        hkArray<StateMachineInfo> machines;
        hkArray<int> anonymousMachines;
        hkPointerMap<hkbStateMachine*, int> indices;
        hkPointerMap<int, hkArray<int>*> eventMachines;
    };
    char graphData[0xa0];
    GlobalTransitionData* global;
    int collectStateMachinesRootFirstInternal(hkbGenerator*, hkbBehaviorGraph*, int, int,
        IndexMap&, bool&, IndexMap&, bool);
};

// src: PC_PDB_2019 0x141740b60
int hkbBehaviorGraph::collectStateMachinesRootFirstInternal(hkbGenerator* generator,
    hkbBehaviorGraph* behavior, int parentStateMachineInfoIndex, int childIndex, IndexMap& generatorToIndexMap,
    bool& foundNestedTransitions, IndexMap& generatorToNestedStateMachineInfoIndexMap, bool abLinkGlobalTransitions) {
    int result = -1;
    if (generatorToIndexMap.isValid(generatorToIndexMap.findKey(generator))) {
        result = generatorToNestedStateMachineInfoIndexMap.getWithDefault(generator, -1);
        if (result >= 0 && parentStateMachineInfoIndex != -1) {
            StateMachineInfo& info = global->machines[parentStateMachineInfoIndex];
            if (!info.nested) info.nested = new hkArray<int>(info.machine->states.getSize(), -1);
            (*info.nested)[childIndex] = result;
        }
    } else {
        generatorToIndexMap.insert(generator, generatorToIndexMap.getSize());
        hkLocalArray<ChildInfo> childInfos(generator->getNumChildren(4));
        ChildrenInfo childrenInfo = { &childInfos };
        generator->getChildren(4, childrenInfo);
        int count = childInfos.getSize();
        bool isMachine = false;
        int type = generator->type;
        if (type == 1) {
            behavior = static_cast<hkbBehaviorGraph*>(generator);
        } else if (type == 8) {
            isMachine = true;
            hkbStateMachine* machine = static_cast<hkbStateMachine*>(generator);
            hkArray<StateMachineInfo>& machines = global->machines;
            StateMachineInfo stateMachineInfo = { machine, behavior, 0, 0, 0, parentStateMachineInfoIndex, childIndex };
            result = machines.getSize();
            machines.pushBack(stateMachineInfo);
            global->indices.insert(machine, result);
            if (parentStateMachineInfoIndex != -1) {
                StateMachineInfo& info = machines[parentStateMachineInfoIndex];
                if (!info.nested) info.nested = new hkArray<int>(info.machine->states.getSize(), -1);
                (*info.nested)[childIndex] = result;
            }
            parentStateMachineInfoIndex = result;
            count = machine->states.getSize();
            for (int i = 0; i < count && !foundNestedTransitions; ++i) {
                hkbStateMachine::StateInfo* state = machine->states[i];
                for (int j = 0; ; ++j) {
                    int num = 0;
                    if (state->transitions) num = state->transitions->transitions.getSize();
                    if (j >= num || foundNestedTransitions) break;
                    foundNestedTransitions = state->transitions->transitions[j].nested();
                }
            }
            const hkArray<Transition>* wildcards = machine->wildcards();
            if (wildcards && abLinkGlobalTransitions) {
                int n = wildcards->getSize();
                hkbBehaviorGraph& owner = behavior ? *behavior : *this;
                StateMachineInfo& info = machines[result];
                for (int i = 0; i < n; ++i) {
                    const Transition& transition = (*wildcards)[i];
                    foundNestedTransitions = foundNestedTransitions || transition.nested();
                    if (!(transition.flags & 0x400)) continue;
                    if (transition.eventId != -1) {
                        int event = IBehaviorGraphSymbolSwapSingleton::GetExternalEventID(*this, owner, transition.eventId);
                        if (!info.events) info.events = new hkPointerMap<int, short>();
                        short old = info.events->getWithDefault(event, -1);
                        const Transition* previous = old == -1 ? 0 : &(*info.machine->wildcards())[old];
                        if (!previous || transition.priority > previous->priority)
                            info.events->insert(event, short(i));
                        if (!previous) {
                            hkArray<int>* entries = global->eventMachines.getWithDefault(event, 0);
                            if (!entries) {
                                entries = new hkArray<int>();
                                global->eventMachines.insert(event, entries);
                            }
                            entries->pushBack(result);
                        }
                    } else if (!info.anonymous) {
                        info.anonymous = new hkArray<short>();
                        info.anonymous->pushBack(short(i));
                        global->anonymousMachines.pushBack(result);
                    } else {
                        hkArray<short>& indices = *info.anonymous;
                        int size = indices.getSize();
                        int j = 0;
                        for (; j < size; ++j) {
                            if (transition.priority > (*info.machine->wildcards())[indices[j]].priority) {
                                indices.insertAt(j, short(i));
                                break;
                            }
                        }
                        if (j == size) indices.pushBack(short(i));
                    }
                }
            }
        }
        for (int i = 0; i < count; ++i) {
            if (childInfos[i].generator) {
                int nested = collectStateMachinesRootFirstInternal(childInfos[i].generator, behavior,
                    parentStateMachineInfoIndex, isMachine ? i : childIndex, generatorToIndexMap, foundNestedTransitions, generatorToNestedStateMachineInfoIndexMap, abLinkGlobalTransitions);
                if (result == -1) result = nested;
            }
        }
    }
    generatorToNestedStateMachineInfoIndexMap.insert(generator, result);
    return result;
}
}   // namespace ns_hkbBehaviorGraph_collectStateMachinesRootFirstInternal

// @f4 0x1417422c0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:876
namespace ns_hkbBehaviorGraph_setActiveGeneratorLocalTimeInternal {
struct hkbNode;
struct hkbNodeInfo;
struct hkbGeneratorSyncInfo;

struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    char pad[0x18 - 0x10];
};

struct hkNodeChildren
{
    hkbNodeChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct NodeFlags
{
    signed char m_storage;

    __forceinline void orWith(signed char mask) { m_storage |= mask; }
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    char pad0[0x28 - 0x10];
    hkNodeChildren m_activeChildren;
    char pad1[0x3c - 0x38];
    NodeFlags m_flags;
};

struct hkbGeneratorSyncInfo
{
    char m_syncPoints[0x80];
    float m_duration;            // 0x80
    float m_localTime;           // 0x84
    char pad0[0xa0 - 0x88];
    float m_activeFraction;      // 0xa0
    char pad1[0xa8 - 0xa4];

    hkbGeneratorSyncInfo();
};

extern "C" bool hkbGeneratorSyncInfo_computeActiveIntervalFromOther(hkbGeneratorSyncInfo* self, const hkbGeneratorSyncInfo& other, bool force);

struct hkbNode
{
    virtual void firstVirtual() = 0;                                              // 00
    virtual void secondVirtual() = 0;                                             // 08
    virtual const void* getClassType() const = 0;                                 // 10
    virtual void deleteThisReferencedObject() const = 0;                          // 18
    virtual void collectBindables(void*) = 0;                                     // 20
    virtual unsigned copyVariablesToMembers(void*, void*, bool) = 0;              // 28
    virtual void copyVariableToEnable(void*, void*) = 0;                          // 30
    virtual void activate(const hkbContext&) = 0;                                 // 38
    virtual void update(const hkbContext&, float) = 0;                            // 40
    virtual void handleEvent(const hkbContext&, const void*) = 0;                 // 48
    virtual void deactivate(const hkbContext&) = 0;                               // 50
    virtual int getMaxNumChildren(int) = 0;                                       // 58
    virtual void getChildren(int, void*) = 0;                                     // 60
    virtual bool isValid(const void*, void*) = 0;                                 // 68
    virtual void precompute(const hkbContext&) = 0;                               // 70
    virtual hkbNode* cloneNode(void*) = 0;                                        // 78
    virtual void* createInternalState() = 0;                                      // 80
    virtual void getInternalState(void*) = 0;                                     // 88
    virtual void getInternalStateUser(const void*, void*) = 0;                    // 90
    virtual void setInternalState(const void*) = 0;                               // 98
    virtual void setInternalStateUser(const hkbContext*, const void*, void*) = 0; // a0
    virtual void getActiveEvents(void*) = 0;                                      // a8
    virtual void getActiveVariablesSpecial(void*) = 0;                            // b0
    virtual void generate(const hkbContext&, const void**, void*, float) = 0;     // b8
    virtual bool canRecycleOutput() = 0;                                          // c0
    virtual void updateSync(const hkbContext&) = 0;                               // c8
    virtual void setLocalTime(const hkbContext& context, float localTime) = 0;    // d0

    char pad0[0x43 - 0x08];
    unsigned char m_type;                        // 0x43
    char pad1[0x48 - 0x44];
    hkbNodeInfo* m_nodeInfo;                     // 0x48
    char pad2[0x78 - 0x50];
    hkbGeneratorSyncInfo* m_syncInfo;            // 0x78
};

class hkbBehaviorGraph
{
private:
    void setActiveGeneratorLocalTimeInternal(const hkbContext& context, hkbNodeInfo& nodeInfo, float localTime);
};

// src: PC_PDB_2019 0x1417422c0
void hkbBehaviorGraph::setActiveGeneratorLocalTimeInternal(
    const hkbContext& context, hkbNodeInfo& nodeInfo, float localTime)
{
    unsigned int flags = static_cast<unsigned int>(static_cast<int>(nodeInfo.m_flags.m_storage));
    if ((static_cast<unsigned char>(flags >> 5) & 1u) != 0)
        return;

    hkbNode* nodeClone = nodeInfo.m_nodeClone;
    if (nodeClone->m_syncInfo == nullptr)
    {
        void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
        nodeClone->m_syncInfo = memory ? new (memory) hkbGeneratorSyncInfo() : nullptr;
    }
    hkbGeneratorSyncInfo* other = nodeClone->m_syncInfo;

    other->m_activeFraction = -1.0f;
    other->m_localTime = localTime;
    nodeInfo.m_flags.orWith(0x20);

    if (nodeInfo.m_activeChildren.m_size > 0 && other->m_duration != 0.0f)
    {
        __int64 remaining = nodeInfo.m_activeChildren.m_size;
        if (remaining > 0)
        {
            __int64 index = 0;
            do
            {
                if (static_cast<unsigned char>(nodeInfo.m_activeChildren.m_data[index].m_node->m_type - 1) <= 0x3e)
                {
                    hkbNode* childClone = nodeInfo.m_activeChildren.m_data[index].m_nodeClone;
                    if (childClone->m_syncInfo == nullptr)
                    {
                        void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
                        childClone->m_syncInfo = memory ? new (memory) hkbGeneratorSyncInfo() : nullptr;
                    }
                    hkbGeneratorSyncInfo* childSync = childClone->m_syncInfo;
                    if (childSync->m_duration != 0.0f)
                    {
                        if (!hkbGeneratorSyncInfo_computeActiveIntervalFromOther(childSync, *other, true))
                            childSync->m_duration = 0.0f;
                        setActiveGeneratorLocalTimeInternal(context, *childClone->m_nodeInfo, childSync->m_localTime);
                    }
                }
                ++index;
            } while (--remaining != 0);
        }
    }
    nodeClone->setLocalTime(context, localTime);
}
}   // namespace ns_hkbBehaviorGraph_setActiveGeneratorLocalTimeInternal
