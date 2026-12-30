// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <emmintrin.h>
#include <new>
#include <stdint.h>
#include "shared/ValueBuffer.h"
#include "hkbContext.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkStringMapOperations.h"
#include "fields/hkbBehaviorGraph.h"
#include "fields/hkbNode.h"
#include "fields/hkbGeneratorPartitionInfo.h"
#include "types/hkbSymbolIdMap.h"
#include "types/hkbEventPayload.h"
#include "types/hkbBehaviorGraphData.h"
#include "types/hkbNodeInfo.h"

// @f4 0x14173c7f0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:327
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


class hkbGenerator : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setRootGenerator(hkbGenerator* rootGenerator);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk098;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unk0B0;
    uint64_t m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
};

// src: PC_PDB_2019 0x14173c7f0
void hkbBehaviorGraph::setRootGenerator(hkbGenerator* rootGenerator)
{
    m_rootGenerator = rootGenerator;
}

// @f4 0x14173ca50  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:414
namespace ns_hkbBehaviorGraph_handleEvents {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

class hkbNode;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
  hkbEvent() {}
  hkbEvent(const hkbEvent &o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T>
class hkQueue {
public:
  __forceinline void dequeue(T &element) {
    element = m_data[m_head];
    if (++m_head == m_capacity) {
      m_head = 0;
    }
    m_elementsInUse--;
  }
  __forceinline int getSize() const { return m_elementsInUse; }

  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbEventQueue {
public:
  __forceinline const hkbEvent dequeue() {
    hkbEvent e;
    m_queue.dequeue(e);
    return e;
  }
  __forceinline int getSize() const { return m_queue.getSize(); }

private:
  hkQueue<hkbEvent> m_queue;
};

class hkbBehaviorGraph {
public:
  void handleEvents(const hkbContext &context, hkbEventQueue &eventQueue);

private:
  void handleEventInternal(const hkbContext &context, hkbEvent e);
};

// src: PC_PDB_2019 0x14173ca50
void hkbBehaviorGraph::handleEvents(const hkbContext &context, hkbEventQueue &eventQueue)
{
  hkMonitorStream::getInstance().timer("TtHandleEvents");
  const int numEvents = eventQueue.getSize();
  for (int i = 0; i < numEvents; ++i) {
    const hkbEvent e = eventQueue.dequeue();
    handleEventInternal(context, e);
  }
  hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hkbBehaviorGraph_handleEvents

// @f4 0x14173cb70  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:807
namespace ns_hkbBehaviorGraph_setData {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setData(hkbBehaviorGraphData* data);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk098;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unk0B0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator_m_pntr;
    hkRefPtr<hkbBehaviorGraphData> m_data;
};

// src: PC_PDB_2019 0x14173cb70
void hkbBehaviorGraph::setData(hkbBehaviorGraphData* data)
{
    m_data = data;
}
}   // namespace ns_hkbBehaviorGraph_setData

// @f4 0x14173ccc0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1720
struct SubObj {
    uint8_t pad00[0x18];
    uint32_t value;
};

struct MainObj {
    uint8_t pad00[0xc8];
    SubObj* sub;
};

uint32_t hkbBehaviorGraph_getNumAttributes(MainObj* self) {
    SubObj* sub = self->sub;
    if (!sub) {
        return 0;
    }
    return sub->value;
}

// @f4 0x14173cce0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1725
class Holder
{
public:
    uint8_t unknown000[0xc8];
    struct Entry* entry;
};

struct Entry
{
    uint8_t unknown000[0x28];
    uint32_t value;
};

uint32_t hkbBehaviorGraph_getNumVariables(const Holder* object)
{
    if (object->entry == NULL)
        return 0;
    return object->entry->value;
}

// @f4 0x14173cd00  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1730
namespace ns_hkbBehaviorGraph_getNumCharacterProperties {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbBehaviorGraphData;
class hkbBehaviorGraph
{
public:
    int getNumCharacterProperties() const;

    uint8_t unknown000[0xc8];
    hkbBehaviorGraphData* characterPropertyData;
};

class hkbCharacterPropertyData
{
public:
    uint8_t unknown000[0x38];
    int numCharacterProperties;
};

int hkbBehaviorGraph::getNumCharacterProperties() const
{
    if (characterPropertyData == NULL)
        return 0;
    return ((hkbCharacterPropertyData*)characterPropertyData)->numCharacterProperties;
}
}   // namespace ns_hkbBehaviorGraph_getNumCharacterProperties

// @f4 0x14173cd20  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:826
namespace ns_hkbBehaviorGraph_setEventIdMap {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setEventIdMap(hkbSymbolIdMap* eventIdMap);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk098;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unk0B0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

// src: PC_PDB_2019 0x14173cd20
void hkbBehaviorGraph::setEventIdMap(hkbSymbolIdMap* eventIdMap)
{
    m_eventIdMap = eventIdMap;
}
}   // namespace ns_hkbBehaviorGraph_setEventIdMap

// @f4 0x14173cdb0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:831
namespace ns_hkbBehaviorGraph_setAttributeIdMap {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setAttributeIdMap(hkbSymbolIdMap* attributeIdMap);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk098;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unk0B0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    uint64_t m_eventIdMap_m_pntr;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
};

// src: PC_PDB_2019 0x14173cdb0
void hkbBehaviorGraph::setAttributeIdMap(hkbSymbolIdMap* attributeIdMap)
{
    m_attributeIdMap = attributeIdMap;
}
}   // namespace ns_hkbBehaviorGraph_setAttributeIdMap

// @f4 0x14173ce40  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:836
namespace ns_hkbBehaviorGraph_setVariableIdMap {



class hkbBehaviorGraph {
public:
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);
    uint64_t unk00;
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
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk98;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unkb0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    uint64_t m_eventIdMap_m_pntr;
    uint64_t m_attributeIdMap_m_pntr;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 100
};

// src: PC_PDB_2019 0x14173ce40
void hkbBehaviorGraph::setVariableIdMap(hkbSymbolIdMap* variableIdMap) {
    m_variableIdMap = variableIdMap;
}
}   // namespace ns_hkbBehaviorGraph_setVariableIdMap

// @f4 0x14173ced0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:841
namespace ns_hkbBehaviorGraph_setCharacterPropertyIdMap {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk098;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unk0B0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    uint64_t m_eventIdMap_m_pntr;
    uint64_t m_attributeIdMap_m_pntr;
    uint64_t m_variableIdMap_m_pntr;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
};

// src: PC_PDB_2019 0x14173ced0
void hkbBehaviorGraph::setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap)
{
    m_characterPropertyIdMap = characterPropertyIdMap;
}
}   // namespace ns_hkbBehaviorGraph_setCharacterPropertyIdMap

// @f4 0x14173cf60  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1666
namespace ns_hkbBehaviorGraph_getMirroredExternalEventId {
// hkbBehaviorGraph stand-in: only the three offsets used by this getter are
// named; everything before the mirrored-id array is opaque padding.
struct hkbBehaviorGraph {
    unsigned char pad00[0xa8];    // +0x00 .. +0xa7
    int* m_mirroredExternalIdMap; // +0xa8
    int m_mirroredExternalIdCount; // +0xb0
    unsigned char padB4[0x1c];    // +0xb4 .. +0xcf
    hkbBehaviorGraph* m_template; // +0xd0
    int getMirroredExternalEventId(int externalEventId) const;
};

// src: PC_PDB_2019 0x14173cf60
int hkbBehaviorGraph::getMirroredExternalEventId(int externalEventId) const
{
    const hkbBehaviorGraph* graph = m_template != 0 ? m_template : this;
    if (graph->m_mirroredExternalIdCount != 0) {
        return graph->m_mirroredExternalIdMap[externalEventId];
    }
    return externalEventId;
}
}   // namespace ns_hkbBehaviorGraph_getMirroredExternalEventId

// @f4 0x14173d280  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:2660
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbBehaviorGraph_postGenerate {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree


class hkbGeneratorOutput
{
public:
    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        unsigned char m_flags;
    };

    struct Tracks
    {
        int m_numBytes;
        int m_numTracks;
        char m_headerTail[8];
        TrackHeader m_tracks[3];
    };

    hkQsTransformf& getWorldFromModel()
    {
        return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_tracks[0].m_dataOffset);
    }

    int getNumPoseBones() const
    {
        return hasPose() ? m_tracks->m_tracks[2].m_numData : 0;
    }

    hkQsTransformf* getPoseLocal()
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_tracks[2].m_dataOffset);
    }

    Tracks* m_tracks;

private:
    bool hasPose() const
    {
        return m_tracks->m_numTracks > 2 && !(m_tracks->m_tracks[2].m_flags & 0x10);
    }
};

struct hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    char m_setupData[16];
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
};

class hkbCharacter : public hkReferencedObject
{
public:
    char m_characterData[32];
    hkbGeneratorOutput* m_generatorOutput;
    char m_characterState[64];
    hkRefPtr<hkbCharacterSetup> m_setup;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    class hkbBehaviorGraph* m_behavior;
    hkbBehaviorGraph* m_generateWorkingData;
};

class hkbGeneratorOutputUtils
{
public:
    static void forceDensePose(hkbGeneratorOutput& output, const hkQsTransformf* referencePose);
};

class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& output, const hkaSkeleton* skeleton,
                                             const hkbGeneratorPartitionInfo& partitionInfo,
                                             hkQsTransformf* poseLocal, int numBones);
};

class hkbBehaviorGraph
{
public:
    class GenerateWorkingData
    {
    public:
        char m_generationState[24];
        hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        char m_nodeState[16];
        void* m_poseBuffer;
        char m_poseState[18];
        bool m_writePoseToCharacter;
    };

    void postGenerate(GenerateWorkingData& data);
};

// src: PC_PDB_2019 0x14173d280
void hkbBehaviorGraph::postGenerate(GenerateWorkingData& data)
{
    data.m_output->getWorldFromModel().m_rotation.normalize();
    const int numPoseBones = data.m_output->getNumPoseBones();
    const hkaSkeleton* skeleton = data.m_context->m_character->m_setup->m_animationSkeleton;
    if (numPoseBones > 0) {
        hkbGeneratorOutputUtils::forceDensePose(*data.m_output, skeleton->m_referencePose.begin());
        hkQsTransformf* pose = data.m_output->getPoseLocal();
        for (int bone = 0; bone < numPoseBones; ++bone) {
            pose[bone].m_rotation.normalize();
        }
    }
    if (data.m_writePoseToCharacter && numPoseBones > 0) {
        hkbGeneratorOutput& characterOutput = *data.m_context->m_character->m_generatorOutput;
        hkbGeneratorOutput& output = *data.m_output;
        const int numBones = skeleton->m_bones.getSize();
        hkbGeneratorOutput::Tracks& characterTracks = *characterOutput.m_tracks;
        hkbGeneratorOutput::Tracks& outputTracks = *output.m_tracks;
        const int outputPoseOffset = outputTracks.m_tracks[2].m_dataOffset;
        const int characterPoseOffset = characterTracks.m_tracks[2].m_dataOffset;
        char* poseData = reinterpret_cast<char*>(&outputTracks) + outputPoseOffset;
        hkQsTransformf* characterPose = reinterpret_cast<hkQsTransformf*>(
            reinterpret_cast<char*>(&characterTracks) + characterPoseOffset);
        int numWeights = outputTracks.m_numTracks > 2 && !(outputTracks.m_tracks[2].m_flags & 0x10) ?
            outputTracks.m_tracks[2].m_numData + 1 : 0;
        hkbGeneratorPartitionInfo& partitionInfo = *reinterpret_cast<hkbGeneratorPartitionInfo*>(poseData +
            (static_cast<hkLong>(numWeights + 3) & ~3LL) * sizeof(float) +
            outputTracks.m_tracks[2].m_numData * sizeof(hkQsTransformf));
        hkbLodUtils::initPoseFromPartialPoseLocal(output, skeleton, partitionInfo, characterPose, numBones);
    }
    data.m_context->m_generateWorkingData = 0;
    void* buffer = data.m_poseBuffer;
    if (buffer) {
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), buffer);
        data.m_poseBuffer = 0;
    }
}
}   // namespace ns_hkbBehaviorGraph_postGenerate
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14173d450  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:856
namespace ns_hkbBehaviorGraph_setActiveGeneratorLocalTime {
class hkbGenerator;
struct hkbNode;


struct hkbNodeInfoArray
{
    hkbNodeInfo** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBehaviorGraph
{
public:
    uint8_t pad00[224];
    hkbNodeInfoArray* m_activeNodes;

    hkbNode* getNodeClone(hkbGenerator* generatorTemplate) const;
    void setActiveGeneratorLocalTime(hkbContext const& context, hkbGenerator* generatorTemplate, float localTime);
    void setActiveGeneratorLocalTimeInternal(hkbContext const& context, hkbNodeInfo& info, float localTime);
};

extern "C" hkbNode* hkbBehaviorGraph_getNodeClone(hkbBehaviorGraph const* graph, hkbGenerator* generatorTemplate);
extern "C" void hkbBehaviorGraph_setActiveGeneratorLocalTimeInternal(hkbBehaviorGraph* graph, hkbContext const& context, hkbNodeInfo* info, float localTime);

// src: PC_PDB_2019 0x14173d450
void hkbBehaviorGraph::setActiveGeneratorLocalTime(hkbContext const& context, hkbGenerator* generatorTemplate, float localTime)
{
    hkbNodeInfoArray* activeNodes;
    activeNodes = m_activeNodes;
    int index;
    index = 0;
    while (index < (&activeNodes->m_size)[0])
    {
        *(uint8_t*)((uint8_t*)(*(index + (&activeNodes->m_data)[0])) + 0x3c) &= 0xdf;
        activeNodes = m_activeNodes;
        index++;
    }

    hkbBehaviorGraph_setActiveGeneratorLocalTimeInternal(this, context, *(hkbNodeInfo**)((uint8_t*)(hkbBehaviorGraph_getNodeClone(this, generatorTemplate)) + 0x48), localTime);

    activeNodes = m_activeNodes;
    index = 0;
    while (index < (&activeNodes->m_size)[0])
    {
        *(uint8_t*)((uint8_t*)(index[(&activeNodes->m_data)[0]]) + 0x3c) &= 0xdf;
        activeNodes = m_activeNodes;
        index++;
    }
}
}   // namespace ns_hkbBehaviorGraph_setActiveGeneratorLocalTime

// @f4 0x14173d880  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1086
namespace ns_hkbBehaviorGraph_getNodeClone {
class hkbNode;
struct hkbBehaviorGraph
{
    uint8_t unk00[0x118];
    void* m_nodeTemplateToCloneMap;
    void* getNodeClone(hkbNode* arg) const;
};

void* hkMapBase_getWithDefault_uint64(void* target, void* arg, int flags);

void*hkbBehaviorGraph::getNodeClone(hkbNode* nodeTemplate) const
{
    void* target = m_nodeTemplateToCloneMap;
    if (target != 0)
        return hkMapBase_getWithDefault_uint64(target, nodeTemplate, 0);
    return nodeTemplate;
}
}   // namespace ns_hkbBehaviorGraph_getNodeClone

// @f4 0x14173d8a0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1101
namespace ns_hkbBehaviorGraph_getOrCreateNodeClone {
class hkbNode;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  __forceinline void *operator new(hk_size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbNodeInfo(hkbNode *nodeClone) {
    m_nodeTemplate = 0;
    m_nodeClone = nodeClone;
    m_behavior = 0;
    m_rootwardmostParentClone = 0;
    m_parentClone = 0;
    m_index = -1;
    m_numParents = 0;
    m_countParents = 0;
    m_flags = FLAG_NONE;
  }
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_IS_GENERATOR = 1 << 1 };
  hkFlags<Flags, hkInt8> m_flags;
  void assignIsGenerator(bool isGenerator) {
    m_flags.setWithMask((hkInt8)((~((hkUint32)isGenerator - 1)) & FLAG_IS_GENERATOR), FLAG_IS_GENERATOR);
  }
};

class hkbBindable : public hkReferencedObject {
  class hkbVariableBindingSet *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
  virtual void collectBindables();
  virtual void copyVariablesToMembers(); virtual void copyVariableToEnable(); virtual void activate(); virtual void update(); virtual void handleEvent();
  virtual void deactivate(); virtual void getMaxNumChildren(); virtual void getChildren(); virtual void isValid(); virtual void precompute();
  virtual hkbNode *cloneNode(hkbBehaviorGraph *behavior) const;
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
  bool isGenerator() const { return m_type >= 1 && m_type < 64; }
  bool isTransitionEffect() const { return m_type >= 48 && m_type < 64; }
};

class hkbBehaviorGraph {
public:
  char m_pad[0x118];
  hkPointerMap<hkbNode *, hkbNode *> *m_nodeTemplateToCloneMap;
  char m_pad2[0x128 - 0x120];
  hkArray<hkbNode *> m_recentlyCreatedClones;
  hkbNode *getOrCreateNodeClone(const hkbContext &context, hkbNode *nodeTemplate, bool mightBeOrphan);
};

// src: PC_PDB_2019 0x14173d8a0
hkbNode *hkbBehaviorGraph::getOrCreateNodeClone(const hkbContext &context, hkbNode *nodeTemplate,
                                                bool mightBeOrphan) {
  hkbNode *nodeClone;
  if (m_nodeTemplateToCloneMap) {
    nodeClone = m_nodeTemplateToCloneMap->getWithDefault(nodeTemplate, 0);
    if (!nodeClone) {
      nodeClone = nodeTemplate->isTransitionEffect() ? nodeTemplate : nodeTemplate->cloneNode(this);
      m_nodeTemplateToCloneMap->insert(nodeTemplate, nodeClone);
      if (mightBeOrphan)
        m_recentlyCreatedClones.pushBack(nodeClone);
    }
  } else {
    nodeClone = nodeTemplate;
  }
  if (nodeClone->m_nodeInfo == 0)
    nodeClone->m_nodeInfo = new hkbNodeInfo(nodeClone);
  hkbNodeInfo *nodeInfo = nodeClone->m_nodeInfo;
  nodeInfo->m_nodeTemplate = nodeTemplate;
  nodeInfo->assignIsGenerator(nodeClone->isGenerator());
  nodeInfo->m_behavior = nodeClone->m_type == 1 ? (hkbBehaviorGraph *)nodeClone : context.m_behavior;
  return nodeClone;
}
}   // namespace ns_hkbBehaviorGraph_getOrCreateNodeClone

// @f4 0x14173db10  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1195
namespace ns_hkbBehaviorGraph_deleteNodeClone {


typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkNodeMap;

class hkbNode : public hkReferencedObject
{
public:
    char pad10[0x42 - 0x10];
    signed char m_cloneState;       // 0x42
};

class hkbBehaviorGraph
{
public:
    void deleteNodeClone(hkbNode* nodeTemplate) const;

    char pad00[0x118];
    hkNodeMap* m_nodeTemplateToCloneMap;    // 0x118
};

// src: PC_PDB_2019 0x14173db10
void hkbBehaviorGraph::deleteNodeClone(hkbNode* nodeTemplate) const
{
    if (m_nodeTemplateToCloneMap)
    {
        hkbNode* clone = (hkbNode*)m_nodeTemplateToCloneMap->getWithDefault((unsigned __int64)nodeTemplate, 0);
        m_nodeTemplateToCloneMap->remove((unsigned __int64)nodeTemplate);
        clone->removeReference();
    }
    else if (nodeTemplate->m_cloneState == 2)
    {
        nodeTemplate->removeReference();
    }
}
}   // namespace ns_hkbBehaviorGraph_deleteNodeClone

// @f4 0x14173dbe0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1217
int64_t hkbBehaviorGraph_getNodeTemplate(int64_t self,int64_t nodeClone)
{
  if ((*(int64_t *)&((fields::hkbBehaviorGraph *)self)->m_nodeTemplateToCloneMap == 0) || (*(char *)&((fields::hkbNode *)nodeClone)->m_cloneState_m_storage == '\x01')) {
    return nodeClone;
  }
  return **(int64_t * *)&((fields::hkbNode *)nodeClone)->m_nodeInfo;
}

// @f4 0x14173de90  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:846
namespace ns_hkbBehaviorGraph_setGlobalTransitionData {
struct hkbBehaviorGraph;

struct hkbBehaviorGraph
{
    uint8_t pad0[0xe8];
    void* m_globalTransitionData; // +0xe8
    void setGlobalTransitionData(void* apArg2);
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
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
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

void hkbBehaviorGraph::setGlobalTransitionData(void* globalTransitionData)
{
    if (globalTransitionData != 0)
    {
        HkAddReference(globalTransitionData);
    }
    if (m_globalTransitionData != 0)
    {
        HkRemoveReference(m_globalTransitionData);
    }
    m_globalTransitionData = globalTransitionData;
}
}   // namespace ns_hkbBehaviorGraph_setGlobalTransitionData

// @f4 0x14173df20  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:851
namespace ns_hkbBehaviorGraph_getGlobalTransitionData {
struct hkbBehaviorGraph;

struct hkbBehaviorGraph
{
    uint8_t pad0[0xe8];
    void* m_globalTransitionData; // +0xe8
    void* getGlobalTransitionData();
};


void* hkbBehaviorGraph::getGlobalTransitionData()
{
    return m_globalTransitionData;
}
}   // namespace ns_hkbBehaviorGraph_getGlobalTransitionData

// @f4 0x14173df30  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:2996
namespace ns_hkbBehaviorGraph_computeUniqueNodeIds {
class Object;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;

struct hkbBehaviorGraph {
    uint8_t unk00[0x40];
    uint16_t m_id;
    void computeUniqueNodeIds(void* tag);
};

void hkbBehaviorGraph_computeUniqueNodeIdsInternal(hkbBehaviorGraph* owner, void* tag, ValueBuffer* buffer);

void hkbBehaviorGraph::computeUniqueNodeIds(void* nextIdInOut)
{
    if (m_id != 0)
        return;

    ValueBuffer rootwardTransitionDatas;
    rootwardTransitionDatas.data = 0;
    rootwardTransitionDatas.unk08 = 0;
    rootwardTransitionDatas.count = static_cast<int32_t>(0x80000000u);

    hkbBehaviorGraph_computeUniqueNodeIdsInternal(this, nextIdInOut, &rootwardTransitionDatas);

    int32_t count = rootwardTransitionDatas.count;
    rootwardTransitionDatas.unk08 = 0;
    if (count < 0)
        return;

    uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
    hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
    allocator->bufFree(rootwardTransitionDatas.data, bytes);
}
}   // namespace ns_hkbBehaviorGraph_computeUniqueNodeIds

// @f4 0x14173dfa0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:3099
namespace ns_hkbBehaviorGraph_getUniqueIdForTransitionEffect {
typedef decltype(((BSSpinLock*)0)->lockCount) SharedCount;

union Object {
    int fast;
    SharedCount shared;
};

struct hkbBehaviorGraph {
    uint8_t unk00[0x90];
    uint16_t* m_uniqueIdPool_m_data;
    Object count;
    uint8_t unk9c[0x10c];
    uint16_t m_nextUniqueId;
    uint16_t getUniqueIdForTransitionEffect();
};

uint16_t hkbBehaviorGraph::getUniqueIdForTransitionEffect()
{
    if (count.fast == 0) {
        return m_nextUniqueId++;
    }

    int index = count.shared;
    uint16_t* list = m_uniqueIdPool_m_data;
    uint16_t result = list[index - 1];
    count.shared = index - 1;
    return result;
}
}   // namespace ns_hkbBehaviorGraph_getUniqueIdForTransitionEffect

// @f4 0x14173dff0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:3118
namespace ns_hkbBehaviorGraph_getDynamicChildNodeId {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkbBehaviorGraph;

struct hkbNode
{
    uint8_t unknown000[0x40];
    uint16_t m_id;
};

uint16_t hkbBehaviorGraph_getDynamicChildNodeId(hkbBehaviorGraph* object, const hkbNode* parentNode)
{
    uint16_t value = parentNode->m_id;
    return 0xfbff - ++value;
}
}   // namespace ns_hkbBehaviorGraph_getDynamicChildNodeId

// @f4 0x141747060  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefVariant_clear {


struct hkArrayBase {
    hkRefVariant* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141747060
void hkArrayBase::clear() {
    hkRefVariant* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefVariant();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefVariant_clear

// @f4 0x141747120  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbNodeInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141747120)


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
}   // namespace ns_hkArray_hkbNodeInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141747180  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_GlobalTransitionData {
// src: PC_PDB_2019 0x140060630 (twin 0x141747180)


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
}   // namespace ns_hkArray_clearAndDeallocate_GlobalTransitionData

// @f4 0x1417471e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbGenerateNodesJob_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417471e0)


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
}   // namespace ns_hkArray_hkbGenerateNodesJob_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141747240  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbGeneratorOutput_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141747240)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbGeneratorOutput_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417472a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbNode_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417472a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_hkbNode_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141747300  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141747300

class hkbStateListener;

namespace hk
{

// Havok's memory allocator interface. The array frees its storage through
// bufFree; the entries before it are the rest of the interface.
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();                        // 0x00
    virtual void* blockAlloc(int numBytes);            // 0x08
    virtual void blockFree(void* p, int numBytes);     // 0x10
    virtual void* bufAlloc(int& numBytes);             // 0x18
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

} // namespace hk

// The heap allocator singleton every array of the behavior graph allocates from.
extern hk::MemoryAllocator hkContainerHeapAllocator_s_alloc;

// Allocator of the behavior graph's arrays: the global heap allocator.
struct hkContainerHeapAllocator
{
    static hk::MemoryAllocator& getInstance() { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray
{
public:
    void clearAndDeallocate();

private:
    T* m_data;              // 0x00: the elements
    int m_size;             // 0x08: number of elements in use
    int m_capacityAndFlags; // 0x0c: capacity in the low 30 bits, flags above
};

// Frees the storage the array owns, then resets it to the empty, non-owning
// state: a null data pointer, no elements, and the "do not deallocate" flag.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    m_size = 0;
    if (!(m_capacityAndFlags & 0x80000000))
    {
        int numBytes = (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T);
        Allocator::getInstance().bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}

template void hkArray<hkbStateListener*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141747360  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_void_hkContainerHeapAllocator_clearAndDeallocate_hkbBehaviorGraph {
// src: PC_PDB_2019 0x140060630 (twin 0x141747360)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_clearAndDeallocate_hkbBehaviorGraph

// @f4 0x1417473c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1417473c0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator

// @f4 0x141747420  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkRefVariant_hkContainerHeapAllocator_clearAndDeallocate {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x141747420
template <>
void hkArray<hkRefVariant, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefVariant));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkRefVariant_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417474f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417474f0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141747590  Havok/common/base/container/bitfield/hkBitField.inl:441

template <typename S> class hkBitFieldBase
{
public:
    static int countOnes(const unsigned int* words, int numBits);
};

extern const __m128i xmm_55555555555555555555555555555555;
extern const __m128i xmm_33333333333333333333333333333333;
extern const __m128i xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f;

// src: PC_PDB_2019 0x141747590
template <>
int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::countOnes(const unsigned int* words, int numBits)
{
    int count = 0;
    unsigned int mask = ~(0xffffffffu << ((numBits - 1) & 31));
    mask = (mask << 1) | 1;
    int index = ((numBits + 31) >> 5) - 1;
    __int64 wideIndex = index;
    if (wideIndex >= 0)
    {
        const __m128i alternatingBits = xmm_55555555555555555555555555555555;
        const __m128i alternatingPairs = xmm_33333333333333333333333333333333;
        const __m128i lowNibbles = xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f;
        const __m128i zero = _mm_castps_si128(_mm_setzero_ps());
        do
        {
            __m128i wordBits = _mm_cvtsi32_si128(words[wideIndex] & mask);
            __m128i evenBits = _mm_and_si128(wordBits, alternatingBits);
            __m128i pairCounts = _mm_add_epi8(_mm_and_si128(_mm_srli_epi16(wordBits, 1), alternatingBits), evenBits);
            __m128i lowPairCounts = _mm_and_si128(pairCounts, alternatingPairs);
            __m128i nibbleCounts = _mm_add_epi8(_mm_and_si128(_mm_srli_epi16(pairCounts, 2), alternatingPairs), lowPairCounts);
            __m128i byteCounts = _mm_and_si128(_mm_add_epi8(_mm_srli_epi16(nibbleCounts, 4), nibbleCounts), lowNibbles);
            __m128i partialSums = _mm_sad_epu8(byteCounts, zero);
            count += _mm_cvtsi128_si32(_mm_add_epi32(_mm_shuffle_epi32(partialSums, 0x4e), partialSums));

            --wideIndex;
            mask = ~0u;
        } while (wideIndex >= 0);
    }
    return count;
}

// @f4 0x141747640  Havok/behavior/behavior/node/hkbNode.inl:74
namespace ns_hkbNode_createAndAccessNodeInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)


class hkbNode;
class hkbBehaviorGraph;
struct hkbNodeChildInfo;

template <class T>
struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbNodeInfo
{
    hkbNodeInfo(hkbNode* nodeClone) throw()
    {
        m_nodeTemplate = 0;
        m_behavior = 0;
        m_rootwardmostParentClone = 0;
        m_parentClone = 0;
        m_nodeClone = nodeClone;
        m_index = -1;
        m_numParents = 0;
        m_countParents = 0;
        m_flags = 0;
    }

    void* operator new(size_t, void* p) throw() { return p; }

    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
    unsigned char m_countParents;
    signed char m_flags;
};

class hkbNode
{
public:
    char pad[0x48];
    hkbNodeInfo* m_nodeInfo;
    hkbNodeInfo& createAndAccessNodeInfo();
};

// src: PC_PDB_2019 0x141747640
hkbNodeInfo& hkbNode::createAndAccessNodeInfo()
{
    if (!m_nodeInfo)
    {
        void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbNodeInfo));
        m_nodeInfo = mem ? new (mem) hkbNodeInfo(this) : 0;
    }
    return *m_nodeInfo;
}
}   // namespace ns_hkbNode_createAndAccessNodeInfo

// @f4 0x1417476e0  Havok/common/base/container/stringmap/hkstringmap.h:93
namespace ns_hkStringMap_int_hkContainerHeapAllocator_get {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkResult
{
    uint32_t value;
    explicit hkResult(uint32_t status) : value(status) {}
};

template <typename T, typename Allocator>
struct hkCachedHashMap
{
    hkResult get(uint64_t key, uint64_t* outValue) const;
};

template <typename T, typename Allocator>
struct hkStringMap
{
    hkCachedHashMap<hkStringMapOperations, Allocator> map;
    hkResult get(char const* key, int* outValue) const;
};

hkResult hkStringMap<int, hkContainerHeapAllocator>::get(char const* key, int* out) const
{
    uint64_t tmp;
    if (map.get((uint64_t)key, &tmp).value == 0)
    {
        hkResult result(0);
        *out = (int)tmp;
        return result;
    }
    return hkResult(1);
}
}   // namespace ns_hkStringMap_int_hkContainerHeapAllocator_get

// @f4 0x141747b70  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_hkbGenerator_int_hkContainerHeapAllocator_hasKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_uint64(void*, void*, void*);

void* hkPointerMap_hkbGenerator_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMapBase_findKey_uint64(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_hkbGenerator_int_hkContainerHeapAllocator_hasKey

// @f4 0x141747bb0  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.inl:76
namespace ns_hkbGeneratorPartitionInfo_hasSameNumBones {
int __declspec(noalias) hkBitFieldBase_countOnes(__int64, int);

struct PartitionInfo
{
    unsigned int m_boneMask[8]; // +0x0
    unsigned int m_partitionMask; // +0x20
    short m_numBones; // +0x24
    short m_numMaxPartitions; // +0x26
};

bool hkbGeneratorPartitionInfo_hasSameNumBones(__int64 selfPtr, __int64 info, unsigned short numBonesInOutput)
{
    int count;
    if (((const PartitionInfo*)selfPtr)->m_numMaxPartitions > 0)
    {
        count = hkBitFieldBase_countOnes(selfPtr + 0x20, 0x20);
        if ((unsigned short)count != (unsigned short)((const PartitionInfo*)selfPtr)->m_numMaxPartitions)
            goto checkBones;
    }
    if (((const PartitionInfo*)info)->m_numMaxPartitions <= 0)
        goto returnTrue;
    count = hkBitFieldBase_countOnes(info + 0x20, 0x20);
    if ((unsigned short)count == (unsigned short)((const PartitionInfo*)info)->m_numMaxPartitions)
        goto returnTrue;
checkBones:
    if ((unsigned short)((const PartitionInfo*)selfPtr)->m_numBones != numBonesInOutput)
        return false;
returnTrue:
    return true;
}
}   // namespace ns_hkbGeneratorPartitionInfo_hasSameNumBones

// @f4 0x141747dc0  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.inl:71
namespace ns_hkbGeneratorPartitionInfo_isAllPartitions {
extern uint16_t hkBitFieldBase_countOnes(void* buffer, uint32_t size);

struct Record
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t data[0x20];
    uint16_t checksum;
};

bool hkbGeneratorPartitionInfo_isAllPartitions(Record* record)
{
    uint16_t expected = *(uint16_t *)&((fields::hkbGeneratorPartitionInfo *)record)->m_numMaxPartitions;
    if ((int16_t)expected > 0)
    {
        if (hkBitFieldBase_countOnes(record->data, 0x20) != expected)
            return false;
    }
    return true;
}
}   // namespace ns_hkbGeneratorPartitionInfo_isAllPartitions

// @f4 0x141747e70  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_int_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141747eb0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_short_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141747eb0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<short, hkContainerHeapAllocator>::pushBack(short const& e);
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_pushBack

// @f4 0x141747f10  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbNodeInfo_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkbNodeInfo_hkContainerHeapAllocator_pushBack

// @f4 0x141747f70  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_GlobalTransitionData {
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
}   // namespace ns_hkArray_pushBack_GlobalTransitionData

// @f4 0x141747fd0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbGeneratorOutput_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkbGeneratorOutput_hkContainerHeapAllocator_pushBack
