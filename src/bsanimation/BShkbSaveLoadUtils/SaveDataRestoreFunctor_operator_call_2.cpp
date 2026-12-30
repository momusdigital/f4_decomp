#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "hkbContext.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"

class hkbCharacter {
public:
    char m_characterSetup[0x80];
    hkbBehaviorGraph* m_behavior;
};

class hkbNodeInfo;
class hkbNode {
public:
    char m_bindable[0x30];
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkUint8 m_cloneState, m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbBlendingTransitionEffect : public hkbNode {
public:
    char m_transitionEffect[0x58];
    float m_duration;
    char m_blendingData[0x84];
    float m_timeRemaining, m_timeInTransition;
    bool m_toGeneratorSelfTranstitionMode;
};

class hkbGeneratorTransitionEffect : public hkbNode {
public:
    char m_generatorData[0x7e];
    bool m_toGeneratorSelfTransitionMode;
};

class hkbStateMachine : public hkbNode {
public:
    class TransitionInfo;
    struct TransitionInfoArray {
        char m_referencedObject[16];
        hkArray<TransitionInfo> m_transitions;
    };
    struct StateInfo {
        char m_bindingsAndEvents[0x50];
        TransitionInfoArray* m_transitions;
        hkbNode* m_generator;
        hkStringPtr m_name;
        int m_stateId;
    };
    struct TransitionInfoReference {
        short m_fromStateIndex, m_transitionIndex, m_stateMachineId;
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}
    };
    struct ProspectiveTransitionInfo {
        TransitionInfoReference m_transitionInfoReference, m_transitionInfoReferenceForTE;
        int m_toStateId;
    };
    struct ActiveTransitionInfo {
        hkbNode* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference, m_transitionInfoReferenceForTE;
        int m_fromStateId, m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    char m_generatorAndStartState[0x58];
    int m_startStateId;
    int m_returnToPreviousStateEventId, m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId, m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex, m_currentStateId;
    char m_stateOptions[12];
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkArray<TransitionInfo>* getTransitionsFromAnyState() const {
        if (!m_wildcardTransitions)
            return 0;
        return &m_wildcardTransitions->m_transitions;
    }
    void* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    char m_transitionHistory[0x40];
    hkBool m_stateOrTransitionChanged, m_echoNextUpdate;
};

class hkbBehaviorGraph : public hkbNode {
public:
    struct StateMachineInfo {
        hkbStateMachine* m_stateMachineTemplate;
        hkbBehaviorGraph* m_behaviorTemplate;
        hkArray<short>* m_eventlessGlobalTransitions;
        void* m_eventToGlobalTransitionMap;
        hkArray<int>* m_childStateMachineInfoIndices;
        int m_parentStateMachineInfoIndex, m_stateIndexInParent;
    };
    struct GlobalTransitionData {
        char m_referencedObject[16];
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkArray<int> m_eventlessGlobalTransitionStateMachineIndices;
        hkPointerMap<hkbStateMachine*, int> m_stateMachineTemplateToIndexMap;
        hkPointerMap<int, hkArray<int>*> m_eventToStateMachineInfoIndices;
        hkPointerMap<unsigned short, hkbStateMachine*> m_idToStateMachineTemplateMap;
    };
    char m_graphData[0x98];
    GlobalTransitionData* m_globalTransitionData;
    char m_runtimeData[0xbc];
    hkBool m_updateActiveNodes;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
};

template <int N> class BSStaticStringT {
public:
    char buffer[N];
    char* pData;
    unsigned short usLength, usCapacity;
    BSStaticStringT() : pData(0), usLength(0), usCapacity(0) {}
    ~BSStaticStringT() { pData = 0; }
};

struct SubgraphIdentifier;
extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier*);
struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
};

namespace BShkbUtils {
struct RecursionParameters;
struct StateRecursionData;
struct SavedIntervalTransitionInfo;
struct SavedStateMachineData {
    BSFixedString ActiveStateName;
    SubgraphIdentifier ActiveSubgraphIdentifier;
    int iActiveStateID;
    unsigned short usActiveTransitionInfoArrayIndex, usNumActiveTransitions;
    unsigned short usIntervalTransitionInfoArrayIndex, usNumIntervalTransitions;

    SavedStateMachineData() : iActiveStateID(-1), usActiveTransitionInfoArrayIndex(0),
        usNumActiveTransitions(0), usIntervalTransitionInfoArrayIndex(0), usNumIntervalTransitions(0) {}
};

struct SavedActiveTransitionInfo {
    SubgraphIdentifier StateMachineTransitionHeldIdentifier;
    BSFixedString FromStateName;
    SubgraphIdentifier FromStateIdentifier;
    BSFixedString ToStateName;
    SubgraphIdentifier ToStateIdentifier;
    BSFixedString StateMachineTransitionHeldName, EventName;
    int iToStateID;
    float TimeInTransition;
    short sStateMachineTransitionHeldID;
    unsigned short usTransitionIndex;
    short sFromStateIndex;
    bool bGlobalTransition, bApplySelfTransition;
};
}

extern const char str_empty[];
// Both context copies call the out-of-line copy constructor and destructor.
extern void hkbContext_ctor(hkbContext*, const hkbContext&);
extern void hkbContext_dtor(hkbContext*);

class ContextCopy {
    __declspec(align(8)) unsigned char storage[sizeof(hkbContext)];
public:
    hkbContext& get() { return *reinterpret_cast<hkbContext*>(storage); }
    explicit ContextCopy(const hkbContext& source) { hkbContext_ctor(&get(), source); }
    ~ContextCopy() { hkbContext_dtor(&get()); }
};

// BShkbUtils::CreateBehaviorPrependedName
extern void BShkbUtils_CreateBehaviorPrependedName(hkbBehaviorGraph const* apUpdateGraph, hkStringPtr const& arStringName,
        BSStaticStringT<260>& arBehaviorStateString);
// hkbStateMachine::endTransition
extern void hkbStateMachine_endTransition(hkbStateMachine *self, int activeTransitionIndex, hkbContext const& context,
        bool callRequestUpdateActiveNodes);
// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC_uint64(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
// hkbBehaviorGraph::getNodeTemplate
extern hkbNode* hkbBehaviorGraph_getNodeTemplate(hkbBehaviorGraph const *self, hkbNode const* nodeClone);
// BSBehaviorGraphSwapUtils::GetTemplateStateMachine
extern hkbStateMachine& BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
// GetIDFromIdentifier
extern int GetIDFromIdentifier(hkbBehaviorGraph const& arRootBehavior, hkbStateMachine const& arStateMachine,
        SubgraphIdentifier const& arIdentifierC, BSFixedString const& arStateName);
// GetIDFromIDAndName
extern int GetIDFromIDAndName(hkbStateMachine const& arStateMachine, int aiStateID,
        BSFixedString const& arStateName);
// GetSubgraphNodeIDPrefix
extern unsigned short GetSubgraphNodeIDPrefix(hkbBehaviorGraph const& arRootBehavior,
        SubgraphIdentifier const& arIdentifierC);
// ValidateFromStateMachineID
extern void ValidateFromStateMachineID(hkbBehaviorGraph const& arRootBehaviorC, BSFixedString const& arNameC,
        short& arStateMachineID);
// hkbStateMachine::getStateIndex
extern int hkbStateMachine_getStateIndex(hkbStateMachine const *self, int stateId);
// hkbBehaviorGraph::requestUpdateActiveNodes
extern void hkbBehaviorGraph_requestUpdateActiveNodes(hkbBehaviorGraph *self, hkbContext const& context, hkbNode* nodeClone,
        bool ifThisIsTrue);
// BShkbUtils::SetStateOfStateMachine
extern void BShkbUtils_SetStateOfStateMachine(hkbContext const& arContext, hkbStateMachine& arStateMachine, int aiStateIDActivate);
template<class, class> struct BSTDefaultScatterTable;
template<class K, class V, template<class, class> class Table> class BSTHashMap;
typedef BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> EventMap;
// ValidateTransitionIndex
extern void ValidateTransitionIndex(hkbBehaviorGraph const& arRootBehaviorC, hkbStateMachine& arStateMachineTemplate,
        const hkArray<hkbStateMachine::TransitionInfo>& arTransitionInfoAC, BSFixedString const& arEventNameC,
        int aToStateID, const EventMap& arEventToID, short& arTransitionIndex);
// hkbBehaviorGraph::processGlobalTransition
extern bool hkbBehaviorGraph_processGlobalTransition(hkbBehaviorGraph *self, hkbContext const& context,
        hkbBehaviorGraph::StateMachineInfo* stateMachineInfoIn, int transitionIndex);
// hkbBehaviorGraph::getNodeClone
extern hkbNode* hkbBehaviorGraph_getNodeClone(hkbBehaviorGraph const *self, hkbNode* nodeTemplate);
// hkbStateMachine::beginGlobalTransition
extern void hkbStateMachine_beginGlobalTransition(hkbStateMachine *self, hkbContext const& context,
        hkbStateMachine::ProspectiveTransitionInfo& pti);
// hkbStateMachine::beginTransition
extern void hkbStateMachine_beginTransition(hkbStateMachine *self, hkbContext const& context,
        hkbStateMachine::ProspectiveTransitionInfo& pti, bool isReturnToPreviousState, bool isGlobal);
// BShkbUtils::CopyVariablesToMembersToNode
extern void BShkbUtils_CopyVariablesToMembersToNode(hkbNode& arNode, hkbContext const& arContextC);
// hkbBehaviorGraph::updateActiveNodes
extern void hkbBehaviorGraph_updateActiveNodes(hkbBehaviorGraph *self, hkbContext const& context, hkPointerMap<short,
        const hkbNodeInternalStateInfo*>* nodeIdToInternalState);
// hkbBehaviorGraph::updateSyncOnActiveNodes
extern void hkbBehaviorGraph_updateSyncOnActiveNodes(hkbBehaviorGraph *self, hkbContext const& context);
// hkbGeneratorTransitionEffect::SetTimeInTransition
extern void hkbGeneratorTransitionEffect_SetTimeInTransition(hkbGeneratorTransitionEffect *self, float afTimeInTransition);
// ApplyIntervalSaveInformation
extern void ApplyIntervalSaveInformation(hkbBehaviorGraph const& arLocalBehavior, hkbStateMachine& arStateMachine,
        const BSScrapArray<BShkbUtils::SavedIntervalTransitionInfo>& arIntervalDataA,
        unsigned short usStartIndex, unsigned short usNumDataToUse);

namespace {
class SavedStateTable {
    struct Entry {
        BSFixedString key;
        BShkbUtils::SavedStateMachineData value;
        Entry* next;
    };
    char tableState[12];
    unsigned capacity;
    unsigned freeCount, freeOffset;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
public:
    __forceinline bool GetAt(const BSFixedString& key, BShkbUtils::SavedStateMachineData& out) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uintptr_t>(key.pData), 0);
        const Entry* found = 0;
        if (entries) {
            const Entry* slot = entries + (hash & (capacity - 1));
            if (slot && slot->next) {
                do {
                    if (slot->key.pData == key.pData) {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != sentinel);
            }
        }
        bool present = found != 0;
        if (present)
            out = found->value;
        return present;
    }
};

struct SavedGraphData {
    SavedStateTable* states;
    void* generatorTables[3];
    BSScrapArray<BShkbUtils::SavedActiveTransitionInfo>* activeTransitions;
    BSScrapArray<BShkbUtils::SavedIntervalTransitionInfo>* intervals;
};

class SaveDataRestoreFunctor {
public:
    SavedGraphData* saveData;
    const EventMap* eventToID;
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine,
                            BShkbUtils::RecursionParameters&, BSScrapArray<BShkbUtils::StateRecursionData>&);
};

static __forceinline void updateActiveNodes(hkbBehaviorGraph* root, hkbContext& context) {
    context.m_behavior = 0;
    if (root->m_updateActiveNodes) {
        hkbBehaviorGraph_updateActiveNodes(root, context, 0);
        hkbBehaviorGraph_updateSyncOnActiveNodes(root, context);
    }
}

static __forceinline short validateHeldID(const hkbBehaviorGraph& root, const BSFixedString& name, short held) {
    short validated = held;
    if (name.QLength()) {
        ValidateFromStateMachineID(root, name, validated);
        return validated;
    }
    return held;
}

// src: PC_PDB_2019 0x141732cb0
bool SaveDataRestoreFunctor::operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine,
        BShkbUtils::RecursionParameters& arRecursionParams, BSScrapArray<BShkbUtils::StateRecursionData>&) {
    hkbBehaviorGraph* behavior = arContext.m_behavior;
    hkbBehaviorGraph* root = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behavior;
    // Transition processing temporarily replaces the active behavior in the caller's context.
    hkbContext& current = const_cast<hkbContext&>(arContext);
    BShkbUtils::SavedStateMachineData stateDataSet;
    BSStaticStringT<260> behaviorStateName;
    BShkbUtils_CreateBehaviorPrependedName(behavior, arStateMachine.m_name, behaviorStateName);
    BSFixedString stateName(behaviorStateName.pData ? behaviorStateName.pData : str_empty);

    bool wasTransitioning = arStateMachine.m_activeTransitions.getSize() > 0;
    if (wasTransitioning)
        hkbStateMachine_endTransition(&arStateMachine, arStateMachine.m_activeTransitions.getSize() - 1, arContext, false);

    if (root) {
        if (behavior && saveData->states->GetAt(stateName, stateDataSet)) {
            hkbStateMachine* machineTemplate = static_cast<hkbStateMachine*>(hkbBehaviorGraph_getNodeTemplate(root, &arStateMachine));
            bool swapped = machineTemplate == &BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
            int stateID = swapped ?
                GetIDFromIdentifier(*root, arStateMachine, stateDataSet.ActiveSubgraphIdentifier, stateDataSet.ActiveStateName) :
                GetIDFromIDAndName(arStateMachine, stateDataSet.iActiveStateID, stateDataSet.ActiveStateName);
            arStateMachine.m_echoNextUpdate = false;
            if (stateID != -1) {
                current.m_eventTriggeredTransition = false;
                unsigned size = saveData->activeTransitions->size;
                unsigned end = stateDataSet.usActiveTransitionInfoArrayIndex + stateDataSet.usNumActiveTransitions;
                end = end < size ? end : size;
                hkbStateMachine::ProspectiveTransitionInfo prospectiveTransition;
                bool hadGlobalTransition = false;
                for (unsigned i = stateDataSet.usActiveTransitionInfoArrayIndex; i < end; ++i) {
                    const BShkbUtils::SavedActiveTransitionInfo& saved = (*saveData->activeTransitions)[i];
                    prospectiveTransition.m_toStateId = swapped ?
                        GetIDFromIdentifier(*root, arStateMachine, saved.ToStateIdentifier, saved.ToStateName) :
                        GetIDFromIDAndName(arStateMachine, saved.iToStateID, saved.ToStateName);
                    short stateMachineTransitionHeld = saved.sStateMachineTransitionHeldID;
                    if (saved.StateMachineTransitionHeldIdentifier.ulIdentifier && saved.bGlobalTransition) {
                        stateMachineTransitionHeld += GetSubgraphNodeIDPrefix(*root, saved.StateMachineTransitionHeldIdentifier);
                        stateMachineTransitionHeld = validateHeldID(*root, saved.StateMachineTransitionHeldName,
                                                                     stateMachineTransitionHeld);
                    }
                    hkbStateMachine::TransitionInfoReference& ref = prospectiveTransition.m_transitionInfoReference;
                    hkbStateMachine::TransitionInfoReference& effect = prospectiveTransition.m_transitionInfoReferenceForTE;
                    ref.m_stateMachineId = stateMachineTransitionHeld;
                    effect.m_stateMachineId = stateMachineTransitionHeld;

                    int fromID;
                    if (saved.sFromStateIndex > 0 && saved.sFromStateIndex < arStateMachine.m_states.getSize())
                        fromID = arStateMachine.m_states[saved.sFromStateIndex]->m_stateId;
                    else
                        fromID = -1;
                    fromID = swapped ? GetIDFromIdentifier(*root, arStateMachine, saved.FromStateIdentifier, saved.FromStateName) :
                                       GetIDFromIDAndName(arStateMachine, fromID, saved.FromStateName);
                    if (saved.sFromStateIndex != -1 && fromID != -1)
                        ref.m_fromStateIndex = static_cast<short>(hkbStateMachine_getStateIndex(&arStateMachine, fromID));
                    else
                        ref.m_fromStateIndex = -1;
                    effect.m_fromStateIndex = ref.m_fromStateIndex;
                    ref.m_transitionIndex = saved.usTransitionIndex;
                    effect.m_transitionIndex = saved.usTransitionIndex;
                    if (prospectiveTransition.m_toStateId == -1 ||
                        (saved.sFromStateIndex != -1 && ref.m_fromStateIndex == -1))
                        continue;

                    int count = arStateMachine.m_activeTransitions.getSize();
                    if (arStateMachine.m_currentStateId != fromID && fromID != -1) {
                        if (i != stateDataSet.usActiveTransitionInfoArrayIndex)
                            hkbBehaviorGraph_requestUpdateActiveNodes(root, arContext, &arStateMachine, true);
                        BShkbUtils_SetStateOfStateMachine(arContext, arStateMachine, fromID);
                    }
                    effect = ref;
                    hkbStateMachine* source = machineTemplate;
                    const hkArray<hkbStateMachine::TransitionInfo>* transitions = 0;
                    if (ref.m_fromStateIndex == -1) {
                        if (stateMachineTransitionHeld != -1)
                            source = root->m_globalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(
                                static_cast<unsigned short>(stateMachineTransitionHeld), 0);
                        transitions = source ? source->getTransitionsFromAnyState() : 0;
                    } else if (fromID != -1) {
                        hkbStateMachine::StateInfo* from = arStateMachine.m_states[hkbStateMachine_getStateIndex(&arStateMachine, fromID)];
                        transitions = from->m_transitions ? &from->m_transitions->m_transitions : 0;
                    }
                    hkbBehaviorGraph* transitionBehavior = 0;
                    if (transitions && source) {
                        ValidateTransitionIndex(*root, *source, *transitions, saved.EventName, prospectiveTransition.m_toStateId,
                                      *eventToID, ref.m_transitionIndex);
                        if (ref.m_transitionIndex >= 0 && ref.m_transitionIndex < transitions->getSize()) {
                            if (saved.bGlobalTransition) {
                                if (ref.m_stateMachineId != -1) {
                                    hkbBehaviorGraph::GlobalTransitionData* global = root->m_globalTransitionData;
                                    if (global) {
                                        hkbStateMachine* target = global->m_idToStateMachineTemplateMap.getWithDefault(
                                            static_cast<unsigned short>(ref.m_stateMachineId), 0);
                                        if (target) {
                                            int index = global->m_stateMachineTemplateToIndexMap.getWithDefault(target, -1);
                                            if (index >= 0 && index < global->m_stateMachineInfos.getSize()) {
                                                hkbBehaviorGraph::StateMachineInfo* info = &global->m_stateMachineInfos[index];
                                                if (info) {
                                                    hkbBehaviorGraph_processGlobalTransition(root, arContext, info, ref.m_transitionIndex);
                                                    transitionBehavior = info->m_behaviorTemplate ?
                                                        static_cast<hkbBehaviorGraph*>(hkbBehaviorGraph_getNodeClone(root, info->m_behaviorTemplate)) : root;
                                                    hadGlobalTransition = true;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    hkbStateMachine_beginGlobalTransition(&arStateMachine, arContext, prospectiveTransition);
                                }
                            } else {
                                hkbStateMachine_beginTransition(&arStateMachine, arContext, prospectiveTransition, false, false);
                            }
                        }
                    }
                    if (count + 1 == arStateMachine.m_activeTransitions.getSize()) {
                        hkbNode* clone = hkbBehaviorGraph_getNodeClone(root, arStateMachine.m_activeTransitions[count].m_transitionEffect);
                        if (clone) {
                            if (transitionBehavior)
                                current.m_behavior = transitionBehavior;
                            BShkbUtils_CopyVariablesToMembersToNode(*clone, arContext);
                            if (transitionBehavior)
                                current.m_behavior = behavior;
                            if (clone->m_type == 0x30) {
                                hkbBlendingTransitionEffect* blend = static_cast<hkbBlendingTransitionEffect*>(clone);
                                blend->m_timeInTransition = saved.TimeInTransition;
                                blend->m_timeRemaining = blend->m_duration - blend->m_timeInTransition;
                                blend->m_toGeneratorSelfTranstitionMode = !saved.bApplySelfTransition;
                            } else if (clone->m_type == 0x31) {
                                hkbGeneratorTransitionEffect* generator = static_cast<hkbGeneratorTransitionEffect*>(clone);
                                generator->m_toGeneratorSelfTransitionMode = !saved.bApplySelfTransition;
                                ContextCopy context(arContext);
                                updateActiveNodes(root, context.get());
                                hkbGeneratorTransitionEffect_SetTimeInTransition(generator, saved.TimeInTransition);
                            }
                        }
                    }
                }
                if (arStateMachine.m_currentStateId != stateID) {
                    BShkbUtils_SetStateOfStateMachine(arContext, arStateMachine, stateID);
                } else if (arContext.m_eventTriggeredTransition || wasTransitioning) {
                    hkbBehaviorGraph_requestUpdateActiveNodes(root, arContext, &arStateMachine, true);
                    if (hadGlobalTransition) {
                        ContextCopy context(arContext);
                        updateActiveNodes(root, context.get());
                    }
                }
                ApplyIntervalSaveInformation(*behavior, arStateMachine, *saveData->intervals,
                              stateDataSet.usIntervalTransitionInfoArrayIndex, stateDataSet.usNumIntervalTransitions);
            } else if (wasTransitioning) {
                hkbBehaviorGraph_requestUpdateActiveNodes(root, arContext, &arStateMachine, true);
            }
        } else if (hkbBehaviorGraph_getNodeTemplate(root, &arStateMachine) != &BSBehaviorGraphSwapUtils_GetTemplateStateMachine()) {
            BShkbUtils_CopyVariablesToMembersToNode(arStateMachine, arContext);
            if (behavior && arStateMachine.m_currentStateId != arStateMachine.m_startStateId)
                BShkbUtils_SetStateOfStateMachine(arContext, arStateMachine, arStateMachine.m_startStateId);
            else if (wasTransitioning)
                hkbBehaviorGraph_requestUpdateActiveNodes(root, arContext, &arStateMachine, true);
        }
    }
    current.m_behavior = behavior;
    return false;
}
}
