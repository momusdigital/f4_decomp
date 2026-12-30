// Functions of Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
#include "havok_base.h"

// @f4 0x141fafb60  Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob.cpp:824
template <class T>
class hkLocalBuffer
{
public:
    explicit hkLocalBuffer(int size) : m_size(size)
    {
        m_data = hkAllocateStack<T>(size);
    }

    ~hkLocalBuffer()
    {
        const int size = (m_size * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* data = m_data;
        hkMemoryRouter::getInstance().stack().fastBlockFree(data, size);
    }

    T* begin() const { return m_data; }
    int getSize() const { return m_size; }

private:
    T* m_data;
    int m_size;
};

template <class K, class V, class Allocator = hkContainerHeapAllocator>
class hkLocalPointerMap : public hkPointerMap<K, V, Allocator>
{
    typedef hkPointerMap<K, V, Allocator> Base;

public:
    explicit hkLocalPointerMap(int numKeys)
        : Base(Base::UNINITIALIZED), m_buffer(Base::getSizeInBytesFor(numKeys))
    {
        this->init(m_buffer.begin(), m_buffer.getSize());
    }

    void clearAndDeallocate() { this->m_map.clearAndDeallocate(Allocator().get(this)); }

private:
    hkLocalBuffer<char> m_buffer;
};

class hkbNodeInfo;

class hkbNode
{
public:
    char m_unknown[0x48];
    hkbNodeInfo* m_nodeInfo;
};

class hkbNodeTemplate
{
public:
    char m_unknown[0x74];
    unsigned short m_numTracks;
    short m_numTracksSet;
};

struct hkbNodeChildInfo
{
    hkbNode* m_unknown;
    hkbNode* m_node;
    void* m_unknownTail;
};

class hkbNodeInfo
{
public:
    bool isGenerator() const
    {
        return (static_cast<unsigned int>(m_flags) >> 1) & 1;
    }

    hkbNode* m_unknown;
    hkbNodeTemplate* m_nodeTemplate;
    char m_unknownBeforeChildren[0x18];
    hkbNodeChildInfo* m_childInfos;
    char m_unknownBeforeIndex[8];
    short m_nodeIndex;
    short m_unknownBeforeFlags;
    signed char m_flags;
};

struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;
    int m_numNodes;
    int m_firstOutsideChildIndex;
    int m_unknown;
};

struct hkaSkeleton
{
    char m_unknown[0x30];
    unsigned short m_numBones;
};

struct hkbCharacterSetup
{
    char m_unknown[0x20];
    hkaSkeleton* m_animationSkeleton;
};

struct hkbCharacter
{
    char m_unknown[0x78];
    hkbCharacterSetup* m_setup;
};

struct hkbContext
{
    hkbCharacter* m_character;
};

class hkbBehaviorGraph
{
public:
    class GenerateWorkingData;

    char m_unknown[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;
    char m_unknownBeforePartitions[0x50];
    hkbNodePartitionInfo* m_nodePartitionInfo;
};


class hkbBehaviorGraph::GenerateWorkingData
{
public:
    hkPointerMap<hkbNode*, hkbGeneratorOutput*> m_nodeToOutputMap;
    hkbBehaviorGraph& m_behaviorGraph;
    const hkbContext& m_context;
};

struct hkbGenerateNodesJobNodeSetup
{
    hkbNode* m_node;
    void* m_data;
    void* m_tracks;
    int m_trackSizeBytes;
    int m_dataSizeBytes;
    int m_firstChildIndex;
    int m_numChildren;
    int m_nodeType;
    int m_spuOutputIndex;
    int m_cpuOutputIndex;
    int m_trackReadWriteFlags;
    char m_variableAndAttributeSetupIndex;
};

class hkbGenerateNodesJob
{
public:
    char m_unknown[0x28];
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;
    char m_unknownBeforeChildren[0x28];
    int* m_childrenIndices;
    char m_unknownBeforeChildrenSize[0x12];
    short m_childrenIndicesSizeBytes;
    char m_unknownBeforeNodeCount[4];
    unsigned char m_numNodes;
    unsigned char m_numIntermediateOutputsSpu;
};

struct hkbNodePartitionInfoInternal
{
    int m_partitionIndex;
    int m_nodeIndexInPartition;
    int m_spuOutputIndex;
    int m_numNodeSetups;
    int m_generatorType;
    hkBool m_outputOnCpu;
};

class hkbCpuBehaviorJob
{
    static void computeChildren(hkbGenerateNodesJob& job, hkbBehaviorGraph::GenerateWorkingData& data,
        hkbNodePartitionInfoInternal* nodePartitionInfoInternal, short* intermediateOutputSizes,
        int numTotalChildren, int firstNodeInPartitionIndex);
};

// src: PC_PDB_2019 0x141fafb60
void hkbCpuBehaviorJob::computeChildren(hkbGenerateNodesJob& job, hkbBehaviorGraph::GenerateWorkingData& data,
    hkbNodePartitionInfoInternal* nodePartitionInfoInternal, short* intermediateOutputSizes,
    int numTotalChildren, int firstNodeInPartitionIndex)
{
    hkbBehaviorGraph& graph = data.m_behaviorGraph;
    hkbNodePartitionInfo* partitionInfo = graph.m_nodePartitionInfo;
    const hkArray<hkbNodeInfo*>& activeNodes = *graph.m_activeNodes;
    int outsideIndex = partitionInfo[firstNodeInPartitionIndex].m_firstOutsideChildIndex;
    int numNodes = partitionInfo[firstNodeInPartitionIndex].m_numNodes;

    short childrenIndicesSize = static_cast<short>((numTotalChildren + 3) & ~3);
    job.m_childrenIndices = static_cast<int*>(hkMemoryRouter::easyAlloc(
        hkMemoryRouter::getInstance().temp(), childrenIndicesSize * static_cast<int>(sizeof(int))));
    job.m_childrenIndicesSizeBytes = static_cast<short>(childrenIndicesSize * sizeof(int));

    hkLocalPointerMap<int, int> outsideChildIndexMap(numTotalChildren);
    int childIndex = 0;
    int setupIndex = 0;
    for (int n = 0; n < numNodes; ++n)
    {
        hkbNodeInfo* nodeInfo = activeNodes[firstNodeInPartitionIndex + n];
        if (nodeInfo->isGenerator())
        {
            hkbGenerateNodesJobNodeSetup& nodeSetup = job.m_nodeSetups[setupIndex++];
            int numChildren = nodeSetup.m_numChildren;
            nodeSetup.m_numChildren = 0;
            nodeSetup.m_firstChildIndex = childIndex;
            for (int i = 0; i < numChildren; ++i)
            {
                hkbNodeInfo* childInfo = nodeInfo->m_childInfos[i].m_node->m_nodeInfo;
                int childNodeIndex = childInfo->m_nodeIndex;
                if (childInfo->isGenerator())
                {
                    ++nodeSetup.m_numChildren;
                    int index;
                    if (childNodeIndex < firstNodeInPartitionIndex)
                    {
                        int key = childNodeIndex + 1;
                        index = outsideChildIndexMap.getWithDefault(key, -1);
                        if (index == -1)
                        {
                            index = outsideIndex;
                            outsideChildIndexMap.insert(key, outsideIndex);
                            ++outsideIndex;
                        }
                    }
                    else
                    {
                        index = nodePartitionInfoInternal[childNodeIndex].m_nodeIndexInPartition;
                    }
                    job.m_childrenIndices[childIndex++] = index;
                }
            }
        }
    }

    job.m_numNodes += static_cast<unsigned char>(outsideChildIndexMap.getSize());
    for (hkPointerMap<int, int>::Iterator it = outsideChildIndexMap.getIterator();
         outsideChildIndexMap.isValid(it); it = outsideChildIndexMap.getNext(it))
    {
        int nodeIndex = outsideChildIndexMap.getKey(it) - 1;
        int nodeSetupIndex = outsideChildIndexMap.getValue(it);
        int cpuOutputIndex = partitionInfo[nodeIndex].m_cpuOutputIndex;
        job.m_nodeSetups[nodeSetupIndex].m_nodeType = 0xe;
        job.m_nodeSetups[nodeSetupIndex].m_trackReadWriteFlags = 1;
        job.m_nodeSetups[nodeSetupIndex].m_cpuOutputIndex = cpuOutputIndex;
        job.m_nodeSetups[nodeSetupIndex].m_spuOutputIndex = job.m_numIntermediateOutputsSpu;
        job.m_nodeSetups[nodeSetupIndex].m_variableAndAttributeSetupIndex = -1;

        hkbNodeTemplate* nodeTemplate = activeNodes[nodeIndex]->m_nodeTemplate;
        unsigned short numTracks = (nodeTemplate->m_numTracksSet > 0) ? nodeTemplate->m_numTracks
            : data.m_context.m_character->m_setup->m_animationSkeleton->m_numBones;
        intermediateOutputSizes[job.m_numIntermediateOutputsSpu] = static_cast<short>(numTracks);
        ++job.m_numIntermediateOutputsSpu;
    }

    outsideChildIndexMap.clearAndDeallocate();
}

// @f4 0x141fb0130  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkbModifier_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkbModifier;

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbModifier*>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbModifier_dtor
