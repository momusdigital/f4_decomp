// src: PC_PDB_2019 0x141faea30
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include <new.h>
#include "shared/hkbVariableBounds.h"
#include "types/hkaMirroredSkeleton.h"
#include "types/hkbAnimationBindingSet.h"

#define HK_NULL 0

class hkaSkeleton;
class hkaSkeletonMapper;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbGenerator;
class hkbBehaviorGraphData;
class hkbNode;
class hkbProjectData;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableInfo;
class hkbVariableValueSet;
struct hkbNodeChildInfo;
struct hkbNodePartitionInfo;

enum hkbNodeType
{
    HKB_NODE_TYPE_UNKNOWN = 0
};

class hkbNode
{
public:
    unsigned char m_jobSubType[0x74];
    unsigned short unknown074;
    short unknown076;
};

struct hkbNodeInfo
{
public:
    enum Flags
    {
        FLAG_IS_GENERATOR = 2
    };

    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
    unsigned char m_countParents;
    hkFlags<Flags, signed char> m_flags;

    bool isGenerator() const { return ((unsigned char)((unsigned int)m_flags.get() >> 1)) & 1; }
};

class hkbCharacterData
{
public:
    struct MirroredInfo
    {
        unsigned char m_jobSubType[0x28];
        int unknown028;
    };

    unsigned char m_jobSubType[0x40];
    hkVector4f unknown040;
    hkVector4f unknown050;
    hkVector4f unknown060;
    unsigned char unknown070[0x48];
    MirroredInfo* m_mirroredSkeletonInfo_m_pntr;
    unsigned char unknown0c0[0x20];
    float m_scale;
};

class hkbProjectData
{
public:
    unsigned char m_jobSubType[0x10];
    hkVector4f unknown010;
};

class hkaSkeleton
{
public:
    unsigned char m_jobSubType[0x30];
    unsigned short unknown030;
};

class hkbCharacterSetup
{
public:
    unsigned char m_jobSubType[0x10];
    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;

    const hkbCharacterData* getData() const { return m_data.val(); }
    const hkaMirroredSkeleton* getMirroredSkeleton() const;
};

class hkbCharacter
{
public:
    unsigned char m_jobSubType[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;
    unsigned char unknown080[8];
    hkRefPtr<hkbProjectData> m_projectData;
    unsigned char unknown090[0x48];
};

struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    hkbVariableInfo* m_variableInfos;
    hkbVariableInfo* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
    unsigned char unknown045[11];

    void setRootBehavior(hkbBehaviorGraph&);
    void setCurrentBehavior(hkbBehaviorGraph&);
    void setCharacterSetup(const hkbCharacterSetup&);
};

struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;
    int m_numNodesInPartition;
    int m_numGeneratorsInPartition;
    hkBool m_runOnSpu;
    hkBool m_requiresOwnOutput;
    unsigned char unknown00e[2];
};

struct hkbNodePartitionInfoInternal
{
    int m_partitionIndex;
    int m_nodeIndexInPartition;
    int m_spuOutputIndex;
    int m_numNodeSetups;
    hkEnum<hkbNodeType, int> m_generatorType;
    hkBool m_outputOnCpu;
};

struct hkbGenerateNodesJobNodeSetup
{
    hkbNode* m_node;
    void* m_data;
    hkbGeneratorOutput::Tracks* m_tracks;
    int m_trackSizeBytes;
    int m_dataSizeBytes;
    int m_firstChildIndex;
    int m_numChildren;
    hkEnum<hkbNodeType, int> m_nodeType;
    int m_spuOutputIndex;
    int m_cpuOutputIndex;
    int m_trackReadWriteFlags;
    signed char m_variableAndAttributeSetupIndex;
};

struct hkbBehaviorJob
{
    unsigned char m_jobSubType;
    unsigned char m_jobType_m_storage;
    unsigned char m_jobSpuType_m_storage;
    unsigned char unknown003;
    unsigned short m_size;
    short m_threadAffinity;
    unsigned char unknown008[8];
    void* m_behaviorGenerateData;
    unsigned char unknown018[8];
};

class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo
    {
        hkQsTransformf m_initialWorldFromModel;
        hkVector4f m_modelUpMS;
        hkVector4f m_modelForwardMS;
        hkVector4f m_modelRightMS;
        hkVector4f m_worldUpWS;
        hkaSkeleton* m_animationSkeleton;
        hkaMirroredSkeleton* m_mirroredSkeleton;
        void* m_internalLegData;
        hkQsTransformf* m_lastCharacterPose;
        int m_numInternalLegData;
        float m_scale;
        unsigned char unknown098[8];
    };

    struct VariableAndAttributeSetup : public hkbSyncVariableSetup
    {
        const int* m_attributeIdMap;
        int m_numAttributes;
        unsigned char unknown05c[4];
    };

    hkbGenerateNodesJob()
    {
        m_jobSubType = 1;
        m_jobType_m_storage = 7;
        m_jobSpuType_m_storage = 1;
        m_size = static_cast<unsigned short>(sizeof(hkbGenerateNodesJob));
        m_behaviorGenerateData = HK_NULL;
        m_threadAffinity = -1;
    }

    CharacterInfo* m_characterInfo;
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;
    hkbGeneratorOutput::Tracks* m_tracksTemplate;
    VariableAndAttributeSetup* m_variableAndAttributeSetups;
    hkVector4f* m_intermediateOutputTracksBufferCpu;
    short* m_intermediateOutputSizesSpu;
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;
    int* m_childrenIndices;
    float* m_attributes;
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;
    unsigned int m_numIntermediateOutputsCpu;
    unsigned short m_tracksTemplateSizeBytes;
    short m_childrenIndicesSizeBytes;
    short m_numVariableAndAttributeSetups;
    unsigned short m_numAttributes;
    unsigned char m_numNodes;
    unsigned char m_numIntermediateOutputsSpu;
    signed char m_nodeSetupIndexOfRootNode;
};

class hkbBehaviorGraph
{
public:
    class GenerateWorkingData
    {
    public:
        hkPointerMap<hkbNode*, hkbGeneratorOutput*, hkContainerHeapAllocator> m_nodeToOutputMap;
        hkbBehaviorGraph& m_behaviorGraph;
        const hkbContext& m_context;
        hkbGeneratorOutput& m_output;
        hkVector4f* m_outputTracksBuffer;
        unsigned int* m_outputTracksBufferOffset;
        float* m_timeOffsets;
        GenerateWorkingData* m_nextData;
        float m_timeOffset;
        int m_nodeIndex;
        short m_currentSpuPartitionIndex;
        bool m_setCharacterPose;
        bool m_initAtStartUp;
        unsigned char unknown054[12];
    };

    enum VariableMode
    {
        VARIABLE_MODE_0 = 0
    };

    unsigned char m_jobSubType[0x88];
    hkEnum<VariableMode, signed char> m_variableMode;
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;
    unsigned char m_mirroredSkeletonInfo_m_pntr[0x28];
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;
    unsigned char unknown0e8[0x50];
    hkbNodePartitionInfo* m_nodePartitionInfo;
    unsigned char unknown140[0x18];
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;
    unsigned char unknown168[0x30];
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
    unsigned char unknown1a8[8];
};

class hkbCpuBehaviorJob
{
    static void initSpuJob(hkbBehaviorGraph::GenerateWorkingData&, hkbNodePartitionInfoInternal*, const int);
    static void initNodeSetup(hkbGenerateNodesJobNodeSetup&, hkbGenerateNodesJob&, hkbBehaviorGraph::GenerateWorkingData&);
    static void computeChildren(hkbGenerateNodesJob&, hkbBehaviorGraph::GenerateWorkingData&, hkbNodePartitionInfoInternal*, short*, const int, const int);
};

int hkbBehaviorGraph_getNumAttributes(const hkbBehaviorGraph* behaviorGraph); // hkbBehaviorGraph::getNumAttributes

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static hkMonitorStream* getInstancePtr()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return hkMonitorStream__m_instance.getData();
    }

    static hkMonitorStream& getInstance() { return *getInstancePtr(); }

    __forceinline char* getEnd() { return m_end; }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl
#define HK_TIMER_BEGIN_LIST( NAME, FIRSTITEM ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if ( mStream.memoryAvailable() ) { hkMonitorStream::TimerBeginListCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>( mStream.getEnd() ); h->m_commandAndMonitor = "L" "t" NAME; h->m_nameOfFirstSplit = "S" "t" FIRSTITEM; h->setTime(); mStream.setEnd( reinterpret_cast<char*>( h + 1 ) ); } }
#define HK_TIMER_SPLIT_LIST( NEXTITEM ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if ( mStream.memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>( mStream.getEnd() ); h->m_commandAndMonitor = "S" "t" NEXTITEM; h->setTime(); mStream.setEnd( reinterpret_cast<char*>( h + 1 ) ); } }
#define HK_TIMER_END_LIST() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if ( mStream.memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>( mStream.getEnd() ); h->m_commandAndMonitor = "l" "t" ""; h->setTime(); mStream.setEnd( reinterpret_cast<char*>( h + 1 ) ); } }

void hkbCpuBehaviorJob::initSpuJob(hkbBehaviorGraph::GenerateWorkingData& data, hkbNodePartitionInfoInternal* partitionInfoInternal, const int firstNodeInPartitionIndex)
{
    HK_TIMER_BEGIN_LIST( "initSpuJob", "create spu job" );

    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* activeNodes = data.m_behaviorGraph.m_activeNodes;
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator>& jobs = data.m_behaviorGraph.m_jobs;
    hkbNodePartitionInfo* partitionInfos = data.m_behaviorGraph.m_nodePartitionInfo;
    int numGeneratorsInPartition = partitionInfos[firstNodeInPartitionIndex].m_numGeneratorsInPartition;
    int numNodesInPartition = partitionInfos[firstNodeInPartitionIndex].m_numNodesInPartition;
    int jobIndex = jobs.getSize();

    hkbGenerateNodesJob* jobAlloc = static_cast<hkbGenerateNodesJob*>(hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().temp(), sizeof(hkbGenerateNodesJob)));
    jobs.pushBack(jobAlloc);
    if (jobs[jobIndex])
        ::new (jobs[jobIndex]) hkbGenerateNodesJob();
    hkbGenerateNodesJob* job = jobs[jobIndex];

    job->m_childrenIndices = HK_NULL;
    job->m_attributes = HK_NULL;
    job->m_childrenIndicesSizeBytes = 0;
    job->m_numNodes = static_cast<unsigned char>(numGeneratorsInPartition);

    hkMemoryRouter* memoryRouter = hkMemoryRouter::getInstancePtr();
    job->m_variableAndAttributeSetups = static_cast<hkbGenerateNodesJob::VariableAndAttributeSetup*>(hkMemoryRouter::easyAlloc(memoryRouter->temp(), sizeof(hkbGenerateNodesJob::VariableAndAttributeSetup) * 8));
    job->m_numVariableAndAttributeSetups = 0;
    job->m_numAttributes = 0;
    job->m_intermediateOutputSizesSpu = HK_NULL;
    job->m_numIntermediateOutputsSpu = 0;

    const hkbCharacterData* characterData = data.m_context.m_character->m_setup->getData();
    job->m_characterInfo = static_cast<hkbGenerateNodesJob::CharacterInfo*>(hkMemoryRouter::easyAlloc(memoryRouter->temp(), sizeof(hkbGenerateNodesJob::CharacterInfo)));

    job->m_characterInfo->m_modelUpMS = characterData->unknown040;
    job->m_characterInfo->m_modelForwardMS = characterData->unknown050;
    job->m_characterInfo->m_modelRightMS = characterData->unknown060;
    job->m_characterInfo->m_worldUpWS = data.m_context.m_character->m_projectData->unknown010;
    job->m_characterInfo->m_scale = characterData->m_scale;
    job->m_characterInfo->m_animationSkeleton = const_cast<hkaSkeleton*>(data.m_context.m_character->m_setup->m_animationSkeleton.val());
    if (characterData->m_mirroredSkeletonInfo_m_pntr && characterData->m_mirroredSkeletonInfo_m_pntr->unknown028 > 0)
        job->m_characterInfo->m_mirroredSkeleton = const_cast<hkaMirroredSkeleton*>(data.m_context.m_character->m_setup->getMirroredSkeleton());
    else
        job->m_characterInfo->m_mirroredSkeleton = HK_NULL;

    job->m_nodeSetupIndexOfRootNode = -1;

    HK_TIMER_SPLIT_LIST( "allocate node setups" );

    job->m_nodeSetups = static_cast<hkbGenerateNodesJobNodeSetup*>(hkMemoryRouter::easyAlloc(memoryRouter->temp(), partitionInfoInternal[firstNodeInPartitionIndex].m_numNodeSetups * sizeof(hkbGenerateNodesJobNodeSetup)));

    char numIntermediateOutputsSpu = 0;
    short* intermediateOutputSizes = hkAllocateStack<short>(numNodesInPartition);

    hkbBehaviorGraph* previousBehavior = HK_NULL;
    int numChildren = 0;
    int nodeSetupIndex = 0;

    hkbNodePartitionInfo* partitionInfo = partitionInfos + firstNodeInPartitionIndex;
    hkbNodePartitionInfoInternal* internalCursor = partitionInfoInternal + firstNodeInPartitionIndex;

    for (int i = 0; i < numNodesInPartition; i++, ++partitionInfo, ++internalCursor)
    {
        const int nodeIndex = firstNodeInPartitionIndex + i;
        hkbNodeInfo* nodeInfo = (*activeNodes)[nodeIndex];
        if (nodeInfo->isGenerator())
        {

        hkbGenerateNodesJobNodeSetup& nodeSetup = job->m_nodeSetups[nodeSetupIndex];

        nodeSetup.m_spuOutputIndex = internalCursor->m_spuOutputIndex;
        nodeSetup.m_node = nodeInfo->m_nodeClone;
        nodeSetup.m_nodeType = internalCursor->m_generatorType;

        if (previousBehavior != nodeInfo->m_behavior)
        {
            hkbGenerateNodesJob::VariableAndAttributeSetup& setup = job->m_variableAndAttributeSetups[job->m_numVariableAndAttributeSetups];
            setup.setRootBehavior(data.m_behaviorGraph);
            setup.setCurrentBehavior(*nodeInfo->m_behavior);
            setup.setCharacterSetup(*data.m_context.m_character->m_setup.val());
            setup.m_hasEnableChanged = false;
            setup.m_attributeIdMap = nodeInfo->m_behavior->m_internalToRootAttributeIdMap.begin();
            setup.m_numAttributes = hkbBehaviorGraph_getNumAttributes(nodeInfo->m_behavior);
            ++job->m_numVariableAndAttributeSetups;
            previousBehavior = nodeInfo->m_behavior;
        }

        nodeSetup.m_variableAndAttributeSetupIndex = static_cast<signed char>(job->m_numVariableAndAttributeSetups - 1);

        if (partitionInfo->m_requiresOwnOutput && nodeSetup.m_spuOutputIndex >= numIntermediateOutputsSpu)
        {
            unsigned short numTracks = nodeInfo->m_nodeClone->unknown076 > 0 ? nodeInfo->m_nodeClone->unknown074 : data.m_context.m_character->m_setup->m_animationSkeleton.val()->unknown030;
            intermediateOutputSizes[numIntermediateOutputsSpu] = static_cast<short>(numTracks);
            ++numIntermediateOutputsSpu;
        }

        nodeSetup.m_tracks = HK_NULL;

        int numNodeChildren = nodeInfo->m_activeChildren.getSize();
        nodeSetup.m_numChildren = numNodeChildren;
        numChildren += numNodeChildren;

        if (internalCursor->m_outputOnCpu)
        {
            nodeSetup.m_cpuOutputIndex = partitionInfo->m_cpuOutputIndex;
            nodeSetup.m_trackReadWriteFlags = 2;
        }
        else
            nodeSetup.m_trackReadWriteFlags = 0;

        const_cast<hkbContext&>(data.m_context).m_behavior = nodeInfo->m_behavior;
        initNodeSetup(nodeSetup, *job, data);
        const_cast<hkbContext&>(data.m_context).m_behavior = HK_NULL;

        if (nodeIndex == activeNodes->getSize() - 1)
            job->m_nodeSetupIndexOfRootNode = static_cast<signed char>(nodeSetupIndex);

        ++nodeSetupIndex;
        }
    }

    job->m_numIntermediateOutputsSpu = static_cast<unsigned char>(numIntermediateOutputsSpu);

    HK_TIMER_SPLIT_LIST( "prepare children" );

    if (numChildren > 0)
        computeChildren(*job, data, partitionInfoInternal, intermediateOutputSizes, numChildren, firstNodeInPartitionIndex);

    if (job->m_numIntermediateOutputsSpu != 0)
    {
        int intermediateOutputSizesSize = (job->m_numIntermediateOutputsSpu * sizeof(short) + 15) & ~15;
        job->m_intermediateOutputSizesSpu = static_cast<short*>(hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), intermediateOutputSizesSize));
        hkString::memCpy(job->m_intermediateOutputSizesSpu, intermediateOutputSizes, intermediateOutputSizesSize);
    }

    HK_TIMER_END_LIST();

    hkDeallocateStack<short>(intermediateOutputSizes, numNodesInPartition);
}
