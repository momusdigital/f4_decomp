#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkBitFieldStorage.h"

template <typename T>
class hkLocalBuffer
{
public:
    __forceinline hkLocalBuffer(int capacity)
    {
        m_data = hkAllocateStack<T>(capacity);
        m_size = capacity;
    }

    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack<T>(m_data, m_size);
    }

    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkLocalPointerMap : public hkPointerMap<K, V, Allocator>
{
public:
    inline hkLocalPointerMap(int numKeys)
        : hkPointerMap<K, V, Allocator>(hkPointerMap<K, V, Allocator>::UNINITIALIZED)
    {
        m_numData = hkPointerMap<K, V, Allocator>::m_map.getSizeInBytesFor(numKeys);
        m_data = hkAllocateStack<char>(m_numData);
        hkPointerMap<K, V, Allocator>::m_map.init(m_data, m_numData);
    }

    __forceinline ~hkLocalPointerMap()
    {
        hkPointerMap<K, V, Allocator>::m_map.clearAndDeallocate(Allocator().get(this));
        hkDeallocateStack<char>(m_data, m_numData);
    }

    char* m_data;
    int m_numData;
};


template <typename Storage>
class hkBitFieldBase
{
public:
    static int countOnes(const unsigned int* words, int numBits);
    Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > hkBitField;

enum hkbNodeType
{
    HKB_NODE_TYPE_MODIFIER_GENERATOR = 0x6,
    HKB_NODE_TYPE_OTHER_GENERATOR = 0xE,
    HKB_NODE_TYPE_FIRST_MODIFIER = 0x40,
};

struct hkbNodeInfo;
class hkbNode;
class hkbGenerator;
class hkbBehaviorGraph;

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkReferencedObject> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual void collectBindables() {}
    virtual void copyVariablesToMembers() {}
    virtual void copyVariableToEnable() {}
    virtual void activate() {}
    virtual void update() {}
    virtual void handleEvent() {}
    virtual void deactivate() {}
    virtual void getMaxNumChildren() {}
    virtual void getChildren() {}
    virtual void isValid() {}
    virtual void precompute() {}
    virtual void cloneNode() {}
    virtual void createInternalState() {}
    virtual void getInternalState() {}
    virtual void getInternalStateUser() {}
    virtual void setInternalState() {}
    virtual void setInternalStateUser() {}
    virtual void getActiveEvents() {}
    virtual void getActiveVariablesSpecial() {}
    virtual void generate() {}
    virtual bool canRecycleOutput() { return false; }

    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned __int16 m_id;
    hkEnum<int, signed char> m_cloneState;
    hkEnum<enum hkbNodeType, unsigned char> m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    __int16 m_numBones;
    __int16 m_numMaxPartitions;

    // True when no partition is switched off.
    __forceinline bool areAllPartitionsOn() const { return areAllOn(m_partitionMask, m_numMaxPartitions); }
    static __forceinline bool areAllOn(const unsigned int* mask, __int16 numPartitions)
    {
        return numPartitions <= 0 || static_cast<__int16>(hkBitField::countOnes(mask, 32)) == numPartitions;
    }
};

class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
};

struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
};

struct hkbNodeInfo
{
    enum Flags
    {
        FLAG_IGNORE_EVENTS = 0x1,
        FLAG_IS_GENERATOR = 0x2,
        FLAG_SYNC_TO_PARENT = 0x4,
        FLAG_STOPPED = 0x8,
        FLAG_HAS_ACTIVATE_BEEN_CALLED = 0x10,
        FLAG_TOUCHED = 0x20,
        FLAG_IS_MODIFIER_ENABLED = 0x40,
    };

    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> m_activeChildren;
    __int16 m_index;
    unsigned __int8 m_numParents;
    unsigned __int8 m_countParents;
    hkFlags<enum hkbNodeInfo::Flags, signed char> m_flags;

    __forceinline bool isGenerator() const { return (static_cast<int>(m_flags.get()) & FLAG_IS_GENERATOR) != 0; }
};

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
        __int16 m_capacity;
        __int16 m_numData;
        __int16 m_dataOffset;
        __int16 m_elementSizeBytes;
        float m_onFraction;
        hkFlags<int, signed char> m_flags;
        hkEnum<int, signed char> m_type;
    };

    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
};

static __forceinline const hkbGeneratorOutput::Tracks* getOutputTracks(const hkbGeneratorOutput& output)
{
    return output.m_tracks;
}

static __forceinline bool isOutputPoseValid(const hkbGeneratorOutput& output)
{
    return output.m_tracks->m_masterHeader.m_numTracks > 2 && (output.m_tracks->m_trackHeaders[2].m_flags.get() & 0x10) == 0;
}

static __forceinline int getOutputNumPoseWeights(const hkbGeneratorOutput& output)
{
    const hkbGeneratorOutput::Tracks* tracks = output.m_tracks;
    if (tracks->m_masterHeader.m_numTracks > 2 && (tracks->m_trackHeaders[2].m_flags.get() & 0x10) == 0)
        return tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
}

static __forceinline hkQsTransform* getOutputPoseData(const hkbGeneratorOutput& output)
{
    return reinterpret_cast<hkQsTransform*>(reinterpret_cast<char*>(output.m_tracks) + output.m_tracks->m_trackHeaders[2].m_dataOffset);
}

// The partitions of the pose follow its bone transforms and their weights.
static __forceinline hkbGeneratorPartitionInfo* getOutputPosePartitionInfo(const hkbGeneratorOutput& output)
{
    hkQsTransform* pose = getOutputPoseData(output);
    return reinterpret_cast<hkbGeneratorPartitionInfo*>(
        reinterpret_cast<float*>(pose + output.m_tracks->m_trackHeaders[2].m_numData) + HK_NEXT_MULTIPLE_OF(4, getOutputNumPoseWeights(output)));
}

class hkaSkeleton : public hkReferencedObject
{
public:
    struct Bone
    {
        hkStringPtr m_name;
        hkBool m_lockTranslation;
    };

    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<Bone, hkContainerHeapAllocator> m_bones;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<void*, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
};

class hkbCharacter : public hkReferencedObject
{
public:
    char m_pad[0x68];
    hkRefPtr<hkbCharacterSetup> m_setup;
};

struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;
    int m_numNodesInPartition;
    int m_numGeneratorsInPartition;
    hkBool m_runOnSpu;
    hkBool m_requiresOwnOutput;
};

struct hkbNodePartitionInfoInternal
{
    int m_partitionIndex;
    int m_nodeIndexInPartition;
    int m_spuOutputIndex;
    int m_numNodeSetups;
    hkEnum<enum hkbNodeType, int> m_generatorType;
    hkBool m_outputOnCpu;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData
    {
    public:
        hkPointerMap<hkbNode*, hkbGeneratorOutput*, hkContainerHeapAllocator> m_nodeToOutputMap;
        hkbBehaviorGraph& m_behaviorGraph;
        const hkbContext& m_context;
        hkbGeneratorOutput& m_output;
    };

    char m_padGraph[0x58];
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;
};

class hkbCpuUtils
{
public:
    static bool canGenerateOnSpu(hkbGenerator* gen, hkbNodeType nodeType, hkbBehaviorGraph& rootBehavior);
    static int computeSpuBytes(hkbGenerator* gen, hkbNodeType nodeType, hkbBehaviorGraph::GenerateWorkingData& data);
    static int computeSpuBytesForBehavior(const hkbBehaviorGraph& behavior);

    static int computeSpuNodePartitionInfo(
        hkbBehaviorGraph& rootBehavior,
        hkbNodePartitionInfo* nodePartitionInfoArray,
        hkbNodePartitionInfoInternal* nodePartitionInfoInternalArray,
        int maxPartitionBytes,
        hkbBehaviorGraph::GenerateWorkingData& data,
        short* intermediateGeneratorOutputSizes);
};

class hkbGeneratorOutputUtils
{
public:
    static int adjustTrackBufferSizeBytes(int trackBufferSizeBytesIn, int numBonesIn, int numBonesOut);
};

int _getOutputIndexFromPool(
    hkArray<int, hkContainerHeapAllocator>& pool,
    hkArray<unsigned short, hkContainerHeapAllocator>& poolSizes,
    unsigned short size);

// How many bones a generator writes: those of its partitions, or the tracks of the level of detail.
static __forceinline unsigned short getNumBones(const hkbGenerator* gen, short numTracksInLod)
{
    return gen->m_partitionInfo.m_numMaxPartitions > 0 ? gen->m_partitionInfo.m_numBones : numTracksInLod;
}

// True when the two outputs hold the same bones.
static __forceinline bool hasSameBones(const hkbGeneratorPartitionInfo& a, const hkbGeneratorPartitionInfo& b, short numBones)
{
    if (a.areAllPartitionsOn() && b.areAllPartitionsOn())
        return true;
    if (a.m_numBones == numBones)
        return true;
    return false;
}

// The bytes of a child generator's output with room for the given number of bones.
static __forceinline int getOutputBytes(const hkbGeneratorOutput& output, short numTracksInLod, short numBones)
{
    const int numBytes = getOutputTracks(output)->m_masterHeader.m_numBytes;
    return hkbGeneratorOutputUtils::adjustTrackBufferSizeBytes(numBytes, numTracksInLod, numBones);
}

// True when a generator can write over the output of its first child.
static __forceinline bool canRecycleChildOutput(const hkbNodeInfo* nodeInfo, short numBones)
{
    hkbGenerator* gen = static_cast<hkbGenerator*>(nodeInfo->m_nodeClone);
    if ((nodeInfo->m_activeChildren.getSize() > 0 || gen->m_type == HKB_NODE_TYPE_MODIFIER_GENERATOR) && gen->canRecycleOutput())
    {
        hkbGenerator* child = static_cast<hkbGenerator*>(nodeInfo->m_activeChildren[0].m_nodeClone);
        if (child->m_nodeInfo->m_numParents == 1 && hasSameBones(gen->m_partitionInfo, child->m_partitionInfo, numBones))
            return true;
    }
    return false;
}

// src: PC_PDB_2019 0x14201f220
int hkbCpuUtils::computeSpuNodePartitionInfo(
    hkbBehaviorGraph& rootBehavior,
    hkbNodePartitionInfo* nodePartitionInfoArray,
    hkbNodePartitionInfoInternal* nodePartitionInfoInternalArray,
    int maxPartitionBytes,
    hkbBehaviorGraph::GenerateWorkingData& data,
    short* intermediateGeneratorOutputSizes)
{
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& activeNodes = *(rootBehavior.m_activeNodes);
    const int numActiveNodes = activeNodes.getSize();
    const short numTracksInLod = static_cast<short>(data.m_context.m_character->m_setup->m_animationSkeleton->m_bones.getSize());
    hkLocalBuffer<int> numChildrenLeft(numActiveNodes);

    int currentPartitionIndex = -1;
    int partitionStart = -1;
    int currentPartitionBytes = 0;
    hkLocalPointerMap<int, int> childrenOutsideNodePartition(numActiveNodes);
    bool currentPartitionRunsOnSpu = false;
    int maxSpuBytes = 0;
    const hkbBehaviorGraph* currentBehavior = activeNodes[0]->m_behavior;
    int maxBehaviorBytes = computeSpuBytesForBehavior(*currentBehavior);
    int numBehaviors = 1;

    for (int i = 0; i < numActiveNodes; ++i)
    {
        hkbNodeInfo* nodeInfo = activeNodes[i];
        hkbNodePartitionInfo& info = nodePartitionInfoArray[i];
        hkbNodePartitionInfoInternal& infoInternal = nodePartitionInfoInternalArray[i];
        info.m_cpuOutputIndex = -2;
        infoInternal.m_spuOutputIndex = -2;
        info.m_runOnSpu = false;
        info.m_requiresOwnOutput = false;
        infoInternal.m_generatorType = HKB_NODE_TYPE_OTHER_GENERATOR;
        info.m_numNodesInPartition = 0;
        info.m_numGeneratorsInPartition = 0;
        infoInternal.m_numNodeSetups = 0;
        numChildrenLeft[i] = activeNodes[i]->m_numParents;

        if (activeNodes[i]->isGenerator())
        {
            hkbGenerator* gen = static_cast<hkbGenerator*>(nodeInfo->m_nodeClone);
            const hkbNodeType nodeType = gen->m_type;
            infoInternal.m_generatorType = nodeType;
            info.m_runOnSpu = canGenerateOnSpu(gen, nodeType, rootBehavior);
            const short numBones = getNumBones(gen, numTracksInLod);
            const int outputBytes = hkbGeneratorOutputUtils::adjustTrackBufferSizeBytes(
                getOutputTracks(data.m_output)->m_masterHeader.m_numBytes, numTracksInLod, numBones);
            if (info.m_runOnSpu)
            {
                const int spuBytes = computeSpuBytes(gen, infoInternal.m_generatorType, data);
                int extraSpuBytes;
                if (spuBytes > maxSpuBytes)
                {
                    extraSpuBytes = spuBytes - maxSpuBytes;
                    maxSpuBytes = spuBytes;
                }
                else
                    extraSpuBytes = 0;
                int nodeBytes = nodeInfo->m_activeChildren.getSize() * 4 + 0x56;
                int totalChildBytes = 0;
                int numNewChildren = 0;

                const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& children = nodeInfo->m_activeChildren;
                int newChildBytes = 0;
                for (int c = 0; c < children.getSize(); ++c)
                {
                    const hkbNodeChildInfo* childData = children.begin();
                    hkbNode* child = childData[c].m_nodeClone;
                    const int childBytes = getOutputBytes(data.m_output, numTracksInLod, getNumBones((static_cast<hkbGenerator*>(static_cast<unsigned char>(child->m_type - 1) <= 0x3e ? child : childData[0].m_nodeClone)), numTracksInLod)) + 0x56;
                    const int childIndex = child->m_nodeInfo->m_index;
                    if (nodePartitionInfoInternalArray[childIndex].m_partitionIndex != currentPartitionIndex && !childrenOutsideNodePartition.hasKey(childIndex + 1))
                    {
                        newChildBytes += childBytes;
                        childrenOutsideNodePartition.insert(childIndex + 1, childIndex + 1);
                        ++numNewChildren;
                    }
                    totalChildBytes += childBytes;
                }
                if (!canRecycleChildOutput(nodeInfo, numBones) || numNewChildren != 0)
                {
                    info.m_requiresOwnOutput = true;
                    nodeBytes += outputBytes;
                }
                int neededBytes = nodeBytes + extraSpuBytes;
                const hkbBehaviorGraph* behavior = nodeInfo->m_behavior;
                if (currentBehavior != behavior)
                {
                    const int behaviorBytes = computeSpuBytesForBehavior(*behavior);
                    currentBehavior = behavior;
                    if (behaviorBytes > maxBehaviorBytes)
                        maxBehaviorBytes = behaviorBytes;
                    ++numBehaviors;
                }
                int partitionBytes;
                if (!currentPartitionRunsOnSpu || (currentPartitionBytes + newChildBytes + neededBytes + maxBehaviorBytes > maxPartitionBytes) || (numBehaviors > 8))
                {
                    ++currentPartitionIndex;
                    partitionStart = i;
                    childrenOutsideNodePartition.clear();
                    maxSpuBytes = spuBytes > getOutputTracks(data.m_output)->m_masterHeader.m_numBytes ? spuBytes : getOutputTracks(data.m_output)->m_masterHeader.m_numBytes;
                    partitionBytes = totalChildBytes + 0x200 + nodeBytes + maxSpuBytes;
                    infoInternal.m_numNodeSetups += nodeInfo->m_activeChildren.getSize();
                    if (partitionBytes + maxBehaviorBytes > maxPartitionBytes)
                        info.m_runOnSpu = false;
                    if (!info.m_requiresOwnOutput)
                    {
                        partitionBytes += outputBytes;
                        info.m_requiresOwnOutput = true;
                    }
                    maxBehaviorBytes = computeSpuBytesForBehavior(*nodeInfo->m_behavior);
                    numBehaviors = 1;
                    currentPartitionBytes = 0;
                }
                else
                {
                    hkbNodePartitionInfoInternal& startInfo = nodePartitionInfoInternalArray[partitionStart];
                    startInfo.m_numNodeSetups += numNewChildren;
                    partitionBytes = newChildBytes + neededBytes;
                }
                currentPartitionBytes += partitionBytes;
            }
            else
            {
                currentPartitionBytes = 0;
                ++currentPartitionIndex;
                partitionStart = i;
                childrenOutsideNodePartition.clear();
                maxSpuBytes = 0;
            }
            currentPartitionRunsOnSpu = nodePartitionInfoArray[i].m_runOnSpu;
        }
        else
        {
            info.m_runOnSpu = currentPartitionRunsOnSpu;
        }
        nodePartitionInfoInternalArray[i].m_partitionIndex = currentPartitionIndex;
        ++nodePartitionInfoArray[partitionStart].m_numNodesInPartition;
        nodePartitionInfoArray[partitionStart].m_numGeneratorsInPartition += activeNodes[i]->isGenerator();
        nodePartitionInfoInternalArray[partitionStart].m_numNodeSetups += activeNodes[i]->isGenerator();
    }

    int nodeIndexInPartition = 0;
    for (int i = 0; i < numActiveNodes; ++i)
    {
        nodePartitionInfoInternalArray[i].m_outputOnCpu = false;
        if (activeNodes[i]->isGenerator())
        {
            if (i > 0 && nodePartitionInfoInternalArray[i].m_partitionIndex != nodePartitionInfoInternalArray[i - 1].m_partitionIndex)
                nodeIndexInPartition = 0;
            nodePartitionInfoInternalArray[i].m_nodeIndexInPartition = nodeIndexInPartition++;
            const int numChildren = activeNodes[i]->m_activeChildren.getSize();
            for (int c = 0; c < numChildren; ++c)
            {
                hkbNodePartitionInfoInternal& childInfo = nodePartitionInfoInternalArray[activeNodes[i]->m_activeChildren[c].m_nodeClone->m_nodeInfo->m_index];
                if (nodePartitionInfoInternalArray[i].m_partitionIndex != childInfo.m_partitionIndex)
                    childInfo.m_outputOnCpu = true;
            }
        }
        else
        {
            nodePartitionInfoInternalArray[i].m_nodeIndexInPartition = -1;
        }
    }
    nodePartitionInfoInternalArray[numActiveNodes - 1].m_outputOnCpu = true;

    for (int i = numActiveNodes - 1; i >= 0; --i)
    {
        const hkbNodeInfo* nodeInfo = activeNodes[i];
        if (nodeInfo->isGenerator())
        {
            hkbGenerator* gen = static_cast<hkbGenerator*>(nodeInfo->m_nodeClone);
            const unsigned short numBones = getNumBones(gen, numTracksInLod);
            if (!isOutputPoseValid(data.m_output))
                break;
            if (hasSameBones(*getOutputPosePartitionInfo(data.m_output), gen->m_partitionInfo, numBones))
                break;
            nodePartitionInfoArray[i].m_cpuOutputIndex = -1;
            if (!gen->canRecycleOutput())
                break;
        }
    }

    hkLocalArray<int> cpuOutputPool(numActiveNodes);
    hkLocalArray<int> spuOutputPool(numActiveNodes);
    hkLocalArray<unsigned short> cpuOutputPoolSizes(numActiveNodes);
    hkLocalArray<unsigned short> spuOutputPoolSizes(numActiveNodes);

    int previousPartitionIndex = nodePartitionInfoInternalArray[0].m_partitionIndex;
    int numCpuOutputs = 0;
    int numSpuOutputs = 0;
    for (int i = 0; i < numActiveNodes; ++i)
    {
        hkbNodeInfo* const& nodeInfo = activeNodes[i];
        if (!nodeInfo->isGenerator())
            continue;
        if (previousPartitionIndex != nodePartitionInfoInternalArray[i].m_partitionIndex)
        {
            spuOutputPool.clear();
            spuOutputPoolSizes.clear();
            numSpuOutputs = 0;
        }
        previousPartitionIndex = nodePartitionInfoInternalArray[i].m_partitionIndex;
        const hkbGenerator* gen = static_cast<hkbGenerator*>(nodeInfo->m_nodeClone);
        const int numChildren = nodeInfo->m_activeChildren.getSize();
        const short numBones = getNumBones(gen, numTracksInLod);
        const int firstChildIndex = numChildren == 0 ? -1 : nodeInfo->m_activeChildren[0].m_nodeClone->m_nodeInfo->m_index;
        const bool canRecycle = canRecycleChildOutput(nodeInfo, numBones);
        const bool recycleOnCpu = canRecycle && !nodePartitionInfoArray[i].m_runOnSpu && !nodePartitionInfoArray[firstChildIndex].m_runOnSpu;
        const bool recycleOnSpu = canRecycle && nodePartitionInfoInternalArray[i].m_partitionIndex == nodePartitionInfoInternalArray[firstChildIndex].m_partitionIndex;

        if (nodePartitionInfoInternalArray[i].m_outputOnCpu && nodePartitionInfoArray[i].m_cpuOutputIndex == -2)
        {
            int index = -2;
            if (recycleOnCpu)
                index = nodePartitionInfoArray[firstChildIndex].m_cpuOutputIndex;
            if (index == -2)
            {
                index = _getOutputIndexFromPool(cpuOutputPool, cpuOutputPoolSizes, numBones);
                if (index == -1)
                {
                    *intermediateGeneratorOutputSizes = numBones;
                    index = numCpuOutputs++;
                    ++intermediateGeneratorOutputSizes;
                }
            }
            nodePartitionInfoArray[i].m_cpuOutputIndex = index;
        }
        if (nodePartitionInfoArray[i].m_runOnSpu)
        {
            if (recycleOnSpu)
            {
                nodePartitionInfoInternalArray[i].m_spuOutputIndex = nodePartitionInfoInternalArray[firstChildIndex].m_spuOutputIndex;
            }
            else
            {
                int index = _getOutputIndexFromPool(spuOutputPool, spuOutputPoolSizes, numBones);
                if (index == -1)
                    index = numSpuOutputs++;
                nodePartitionInfoInternalArray[i].m_spuOutputIndex = index;
            }
        }
        for (int c = 0; c < numChildren; ++c)
        {
            hkbNode* child = activeNodes[i]->m_activeChildren[c].m_nodeClone;
            const int childIndex = child->m_nodeInfo->m_index;
            if (--numChildrenLeft[childIndex] == 0 && activeNodes[childIndex]->isGenerator())
            {
                const short childNumBones = getNumBones(static_cast<hkbGenerator*>(child), numTracksInLod);
                if (!recycleOnCpu && nodePartitionInfoArray[childIndex].m_cpuOutputIndex >= 0)
                {
                    cpuOutputPool.pushBack(nodePartitionInfoArray[childIndex].m_cpuOutputIndex);
                    cpuOutputPoolSizes.pushBack(childNumBones);
                }
                if (!recycleOnSpu && nodePartitionInfoInternalArray[childIndex].m_partitionIndex == nodePartitionInfoInternalArray[i].m_partitionIndex)
                {
                    spuOutputPool.pushBack(nodePartitionInfoInternalArray[childIndex].m_spuOutputIndex);
                    spuOutputPoolSizes.pushBack(childNumBones);
                }
            }
        }
    }
    return numCpuOutputs;
}
