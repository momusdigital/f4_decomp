#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "havok_base.h"
#include <new>
extern unsigned long hkMonitorStream_m_instance;
extern const char str_lt[];
class hkMonitorStream {
  public:
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned m_time0, m_time1;
        __forceinline void setTime() { m_time0 = static_cast<unsigned>(__rdtsc()); }
    };
    struct TimerBeginListCommand : public TimerCommand {
        const char* m_nameOfFirstSplit;
    };
    static __forceinline hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

  private:
    hkPadSpu<char*> m_start, m_end, m_capacity, m_capacityMinus16;
};

#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }
#define TIMER_LIST(NAME1, NAME2) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME1; h->m_nameOfFirstSplit = NAME2; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

class hkaSkeleton;
class hkbCharacterSetup {
  public:
    char m_characterData[0x20];
    hkaSkeleton* m_animationSkeleton;
};
class hkbCharacter {
  public:
    char m_drivers[0x78];
    hkbCharacterSetup* m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
};
struct hkbSyncVariableSetup {
    void setRootBehavior(hkbBehaviorGraph& rootBehavior);
    void setCharacterSetup(const hkbCharacterSetup& characterSetup);
    void setCurrentBehavior(hkbBehaviorGraph& currentBehavior);
    char m_data[0x50];
};

struct hkbNodeChildInfo {
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents;
    hkUint8 m_countParents;
    enum Flags { FLAG_NONE = 0, FLAG_IGNORE_EVENTS = 1, FLAG_IS_GENERATOR = 1 << 1 };
    hkFlags<Flags, hkInt8> m_flags;
    bool isGenerator() const { return m_flags.anyIsSet(FLAG_IS_GENERATOR); }
};

class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
  public:
    virtual void collectBindables(void*);
    virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup,
                                            hkbBehaviorGraph& rootBehavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);
    hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
  public:
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext&);
    virtual void deactivate(const hkbContext&);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, void*);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    virtual void precompute(const hkbContext&);
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorPartitionInfo {
  public:
    hkbGeneratorPartitionInfo();
    hkUint32 m_boneMask[8], m_partitionMask[1];
    hkInt16 m_numBones, m_numMaxPartitions;
};
class hkbGenerator : public hkbNode {
  public:
    virtual void generate(const hkbContext&, const hkbGeneratorOutput**, hkbGeneratorOutput&, hkReal) const;
    hkbGeneratorPartitionInfo m_partitionInfo;
};
class hkbGeneratorOutputListener : public hkReferencedObject {
  public:
    virtual void handleOutput(const hkbNode&, const hkbGeneratorOutput&) = 0;
};
class hkbGeneratorOutputUtils {
  public:
    static void copyTrackData(const hkbGeneratorOutput&, hkbGeneratorOutput&, bool);
    static void copyDataToRootGeneratorOutput(const hkbGeneratorOutput&, const hkaSkeleton*,
                                              hkbGeneratorOutput&);
};

struct hkbNodePartitionInfo {
    int m_cpuOutputIndex, m_numNodesInPartition, m_numGeneratorsInPartition;
    hkBool m_runOnSpu, m_requiresOwnOutput;
};

class hkbBehaviorGraph {
  public:
    class GenerateWorkingData {
      public:
        char m_nodeToOutputMap[16];
        hkbBehaviorGraph& m_behaviorGraph;
        hkbContext& m_context;
        hkbGeneratorOutput& m_output;
        hkVector4f* m_outputTracksBuffer;
        unsigned* m_outputTracksBufferOffset;
        float* m_timeOffsets;
        GenerateWorkingData* m_nextData;
        float m_timeOffset;
        int m_nodeIndex;
        hkbGeneratorOutput::Tracks* tracks(int index) const {
            return reinterpret_cast<hkbGeneratorOutput::Tracks*>(m_outputTracksBuffer +
                                                                 (m_outputTracksBufferOffset[index] >> 4));
        }
        hkbBehaviorGraph& rootBehavior() const {
            return *(m_context.m_rootBehavior ? m_context.m_rootBehavior
                                              : m_context.m_character->m_behaviorGraph);
        }
    };
    char m_graphData[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;
    char m_outputData[0x50];
    hkbNodePartitionInfo* m_nodePartitionInfo;
};

struct hkbGeneratorOutput::Tracks {
    enum TrackFlags { TRACK_ADDITIVE = 3, TRACK_SPARSE_OR_PALETTE = 12, TRACK_FLAG_DISABLED = 16 };
    struct TrackHeader {
        short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        float m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkInt8 m_type;
    };
    int m_numBytes, m_numTracks;
    char m_reserved[8];
    // The buffer holds one header per track followed by the track data.
    TrackHeader m_trackHeaders[1];

    bool hasPose() const {
        return m_numTracks > 2 && m_trackHeaders[2].m_flags.noneIsSet(TRACK_FLAG_DISABLED);
    }
};

template <class T> class hkLocalBuffer {
  public:
    __forceinline hkLocalBuffer(int n) : m_data(hkAllocateStack<T>(n)), m_size(n) {}
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(m_data, m_size); }
    T* begin() { return m_data; }

  private:
    T* m_data;
    int m_size;
};

class ScopedOutput : public hkbGeneratorOutput {
  public:
    typedef Tracks::TrackHeader TrackHeader;
    struct Track {
        TrackHeader* m_header;
        hkReal* m_data;
        Track(TrackHeader* header, hkReal* data) : m_header(header), m_data(data) {}
        int getNumData() const { return m_header->m_numData; }
        hkQsTransformf* pose() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
    };
    __forceinline Track accessTrack(int index) {
        TrackHeader* header = &m_tracks->m_trackHeaders[index];
        hkReal* data = reinterpret_cast<hkReal*>(reinterpret_cast<char*>(m_tracks) + header->m_dataOffset);
        return Track(header, data);
    }
    __forceinline float* accessBoneWeights() {
        Track track = accessTrack(2);
        return reinterpret_cast<float*>(track.pose() + track.getNumData());
    }
    int getNumBoneWeights() const {
        if (m_tracks->hasPose())
            return m_tracks->m_trackHeaders[2].m_numData + 1;
        return 0;
    }
    __forceinline hkbGeneratorPartitionInfo& partitionInfo() {
        return *reinterpret_cast<hkbGeneratorPartitionInfo*>(accessBoneWeights() +
                                                             ((getNumBoneWeights() + 3) & ~3));
    }
    explicit ScopedOutput(Tracks* tracks) {
        m_tracks = tracks;
        m_deleteTracks = false;
    }
    ~ScopedOutput() {
        if (m_deleteTracks) {
            Tracks* tracks = m_tracks;
            hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), tracks);
        }
    }
    __forceinline void clearTracks() {
        for (int i = 0; i < m_tracks->m_numTracks; ++i) {
            m_tracks->m_trackHeaders[i].m_onFraction = 0;
            m_tracks->m_trackHeaders[i].m_flags.andWith(~Tracks::TRACK_ADDITIVE);
            if (m_tracks->m_trackHeaders[i].m_flags.anyIsSet(Tracks::TRACK_SPARSE_OR_PALETTE))
                m_tracks->m_trackHeaders[i].m_numData = 0;
        }
    }
};

class hkbCpuBehaviorJob {
    static void simulateCpuJob(hkbBehaviorGraph::GenerateWorkingData& data);
};

// src: PC_PDB_2019 0x141faf3d0
void hkbCpuBehaviorJob::simulateCpuJob(hkbBehaviorGraph::GenerateWorkingData& data) {
    const hkbNodePartitionInfo* partitions = data.m_behaviorGraph.m_nodePartitionInfo;
    const hkbNodeInfo* node = (*data.m_behaviorGraph.m_activeNodes)[data.m_nodeIndex];
    if (node->isGenerator()) {
        TIMER_LIST("Ltgenerate a node on CPU", "Stprepare children outputs");
        int numChildren = node->m_activeChildren.getSize();
        hkLocalBuffer<const hkbGeneratorOutput*> pointers(numChildren);
        const hkbGeneratorOutput** children = pointers.begin();
        hkLocalBuffer<char> storage(numChildren * sizeof(ScopedOutput));
        ScopedOutput* childOutputs = reinterpret_cast<ScopedOutput*>(storage.begin());
        int numGenerators = 0;
        for (int i = 0; i < numChildren; ++i) {
            hkbNode* child = node->m_activeChildren[i].m_nodeClone;
            if (child->m_nodeInfo->isGenerator()) {
                int index = partitions[child->m_nodeInfo->m_index].m_cpuOutputIndex;
                if (index == -1) {
                    children[numGenerators] = &data.m_output;
                } else {
                    ScopedOutput* childOutput =
                        new (&childOutputs[numGenerators]) ScopedOutput(data.tracks(index));
                    if (childOutput->m_tracks->hasPose()) {
                        children[numGenerators] = &childOutputs[numGenerators];
                        childOutput->partitionInfo() = static_cast<hkbGenerator*>(child)->m_partitionInfo;
                    }
                }
                ++numGenerators;
            }
        }

        {
            TIMER_INTERN("Stprepare main output");
            int index = partitions[data.m_nodeIndex].m_cpuOutputIndex;
            hkbGeneratorPartitionInfo partitionInfo;
            ScopedOutput output(index == -1 ? data.m_output.m_tracks : data.tracks(index));
            hkbGenerator* generator = static_cast<hkbGenerator*>(node->m_nodeClone);
            if ((numGenerators <= 0 || output.m_tracks != children[0]->m_tracks) && index != -1) {
                TIMER_INTERN("Stclear tracks");
                output.clearTracks();
                hkbGeneratorOutputUtils::copyTrackData(data.m_output, output, false);
            }
            if (output.m_tracks->hasPose())
                output.partitionInfo() = generator->m_partitionInfo;
            data.m_context.m_behavior = node->m_behavior;
            TIMER_INTERN("Stsync variables");
            hkbSyncVariableSetup syncVariableSetup;
            syncVariableSetup.setRootBehavior(data.rootBehavior());
            syncVariableSetup.setCharacterSetup(*data.m_context.m_character->m_setup);
            syncVariableSetup.setCurrentBehavior(*data.m_context.m_behavior);
            hkBool32 hasBindings =
                generator->copyVariablesToMembers(syncVariableSetup, data.rootBehavior(), false);
            hkbGeneratorOutput& target = index == -1 ? data.m_output : output;
            TIMER_INTERN("Stcall generate");
            data.m_context.m_syncVariableSetup = &syncVariableSetup;
            generator->generate(data.m_context, children, target, 0.0f);
            data.m_context.m_syncVariableSetup = 0;
            TIMER_INTERN("Streverse sync variables");
            if (hasBindings)
                generator->copyVariablesToMembers(syncVariableSetup, data.rootBehavior(), true);
            if (!data.m_timeOffsets && data.m_context.m_generatorOutputListener)
                data.m_context.m_generatorOutputListener->handleOutput(*node->m_nodeTemplate, output);
            data.m_context.m_behavior = 0;
            if (data.m_nodeIndex == data.m_behaviorGraph.m_activeNodes->getSize() - 1 &&
                output.m_tracks != data.m_output.m_tracks)
                hkbGeneratorOutputUtils::copyDataToRootGeneratorOutput(
                    output, data.m_context.m_character->m_setup->m_animationSkeleton, data.m_output);
            TIMER_INTERN(str_lt);
        }
    }
    ++data.m_nodeIndex;
}

#undef TIMER_INTERN
#undef TIMER_LIST
