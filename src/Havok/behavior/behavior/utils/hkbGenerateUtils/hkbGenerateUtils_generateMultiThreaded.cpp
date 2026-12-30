// src: PDB 0x1419b76d0 hkbGenerateUtils::generateMultiThreaded (see NOTES.md for the decoded semantics).
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"

class hkbBehaviorGraph;
class hkbCharacter;
class hkbGenerateNodesJob;
class hkbNode;
class hkJobQueue;
class hkTaskQueue;
class hkThreadPool;
struct hkTimerData;

// src: Havok 2014.1.0 SDK hkJobQueue.h:26-56 (hkJobType / hkJobSpuType enumerators).
enum hkJobType
{
    HK_JOB_TYPE_DYNAMICS,
    HK_JOB_TYPE_COLLIDE,
    HK_JOB_TYPE_COLLISION_QUERY,
    HK_JOB_TYPE_RAYCAST_QUERY,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_COMBINE,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_BLEND,
    HK_JOB_TYPE_ANIMATION_MAPPING,
    HK_JOB_TYPE_BEHAVIOR,
    HK_JOB_TYPE_CLOTH,
    HK_JOB_TYPE_DESTRUCTION,
    HK_JOB_TYPE_UNIT_TEST,
    HK_JOB_TYPE_CHARACTER_PROXY,
    HK_JOB_TYPE_VEHICLE,
    HK_JOB_TYPE_COLLIDE_STATIC_COMPOUND,
    HK_JOB_TYPE_HAVOK_MAX,
    HK_JOB_TYPE_USER_0 = HK_JOB_TYPE_HAVOK_MAX,
    HK_JOB_TYPE_MAX
};

enum hkJobSpuType
{
    HK_JOB_SPU_TYPE_INVALID,
    HK_JOB_SPU_TYPE_ENABLED,
    HK_JOB_SPU_TYPE_DISABLED
};

// src: Havok 2014.1.0 SDK hkJobQueue.h:59-70 and hkJobQueue.inl:9-18 (hkJob ctor sets threadAffinity -1).
struct hkJob
{
    hkJob(hkJobType jobType, hkUint32 jobSubType, hkUint16 size, hkJobSpuType jobSpuType = HK_JOB_SPU_TYPE_ENABLED)
        : m_jobSubType((unsigned char)jobSubType), m_jobType(jobType), m_jobSpuType(jobSpuType), m_size(size), m_threadAffinity(-1)
    {
    }
    hkJob() {}

    __declspec(align(16)) unsigned char m_jobSubType;   // 0x0 (hkJobQueue.h:64 HK_ALIGN16)
    hkEnum<hkJobType, unsigned char> m_jobType;          // 0x1
    hkEnum<hkJobSpuType, unsigned char> m_jobSpuType;    // 0x2
    unsigned short m_size;                               // 0x4
    short m_threadAffinity;                              // 0x6
    unsigned char pad_0008[0x8];
};

// src: Havok 2014.1.0 SDK hkJobQueue.h (JobQueueEntry : hkJob with m_data, JobPriority, JobStatus).
class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        JobQueueEntry() {}
        unsigned char m_data[240];   // 0x10
    };
    enum JobPriority
    {
        JOB_HIGH_PRIORITY,
        JOB_LOW_PRIORITY
    };
    enum JobStatus
    {
        JOB_INVALID = -1,
        GOT_NEXT_JOB,
        NO_JOBS_AVAILABLE,
        ALL_JOBS_FINISHED,
        JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF,
        SPU_QUIT_ELF
    };

    void addJob(JobQueueEntry& job, JobPriority priority);
    JobStatus processAllJobs(bool addTimers = true);
};

// src: Havok 2014.1.0 SDK hkThreadPool.h:19-61 (virtual order; processJobQueue is slot 4, waitForCompletion slot 7).
class hkThreadPool : public hkReferencedObject
{
public:
    virtual ~hkThreadPool() {}
    virtual void processJobQueue(hkJobQueue* jobQueue, hkJobType firstJobType = HK_JOB_TYPE_MAX) = 0;
    virtual void processTaskQueue(hkTaskQueue* taskQueue, int waitingMode) = 0;
    virtual bool isProcessing() const = 0;
    virtual void waitForCompletion() = 0;
    virtual int getNumThreads() const = 0;
    virtual void setNumThreads(int numThreads) = 0;
    virtual void appendTimerData(hkArrayBase<hkTimerData>& timerDataOut, hkMemoryAllocator& alloc) = 0;
    virtual void clearTimerData() = 0;
    virtual void gcThreadMemoryOnNextCompletion() = 0;
};

// The end-list label "lt" (command "l" + type "t" + empty name) sits at 0x142dba830 in the listing.
extern const char str_lt[];

// src: Havok 2014.1.0 SDK hkMonitorStream.h:53-227 and hkMonitorStream.inl (timer lists, 32-bit TimerValue).
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;   // 0x0
    };
    struct TimerCommand : public hkMonitorStream::Command
    {
        __forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }
        hkUint32 m_time0;   // 0x8
        hkUint32 m_time1;   // 0xc
    };
    struct TimerBeginListCommand : public hkMonitorStream::TimerCommand
    {
        const char* m_nameOfFirstSplit;   // 0x10
    };

    static hkMonitorStream* __cdecl getInstancePtr();
    static hkMonitorStream& __cdecl getInstance();

    __forceinline bool memoryAvailable() { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    __forceinline void beginList(const char* name, const char* firstSplit)
    {
        if (memoryAvailable())
        {
            TimerBeginListCommand* h = reinterpret_cast<TimerBeginListCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->m_nameOfFirstSplit = firstSplit;
            h->setTime();
            setEnd((char*)(h + 1));
        }
    }
    __forceinline void splitList(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd((char*)(h + 1));
        }
    }
    __forceinline void endList()
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = str_lt;
            h->setTime();
            setEnd((char*)(h + 1));
        }
    }

    char* m_start;              // 0x0
    char* m_end;                // 0x8
    char* m_capacity;           // 0x10
    char* m_capacityMinus16;    // 0x18
    hkBool m_isBufferAllocatedOnTheHeap;   // 0x20
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;   // 0x145b02f18

inline hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return hkMonitorStream__m_instance.getData();
}
inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *getInstancePtr();
}

// src: Havok 2014.1.0 SDK hkLocalBuffer.h:13-78 (hkFixedArray + hkLocalBuffer over hkAllocateStack).
template <typename T>
class hkFixedArray
{
public:
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }
    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }

protected:
    hkFixedArray() {}
    T* m_data;   // 0x0
    int m_size;  // 0x8
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity, what);
        this->m_size = capacity;
    }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(this->m_data, this->m_size); }
    __forceinline int getSize() const { return this->m_size; }
};

// src: PC_PDB_2019 hkbSyncVariableSetup (size 0x50; m_hasEnableChanged at 0x44).
class hkbVariableValueSet;
class hkbVariableInfo;
class hkbVariableBounds;
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;            // 0x0
    hkbVariableValueSet* m_characterPropertyValues;   // 0x8
    const int* m_variableIdMap;        // 0x10
    const int* m_characterPropertyIdMap;   // 0x18
    hkbVariableInfo* m_variableInfos;             // 0x20
    hkbVariableInfo* m_characterPropertyInfos;    // 0x28
    hkbVariableBounds* m_variableBounds;            // 0x30
    int m_numVariableInfos;            // 0x38
    int m_numCharacterPropertyInfos;   // 0x3c
    int m_numMinMaxVariableValues;     // 0x40
    bool m_hasEnableChanged;           // 0x44
    unsigned char pad_0045[0xb];
};

// src: PC_PDB_2019 hkbGenerateNodesJob::VariableAndAttributeSetup (size 0x60).
struct hkbGenerateNodesJob_VariableAndAttributeSetup
{
    hkbSyncVariableSetup m_syncVariableSetup;   // 0x0
    const int* m_attributeIdMap;                // 0x50
    int m_numAttributeIds;                      // 0x58
};

// src: PC_PDB_2019 hkbGenerateNodesJob (size 0x80; setups at 0x38, their count at 0x74).
class hkbGenerateNodesJob
{
public:
    typedef ::hkbGenerateNodesJob_VariableAndAttributeSetup VariableAndAttributeSetup;
    unsigned char pad_0000[0x38];
    VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    unsigned char pad_0040[0x74 - 0x40];
    short m_numVariableAndAttributeSetups;   // 0x74
};

// src: PC_PDB_2019 hkbBehaviorGraph (size 0x1b0; m_jobs at 0x158, active-node flags at 0x1aa-0x1af).
class hkbBehaviorGraph
{
public:
    // src: PC_PDB_2019 hkbBehaviorGraph::GenerateWorkingData (size 0x60; fields end at 0x54, class is 16-byte aligned).
    class __declspec(align(16)) GenerateWorkingData
    {
    public:
        __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
        __forceinline void __cdecl operator delete(void*, void*) {}

        GenerateWorkingData(hkbBehaviorGraph& behaviorGraph, const hkbContext& context, hkbGeneratorOutput& output)
            : m_behaviorGraph(behaviorGraph), m_context(context), m_output(output), m_outputTracksBuffer(0),
              m_outputTracksBufferOffset(0), m_timeOffsets(0), m_nextData(0), m_timeOffset(0), m_nodeIndex(0),
              m_currentSpuPartitionIndex(-1), m_setCharacterPose(true), m_initAtStartUp(true)
        {
        }
        ~GenerateWorkingData() {}

        hkPointerMap<hkbNode*, hkbGeneratorOutput*, hkContainerHeapAllocator> m_nodeToOutputMap;   // 0x0
        hkbBehaviorGraph& m_behaviorGraph;                                                           // 0x10
        const hkbContext& m_context;                                                                 // 0x18
        hkbGeneratorOutput& m_output;                                                                // 0x20
        hkVector4f* m_outputTracksBuffer;                                                            // 0x28
        unsigned int* m_outputTracksBufferOffset;                                                    // 0x30
        float* m_timeOffsets;                                                                        // 0x38
        GenerateWorkingData* m_nextData;                                                             // 0x40
        float m_timeOffset;                                                                          // 0x48
        int m_nodeIndex;                                                                             // 0x4c
        short m_currentSpuPartitionIndex;                                                            // 0x50
        bool m_setCharacterPose;                                                                     // 0x52
        bool m_initAtStartUp;                                                                        // 0x53
    };

    unsigned char pad_0000[0x158];
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;   // 0x158
    unsigned char pad_0168[0x1a8 - 0x168];
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;               // 0x1aa
    hkBool m_isLinked;               // 0x1ab
    hkBool m_updateActiveNodes;      // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;      // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};

class hkbRagdollDriver : public hkReferencedObject {};
class hkbRagdollInterface : public hkReferencedObject {};
class hkbCharacterControllerDriver : public hkReferencedObject {};
class hkbFootIkDriver : public hkReferencedObject {};
class hkbHandIkDriver : public hkReferencedObject {};
class hkbDockingDriver : public hkReferencedObject {};
class hkbCharacterSetup : public hkReferencedObject {};
class hkbAnimationBindingSet : public hkReferencedObject {};
class hkbWorld;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;

// src: PC_PDB_2019 hkbCharacter (size 0xd8; m_behaviorGraph at 0x80).
class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph.val(); }

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;                                           // 0x20
    short m_currentLod;                                                    // 0x28
    short m_numTracksInLod;                                                // 0x2a
    unsigned char pad_002c[4];
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;                      // 0x38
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
};

// src: PC_PDB_2019 hkbBehaviorJob (size 0x20; the job handed to the queue carries the working data pointer at 0x10).
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorJob(hkJobType jobType, hkUint32 jobSubType, hkUint16 size, hkJobSpuType jobSpuType,
                   hkbBehaviorGraph::GenerateWorkingData* data)
        : hkJob(jobType, jobSubType, size, jobSpuType), m_behaviorGenerateData(data)
    {
    }

    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
};

// src: PC_PDB_2019 hkbSceneCharacters (size 0x28) and its SceneCharacterInfo (size 0x18).
struct hkbSceneCharacters
{
    struct SceneCharacterInfo
    {
        hkbCharacter* m_character;          // 0x0
        hkbGeneratorOutput* m_generatorOutput;   // 0x8
        hkbContext* m_context;              // 0x10
    };

    hkPointerMap<hkbCharacter*, hkbGeneratorOutput*, hkContainerHeapAllocator> m_characterOutputs;   // 0x0
    hkArray<SceneCharacterInfo*, hkContainerHeapAllocator> m_characterInfos;   // 0x10
    bool m_isPhysicsUpdated;   // 0x20
};

class hkbGenerateUtils
{
public:
    static void generateMultiThreaded(hkbSceneCharacters& sceneCharacters, hkJobQueue& jobQueue, hkThreadPool& threadPool,
                                      bool setCharacterPose);
};

// Builds one working-data job per character, runs them on the thread pool, then propagates
// variable-change flags to each character's root behavior.
void hkbGenerateUtils::generateMultiThreaded(hkbSceneCharacters& sceneCharacters, hkJobQueue& jobQueue,
                                             hkThreadPool& threadPool, bool setCharacterPose)
{
    hkMonitorStream::getInstance().beginList("LtgenerateMultiThreading", "Stadd jobs");

    const int numCharacters = sceneCharacters.m_characterInfos.getSize();
    {
        hkLocalBuffer<hkbBehaviorGraph::GenerateWorkingData> behaviorJobs(numCharacters);
        for (int i = 0; i < numCharacters; ++i)
        {
            new (&behaviorJobs[i]) hkbBehaviorGraph::GenerateWorkingData(
                *sceneCharacters.m_characterInfos[i]->m_character->m_behaviorGraph.val(),
                *sceneCharacters.m_characterInfos[i]->m_context,
                *sceneCharacters.m_characterInfos[i]->m_generatorOutput);
            behaviorJobs[i].m_setCharacterPose = setCharacterPose;

            hkbBehaviorJob behaviorJob(HK_JOB_TYPE_BEHAVIOR, 0, sizeof(hkbBehaviorJob), HK_JOB_SPU_TYPE_DISABLED,
                                       &behaviorJobs[i]);
            jobQueue.addJob(reinterpret_cast<hkJobQueue::JobQueueEntry&>(behaviorJob), hkJobQueue::JOB_LOW_PRIORITY);
        }

        hkMonitorStream::getInstance().splitList("StprocessAllJobs");
        threadPool.processJobQueue(&jobQueue);
        jobQueue.processAllJobs();
        threadPool.waitForCompletion();

        for (int i = 0; i < numCharacters; ++i)
        {
            behaviorJobs[i].~GenerateWorkingData();
        }

        for (int i = 0; i < numCharacters; ++i)
        {
            hkbContext* context = sceneCharacters.m_characterInfos[i]->m_context;
            hkbBehaviorGraph* behavior = sceneCharacters.m_characterInfos[i]->m_character->m_behaviorGraph.val();
            for (int j = 0; j < behavior->m_jobs.getSize(); ++j)
            {
                for (int k = 0; k < behavior->m_jobs[j]->m_numVariableAndAttributeSetups; ++k)
                {
                    hkbBehaviorGraph* rootBehavior = context->m_rootBehavior;
                    if (!rootBehavior)
                    {
                        rootBehavior = context->m_character->getBehavior();
                    }
                    rootBehavior->m_updateActiveNodesForEnable =
                        rootBehavior->m_updateActiveNodesForEnable ||
                        behavior->m_jobs[j]->m_variableAndAttributeSetups[k].m_syncVariableSetup.m_hasEnableChanged;
                    rootBehavior->m_updateActiveNodes =
                        rootBehavior->m_updateActiveNodes || rootBehavior->m_updateActiveNodesForEnable;
                }
            }
        }
    }

    hkMonitorStream::getInstance().endList();
}
