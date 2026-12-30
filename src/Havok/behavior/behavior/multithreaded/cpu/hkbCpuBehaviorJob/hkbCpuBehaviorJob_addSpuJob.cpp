// src: PC_PDB_2019 0x141faf030
// src: Havok 2013.2 (Project Anarchy) Behavior/Behavior/Multithreaded/Cpu/hkbCpuBehaviorJob.h, hkbBehaviorJob.h, hkMonitorStream.h, hkMonitorStream.inl, hkbGeneratorOutput.h, hkbGeneratorOutput.inl, hkbCharacter.h, hkbCharacter.inl, hkJobQueue.h, hkbNode.h
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkbClipTrigger.h"
#include "shared/hkbEvent.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkbVariableValue.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkCriticalSection.h"
#include "types/hkSemaphore.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaAnimation.h"
#include "types/hkaAnimationControl.h"
#include "types/hkaDefaultAnimationControlMapperData.h"
#include "types/hkaMirroredSkeleton.h"

#ifndef HK_FORCE_INLINE
#define HK_FORCE_INLINE __forceinline
#endif
#ifndef HK_NULL
#define HK_NULL 0
#endif

template<class T0> class hkQueue;
class hkBitField;
class hkExternalJobProfiler;
struct hkJob;
class hkJobQueue;
struct hkJobQueueHwSetup;
struct hkSpuThreadPool;
class hkaAnimationBinding;
class hkaAnimationControlListener;
class hkaAnimationSampleAndCombineJobBase;
class hkaAnimationSampleOnlyJob;
class hkaAnnotationTrack;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlListener;
class hkaFootPlacementIkSolver;
struct hkaJobDoneNotifier;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAiControlDriver;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbClipGenerator;
class hkbClipTriggerArray;
class hkbCpuBehaviorJob;
class hkbCustomIdSelector;
class hkbDockingDriver;
class hkbEventInfo;
class hkbEventPayload;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutputUtils;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableInfo;
class hkbVariableValueSet;
class hkbWorld;
class hkaBoneAttachment;
class hkbAnimationBindingSet;

enum hkJobSpuType {};
enum hkJobType {};

// src: Havok 2013.2 hkbNode.h
enum hkbNodeType
{
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = 1,
    HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR = 2,
    HKB_NODE_TYPE_BLENDER_GENERATOR = 3,
    HKB_NODE_TYPE_CLIP_GENERATOR = 4
};

// src: PC_PDB_2019 hkbGeneratorOutput::TrackFlags
enum hkbTrackFlags
{
    TRACK_FLAG_ADDITIVE_POSE = 0x0001,
    TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 0x0002,
    TRACK_FLAG_PALETTE = 0x0004,
    TRACK_FLAG_SPARSE = 0x0008,
    TRACK_FLAG_DISABLED = 0x0010
};

enum hkbTrackTypes
{
    TRACK_TYPE_REAL = 0,
    TRACK_TYPE_QSTRANSFORM = 1,
    TRACK_TYPE_BINARY = 2
};

// src: PC_PDB_2019 hkbGeneratorOutput::Tracks
struct hkbGeneratorOutput::Tracks
{
    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        char m_unused[8];
    };

    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        hkFlags<hkbTrackFlags, signed char> m_flags;
        hkEnum<hkbTrackTypes, signed char> m_type;
    };

    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];

    HK_FORCE_INLINE bool trackExists(int trackId) const
    {
        return (m_masterHeader.m_numTracks > trackId) && m_trackHeaders[trackId].m_flags.noneIsSet(TRACK_FLAG_DISABLED);
    }

    HK_FORCE_INLINE int getNumTracks() const
    {
        return m_masterHeader.m_numTracks;
    }

    HK_FORCE_INLINE int getNumPoseLocal() const
    {
        return trackExists(2) ? m_trackHeaders[2].m_numData : 0;
    }

    HK_FORCE_INLINE const hkQsTransformf* getTrackDataQsTransform(int trackId) const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(this) + m_trackHeaders[trackId].m_dataOffset);
    }

    HK_FORCE_INLINE const hkQsTransformf& getWorldFromModel() const
    {
        return *getTrackDataQsTransform(0);
    }

    HK_FORCE_INLINE const hkQsTransformf* getPoseLocal() const
    {
        return getTrackDataQsTransform(2);
    }
};

// src: Havok 2013.2 hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return *hkMonitorStream__m_instance.getData();
    }

    HK_FORCE_INLINE char* getEnd() { return m_end.val(); }
    HK_FORCE_INLINE char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    HK_FORCE_INLINE hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    HK_FORCE_INLINE void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public hkMonitorStream::Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        HK_FORCE_INLINE void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_BEGIN_LIST "\x4c"
#define HK_MONITOR_COMMAND_SPLIT_LIST "S"
#define HK_MONITOR_COMMAND_END_LIST "\x6c"

#define HK_TIMER_INTERN(STREAM, NAME, COMMAND, OBJECT) { if (STREAM.memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(STREAM.getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); STREAM.setEnd(reinterpret_cast<char*>(&h[1])); } }

#define HK_TIMER_INTERN_LIST(STREAM, NAME1, NAME2, COMMAND, OBJECT) { if (STREAM.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(STREAM.getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME1; h->m_nameOfFirstSplit = HK_MONITOR_COMMAND_SPLIT_LIST HK_MONITOR_TYPE_TIMER NAME2; h->setTime(); STREAM.setEnd(reinterpret_cast<char*>(&h[1])); } }

#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, "", HK_MONITOR_COMMAND_END_TIMER, HK_NULL); }
#define HK_TIMER_BEGIN_LIST(NAME, FIRSTITEM) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN_LIST(mStream, NAME, FIRSTITEM, HK_MONITOR_COMMAND_BEGIN_LIST, HK_NULL); }
#define HK_TIMER_SPLIT_LIST(NEXTITEM) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NEXTITEM, HK_MONITOR_COMMAND_SPLIT_LIST, HK_NULL); }
#define HK_TIMER_END_LIST() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, "", HK_MONITOR_COMMAND_END_LIST, HK_NULL); }

// havok/source/behavior/behavior/node/hkbbindable.h:30 (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
// havok/source/behavior/behavior/node/hkbnode.h:191 (size 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
// havok/source/behavior/behavior/generator/hkbgenerator.h:25 (size 0x88)
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:40 (size 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};
    class GenerateWorkingData
    {
    public:
        hkPointerMap<hkbNode *,hkbGeneratorOutput *,hkContainerHeapAllocator> m_nodeToOutputMap;   // 0x0
        hkbBehaviorGraph& m_behaviorGraph;   // 0x10
        const hkbContext& m_context;   // 0x18
        hkbGeneratorOutput& m_output;   // 0x20
        hkVector4f* m_outputTracksBuffer;   // 0x28
        unsigned int* m_outputTracksBufferOffset;   // 0x30
        float* m_timeOffsets;   // 0x38
        hkbBehaviorGraph::GenerateWorkingData* m_nextData;   // 0x40
        float m_timeOffset;   // 0x48
        int m_nodeIndex;   // 0x4c
        short m_currentSpuPartitionIndex;   // 0x50
        bool m_setCharacterPose;   // 0x52
        bool m_initAtStartUp;   // 0x53
        unsigned char pad_0054[0xc];
    };
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
// Havok/behavior/behavior/multithreaded/cpu/hkbcpubehaviorjob.h:19 (size 0x1)
class hkbCpuBehaviorJob
{
private:
    static void addSpuJob(hkJobQueue & jobQueue, hkbBehaviorGraph::GenerateWorkingData & data);
};
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
struct hkJobQueueHwSetup
{
    enum CellRules {};
    enum SpuSchedulePolicy {};
    hkJobQueueHwSetup::CellRules m_cellRules;   // 0x0
    hkBool m_noSpu;   // 0x4
    hkJobQueueHwSetup::SpuSchedulePolicy m_spuSchedulePolicy;   // 0x8
    int m_numCpuThreads;   // 0xc
    hkArray<hkArray<int,hkContainerHeapAllocator>,hkContainerHeapAllocator> m_threadIdsSharingCaches;   // 0x10
};
template<class T0> class hkQueue
{
public:
    T0* m_data;   // 0x0
    int m_capacity;   // 0x8
    int m_head;   // 0xc
    int m_tail;   // 0x10
    int m_elementsInUse;   // 0x14
};
class hkJobQueue
{
public:
    struct CustomJobType;
    struct CustomJobTypeSetup;
    struct DynamicData;
    struct JobQueueEntry;
    struct hkJobHandlerFuncs;
    enum JobPriority
    {
        JOB_HIGH_PRIORITY = 0,
        JOB_LOW_PRIORITY = 1
    };
    enum WaitPolicy {};
    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];   // 0x10
    };
    struct DynamicData
    {
        short m_numActiveJobs[15];   // 0x0
        int m_masterThreadFinishingFlags;   // 0x20
        hkJobQueue::WaitPolicy m_waitPolicy;   // 0x24
        hkBool m_outOfMemory;   // 0x28
        unsigned short m_numThreadsWaiting[5];   // 0x2a
        hkQueue<hkJobQueue::JobQueueEntry> m_jobQueue[20];   // 0x38
        unsigned char pad_0218[0x8];
    };
    struct CustomJobType
    {
        hkJobType m_jobType;   // 0x0
        unsigned char m_jobSubType;   // 0x4
        unsigned char m_queueId;   // 0x5
    };
    struct hkJobHandlerFuncs
    {
        void* m_processJobFuncs;   // 0x0
        int m_numProcessJobFuncs;   // 0x8
        void* m_popJobFunc;   // 0x10
        void* m_finishJobFunc;   // 0x18
    };
    struct CustomJobTypeSetup
    {
        hkJobType m_jobType;   // 0x0
        unsigned char m_jobSubType;   // 0x4
        int m_threadId;   // 0x8
    };
    void addJob(hkJobQueue::JobQueueEntry & job, hkJobQueue::JobPriority priority);   // callee 0x1418eff10
    hkCriticalSection m_criticalSection;   // 0x0
    hkJobQueue::DynamicData* m_data;   // 0x28
    void* m_popJobFunc;   // 0x30
    void* m_finishJobFunc;   // 0x38
    const int m_numJobTypes;   // 0x40
    int m_cpuCacheQueuesBegin;   // 0x44
    int m_cpuCustomQueuesBegin;   // 0x48
    int m_cpuTypesQueuesBegin;   // 0x4c
    int m_numJobQueues;   // 0x50
    hkJobQueue::CustomJobType m_customJobs[2];   // 0x54
    int m_numCustomJobs;   // 0x64
    int m_cpuSemaphoreBegin;   // 0x68
    int m_directMapSemaphoreEnd;   // 0x6c
    int m_masterThreadQueue;   // 0x70
    hkJobQueueHwSetup m_hwSetup;   // 0x78
    hkBool m_queryRulesAreUpdated;   // 0x98
    hkSemaphore* m_queueSemaphores[5];   // 0xa0
    int m_numQueueSemaphores;   // 0xc8
    char m_nextQueueToGet[5][22];   // 0xcc
    char m_cpuThreadIndexToSemaphoreIndex[12];   // 0x13a
    hkJobQueue::hkJobHandlerFuncs m_jobFuncs[15];   // 0x148
    hkSpuThreadPool* m_threadPool;   // 0x328
    hkArray<hkJobQueue::CustomJobTypeSetup,hkContainerHeapAllocator> m_customJobSetup;   // 0x330
    hkExternalJobProfiler* m_externalJobProfiler;   // 0x340
    unsigned char pad_0348[0x8];
};
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
// src: PC_PDB_2019 hkbGenerateNodesJobNodeSetup
struct hkbGenerateNodesJobNodeSetup
{
    hkbNode* m_node;   // 0x0
    void* m_data;   // 0x8
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x10
    int m_trackSizeBytes;   // 0x18
    int m_dataSizeBytes;   // 0x1c
    int m_firstChildIndex;   // 0x20
    int m_numChildren;   // 0x24
    hkEnum<hkbNodeType, int> m_nodeType;   // 0x28
    int m_spuOutputIndex;   // 0x2c
    int m_cpuOutputIndex;   // 0x30
    int m_trackReadWriteFlags;   // 0x34
    char m_variableAndAttributeSetupIndex;   // 0x38
};
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};
class hkbGeneratorOutputUtils
{
public:
    static int adjustTrackBufferSizeBytes(int trackBufferSizeBytesIn, int numBonesIn, int numBonesOut);   // callee 0x14188b530
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
class hkbFootIkDriver : public hkReferencedObject
{
public:
    struct InternalLegData
    {
        hkVector4f m_groundPosition;   // 0x0
        hkVector4f m_groundNormal;   // 0x10
        hkaFootPlacementIkSolver* m_footIkSolver;   // 0x20
        float m_verticalError;   // 0x28
        hkBool m_hitSomething;   // 0x2c
        hkBool m_isPlantedMS;   // 0x2d
    };
    hkArray<hkbFootIkDriver::InternalLegData,hkContainerHeapAllocator> m_internalLegData;   // 0x10
    hkVector4f m_errorOutTranslation;   // 0x20
    hkQuaternionf m_alignWithGroundRotation;   // 0x30
    hkArray<hkQuaternionf,hkContainerHeapAllocator> m_prevAnkleRotLSA;   // 0x40
    hkBitField m_prevSetup;   // 0x50
    float m_worldFromModelFeedback;   // 0x68
    float m_prevIsFootIkEnabled;   // 0x6c
    hkBool m_isSetUp;   // 0x70
    hkBool m_isGroundPositionValid;   // 0x71
    hkBool m_isDisabled;   // 0x72
    float m_timeStep;   // 0x74
    float m_worldFromModelFeedbackGainGain;   // 0x78
};
// src: PC_PDB_2019 hkbGenerateNodesJob::CharacterInfo
struct hkbGenerateNodesJob::CharacterInfo
{
    hkQsTransformf m_initialWorldFromModel;   // 0x0
    hkVector4f m_modelUpMS;   // 0x30
    hkVector4f m_modelForwardMS;   // 0x40
    hkVector4f m_modelRightMS;   // 0x50
    hkVector4f m_worldUpWS;   // 0x60
    hkaSkeleton* m_animationSkeleton;   // 0x70
    hkaMirroredSkeleton* m_mirroredSkeleton;   // 0x78
    hkbFootIkDriver::InternalLegData* m_internalLegData;   // 0x80
    hkQsTransformf* m_lastCharacterPose;   // 0x88
    int m_numInternalLegData;   // 0x90
    float m_scale;   // 0x94
};
// src: PC_PDB_2019 hkbCharacter
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned long long m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;   // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;   // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;   // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;   // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;   // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
    hkRefPtr<hkbProjectData> m_projectData;   // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;   // 0x98
    hkbWorld* m_world;   // 0xa0
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
    hkbEventQueue* m_eventQueue;   // 0xb8
    void* m_characterLuaState;   // 0xc0
    hkbProjectAssetManager* m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4

    HK_FORCE_INLINE hkbFootIkDriver* getFootIkDriver() const { return m_footIkDriver; }
    HK_FORCE_INLINE const hkQsTransformf& getWorldFromModel() const { return m_generatorOutput->m_tracks->getWorldFromModel(); }
    HK_FORCE_INLINE const hkQsTransformf* getPoseLocal() const { return m_generatorOutput->m_tracks->getPoseLocal(); }
};
class hkbClipGenerator : public hkbGenerator
{
public:
    void computeAnimationData(hkbContext const & context, int numPoseLocal);   // callee 0x1418acae0
};

// src: PC_PDB_2019 0x141726400 hkbFootIkDriver::getInternalLegData
extern "C" const hkArray<hkbFootIkDriver::InternalLegData>& hkbFootIkDriver_getInternalLegData(const hkbFootIkDriver* self);

void hkbCpuBehaviorJob::addSpuJob(hkJobQueue& jobQueue, hkbBehaviorGraph::GenerateWorkingData& data)
{
    HK_TIMER_BEGIN_LIST("addSpuJob", "init job");

    data.m_currentSpuPartitionIndex++;

    hkbNodePartitionInfo* nodePartitionInfo = data.m_behaviorGraph.m_nodePartitionInfo;
    hkbGenerateNodesJob* job = data.m_behaviorGraph.m_jobs[data.m_currentSpuPartitionIndex];

    const int numNodes = nodePartitionInfo[data.m_nodeIndex].m_numNodesInPartition;
    const int numGenerators = nodePartitionInfo[data.m_nodeIndex].m_numGeneratorsInPartition;
    const int nextNodeIndex = data.m_nodeIndex + numNodes;

    job->m_behaviorGenerateData = &data;
    job->m_tracksTemplate = data.m_output.m_tracks;
    job->m_intermediateOutputTracksBufferCpu = data.m_outputTracksBuffer;
    job->m_intermediateOutputTracksBufferOffsetCpu = data.m_outputTracksBufferOffset;
    job->m_numIntermediateOutputsCpu = data.m_behaviorGraph.m_numIntermediateOutputs;

    const int numTracks = data.m_output.m_tracks->getNumTracks();
    job->m_tracksTemplateSizeBytes = static_cast<unsigned short>(sizeof(hkbGeneratorOutput::Tracks::TrackMasterHeader) + numTracks * sizeof(hkbGeneratorOutput::Tracks::TrackHeader));
    job->m_intermediateOutputTotalTracksBufferSizeSpu = 0;

    for (int i = 0; i < job->m_numIntermediateOutputsSpu; i++)
    {
        short* intermediateOutputSizes = job->m_intermediateOutputSizesSpu;
        hkbGeneratorOutput& output = data.m_output;
        short numBonesOut = intermediateOutputSizes[i];
        job->m_intermediateOutputTotalTracksBufferSizeSpu += hkbGeneratorOutputUtils::adjustTrackBufferSizeBytes(
            output.m_tracks->m_masterHeader.m_numBytes,
            output.m_tracks->getNumPoseLocal(),
            numBonesOut);
    }

    hkbFootIkDriver* footIkDriver = data.m_context.m_character->getFootIkDriver();
    if (footIkDriver == HK_NULL)
    {
        job->m_characterInfo->m_internalLegData = HK_NULL;
        job->m_characterInfo->m_numInternalLegData = 0;
    }
    else
    {
        const hkArray<hkbFootIkDriver::InternalLegData>& internalLegData = hkbFootIkDriver_getInternalLegData(footIkDriver);
        job->m_characterInfo->m_internalLegData = const_cast<hkbFootIkDriver::InternalLegData*>(internalLegData.begin());
        job->m_characterInfo->m_numInternalLegData = internalLegData.getSize();
    }

    job->m_characterInfo->m_initialWorldFromModel = data.m_context.m_character->getWorldFromModel();
    job->m_characterInfo->m_lastCharacterPose = const_cast<hkQsTransformf*>(data.m_context.m_character->getPoseLocal());

    HK_TIMER_SPLIT_LIST("init anim data");

    int i = 0;
    while (i < numGenerators)
    {
        hkbGenerateNodesJobNodeSetup& nodeSetup = job->m_nodeSetups[i];
        if (nodeSetup.m_nodeType == HKB_NODE_TYPE_CLIP_GENERATOR)
        {
            HK_TIMER_BEGIN("hkbClipGenerator", HK_NULL);
            hkbClipGenerator* clip = static_cast<hkbClipGenerator*>(nodeSetup.m_node);
            clip->computeAnimationData(
                data.m_context,
                data.m_output.m_tracks->getNumPoseLocal());
            HK_TIMER_END();
        }
        i++;
    }

    HK_TIMER_SPLIT_LIST("addJob");
    data.m_nodeIndex = nextNodeIndex;
    jobQueue.addJob(reinterpret_cast<hkJobQueue::JobQueueEntry&>(*job), hkJobQueue::JOB_LOW_PRIORITY);
    HK_TIMER_END_LIST();
}
