#include <new>
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hkaSkeleton;
class hkbNodeInternalStateInfo;
class hkbBehaviorGraph;

extern int hkBitFieldBase_countOnes(const unsigned int *words, int numBits);
// The callee forwards the full second argument to memcpy as a source pointer.
extern void hkString_memCpy(void *dst, const void *src, int n);

class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();
    void setNumLodBones(const hkaSkeleton &skeleton, short numLodBones);
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
};

static __forceinline bool partitionsIncomplete(const hkbGeneratorPartitionInfo &info) {
    const short numMax = info.m_numMaxPartitions;
    return numMax > 0 && static_cast<short>(hkBitFieldBase_countOnes(info.m_partitionMask, 32)) != numMax;
}

class hkbCharacterSetup {
public:
    char m_pad[0x20];
    const hkaSkeleton *m_animationSkeleton;
};
class hkbCharacter {
public:
    char m_pad[0x78];
    hkbCharacterSetup *m_setup;
    const hkbCharacterSetup *getSetup() const { return m_setup; }
};

class hkbNode {
public:
    virtual ~hkbNode();
};

class hkbGenerator : public hkbNode {
public:
    virtual void v01(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void collectBindables(); virtual void copyVariablesToMembers(); virtual void copyVariableToEnable(); virtual void activate();
    virtual void update(); virtual void handleEvent(); virtual void deactivate(); virtual void getMaxNumChildren();
    virtual void getChildren(); virtual void isValid(); virtual void precompute(); virtual void cloneNode();
    virtual void createInternalState(); virtual void getInternalState(); virtual void getInternalStateUser(); virtual void setInternalState();
    virtual void setInternalStateUser(); virtual void getActiveEvents(); virtual void getActiveVariablesSpecial(); virtual void generate();
    virtual bool canRecycleOutput() const;
    char m_pad[0x50 - 8];
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorPartitionInfo& accessPartitionInfo() { return m_partitionInfo; }
};

struct hkbNodeInfo {
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    char m_pad[0x3c - 0x10];
    hkInt8 m_flags;
    static bool bitSet(unsigned v, int bit) { return ((v >> bit) & 1) != 0; }
    bool isGenerator() const { return bitSet(m_flags, 1); }
};

struct hkbGeneratorOutput::Tracks {
    struct TrackHeader {
        hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        hkReal m_onFraction;
        hkUint8 m_flags;
        hkInt8 m_type;
    };
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
    enum { TRACK_POSE = 2, TRACK_ATTRIBUTES = 6 };
    bool trackExists(int trackId) const { return m_numTracks > trackId; }
    bool isTrackUsable(int trackId) const {
        return trackExists(trackId) && (m_trackHeaders[trackId].m_flags & 0x10) == 0;
    }
    int getNumPoseLocal() const {
        if (isTrackUsable(TRACK_POSE))
            return m_trackHeaders[TRACK_POSE].m_numData;
        return 0;
    }
    int getNumBoneWeights() const {
        if (isTrackUsable(TRACK_POSE))
            return m_trackHeaders[TRACK_POSE].m_numData + 1;
        return 0;
    }
    struct Track {
        TrackHeader *m_header;
        hkReal *m_data;
        Track(TrackHeader *header, hkReal *data) : m_header(header), m_data(data) {}
    };
    Track accessTrack(int trackId) {
        TrackHeader *header = &m_trackHeaders[trackId];
        char *base = reinterpret_cast<char *>(this);
        return Track(header, reinterpret_cast<hkReal *>(base + header->m_dataOffset));
    }
    float *accessBoneWeights() {
        Track trackInfo = accessTrack(TRACK_POSE);
        return reinterpret_cast<float *>(reinterpret_cast<hkQsTransformf *>(trackInfo.m_data) + trackInfo.m_header->m_numData);
    }
    hkbGeneratorPartitionInfo &accessPartitionInfo() {
        return *reinterpret_cast<hkbGeneratorPartitionInfo*>(accessBoneWeights() + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights()));
    }
};

struct hkbBehaviorGraphData {
    char m_pad[0x10];
    hkArray<hkReal> m_attributeDefaults;
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    class GenerateWorkingData {
    public:
        hkPointerMap<hkbNode *, hkbGeneratorOutput *> m_nodeToOutputMap;
        hkbBehaviorGraph &m_behaviorGraph;
        const hkbContext &m_context;
        hkbGeneratorOutput &m_output;
        hkVector4f *m_outputTracksBuffer;
        hkUint32 *m_outputTracksBufferOffset;
        hkReal *m_timeOffsets;
        GenerateWorkingData *m_nextData;
        hkReal m_timeOffset;
    };
    hkArray<hkbNodeInfo*>& getActiveNodes() { return *m_activeNodes; }
    void preGenerate(GenerateWorkingData &data, bool doUpdateActiveNodes, bool initNodeToOutputMap);

private:
    void copyVariablesToMembersRoot(const hkbContext &context, bool reverse, bool onlyEnable);
    void updateActiveNodes(const hkbContext &context,
                           hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> *nodeIdToInternalState);
    void updateSyncOnActiveNodes(const hkbContext &context);
    void computeTimestepForActiveNodes(float rootTimestep, float *nodeTimesteps);

    char m_pad[0xc8 - sizeof(hkbGenerator)];
    hkbBehaviorGraphData *m_data;
    char m_pad2[0xe0 - 0xd0];
    hkArray<hkbNodeInfo *> *m_activeNodes;
};

// src: PC_PDB_2019 0x14173cf90
void hkbBehaviorGraph::preGenerate(GenerateWorkingData &data, bool doUpdateActiveNodes, bool initNodeToOutputMap) {
    if (doUpdateActiveNodes) {
        copyVariablesToMembersRoot(data.m_context, false, false);
        updateActiveNodes(data.m_context, 0);
        updateSyncOnActiveNodes(data.m_context);
    }
    hkbGeneratorOutput *output;
    if (m_data && m_data->m_attributeDefaults.getSize() > 0) {
        output = &data.m_output;
        if (output->m_tracks->isTrackUsable(hkbGeneratorOutput::Tracks::TRACK_ATTRIBUTES)) {
            hkbGeneratorOutput::Tracks::Track attributes = output->m_tracks->accessTrack(hkbGeneratorOutput::Tracks::TRACK_ATTRIBUTES);
            hkbGeneratorOutput::Tracks *tracks = data.m_output.m_tracks;
            hkString_memCpy(attributes.m_data, m_data->m_attributeDefaults.begin(), m_data->m_attributeDefaults.getSize() * 4);
            tracks->m_trackHeaders[hkbGeneratorOutput::Tracks::TRACK_ATTRIBUTES].m_onFraction = 1.0f;
        }
    }
    bool hasPartitionInfo;
    if (data.m_output.m_tracks->isTrackUsable(hkbGeneratorOutput::Tracks::TRACK_POSE)) {
        hasPartitionInfo = true;
        hkbGeneratorOutput &poseData = data.m_output;
        hkbGeneratorOutput::Tracks::Track pose = poseData.m_tracks->accessTrack(hkbGeneratorOutput::Tracks::TRACK_POSE);
        int count = poseData.m_tracks->getNumBoneWeights();
        hkQsTransformf *transforms = reinterpret_cast<hkQsTransformf *>(pose.m_data);
        hkReal *weights = reinterpret_cast<hkReal *>(transforms + pose.m_header->m_numData);
        new (weights + HK_NEXT_MULTIPLE_OF(4, count)) hkbGeneratorPartitionInfo();
    } else {
        hasPartitionInfo = false;
    }
    if (initNodeToOutputMap) {
        for (int i = data.m_behaviorGraph.getActiveNodes().getSize() - 1; i >= 0; --i) {
            hkbNodeInfo *nodeInfo = data.m_behaviorGraph.getActiveNodes()[i];
            if (nodeInfo->isGenerator()) {
                hkbGenerator *nodeClone = static_cast<hkbGenerator *>(nodeInfo->m_nodeClone);
                output = &data.m_output;
                const int numPoseLocal = output->m_tracks->getNumPoseLocal();
                // Q14: Keep the node partition reference live across the partition check.
                hkbGeneratorPartitionInfo &nodePartition = nodeClone->accessPartitionInfo();
                if (hasPartitionInfo) {
                    if (nodePartition.m_numMaxPartitions > 0) {
                        nodePartition.setNumLodBones(*data.m_context.m_character->getSetup()->m_animationSkeleton,
                                                 static_cast<short>(numPoseLocal));
                    }
                    output = &data.m_output;
                    const hkbGeneratorPartitionInfo &outputInfo = data.m_output.m_tracks->accessPartitionInfo();
                    if ((partitionsIncomplete(outputInfo) || partitionsIncomplete(nodePartition)) &&
                        outputInfo.m_numBones != static_cast<short>(numPoseLocal))
                        break;
                }
                data.m_nodeToOutputMap.insert(nodeClone, output);
                if (!nodeClone->canRecycleOutput())
                    break;
            }
        }
    }
    if (!(data.m_timeOffset <= 0.0f)) {
        const int numNodes = m_activeNodes->getSize();
        data.m_timeOffsets = static_cast<hkReal *>(hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), numNodes * 4));
        computeTimestepForActiveNodes(data.m_timeOffset, data.m_timeOffsets);
    }
}
