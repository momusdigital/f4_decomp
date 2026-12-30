// Functions of Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include "shared/hkStringMapOperations.h"
#include "types/hkbSymbolIdMap.h"
#include "types/hkbSymbolLinker.h"
#include "types/hkClass.h"
#include "types/hkbBehaviorGraphStringData.h"

// @f4 0x1418b1e20  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:100
namespace ns_hkbBehaviorLinkingUtils_allocateBehaviorDataAndStringData {
class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    virtual ~hkbBehaviorGraphStringData();
    virtual const hkClass* getClassType() const;

    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_attributeNames;
    hkArray<hkStringPtr> m_variableNames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkbBehaviorGraphData();
    void setStringData(hkbBehaviorGraphStringData* stringData);
    hkbBehaviorGraphStringData* getStringData() const { return m_stringData.val(); }

private:
    unsigned char m_attributeVariableAndEventData[0x50];
    unsigned char m_initialVariableValues[8];
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

class hkbBehaviorGraph
{
public:
    void setData(hkbBehaviorGraphData* data);
    hkbBehaviorGraphData* getData() const { return m_data.val(); }

private:
    unsigned char m_generatorAndGraphState[0xc8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
};

class hkbBehaviorLinkingUtils
{
public:
    static void allocateBehaviorDataAndStringData(hkbBehaviorGraph& graph);
};

static_assert(sizeof(hkbBehaviorGraphData) == 0x70, "Behavior graph data layout");
static_assert(sizeof(hkbBehaviorGraphStringData) == 0x50, "Behavior graph string data layout");

// src: PC_PDB_2019 0x1418b1e20
void hkbBehaviorLinkingUtils::allocateBehaviorDataAndStringData(hkbBehaviorGraph& behavior)
{
    hkbBehaviorGraphData* data = behavior.getData();
    if (!data) {
        data = new hkbBehaviorGraphData;
        behavior.setData(data);
        data->removeReference();
    }
    if (!data->getStringData()) {
        hkbBehaviorGraphStringData* stringData = new hkbBehaviorGraphStringData;
        data->setStringData(stringData);
        stringData->removeReference();
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_allocateBehaviorDataAndStringData

// @f4 0x1418b1f80  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:125
namespace ns_hkbBehaviorLinkingUtils_linkBehavior {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(hkMemoryAllocator* allocator, void* array, int32_t elementSize);


struct hkbBehaviorGraphData {
    uint8_t unk00[0x68];
    hkbBehaviorGraphStringData* bodies;
};

struct hkbBehaviorGraph;
void hkbBehaviorLinkingUtils_linkBehaviors(hkArray<hkbBehaviorGraph*>* systems, void* a, void* b, void* c, void* d);

struct hkbBehaviorGraph {
    void hkbBehaviorLinkingUtils_linkBehavior(void* a, void* b, void* c, void* d);

    uint8_t unk00[0xc8];
    hkbBehaviorGraphData* world;
};

// Runs the batch operation on this system alone.
void hkbBehaviorGraph::hkbBehaviorLinkingUtils_linkBehavior(void* attributeLinker, void* variableLinker, void* eventLinker, void* characterPropertyLinker) {
    if (world && world->bodies) {
        hkArray<hkbBehaviorGraph*> behaviors;
        behaviors.pushBack(this);
        hkbBehaviorLinkingUtils_linkBehaviors(&behaviors, attributeLinker, variableLinker, eventLinker, characterPropertyLinker);
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehavior

// @f4 0x1418b2070  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:145
namespace ns_hkbBehaviorLinkingUtils_linkBehaviors {
class hkbNode;
class hkbBehaviorGraph;
class hkbSymbolLinker;
class hkbBehaviorGraphStringData;
class hkbSequenceStringData;

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};

struct NodeBehaviorPair {
  hkbNode *m_node;
  const hkbBehaviorGraph *m_behavior;
};

class hkbBehaviorGraphData {
public:
  char m_pad[0x68];
  hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

class hkbNode {
public:
  char m_pad0[0x40];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
};

class hkbSequence : public hkbNode {
public:
  char m_pad1[0xa0 - sizeof(hkbNode)];
  hkRefPtr<hkbSequenceStringData> m_stringData;
};

class hkbBehaviorGraph : public hkbNode {
public:
  char m_pad1[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
  hkbBehaviorGraphData *m_data;
  char m_pad2[0x1ab - 0xd0];
  hkBool m_isLinked;
};

extern void hkbBehaviorLinkingUtils_linkBehaviorAttributes(hkbBehaviorGraph &behavior, hkbSymbolLinker &attributeLinker) throw();
extern void hkbBehaviorLinkingUtils_linkBehaviorVariables(hkbBehaviorGraph &behavior, hkbSymbolLinker &variableLinker) throw();
extern void hkbBehaviorLinkingUtils_linkBehaviorEvents(hkbBehaviorGraph &behavior, hkbSymbolLinker &eventLinker) throw();
extern void hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(hkbBehaviorGraph &behavior, hkbSymbolLinker &characterPropertyLinker) throw();
extern void hkbBehaviorLinkingUtils_linkSubBehavior(hkbBehaviorGraph &rootBehavior, hkbBehaviorGraph &subBehavior,
                          hkbSymbolLinker *attributeLinker, hkbSymbolLinker *variableLinker,
                          hkbSymbolLinker *eventLinker, hkbSymbolLinker *characterPropertyLinker) throw();
extern void hkbUtils_collectNodesLeafFirst(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags,
                          hkArray<NodeBehaviorPair, BehaviorTempAllocator> &nodeInfo) throw();
extern void hkbBehaviorLinkingUtils_linkSequenceVariables(hkbSequence &sequence, hkbSymbolLinker &variableLinker) throw();
extern void hkbBehaviorLinkingUtils_linkSequenceEvents(hkbSequence &sequence, hkbSymbolLinker &eventLinker) throw();

class hkbBehaviorLinkingUtils {
public:
  static void linkBehaviors(hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator> &behaviorsToBeLinked,
                            hkbSymbolLinker *attributeLinker, hkbSymbolLinker *variableLinker,
                            hkbSymbolLinker *eventLinker, hkbSymbolLinker *characterPropertyLinker);
};

// src: PC_PDB_2019 0x1418b2070
void hkbBehaviorLinkingUtils::linkBehaviors(hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator> &behaviorsToBeLinked,
                                            hkbSymbolLinker *attributeLinker, hkbSymbolLinker *variableLinker,
                                            hkbSymbolLinker *eventLinker, hkbSymbolLinker *characterPropertyLinker) {
  hkbBehaviorGraph *rootBehavior = behaviorsToBeLinked[0];
  rootBehavior->m_isLinked = true;
  hkMap<hkUint64, hkUint64> behaviors;
  hkArray<hkbNode *, hkContainerHeapAllocator> sequenceNodes;
  for (int i = 0; i < behaviorsToBeLinked.getSize(); i++) {
    hkArray<NodeBehaviorPair, BehaviorTempAllocator> nodeInfo;
    hkbBehaviorGraph *behavior = behaviorsToBeLinked[i];
    behavior->m_isLinked = true;
    if (i == 0) {
      if (behavior->m_data && behavior->m_data->m_stringData) {
        if (attributeLinker) hkbBehaviorLinkingUtils_linkBehaviorAttributes(*behavior, *attributeLinker);
        if (variableLinker) hkbBehaviorLinkingUtils_linkBehaviorVariables(*behavior, *variableLinker);
        if (eventLinker) hkbBehaviorLinkingUtils_linkBehaviorEvents(*behavior, *eventLinker);
        if (characterPropertyLinker) hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(*behavior, *characterPropertyLinker);
      }
    } else {
      hkbBehaviorLinkingUtils_linkSubBehavior(*rootBehavior, *behavior, attributeLinker, variableLinker, eventLinker, characterPropertyLinker);
    }
    hkbUtils_collectNodesLeafFirst(behavior->m_rootGenerator, 0, 0, nodeInfo);
    behaviors.insert(reinterpret_cast<hkUint64>(behavior), 1);
    for (int j = 0; j < nodeInfo.getSize(); j++) {
      hkbNode *node = nodeInfo[j].m_node;
      const int type = node->m_type;
      if (type == 1) {
        hkbBehaviorGraph *subBehavior = static_cast<hkbBehaviorGraph *>(nodeInfo[j].m_node);
        if (subBehavior && !behaviors.isValid(behaviors.findKey(reinterpret_cast<hkUint64>(subBehavior)))) {
          behaviors.insert(reinterpret_cast<hkUint64>(subBehavior), 1);
          hkbBehaviorLinkingUtils_linkSubBehavior(*rootBehavior, *subBehavior, attributeLinker, variableLinker, eventLinker,
                        characterPropertyLinker);
        }
      } else if (type == 0x62) {
        sequenceNodes.pushBack(nodeInfo[j].m_node);
      }
    }
  }
  for (int k = 0; k < sequenceNodes.getSize(); k++) {
    hkbSequence *sequence = static_cast<hkbSequence *>(sequenceNodes[k]);
    if (sequence && sequence->m_stringData) {
      hkbBehaviorLinkingUtils_linkSequenceVariables(*sequence, *variableLinker);
      hkbBehaviorLinkingUtils_linkSequenceEvents(*sequence, *eventLinker);
    }
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehaviors

// @f4 0x1418b23c0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:484
namespace ns_hkbBehaviorLinkingUtils_linkBehaviorAttributes {




class hkbBehaviorGraphStringData
{
public:
    char pad00[0x20];
    hkArray<hkStringPtr> m_attributeNames;
};

class hkbBehaviorGraphData
{
public:
    char pad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;            // 0x68
};

class hkbBehaviorGraph
{
public:
    void setAttributeIdMap(hkbSymbolIdMap* attributeIdMap);

    char pad00[0xc8];
    hkbBehaviorGraphData* m_data;           // 0xc8
};

class hkbBehaviorLinkingUtils
{
public:
    static void linkBehaviorAttributes(hkbBehaviorGraph& behavior, hkbSymbolLinker& attributeLinker);
};

struct hkRefPtr_hkbSymbolIdMap
{
    explicit hkRefPtr_hkbSymbolIdMap(hkbSymbolIdMap* p) : m_pntr(p) {}
    ~hkRefPtr_hkbSymbolIdMap()
    {
        if (m_pntr)
            m_pntr->removeReference();
    }

    hkbSymbolIdMap* m_pntr;
};

// src: PC_PDB_2019 0x1418b23c0
void hkbBehaviorLinkingUtils::linkBehaviorAttributes(hkbBehaviorGraph& behavior, hkbSymbolLinker& attributeLinker)
{
    hkbBehaviorGraphStringData& names = *behavior.m_data->m_stringData;
    hkbSymbolIdMap* map = attributeLinker.link(names.m_attributeNames.begin(), names.m_attributeNames.getSize());
    hkRefPtr_hkbSymbolIdMap idMap(map);
    behavior.setAttributeIdMap(map);
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkBehaviorAttributes

// @f4 0x1418b26d0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:583
namespace ns_hkbBehaviorLinkingUtils_linkSequenceEvents {






class hkbSymbolIdMap : public hkReferencedObject
{
};

// src: reasoned name
class hkbSequenceStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames; // src: reasoned name
};

class hkbSymbolLinker
{
public:
    // src: PC_PDB_2019 0x1418b1790
    hkbSymbolIdMap* link(const hkStringPtr* symbols, int numSymbols);
};

class hkbSequence
{
public:
    uint64_t unk00; // src: reasoned name
    uint64_t unk08; // src: reasoned name
    uint64_t m_variableBindingSet_m_pntr; // src: reasoned name
    uint64_t m_cachedBindables_m_data; // src: reasoned name
    uint64_t unk20; // src: reasoned name
    uint64_t unk28; // src: reasoned name
    uint64_t m_userData; // src: reasoned name
    uint64_t m_name_m_stringAndFlag; // src: reasoned name
    uint64_t unk40; // src: reasoned name
    uint64_t m_nodeInfo; // src: reasoned name
    uint64_t unk50; // src: reasoned name
    uint64_t m_eventSequencedData_m_data; // src: reasoned name
    uint64_t unk60; // src: reasoned name
    uint64_t m_realVariableSequencedData_m_data; // src: reasoned name
    uint64_t unk70; // src: reasoned name
    uint64_t m_boolVariableSequencedData_m_data; // src: reasoned name
    uint64_t unk80; // src: reasoned name
    uint64_t m_intVariableSequencedData_m_data; // src: reasoned name
    uint64_t unk90; // src: reasoned name
    uint64_t unk98; // src: reasoned name
    hkRefPtr<hkbSequenceStringData> m_stringData; // src: reasoned name
    uint64_t m_variableIdMap_m_pntr; // src: reasoned name
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap; // src: reasoned name
};

class hkbBehaviorLinkingUtils
{
public:
    static void linkSequenceEvents(hkbSequence& sequence, hkbSymbolLinker& linker);
};

// Links the sequence's event names and keeps the resulting id map.
// src: PC_PDB_2019 0x1418b26d0
void hkbBehaviorLinkingUtils::linkSequenceEvents(hkbSequence& sequence, hkbSymbolLinker& eventLinker)
{
    hkRefPtr<hkbSymbolIdMap> eventIdMap;
    eventIdMap.setAndDontIncrementRefCount(eventLinker.link(sequence.m_stringData->m_eventNames.begin(), sequence.m_stringData->m_eventNames.getSize()));
    sequence.m_eventIdMap = eventIdMap;
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkSequenceEvents

// @f4 0x1418b28e0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:597
namespace ns_hkbBehaviorLinkingUtils_unlinkBehavior {
class hkbNode;
class hkbBehaviorGraph;
class hkbSymbolIdMap;
class GlobalTransitionData;

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};

struct NodeBehaviorPair {
  hkbNode *m_node;
  const hkbBehaviorGraph *m_behavior;
};

class hkbNode {
public:
  char m_pad0[0x40];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
};

class hkbBehaviorReferenceGenerator : public hkbNode {
public:
  char m_pad1[0xa8 - sizeof(hkbNode)];
  hkRefPtr<hkReferencedObject> m_firstRef;
  hkRefPtr<hkReferencedObject> m_secondRef;
};

class hkbBehaviorGraph : public hkbNode {
public:
  char m_pad1[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
  char m_pad2[0x1a8 - 0xc8];
  hkUint16 m_linkedState;
  char m_pad3[1];
  hkBool m_isLinked;
};

extern void hkbBehaviorGraph_setEventIdMap(hkbBehaviorGraph *self, hkbSymbolIdMap *eventIdMap) throw();
extern void hkbBehaviorGraph_setVariableIdMap(hkbBehaviorGraph *self, hkbSymbolIdMap *variableIdMap) throw();
extern void hkbBehaviorGraph_setAttributeIdMap(hkbBehaviorGraph *self, hkbSymbolIdMap *attributeIdMap) throw();
extern void hkbBehaviorGraph_setGlobalTransitionData(hkbBehaviorGraph *self, GlobalTransitionData *globalTransitionData) throw();
extern void hkbUtils_collectNodesLeafFirst(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags,
                          hkArray<NodeBehaviorPair, BehaviorTempAllocator> &nodeInfo) throw();

class hkbBehaviorLinkingUtils {
public:
  static void unlinkBehavior(hkbBehaviorGraph &behavior);
};

static __forceinline void resetBehavior(hkbBehaviorGraph &behavior) throw() {
  behavior.m_isLinked = false;
  behavior.m_id = 0;
  behavior.m_linkedState = 0;
  hkbBehaviorGraph_setEventIdMap(&behavior, 0);
  hkbBehaviorGraph_setVariableIdMap(&behavior, 0);
  hkbBehaviorGraph_setAttributeIdMap(&behavior, 0);
  hkbBehaviorGraph_setGlobalTransitionData(&behavior, 0);
}

// src: PC_PDB_2019 0x1418b28e0
void hkbBehaviorLinkingUtils::unlinkBehavior(hkbBehaviorGraph &rootBehavior) {
  resetBehavior(rootBehavior);
  hkMap<hkUint64, hkUint64> behaviors;
  behaviors.insert(reinterpret_cast<hkUint64>(&rootBehavior), 1);
  hkArray<NodeBehaviorPair, BehaviorTempAllocator> nodeInfo;
  hkbUtils_collectNodesLeafFirst(rootBehavior.m_rootGenerator, 0, 0, nodeInfo);
  for (int i = 0; i < nodeInfo.getSize(); i++) {
    hkbNode *node = nodeInfo[i].m_node;
    const int type = node->m_type;
    if (type == 1) {
      hkbBehaviorGraph *graph = static_cast<hkbBehaviorGraph *>(nodeInfo[i].m_node);
      if (graph && !behaviors.isValid(behaviors.findKey(reinterpret_cast<hkUint64>(graph)))) {
        resetBehavior(*graph);
        behaviors.insert(reinterpret_cast<hkUint64>(graph), 1);
      }
    } else if (type == 0x62) {
      hkbBehaviorReferenceGenerator *ref = static_cast<hkbBehaviorReferenceGenerator *>(node);
      ref->m_firstRef = 0;
      ref->m_secondRef = 0;
    }
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_unlinkBehavior

// @f4 0x1418b2eb0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:734
namespace ns_hkbBehaviorLinkingUtils_convertAnnotationsToTriggers_hkbBehaviorGraph {
// Havok Behavior: converts the annotations of every clip generator in a behavior graph into clip triggers.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;


// src: Havok (class name)


// src: Havok (class name)
template <class V, class Allocator>
class hkStringMap;

// src: Havok (class name)
class hkbSymbolIdMap;

// src: Havok (class name)
class hkbNode {
public:
    enum {
        TYPE_CLIP_GENERATOR = 4  // src: reasoned name
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint16_t m_id;
    uint8_t m_cloneState_m_storage;
    uint8_t m_type;  // src: reasoned name
    uint32_t unk44;
};

// src: Havok (class name)
class hkbGenerator : public hkbNode {
};

// src: Havok (class name)
class hkbBehaviorGraph : public hkbGenerator {
public:
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk98;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unkB0;
    uint64_t m_pseudoRandomGenerator;
    hkbNode* m_rootGenerator;  // src: reasoned name
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    const hkbSymbolIdMap* m_eventIdMap;  // src: reasoned name
};

// src: reasoned name
class hkaAnimationBinding;
struct hkaDefaultAnimationControl {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_transformTrackWeights_m_data;
    uint64_t unk20;
    uint64_t m_floatTrackWeights_m_data;
    uint64_t unk30;
    hkaAnimationBinding* m_binding;  // src: reasoned name
};

// src: Havok (class name)
class hkbClipGenerator : public hkbGenerator {
public:
    enum {
        FLAG_IGNORE_ANNOTATIONS = 0x10  // src: reasoned name
    };

    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t m_animationBundleName_m_stringAndFlag;
    uint64_t m_animationName_m_stringAndFlag;
    uint64_t m_triggers_m_pntr;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint32_t m_userControlledTimeFraction;
    int16_t m_animationInternalId;  // src: reasoned name
    uint8_t m_mode_m_storage;
    uint8_t m_flags;  // src: reasoned name
    uint64_t m_animDatas_m_data;
    uint64_t unkC8;
    hkaDefaultAnimationControl* m_binding;  // src: reasoned name
};

// src: Havok (class name)
class hkbUtils {
public:
    // src: Havok (class name)
    struct NodeBehaviorPair {
        hkbNode* m_node;
        const hkbBehaviorGraph* m_behavior;
    };

    // src: PC_PDB_2019 (symbol name)
    static void collectNodesLeafFirst(hkbNode* root, const hkbBehaviorGraph* rootBehavior, int flags,
                                      hkArray<NodeBehaviorPair, hkContainerTempAllocator>& nodesOut);
};

// src: Havok (class name)
class hkbBehaviorLinkingUtils {
public:
    static void convertAnnotationsToTriggers(hkbBehaviorGraph& behaviorGraph,
                                             const hkStringMap<int, hkContainerHeapAllocator>& eventNameToIdMap);
    // src: PC_PDB_2019 (symbol name)
    static void convertAnnotationsToTriggers(hkbClipGenerator& clipGenerator,
                                             const hkStringMap<int, hkContainerHeapAllocator>& eventNameToIdMap,
                                             const hkbSymbolIdMap* eventIdMap);
};

// src: PC_PDB_2019 0x1418b2eb0
void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(
    hkbBehaviorGraph& behaviorGraph, const hkStringMap<int, hkContainerHeapAllocator>& annotationToEventIdMap)
{
    hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator> nodeInfo;
    hkbUtils::collectNodesLeafFirst(behaviorGraph.m_rootGenerator, &behaviorGraph, 4, nodeInfo);
    const int numNodes = nodeInfo.getSize();
    for (int i = 0; i < numNodes; i++) {
        hkbNode* node = nodeInfo[i].m_node;
        if (node->m_type != hkbNode::TYPE_CLIP_GENERATOR) {
            continue;
        }
        hkbClipGenerator* clip = static_cast<hkbClipGenerator*>(node);
        if (clip->m_binding && clip->m_binding->m_binding
            && (clip->m_flags & hkbClipGenerator::FLAG_IGNORE_ANNOTATIONS) == 0 && clip->m_animationInternalId < 0) {
            convertAnnotationsToTriggers(*clip, annotationToEventIdMap, nodeInfo[i].m_behavior->m_eventIdMap);
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_convertAnnotationsToTriggers_hkbBehaviorGraph

// @f4 0x1418b2fb0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:776
namespace ns_hkbBehaviorLinkingUtils_convertAnnotationsToTriggers_hkbAnimationBindingWithTriggers {
class hkbEventPayload : public hkReferencedObject {
public:
  hkbEventPayload() {}
};

class hkbStringEventPayload : public hkbEventPayload {
public:
  hkbStringEventPayload() {}
  hkStringPtr m_data;
};

class hkbEventBase {
public:
  __forceinline hkbEventBase() : m_id(-1), m_payload(0) {}
  __forceinline hkbEventBase(int id) : m_id(id), m_payload(0) {}
  int m_id;
  hkbEventPayload *m_payload;
};

class hkbEventProperty : public hkbEventBase {
public:
  __forceinline hkbEventProperty() {}
  __forceinline hkbEventProperty(int id) : hkbEventBase(id) {}
  __forceinline hkbEventProperty(int id, hkbEventPayload *payload) : hkbEventBase(id) { setPayload(payload); }
  __forceinline hkbEventProperty(const hkbEventProperty &e) : hkbEventBase(e.m_id) { setPayload(e.m_payload); }
  __forceinline ~hkbEventProperty() { setPayload(0); }
  __forceinline void setPayload(hkbEventPayload *payload) {
    if (payload != 0)
      payload->addReference();
    if (m_payload != 0)
      m_payload->removeReference();
    m_payload = payload;
  }
  __forceinline void operator=(const hkbEventProperty &e) {
    m_id = e.m_id;
    setPayload(e.m_payload);
  }
};

struct Annotation {
  hkReal m_time;
  hkStringPtr m_text;
};

class hkaAnnotationTrack {
public:
  hkStringPtr m_trackName;
  hkArray<Annotation> m_annotations;
};

class hkaAnimatedReferenceFrame;
class hkaAnimation : public hkReferencedObject {
public:
  int m_type;
  hkReal m_duration;
  int m_numberOfTransformTracks;
  int m_numberOfFloatTracks;
  hkaAnimatedReferenceFrame* m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaAnimationBinding : public hkReferencedObject {
public:
  char m_pad[0x8];
  hkRefPtr<hkaAnimation> m_animation;
};

struct Trigger {
  hkReal m_time;
  hkbEventProperty m_event;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
  hkRefPtr<hkaAnimationBinding> m_binding;
  hkArray<Trigger> m_triggers;
};

extern unsigned __int64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void *self, unsigned __int64 key, unsigned __int64 def) throw();

template <class V, class A>
class hkStringMap {
public:
  __forceinline V getWithDefault(const char *key, V def) const throw() {
    return (V)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator((void *)this, (unsigned __int64)key, (unsigned __int64)def);
  }
};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }

class StrBuf {
public:
  StrBuf() throw() {
    m_data = m_inplace;
    m_capacityAndFlags = 0x80000080;
    m_size = 1;
    m_inplace[0] = 0;
  }
  ~StrBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
  }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

extern unsigned int hkbBehaviorLinkingUtils_SplitAnnotationToEventAndPayload(const char *apAnnotation, StrBuf &arEventName, StrBuf &arPayload) throw();

class hkbBehaviorLinkingUtils {
public:
  static void convertAnnotationsToTriggers(hkbAnimationBindingWithTriggers *bindingWithTriggers,
                                           const hkStringMap<int, hkContainerHeapAllocator> &annotationToEventIdMap);
};

// src: PC_PDB_2019 0x1418b2fb0
void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(hkbAnimationBindingWithTriggers *bindingWithTriggers,
                                                           const hkStringMap<int, hkContainerHeapAllocator> &annotationToEventIdMap) {
  const hkaAnimation *animation = bindingWithTriggers->m_binding->m_animation;
  const int numTracks = animation->m_annotationTracks.getSize();
  for (int t = 0; t < numTracks; t++) {
    const hkaAnnotationTrack &track = animation->m_annotationTracks[t];
    const int numAnnotations = track.m_annotations.getSize();
    for (int a = 0; a < numAnnotations; a++) {
      const Annotation &annotation = track.m_annotations[a];
      int eventId = annotationToEventIdMap.getWithDefault(annotation.m_text.cString(), -1);
      if (eventId != -1) {
        Trigger trigger;
        trigger.m_time = annotation.m_time;
        trigger.m_event.m_id = eventId;
        bindingWithTriggers->m_triggers.pushBack(trigger);
      } else {
        StrBuf splitEventName;
        StrBuf splitPayload;
        if (hkbBehaviorLinkingUtils_SplitAnnotationToEventAndPayload(annotation.m_text.cString(), splitEventName, splitPayload)) {
          eventId = annotationToEventIdMap.getWithDefault(splitEventName.cString(), -1);
          if (eventId != -1) {
            hkbStringEventPayload *payload = new hkbStringEventPayload;
            payload->m_data = splitPayload.cString();
            Trigger trigger;
            trigger.m_time = annotation.m_time;
            trigger.m_event = hkbEventProperty(eventId, payload);
            bindingWithTriggers->m_triggers.pushBack(trigger);
          }
        }
      }
    }
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_convertAnnotationsToTriggers_hkbAnimationBindingWithTriggers

// @f4 0x1418b35a0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:937
namespace ns_hkbBehaviorLinkingUtils_linkClipBindings {
class Dummy;

template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  ~hkCachedHashMap() throw();
  hkResult get(hkUlong key, hkUlong *out) const throw();
  hkUlong m_pad[3];
};

template <class V, class A> class hkStringMap {
public:
  hkStringMap() : m_map(hkStringMapOperations()) {}
  hkResult get(const char *key, V *out) const { hkUlong tmp; if (m_map.get((hkUlong)key, &tmp) == HK_SUCCESS) { *out = (V)tmp; return HK_SUCCESS; } return HK_FAILURE; }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    if (capacity) {
      this->m_data = hkAllocateStack<T>(capacity);
    } else {
      this->m_data = 0;
    }
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

struct hkbBundleStrings {
  hkStringPtr m_bundleName;
  hkArray<hkStringPtr> m_animationNames;
};
class hkbCharacterStringData {
public:
  char m_pad[0x30];
  hkArray<hkbBundleStrings> m_bundleNames;
};

class hkbNode {
public:
  char m_pad[0x43];
  hkUint8 m_type;
};
class hkbClipGenerator : public hkbNode {
public:
  char m_pad1[0x88 - 0x44];
  hkStringPtr m_animationBundleName;
  hkStringPtr m_animationName;
  char m_pad2[0xbc - 0x98];
  hkInt16 m_animationBindingIndex;
  char m_pad3[0xd0 - 0xbe];
  hkRefPtr<hkReferencedObject> m_animationControl;
};
class hkbBehaviorGraph {
public:
  char m_pad[0xc0];
  hkbNode *m_rootGenerator;
};

class hkbUtils {
public:
  struct NodeBehaviorPair {
    hkbNode *m_nodeTemplate;
    hkbBehaviorGraph *m_behavior;
  };
};

extern int hkError_messageWarning(int, const char *, const char *, int);

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct NodeInfoTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class AnimationNameBuf;
extern void hkStringBuf_ctor_char(AnimationNameBuf *self, const char *s) throw();
extern void hkStringBuf_operator_assign_char(AnimationNameBuf *self, const char *s) throw();
extern void hkStringBuf_lowerCase(AnimationNameBuf *self) throw();
extern const char *hkString_strRchr(const char *haystack, int needle) throw();
extern void hkbUtils_collectNodesLeafFirst(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags, void *nodeInfo) throw();
class AnimationNameBuf {
public:
  AnimationNameBuf(const char *s) throw() { hkStringBuf_ctor_char(this, s); }
  ~AnimationNameBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  int getLength() const throw() { return m_size - 1; }
  const char *cString() const throw() { return m_data; }
  void assign(const char *s) throw() { hkStringBuf_operator_assign_char(this, s); }
  void lowerCase() throw() { hkStringBuf_lowerCase(this); }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

class hkbBehaviorLinkingUtils {
public:
  struct BundleBindingInfo {
    int m_startingIndex;
    hkStringMap<int, hkContainerHeapAllocator> m_animationNameToIndex;
  };
  static void linkClipBindings(const hkbCharacterStringData *stringData, hkbBehaviorGraph *rootBehavior,
                               hkArray<hkbUtils::NodeBehaviorPair> &clipsFailingToLink);

private:
  static void buildClipNameDataToBundleNameData(const hkbCharacterStringData *stringData,
      hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> &bundleNameToInfoMap,
      hkArray<BundleBindingInfo> &bundleInfoMapStorage,
      hkStringMap<int, hkContainerHeapAllocator> &looseAnimationNameToIdxMap);
};

// src: PC_PDB_2019 0x1418b35a0
void hkbBehaviorLinkingUtils::linkClipBindings(const hkbCharacterStringData *stringData,
    hkbBehaviorGraph *rootBehavior, hkArray<hkbUtils::NodeBehaviorPair> &clipsFailingToLink)
{
  if (!rootBehavior) {
    return;
  }

  hkArray<hkbUtils::NodeBehaviorPair, NodeInfoTempAllocator> nodeInfos;
  hkbUtils_collectNodesLeafFirst(rootBehavior->m_rootGenerator, rootBehavior, 0, &nodeInfos);

  if (stringData && stringData->m_bundleNames.getSize()) {
    hkStringMap<BundleBindingInfo *, hkContainerHeapAllocator> bundleNameToBundleInfoMap;
    hkLocalArray<BundleBindingInfo> bundleInfoMapStorage(stringData->m_bundleNames.getSize());
    hkStringMap<int, hkContainerHeapAllocator> looseAnimationNameToIdxMap;
    buildClipNameDataToBundleNameData(stringData, bundleNameToBundleInfoMap, bundleInfoMapStorage,
                                      looseAnimationNameToIdxMap);

    for (int i = 0; i < nodeInfos.getSize(); i++) {
      hkbNode *node = nodeInfos[i].m_nodeTemplate;
      if (node->m_type == 4) {
        hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(node);
        const char *name = clip->m_animationName.cString();
        AnimationNameBuf animationName(name ? hkString_strRchr(name, '\\') : "");
        if (animationName.getLength() == 0) {
          animationName.assign(clip->m_animationName.cString());
        } else {
          animationName.lowerCase();
        }

        if (clip->m_animationControl) {
          clip->m_animationBindingIndex = -1;
          continue;
        }

        int bindingIndex = 0;
        bool linked = false;
        if (clip->m_animationBundleName.cString()) {
          BundleBindingInfo *info;
          if (bundleNameToBundleInfoMap.get(clip->m_animationBundleName.cString(), &info) == HK_SUCCESS) {
            int animationIndex = 0;
            linked = info->m_animationNameToIndex.get(animationName.cString(), &animationIndex) == HK_SUCCESS;
            bindingIndex = animationIndex + info->m_startingIndex;
          }
          if (!linked) {
            char assertBuf[512];
            {
              hkErrStream ostr(assertBuf, sizeof(assertBuf));
              ostr << "Animation " << clip->m_animationName << " expected to be in " << clip->m_animationBundleName
                   << " not found, will try and link against loose animation";
              hkError_messageWarning(0xabba6fdd, assertBuf, "Utils\\hkbBehaviorLinkingUtils.cpp", 0x3ee);
            }
          }
        }
        if (!linked && clip->m_animationName.cString()) {
          linked = looseAnimationNameToIdxMap.get(animationName.cString(), &bindingIndex) == HK_SUCCESS;
        }
        if (linked) {
          clip->m_animationBindingIndex = static_cast<hkInt16>(bindingIndex);
        } else {
          clipsFailingToLink.pushBack(nodeInfos[i]);
          clip->m_animationBindingIndex = -1;
        }
      }
    }
  } else {
    clipsFailingToLink.reserve(nodeInfos.getSize());
    for (int i = 0; i < nodeInfos.getSize(); i++) {
      hkbNode *node = nodeInfos[i].m_nodeTemplate;
      if (node->m_type == 4) {
        hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(node);
        if (!clip->m_animationControl) {
          clipsFailingToLink.pushBack(nodeInfos[i]);
        }
        clip->m_animationBindingIndex = -1;
      }
    }
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkClipBindings

// @f4 0x1418b3b60  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1093
namespace ns_hkbBehaviorLinkingUtils_reactivateClips {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbNode;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbWorld;
class hkbParametricMotionGenerator;

class hkbContext {
public:
    hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface = 0,
               hkbAttachmentManager *attachmentManager = 0) throw();
    ~hkbContext() throw();
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    mutable hkbBehaviorGraph *m_behavior;
private:
    char m_data[0x58 - 0x18];
};

struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
struct hkbNodeInfo {
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
};

extern void hkStringPtr_ctor(void *self) throw();
extern void hkStringPtr_dtor(void *self) throw();
struct ErrorString {
    __forceinline ErrorString() throw() { hkStringPtr_ctor(this); }
    __forceinline ~ErrorString() throw() { hkStringPtr_dtor(this); }
    char m_data[8];
};

class hkbBehaviorGraph {
public:
    char m_pad[0x1aa];
    hkBool m_isActive;
    char m_pad2[3];
    hkBool m_checkNodeValidity;
};

enum hkbNodeType { NODE_TYPE_CLIP_GENERATOR = 4, NODE_TYPE_PARAMETRIC_MOTION_GENERATOR = 12 };

class hkbNode {
public:
    virtual void v00(); virtual void v01(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void collectBindables(); virtual void copyVariablesToMembers(); virtual void copyVariableToEnable();
    virtual void activate(const hkbContext &context);
    virtual void update(const hkbContext &context, hkReal timestep);
    virtual void handleEvent(const hkbContext &context, int e);
    virtual void deactivate(const hkbContext &context);
    virtual void getMaxNumChildren(); virtual void getChildren();
    virtual bool isValid(const hkbCharacter *character, ErrorString &errorString) const;
    virtual void precompute(const hkbContext &context);
    virtual void cloneNode(); virtual void createInternalState(); virtual void getInternalState(); virtual void getInternalStateUser();
    virtual void setInternalState(); virtual void setInternalStateUser(); virtual void getActiveEvents(); virtual void getActiveVariablesSpecial();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28();
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo> &activeChildren, const hkbContext &context);
    __forceinline void activateSafe(const hkbContext &context) throw() { activate(context); }
    __forceinline void deactivateSafe(const hkbContext &context) throw() { deactivate(context); }
    __forceinline void precomputeSafe(const hkbContext &context) throw() { precompute(context); }
    __forceinline bool isValidSafe(const hkbCharacter *character, ErrorString &errorString) throw() {
        return isValid(character, errorString);
    }
    __forceinline void computePartitionInfoSafe(const hkArray<hkbNodeChildInfo> &activeChildren,
                                                const hkbContext &context) throw() {
        computePartitionInfo(activeChildren, context);
    }
    char m_pad[0x42 - 8];
    hkInt8 m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo *m_nodeInfo;
};

class hkbWorld {
public:
    char m_pad[0xf8];
    hkbPhysicsInterface *m_physicsInterface;
};

class hkbCharacter {
public:
    char m_pad[0x80];
    hkbBehaviorGraph *m_behaviorGraph;
    char m_pad2[0xa0 - 0x88];
    hkbWorld *m_world;
};

class hkaAnimationBinding;
class hkbClipGenerator : public hkbNode {
public:
    char m_pad3[0xbc - 0x50];
    hkInt16 m_animationBindingIndex;
    char m_pad4[0xe8 - 0xbe];
    hkaAnimationBinding* m_animationControl;
};

extern void hkbUtils_collectActiveNodes(const hkbContext &context, hkArray<hkbNodeInfo *> &nodeClonesOut) throw();
extern hkbNode *hkbBehaviorGraph_getNodeClone(const hkbBehaviorGraph *self, hkbNode *nodeTemplate) throw();
extern void hkbParametricMotionGenerator_copyNode(hkbNode *self, const hkbNode &gen, bool shouldCleanup) throw();

static __forceinline void reactivateNode(hkbClipGenerator *node, const hkbContext &context) {
    if (node->m_animationControl) {
        node->deactivateSafe(context);
        node->activateSafe(context);
        ErrorString errorString;
        if (node->m_cloneState != 1) {
            hkbCharacter *c = context.m_character;
            hkbBehaviorGraph *root = context.m_rootBehavior ? context.m_rootBehavior : c->m_behaviorGraph;
            if (!root->m_checkNodeValidity || node->isValidSafe(c, errorString))
                node->computePartitionInfoSafe(node->m_nodeInfo->m_activeChildren, context);
        }
    }
}

class hkbBehaviorLinkingUtils {
public:
    static void reactivateClips(const hkArrayBase<hkbCharacter *> &characters,
                                const hkArrayBase<hkBool> &bindingIndicesUpdated);
};

// src: PC_PDB_2019 0x1418b3b60
void hkbBehaviorLinkingUtils::reactivateClips(const hkArrayBase<hkbCharacter *> &characters,
                                              const hkArrayBase<hkBool> &bindingIndicesUpdated) {
    for (int i = 0; i < characters.getSize(); i++) {
        hkbCharacter *character = characters[i];
        hkbBehaviorGraph *behavior = character->m_behaviorGraph;
        if (behavior && behavior->m_isActive) {
            hkbContext context(character, character->m_world->m_physicsInterface, 0);
            context.m_behavior = character->m_behaviorGraph;
            hkArray<hkbNodeInfo *> nodeInfos;
            hkbUtils_collectActiveNodes(context, nodeInfos);
            for (int j = 0; j < nodeInfos.getSize(); j++) {
                hkbNode *nodeTemplate = nodeInfos[j]->m_nodeTemplate;
                switch (nodeTemplate->m_type) {
                case NODE_TYPE_PARAMETRIC_MOTION_GENERATOR: {
                    hkbNode *nodeClone = hkbBehaviorGraph_getNodeClone(behavior, nodeTemplate);
                    nodeTemplate->precomputeSafe(context);
                    if (nodeClone)
                        hkbParametricMotionGenerator_copyNode(nodeClone, *nodeTemplate, true);
                    break;
                }
                case NODE_TYPE_CLIP_GENERATOR: {
                    hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(nodeTemplate);
                    hkbClipGenerator *clipClone = static_cast<hkbClipGenerator *>(hkbBehaviorGraph_getNodeClone(behavior, nodeTemplate));
                    int idx = clip->m_animationBindingIndex;
                    if (idx >= 0 && bindingIndicesUpdated[idx]) {
                        if (clipClone)
                            reactivateNode(clipClone, context);
                        reactivateNode(clip, context);
                    }
                    break;
                }
                }
            }
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_reactivateClips

// @f4 0x1418b3e70  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1156
namespace ns_hkbBehaviorLinkingUtils_initAnimationBindingSet {
class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    hkRefPtr<hkReferencedObject> m_binding;
    hkUint8 m_pad18[0x18];

    hkbAnimationBindingWithTriggers();
};

struct BundleDesc {
    hkUint8 m_pad0[0x10];
    int m_numBindings;
    int m_pad14;
};

struct hkbCharacterStringData {
    hkUint8 m_pad0[0x30];
    hkArray<BundleDesc> m_bundles;
};

struct hkbAnimationBindingSet {
    hkUint8 m_pad0[0x10];
    hkArray<hkbAnimationBindingWithTriggers*> m_bindings;
    hkArray<hkRefPtr<hkReferencedObject> > m_bundles;
};

void initAnimationBindingSet(const hkbCharacterStringData* stringData, hkbAnimationBindingSet* abs) {
    if (!stringData || !abs) {
        return;
    }
    if (abs->m_bindings.getSize() != 0 || abs->m_bundles.getSize() != 0) {
        return;
    }
    abs->m_bundles.setSize(stringData->m_bundles.getSize());
    for (int i = 0; i < stringData->m_bundles.getSize(); ++i) {
        const BundleDesc& bundle = stringData->m_bundles[i];
        abs->m_bundles[i] = 0;
        int start = abs->m_bindings.getSize();
        abs->m_bindings.expandBy(bundle.m_numBindings);
        for (int j = 0; j < bundle.m_numBindings; ++j) {
            hkbAnimationBindingWithTriggers* b = new hkbAnimationBindingWithTriggers();
            b->m_binding = 0;
            abs->m_bindings[start + j] = b;
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_initAnimationBindingSet

// @f4 0x1418b4fd0  Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils.cpp:1236
namespace ns_hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindingsInternal {
class hkbNode;
class hkbBehaviorGraph;
class hkbSymbolIdMap;
class hkaAnimationBinding;

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};

struct NodeBehaviorPair {
  hkbNode *m_node;
  const hkbBehaviorGraph *m_behavior;
};

class hkaAnimationBinding : public hkReferencedObject {};
class hkaAnimationControl : public hkReferencedObject {
public:
  float m_localTime, m_weight;
  hkArray<unsigned char> m_transformTrackWeights, m_floatTrackWeights;
  hkRefPtr<hkaAnimationBinding> m_binding;
};
class hkaDefaultAnimationControl : public hkaAnimationControl {
public:
  hkaDefaultAnimationControl(const hkaAnimationBinding *, hkBool, int);
  char m_playbackState[128];
};

class hkbNode {
public:
  char m_pad0[0x40];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
};

class hkbClipGenerator : public hkbNode {
public:
  char m_pad1[0xd0 - sizeof(hkbNode)];
  hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

class hkbBehaviorReferenceGenerator : public hkbNode {
public:
  char m_pad1[0xa8 - sizeof(hkbNode)];
  hkRefPtr<hkReferencedObject> m_firstRef;
  hkRefPtr<hkReferencedObject> m_secondRef;
};

class hkbBehaviorGraph : public hkbNode {
public:
  char m_pad1[0xc0 - sizeof(hkbNode)];
  hkbNode *m_rootGenerator;
  char m_pad2[0xf0 - 0xc8];
  hkbSymbolIdMap *m_eventIdMap;
  hkbSymbolIdMap *m_attributeIdMap;
  hkbSymbolIdMap *m_variableIdMap;
};

extern void hkbBehaviorGraph_setEventIdMap(hkbBehaviorGraph *self, hkbSymbolIdMap *eventIdMap) throw();
extern void hkbBehaviorGraph_setAttributeIdMap(hkbBehaviorGraph *self, hkbSymbolIdMap *attributeIdMap) throw();
extern void hkbBehaviorGraph_setVariableIdMap(hkbBehaviorGraph *self, hkbSymbolIdMap *variableIdMap) throw();
extern void hkbUtils_collectNodesLeafFirst(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags,
                          hkArray<NodeBehaviorPair, BehaviorTempAllocator> &nodeInfo) throw();
extern void hkbClipGenerator_setAnimationControl(hkbClipGenerator *self, hkaDefaultAnimationControl *animationControl) throw();

class hkbBehaviorLinkingUtils {
private:
  static void copyIdMappersAndAnimationBindingsInternal(hkbBehaviorGraph *from, hkbBehaviorGraph *to,
                                                        hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator> &processedBehaviors);
};

// src: PC_PDB_2019 0x1418b4fd0
void hkbBehaviorLinkingUtils::copyIdMappersAndAnimationBindingsInternal(
    hkbBehaviorGraph *from, hkbBehaviorGraph *to,
    hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator> &processedBehaviors) {
  if (processedBehaviors.isValid(processedBehaviors.findKey(from))) return;
  processedBehaviors.insert(from, 1);
  hkbBehaviorGraph_setEventIdMap(to, from->m_eventIdMap);
  hkbBehaviorGraph_setAttributeIdMap(to, from->m_attributeIdMap);
  hkbBehaviorGraph_setVariableIdMap(to, from->m_variableIdMap);
  hkArray<NodeBehaviorPair, BehaviorTempAllocator> nodeInfo;
  hkbUtils_collectNodesLeafFirst(from->m_rootGenerator, from, 0, nodeInfo);
  for (int i = 0; i < nodeInfo.getSize(); i++) {
    const NodeBehaviorPair &fromNodeInfo = nodeInfo[i];
    const int type = fromNodeInfo.m_node->m_type;
    if (type == 4) {
      hkbClipGenerator *fromClip = static_cast<hkbClipGenerator *>(fromNodeInfo.m_node);
      hkaDefaultAnimationControl *fromControl = fromClip->m_animationControl;
      if (fromControl) {
        hkbClipGenerator *toClip = reinterpret_cast<hkbClipGenerator *>(
            reinterpret_cast<char *>(to) + static_cast<int>(reinterpret_cast<hkUlong>(fromNodeInfo.m_node) - reinterpret_cast<hkUlong>(from)));
        hkaDefaultAnimationControl *control =
            new hkaDefaultAnimationControl(fromControl->m_binding, true, -1);
        hkbClipGenerator_setAnimationControl(toClip, control);
        control->removeReference();
      }
    } else if (type == 0x62) {
      hkbBehaviorReferenceGenerator *fromRef = static_cast<hkbBehaviorReferenceGenerator *>(fromNodeInfo.m_node);
      hkbBehaviorReferenceGenerator *toRef = reinterpret_cast<hkbBehaviorReferenceGenerator *>(
          reinterpret_cast<char *>(to) + static_cast<int>(reinterpret_cast<hkUlong>(fromNodeInfo.m_node) - reinterpret_cast<hkUlong>(from)));
      hkReferencedObject *secondRef = fromRef->m_secondRef;
      toRef->m_secondRef = secondRef;
      hkReferencedObject *firstRef = fromRef->m_firstRef;
      toRef->m_firstRef = firstRef;
    } else if (type == 1) {
      hkbBehaviorGraph *fromGraph = static_cast<hkbBehaviorGraph *>(fromNodeInfo.m_node);
      hkbBehaviorGraph *toGraph = reinterpret_cast<hkbBehaviorGraph *>(
          reinterpret_cast<char *>(to) + static_cast<int>(reinterpret_cast<hkUlong>(fromNodeInfo.m_node) - reinterpret_cast<hkUlong>(from)));
      copyIdMappersAndAnimationBindingsInternal(fromGraph, toGraph, processedBehaviors);
    }
  }
}
}   // namespace ns_hkbBehaviorLinkingUtils_copyIdMappersAndAnimationBindingsInternal

// @f4 0x1418b5e20  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkbBehaviorLinkingUtils_BundleBindingInfo_dtor {

template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    ~hkCachedHashMap();

private:
    struct Element;
    Element* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

template <class Value, class Allocator = hkContainerHeapAllocator>
class hkStringMap {
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorLinkingUtils {
public:
    struct BundleBindingInfo {
        int m_startIndex;
        hkStringMap<int> m_clipNameToIndex;
    };
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

private:
    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1418b5e20
template <>
hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::~hkLocalArray()
{
    if (m_localMemory == this->begin()) {
        this->clear();
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbBehaviorLinkingUtils_BundleBindingInfo_dtor

// @f4 0x1418b5f80
namespace ns_hkbBehaviorGraphStringData_dtor {
class hkbBehaviorGraphStringData : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_attributeNames;
    hkArray<hkStringPtr> m_variableNames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};

template <class T> struct Owner {
    ~Owner() {}
    T member;
};
// src: PC_PDB_2019 0x1418b5f80
template struct Owner<hkbBehaviorGraphStringData>;
}   // namespace ns_hkbBehaviorGraphStringData_dtor

// @f4 0x1418b6550  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbBehaviorLinkingUtils_BundleBindingInfo_expandOne {
typedef unsigned short hkUint16;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x1418b6550
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(OPS ops = OPS());

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

class hkbAssetBundle;

class hkbBehaviorLinkingUtils
{
public:
    struct BundleBindingInfo
    {
        hkbAssetBundle*                                                   m_bundle;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameMap;
    };
};

template hkbBehaviorLinkingUtils::BundleBindingInfo& hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbBehaviorLinkingUtils_BundleBindingInfo_expandOne

// @f4 0x1418b6c20  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkbBehaviorLinkingUtils {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(OPS ops = OPS());

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

class hkbAssetBundle;

class hkbBehaviorLinkingUtils
{
public:
    struct BundleBindingInfo
    {
        hkbAssetBundle*                                                   m_bundle;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameMap;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418b6c20
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkbBehaviorLinkingUtils::BundleBindingInfo& hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkbBehaviorLinkingUtils
