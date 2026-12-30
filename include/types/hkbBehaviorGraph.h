// hkbBehaviorGraph: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbGenerator.h"

class hkPseudoRandomGenerator;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;
class hkbBehaviorGraphData;
class hkbBehaviorGraphInternalState;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbEventQueue;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableValueSet;

class hkbBehaviorGraph : public hkbGenerator
{
public:
    virtual ~hkbBehaviorGraph();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void deactivate(const hkbContext &);
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    void generate(const hkbContext &, hkbGeneratorOutput &, bool, float, bool);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    hkbBehaviorGraph *cloneShallow(hkbGenerator *);
    hkbBehaviorGraph *cloneDeep(bool, bool, bool, hkVtableClassRegistry *, hkTypeInfoRegistry *, hkbGenerator *, void *);
    bool isActive(const hkbNode *) const;
    bool isActive() const;
    void setRootGenerator(hkbGenerator *);
    void handleEvents(const hkbContext &, hkbEventQueue &);
    hkbBehaviorGraphData *getData() const;
    void setData(hkbBehaviorGraphData *);
    void initVariablesBeforeActivate();
    hkbVariableValueSet *accessVariableValues();
    int getNumCharacterProperties() const;
    hkbSymbolIdMap *getEventIdMap() const;
    void setEventIdMap(hkbSymbolIdMap *);
    void setAttributeIdMap(hkbSymbolIdMap *);
    void setVariableIdMap(hkbSymbolIdMap *);
    void setCharacterPropertyIdMap(hkbSymbolIdMap *);
    int getInternalEventId(int) const;
    int getMirroredExternalEventId(int) const;
    void setActiveGeneratorLocalTime(const hkbContext &, hkbGenerator *, float);
    bool startEchoOnSubgraph(float, hkbGenerator *);
    bool startEchoOnSubStateMachines(float, hkbGenerator *, hkbGenerator *);
    const hkbGeneratorSyncInfo &getSyncInfoIsCloneIffIsTransitionEffect(const hkbGenerator *) const;
    hkbNode *getNodeClone(hkbNode *) const;
    hkbNode *getOrCreateNodeClone(const hkbContext &, hkbNode *, bool);
    hkbStateListener *getOrCreateStateListenerClone(hkbStateListener *);
    void deleteNodeClone(hkbNode *) const;
    hkbNode *getNodeTemplate(const hkbNode *) const;
    void setStateOfStateMachine(hkbBehaviorGraph *, hkbStateMachine *, int, const hkbContext &, bool, bool, bool);
    void initializeGlobalTransitionData();
    void setGlobalTransitionData(void *);
    void *getGlobalTransitionData() const;
    hkPseudoRandomGenerator *getPseudoRandomGenerator() const;
    void computeUniqueNodeIds(int &);
    unsigned short getUniqueIdForTransitionEffect();
    unsigned short getDynamicChildNodeId(const hkbNode *);
    void getInternalStateOfGraph(hkbBehaviorGraphInternalState &);
    void activateWithInternalState(const hkbContext &, const hkbBehaviorGraphInternalState &);
    void requestUpdateActiveNodes(const hkbContext &, hkbNode *, bool);
    int computeCheckSumOfActiveNodeIds() const;
    void initializeGlobalTransitionDataFromGenerator(hkbGenerator &, hkbBehaviorGraph &, int, int, bool);
    static void traverseActiveStates(const hkbContext &, hkbNode *, bool);
    void clearAllJobs();
    void handleEventInternal(const hkbContext &, const hkbEvent);
    void updateActiveNodes(const hkbContext &, void *);
    void processGlobalTransitions(const hkbContext &, const hkbEvent);
    void processEventlessGlobalTransitions(const hkbContext &);
    bool processGlobalTransition(const hkbContext &, void *, int);
    void copyVariablesToMembersRoot(const hkbContext &, bool, bool);
    void computeTimestepForActiveNodes(const float, float *);
    void discardUnusedStateListenerClones();
    void cleanupOrphanedNodes();
    void deleteOnDeactivate();
    void updateSyncOnActiveNodes(const hkbContext &);
    void initCachedIdMaps(hkbCharacter &, hkbBehaviorGraph &);
    void setActiveGeneratorLocalTimeInternal(const hkbContext &, hkbNodeInfo &, float);
    void addRootNodeReference(const hkbContext &, hkbNode *);
    void removeRootNodeReference(const hkbContext &, hkbNode *);
    hkbNode *addNodeReference(const hkbContext &, hkbNode *, bool);
    void removeNodeReference(const hkbContext &, hkbNode *);
    void requestUpdateActiveNodesInternal(const hkbContext &, hkbNode *, bool);

    uint8_t m_variableMode[0x1];   // hkEnum<enum hkbBehaviorGraph::VariableMode,signed char>, 0x88
    __declspec(align(8)) uint8_t m_uniqueIdPool[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x90
    void *m_idToStateMachineTemplateMap;   // hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> *, 0xa0
    __declspec(align(8)) uint8_t m_mirroredExternalIdMap[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0xa8
    hkPseudoRandomGenerator *m_pseudoRandomGenerator;   // 0xb8
    __declspec(align(8)) uint8_t m_rootGenerator[0x8];   // hkRefPtr<hkbGenerator>, 0xc0
    __declspec(align(8)) uint8_t m_data[0x8];   // hkRefPtr<hkbBehaviorGraphData>, 0xc8
    __declspec(align(8)) uint8_t m_template[0x8];   // hkRefPtr<hkbBehaviorGraph>, 0xd0
    hkbGenerator *m_rootGeneratorClone;   // 0xd8
    void *m_activeNodes;   // hkArray<hkbNodeInfo *,hkContainerHeapAllocator> *, 0xe0
    __declspec(align(8)) uint8_t m_globalTransitionData[0x8];   // hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, 0xe8
    __declspec(align(8)) uint8_t m_eventIdMap[0x8];   // hkRefPtr<hkbSymbolIdMap>, 0xf0
    __declspec(align(8)) uint8_t m_attributeIdMap[0x8];   // hkRefPtr<hkbSymbolIdMap>, 0xf8
    __declspec(align(8)) uint8_t m_variableIdMap[0x8];   // hkRefPtr<hkbSymbolIdMap>, 0x100
    __declspec(align(8)) uint8_t m_characterPropertyIdMap[0x8];   // hkRefPtr<hkbSymbolIdMap>, 0x108
    hkbVariableValueSet *m_variableValueSet;   // 0x110
    void *m_nodeTemplateToCloneMap;   // hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator> *, 0x118
    void *m_stateListenerTemplateToCloneMap;   // hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator> *, 0x120
    __declspec(align(8)) uint8_t m_recentlyCreatedClones[0x10];   // hkArray<hkbNode *,hkContainerHeapAllocator>, 0x128
    hkbNodePartitionInfo *m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    __declspec(align(8)) uint8_t m_intermediateOutputSizes[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x148
    __declspec(align(8)) uint8_t m_jobs[0x10];   // hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator>, 0x158
    __declspec(align(8)) uint8_t m_allPartitionMemory[0x10];   // hkArray<void *,hkContainerHeapAllocator>, 0x168
    __declspec(align(8)) uint8_t m_internalToRootVariableIdMap[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x178
    __declspec(align(8)) uint8_t m_internalToCharacterCharacterPropertyIdMap[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x188
    __declspec(align(8)) uint8_t m_internalToRootAttributeIdMap[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setToCloneStateDefault();
    hkbGenerator *getRootGenerator() const;
    int getNumAttributes() const;
    int getNumVariables() const;
    hkbSymbolIdMap *getVariableIdMap() const;
    int getExternalEventId(int) const;
    bool isLinked() const;
    hkbBehaviorGraph *getBehaviorTemplateFromStateMachineTemplate(hkbStateMachine *) const;
    void relinquishUniqueIdForTransitionEffect(unsigned short);
    void publicUpdateActiveNodes(const hkbContext &);
};   // 0x1b0
