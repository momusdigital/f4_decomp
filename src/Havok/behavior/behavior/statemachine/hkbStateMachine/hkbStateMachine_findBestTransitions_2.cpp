#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "shared/hkbEvent.h"
#include "types/hkbCustomIdSelector.h"
#include "types/hkbEventPayload.h"
#include "types/hkbBehaviorGraphData.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "types/hkbSymbolIdMap.h"

// src: PC_PDB_2019 layouts of hkbStateMachine, hkbBehaviorGraph and hkbContext; other members by offset

class hkbStateMachine;

class hkbNode : public hkReferencedObject
{
public:
    hkUint64 unk10;
    hkUint64 unk18;
    hkUint64 unk20;
    hkUint64 unk28;
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
};

class hkbGenerator : public hkbNode
{
public:
    hkUint64 unk50;
    hkUint64 unk58;
    hkUint64 unk60;
    hkUint64 unk68;
    hkUint64 unk70;
    hkUint64 unk78;
    hkUint64 unk80;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct GlobalTransitionData : public hkReferencedObject
    {
        hkUint64 unk10;
        hkUint64 unk18;
        hkUint64 unk20;
        hkUint64 unk28;
        hkUint64 unk30;
        hkUint64 unk38;
        hkUint64 unk40;
        hkUint64 unk48;
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachineMap;
    };

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkUint16, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkUint64 unk10;
    hkUint64 unk18;
    hkUint64 unk20;
    hkUint64 unk28;
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    hkUint64 unk58;
    hkUint64 unk60;
    hkUint64 unk68;
    hkUint64 unk70;
    hkUint64 unk78;
    hkbBehaviorGraph* m_behaviorGraph;
};


template <typename T>
class hkLocalBuffer // Q14: the SDK's stack buffer (Common/Base/Container/LocalArray/hkLocalBuffer.h)
{
public:
    hkLocalBuffer(int capacity) : m_localMemory(hkAllocateStack<T>(capacity)), m_capacity(capacity) {}
    ~hkLocalBuffer() { hkDeallocateStack<T>(m_localMemory, m_capacity); }
    T& operator[](int i) { return m_localMemory[i]; }
    T* begin() { return m_localMemory; }

protected:
    T* m_localMemory;
    int m_capacity;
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

    struct TransitionInfo
    {
        enum TransitionFlags
        {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2
        };
        enum InternalFlagBits
        {
            FLAG_INTERNAL_IN_TRIGGER_INTERVAL = 1,
            FLAG_INTERNAL_IN_INITIATE_INTERVAL = 2
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        void* m_transition;
        void* m_condition;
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
        hkArray<TransitionInfo> m_transitions;
        hkBool m_hasEventlessTransitions;
        hkBool m_hasTimeBoundedTransitions;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkBool isValid() const { return m_transitionIndex >= 0; }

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

    class StateInfo : public hkReferencedObject
    {
    public:
        hkUint64 unk10;
        hkUint64 unk18;
        hkUint64 unk20;
        hkUint64 unk28;
        hkArray<void*> m_listeners;
        void* m_enterNotifyEvents;
        void* m_exitNotifyEvents;
        TransitionInfoArray* m_transitions;
        hkbGenerator* m_generator;
        const char* m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
        hkBool m_hasEventlessTransitions;
    };

    int getCurrentStateIndex() const { return m_sCurrentStateIndexAndEntered >> 1; } // Q14: current state index from the packed index-and-entered word

    // Q14: transition lookup by reference (wildcard arrays of this or another state machine, or a state's own array)
    __forceinline TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& rootBehavior, const TransitionInfoReference& tif) const
    {
        if (tif.m_fromStateIndex == -1)
        {
            const hkbStateMachine* sm = (tif.m_stateMachineId == -1)
                                            ? this
                                            : rootBehavior.m_globalTransitionData->m_idToStateMachineMap.getWithDefault(tif.m_stateMachineId, nullptr);
            return &sm->m_wildcardTransitions->m_transitions[tif.m_transitionIndex];
        }
        return &m_states[tif.m_fromStateIndex]->m_transitions->m_transitions[tif.m_transitionIndex];
    }

    const hkUint8& getTransitionFlags(const TransitionInfoReference& tif) const // Q14: internal flags of a referenced transition
    {
        return (tif.m_fromStateIndex == -1) ? m_wildcardTransitionFlags[tif.m_transitionIndex]
                                            : m_transitionFlags[tif.m_transitionIndex];
    }

    int getStateIndex(int stateId) const;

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
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<hkUint64> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkUint64> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    hkUint16 m_sCurrentStateIndexAndEntered;

private:
    hkbStateMachine* getNestedStateMachineTemplate(const hkbBehaviorGraph& behaviorGraph, int currentStateIndex);
    void findValidTransitions(const hkbStateMachine* currentNestedStateMachine, int eventId, int fromStateId,
                              int toStateId, bool ignoreEvents, bool ignoreToState, const hkbContext& context,
                              hkArray<TransitionInfoReference>& transitions);
    void findBestTransitions(const hkbStateMachine* currentNestedStateMachine, hkInt16 fromStateIndex, int eventId,
                             int toStateId, bool ignoreEvents, bool ignoreToState, bool fromAnyState,
                             const hkbContext& context, hkArray<TransitionInfoReference>& transitionsOut);
    int getRandomState(const int* const stateIndices, int numStates, const hkbBehaviorGraph& behaviorGraph);
    void findBestTransitions(const hkbBehaviorGraph& behaviorGraph, int eventId, int fromStateId, int toStateId,
                             bool ignoreEvents, bool ignoreToState, hkbSymbolIdMap* eventIdMap,
                             const hkbContext& context, hkArray<ProspectiveTransitionInfo>& ptis);
};

// src: PC_PDB_2019 0x14189cb10
void hkbStateMachine::findBestTransitions(const hkbBehaviorGraph& behaviorGraph, int eventId, int fromStateId,
                                          int toStateId, bool ignoreEvents, bool ignoreToState,
                                          hkbSymbolIdMap* eventIdMap, const hkbContext& context,
                                          hkArray<ProspectiveTransitionInfo>& ptis)
{
    hkbStateMachine* currentNestedStateMachine = getNestedStateMachineTemplate(behaviorGraph, getCurrentStateIndex());
    if (currentNestedStateMachine)
    {
    int __kp0_s0 = 0; (void)__kp0_s0;
    int __kp1_s0 = 0; (void)__kp1_s0;
    int __kp2_s0 = 0; (void)__kp2_s0;
    int __kp3_s0 = 0; (void)__kp3_s0;
    int __kp4_s0 = 0; (void)__kp4_s0;
    int __kp5_s0 = 0; (void)__kp5_s0;
    int __kp6_s0 = 0; (void)__kp6_s0;
    int __kp7_s0 = 0; (void)__kp7_s0;
    int __kp8_s0 = 0; (void)__kp8_s0;
    int __kp9_s0 = 0; (void)__kp9_s0;
    int __kp10_s0 = 0; (void)__kp10_s0;
    int __kp11_s0 = 0; (void)__kp11_s0;
    int __kp12_s0 = 0; (void)__kp12_s0;
    int __kp13_s0 = 0; (void)__kp13_s0;
    int __kp14_s0 = 0; (void)__kp14_s0;
    int __kp15_s0 = 0; (void)__kp15_s0;
    int __kp16_s0 = 0; (void)__kp16_s0;
    int __kp17_s0 = 0; (void)__kp17_s0;
    int __kp18_s0 = 0; (void)__kp18_s0;
    int __kp19_s0 = 0; (void)__kp19_s0;
    int __kp20_s0 = 0; (void)__kp20_s0;
    int __kp21_s0 = 0; (void)__kp21_s0;
    int __kp22_s0 = 0; (void)__kp22_s0;
    int __kp23_s0 = 0; (void)__kp23_s0;
    int __kp24_s0 = 0; (void)__kp24_s0;
    int __kp25_s0 = 0; (void)__kp25_s0;
    int __kp26_s0 = 0; (void)__kp26_s0;
    int __kp27_s0 = 0; (void)__kp27_s0;
    int __kp28_s0 = 0; (void)__kp28_s0;
    int __kp29_s0 = 0; (void)__kp29_s0;
    int __kp30_s0 = 0; (void)__kp30_s0;
    int __kp31_s0 = 0; (void)__kp31_s0;
    int __kp32_s0 = 0; (void)__kp32_s0;
    int __kp33_s0 = 0; (void)__kp33_s0;
    int __kp34_s0 = 0; (void)__kp34_s0;
    int __kp35_s0 = 0; (void)__kp35_s0;
    int __kp36_s0 = 0; (void)__kp36_s0;
    int __kp37_s0 = 0; (void)__kp37_s0;
    int __kp38_s0 = 0; (void)__kp38_s0;
    int __kp39_s0 = 0; (void)__kp39_s0;
    int __kp40_s0 = 0; (void)__kp40_s0;
    int __kp41_s0 = 0; (void)__kp41_s0;
    int __kp42_s0 = 0; (void)__kp42_s0;
    int __kp43_s0 = 0; (void)__kp43_s0;
    int __kp44_s0 = 0; (void)__kp44_s0;
    int __kp45_s0 = 0; (void)__kp45_s0;
    int __kp46_s0 = 0; (void)__kp46_s0;
    int __kp47_s0 = 0; (void)__kp47_s0;
    int __kp48_s0 = 0; (void)__kp48_s0;
    int __kp49_s0 = 0; (void)__kp49_s0;
    int __kp50_s0 = 0; (void)__kp50_s0;
    int __kp51_s0 = 0; (void)__kp51_s0;
    int __kp52_s0 = 0; (void)__kp52_s0;
    int __kp53_s0 = 0; (void)__kp53_s0;
    int __kp54_s0 = 0; (void)__kp54_s0;
    int __kp55_s0 = 0; (void)__kp55_s0;
    int __kp56_s0 = 0; (void)__kp56_s0;
    int __kp57_s0 = 0; (void)__kp57_s0;
    int __kp58_s0 = 0; (void)__kp58_s0;
    int __kp59_s0 = 0; (void)__kp59_s0;
    int __kp60_s0 = 0; (void)__kp60_s0;
    int __kp61_s0 = 0; (void)__kp61_s0;
    int __kp62_s0 = 0; (void)__kp62_s0;
    int __kp63_s0 = 0; (void)__kp63_s0;
    int __kp64_s0 = 0; (void)__kp64_s0;
    int __kp65_s0 = 0; (void)__kp65_s0;
    int __kp66_s0 = 0; (void)__kp66_s0;
    int __kp67_s0 = 0; (void)__kp67_s0;
    int __kp68_s0 = 0; (void)__kp68_s0;
    int __kp69_s0 = 0; (void)__kp69_s0;
    int __kp70_s0 = 0; (void)__kp70_s0;
    int __kp71_s0 = 0; (void)__kp71_s0;
    int __kp72_s0 = 0; (void)__kp72_s0;
    int __kp73_s0 = 0; (void)__kp73_s0;
    int __kp74_s0 = 0; (void)__kp74_s0;
    int __kp75_s0 = 0; (void)__kp75_s0;
    int __kp76_s0 = 0; (void)__kp76_s0;
    int __kp77_s0 = 0; (void)__kp77_s0;
    int __kp78_s0 = 0; (void)__kp78_s0;
    int __kp79_s0 = 0; (void)__kp79_s0;
    int __kp80_s0 = 0; (void)__kp80_s0;
    int __kp81_s0 = 0; (void)__kp81_s0;
    int __kp82_s0 = 0; (void)__kp82_s0;
    int __kp83_s0 = 0; (void)__kp83_s0;
    int __kp84_s0 = 0; (void)__kp84_s0;
    int __kp85_s0 = 0; (void)__kp85_s0;
    int __kp86_s0 = 0; (void)__kp86_s0;
    int __kp87_s0 = 0; (void)__kp87_s0;
    int __kp88_s0 = 0; (void)__kp88_s0;
    int __kp89_s0 = 0; (void)__kp89_s0;
    int __kp90_s0 = 0; (void)__kp90_s0;
    int __kp91_s0 = 0; (void)__kp91_s0;
    int __kp92_s0 = 0; (void)__kp92_s0;
    int __kp93_s0 = 0; (void)__kp93_s0;
    int __kp94_s0 = 0; (void)__kp94_s0;
    int __kp95_s0 = 0; (void)__kp95_s0;
    int __kp96_s0 = 0; (void)__kp96_s0;
    int __kp97_s0 = 0; (void)__kp97_s0;
    int __kp98_s0 = 0; (void)__kp98_s0;
    int __kp99_s0 = 0; (void)__kp99_s0;
    int __kp100_s0 = 0; (void)__kp100_s0;
    int __kp101_s0 = 0; (void)__kp101_s0;
    int __kp102_s0 = 0; (void)__kp102_s0;
    int __kp103_s0 = 0; (void)__kp103_s0;
    int __kp104_s0 = 0; (void)__kp104_s0;
    int __kp105_s0 = 0; (void)__kp105_s0;
    int __kp106_s0 = 0; (void)__kp106_s0;
    int __kp107_s0 = 0; (void)__kp107_s0;
    int __kp108_s0 = 0; (void)__kp108_s0;
    int __kp109_s0 = 0; (void)__kp109_s0;
    int __kp110_s0 = 0; (void)__kp110_s0;
    int __kp111_s0 = 0; (void)__kp111_s0;
    int __kp112_s0 = 0; (void)__kp112_s0;
    int __kp113_s0 = 0; (void)__kp113_s0;
    int __kp114_s0 = 0; (void)__kp114_s0;
    int __kp115_s0 = 0; (void)__kp115_s0;
    int __kp116_s0 = 0; (void)__kp116_s0;
    int __kp117_s0 = 0; (void)__kp117_s0;
    int __kp118_s0 = 0; (void)__kp118_s0;
    int __kp119_s0 = 0; (void)__kp119_s0;
    int __kp120_s0 = 0; (void)__kp120_s0;
    int __kp121_s0 = 0; (void)__kp121_s0;
    int __kp122_s0 = 0; (void)__kp122_s0;
    int __kp123_s0 = 0; (void)__kp123_s0;
    int __kp124_s0 = 0; (void)__kp124_s0;
    int __kp125_s0 = 0; (void)__kp125_s0;
    int __kp126_s0 = 0; (void)__kp126_s0;
    int __kp127_s0 = 0; (void)__kp127_s0;
    int __kp128_s0 = 0; (void)__kp128_s0;
    int __kp129_s0 = 0; (void)__kp129_s0;
    int __kp130_s0 = 0; (void)__kp130_s0;
    int __kp131_s0 = 0; (void)__kp131_s0;
    int __kp132_s0 = 0; (void)__kp132_s0;
    int __kp133_s0 = 0; (void)__kp133_s0;
    int __kp134_s0 = 0; (void)__kp134_s0;
    int __kp135_s0 = 0; (void)__kp135_s0;
    int __kp136_s0 = 0; (void)__kp136_s0;
    int __kp137_s0 = 0; (void)__kp137_s0;
    int __kp138_s0 = 0; (void)__kp138_s0;
    int __kp139_s0 = 0; (void)__kp139_s0;
    int __kp140_s0 = 0; (void)__kp140_s0;
    int __kp141_s0 = 0; (void)__kp141_s0;
    int __kp142_s0 = 0; (void)__kp142_s0;
    int __kp143_s0 = 0; (void)__kp143_s0;
    int __kp144_s0 = 0; (void)__kp144_s0;
    int __kp145_s0 = 0; (void)__kp145_s0;
    int __kp146_s0 = 0; (void)__kp146_s0;
    int __kp147_s0 = 0; (void)__kp147_s0;
    int __kp148_s0 = 0; (void)__kp148_s0;
    int __kp149_s0 = 0; (void)__kp149_s0;
    int __kp150_s0 = 0; (void)__kp150_s0;
    int __kp151_s0 = 0; (void)__kp151_s0;
    int __kp152_s0 = 0; (void)__kp152_s0;
    int __kp153_s0 = 0; (void)__kp153_s0;
    int __kp154_s0 = 0; (void)__kp154_s0;
    int __kp155_s0 = 0; (void)__kp155_s0;
    int __kp156_s0 = 0; (void)__kp156_s0;
    int __kp157_s0 = 0; (void)__kp157_s0;
    int __kp158_s0 = 0; (void)__kp158_s0;
    int __kp159_s0 = 0; (void)__kp159_s0;
    int __kp160_s0 = 0; (void)__kp160_s0;
    int __kp161_s0 = 0; (void)__kp161_s0;
    int __kp162_s0 = 0; (void)__kp162_s0;
    int __kp163_s0 = 0; (void)__kp163_s0;
    int __kp164_s0 = 0; (void)__kp164_s0;
    int __kp165_s0 = 0; (void)__kp165_s0;
    int __kp166_s0 = 0; (void)__kp166_s0;
    int __kp167_s0 = 0; (void)__kp167_s0;
    int __kp168_s0 = 0; (void)__kp168_s0;
    int __kp169_s0 = 0; (void)__kp169_s0;
    int __kp170_s0 = 0; (void)__kp170_s0;
    int __kp171_s0 = 0; (void)__kp171_s0;
    int __kp172_s0 = 0; (void)__kp172_s0;
    int __kp173_s0 = 0; (void)__kp173_s0;
    int __kp174_s0 = 0; (void)__kp174_s0;
    int __kp175_s0 = 0; (void)__kp175_s0;
    int __kp176_s0 = 0; (void)__kp176_s0;
    int __kp177_s0 = 0; (void)__kp177_s0;
    int __kp178_s0 = 0; (void)__kp178_s0;
    int __kp179_s0 = 0; (void)__kp179_s0;
    int __kp180_s0 = 0; (void)__kp180_s0;
    int __kp181_s0 = 0; (void)__kp181_s0;
    int __kp182_s0 = 0; (void)__kp182_s0;
    int __kp183_s0 = 0; (void)__kp183_s0;
    int __kp184_s0 = 0; (void)__kp184_s0;
    int __kp185_s0 = 0; (void)__kp185_s0;
    int __kp186_s0 = 0; (void)__kp186_s0;
    int __kp187_s0 = 0; (void)__kp187_s0;
    int __kp188_s0 = 0; (void)__kp188_s0;
    int __kp189_s0 = 0; (void)__kp189_s0;
    int __kp190_s0 = 0; (void)__kp190_s0;
    int __kp191_s0 = 0; (void)__kp191_s0;
        currentNestedStateMachine = static_cast<hkbStateMachine*>(behaviorGraph.getNodeClone(currentNestedStateMachine));
    }

    const hkbBehaviorGraph* rootBehavior = context.m_rootBehavior;
    if (!rootBehavior)
    {
        rootBehavior = context.m_character->m_behaviorGraph;
    }

    if (eventId != -1 && eventId == m_randomTransitionEventId)
    {
        hkArray<TransitionInfoReference> transitions;
        findValidTransitions(currentNestedStateMachine, eventId, fromStateId, toStateId, ignoreEvents, ignoreToState,
                             context, transitions);

        if (!transitions.isEmpty())
        {
            hkLocalBuffer<int> stateIndices(transitions.getSize());
            for (int i = 0; i < transitions.getSize(); i++)
            {
                stateIndices[i] = getStateIndex(getTransitionInfo(*rootBehavior, transitions[i])->m_toStateId);
            }

            int randomIndex = getRandomState(stateIndices.begin(), transitions.getSize(), behaviorGraph);

            ProspectiveTransitionInfo& pti = ptis.expandOne();
            pti.m_transitionInfoReference = transitions[randomIndex];
            pti.m_transitionInfoReferenceForTE = transitions[randomIndex];
            pti.m_toStateId = getTransitionInfo(*rootBehavior, transitions[randomIndex])->m_toStateId;
        }
    }
    else
    {
        const int fromStateIndex = getStateIndex(fromStateId);

        hkArray<TransitionInfoReference> tif1s;
        if (ignoreEvents || eventId != -1 || m_states[fromStateIndex]->m_hasEventlessTransitions)
        {
            findBestTransitions(currentNestedStateMachine, static_cast<hkInt16>(fromStateIndex), eventId, toStateId,
                                ignoreEvents, ignoreToState, false, context, tif1s);
        }

        hkArray<TransitionInfoReference> tif2s;
        if (ignoreEvents || eventId != -1 || m_hasEventlessWildcardTransitions)
        {
            findBestTransitions(currentNestedStateMachine, -1, eventId, toStateId, ignoreEvents, ignoreToState, true,
                                context, tif2s);
        }

        ProspectiveTransitionInfo pti;

        hkBool tif1IsReady = tif1s.getSize() > 0 &&
                             (!(getTransitionInfo(*rootBehavior, tif1s[0])->m_flags & TransitionInfo::FLAG_USE_INITIATE_INTERVAL) ||
                              (getTransitionFlags(tif1s[0]) & TransitionInfo::FLAG_INTERNAL_IN_INITIATE_INTERVAL));
        hkBool tif2IsReady = tif2s.getSize() > 0 &&
                             (!(getTransitionInfo(*rootBehavior, tif2s[0])->m_flags & TransitionInfo::FLAG_USE_INITIATE_INTERVAL) ||
                              (getTransitionFlags(tif2s[0]) & TransitionInfo::FLAG_INTERNAL_IN_INITIATE_INTERVAL));

        TransitionInfoReference tif;
        if (tif1IsReady)
        {
            if (tif2IsReady)
            {
                if (getTransitionInfo(*rootBehavior, tif1s[0])->m_priority >= getTransitionInfo(*rootBehavior, tif2s[0])->m_priority)
                {
                    tif = tif1s[0];
                }
                else
                {
                    tif = tif2s[0];
                }
            }
            else
            {
                tif = tif1s[0];
            }
        }
        else if (tif2IsReady)
        {
            tif = tif2s[0];
        }

        if (tif.isValid())
        {
            pti.m_transitionInfoReference = tif;
            pti.m_transitionInfoReferenceForTE = tif;
            pti.m_toStateId = getTransitionInfo(*rootBehavior, tif)->m_toStateId;
            ptis.pushBack(pti);
        }
        else
        {
            hkBool useTif1s = tif1s.getSize() > 0;
            if (useTif1s && tif2s.getSize() > 0)
            {
                useTif1s = getTransitionInfo(*rootBehavior, tif1s[0])->m_priority >= getTransitionInfo(*rootBehavior, tif2s[0])->m_priority;
            }

            if (useTif1s)
            {
                ptis.setSize(tif1s.getSize());
                for (int i = 0; i < tif1s.getSize(); i++)
                {
                    ptis[i].m_transitionInfoReference = tif1s[i];
                    ptis[i].m_transitionInfoReferenceForTE = tif1s[i];
                    ptis[i].m_toStateId = getTransitionInfo(*rootBehavior, tif1s[i])->m_toStateId;
                }
            }
            else
            {
                ptis.setSize(tif2s.getSize());
                for (int i = 0; i < tif2s.getSize(); i++)
                {
                    ptis[i].m_transitionInfoReference = tif2s[i];
                    ptis[i].m_transitionInfoReferenceForTE = tif2s[i];
                    ptis[i].m_toStateId = getTransitionInfo(*rootBehavior, tif2s[i])->m_toStateId;
                }
            }
        }
    }
}
