// Functions of game/misc/JobListManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/BSEventFlag.h"
#include "shared/BSTIteratorBase.h"
#include "BSTSingletonSDM.h"
#include "types/BSThread.h"

// @f4 0x140cbc250  game/misc/JobListManager.cpp:1732
namespace ns_JobListManager_Init {
// Builds the engine's job lists under memory context 0x56: sets the task
// queue's thread counts, then creates each named job list (with its own
// worker thread and wake-up event) and adds it to the job list array, keeping
// the index or owner pointer of the ones the game looks up later.

typedef void* HANDLE;
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE handle);

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const char* data;
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave_JobListManager_Init
{
    explicit ContextSave_JobListManager_Init(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class JobThread_BSJobs_JobList_ctor
{
public:
    JobThread_BSJobs_JobList_ctor(const BSFixedString& name, uint8_t priority, uint32_t threads, uint32_t stackSize,
                            uint32_t affinity, bool flag, HANDLE* wakeEvent, bool flag2);

    void* unk00;
};

void BSJobs_JobList_dtor(void* thread);

struct JobTable
{
    JobTable() : table(0) {}
    const void* table;
};

class JobList : public JobThread_BSJobs_JobList_ctor
{
public:
    JobList(const BSFixedString& name, uint32_t threads, uint32_t stackSize, uint32_t affinity) :
        JobThread_BSJobs_JobList_ctor(name, 0x23, threads, stackSize, affinity, false, &event, false),
        event(CreateEventA(0, 0, 0, 0))
    {
    }

    static void* operator new(size_t, void* where) { return where; }
    static void operator delete(void*, void*) {}

    HANDLE event;        // 08
    JobTable work;       // 10
};

struct JobListOwner
{
    void Set(JobList* list)
    {
        JobList* old = current;
        if (list != old)
        {
            if (old)
            {
                CloseHandle(old->event);
                BSJobs_JobList_dtor(old);
                HeapFree(old);
            }
            current = list;
        }
    }

    JobList* current;
};

struct JobListArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Push(JobList* list)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        JobList** slot = (JobList**)data + index;
        if (slot)
            *slot = list;
    }

    uint32_t PushIndex(JobList* list)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        if (index != (uint32_t)-1)
        {
            JobList** slot = (JobList**)data + index;
            if (slot)
                *slot = list;
        }
        return index;
    }
};

struct JobListFactory
{
    JobListFactory() {}
    JobList* JobListManager_lambda_edb63c29_operator_call(const void* table, const char* name, uint8_t priority, uint32_t threads);
};

void BSThreadStagesManager_SetLocalStageIndex(int mode);
void BSThreadStagesManager_InitStages(void* queue, int index, int count);
void* JobListManager_ServingThread_ctor(void* source);

extern void* BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager;
extern void* BSTSingletonSDMBase_pinstanceS_JobListManager;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_JobListManager[];
extern uint32_t S38_JobListManager;
extern uint32_t numJobsListManagerThreadsC;
extern JobListArray JobListManager_pJobListA;
extern JobListOwner JobListManager_pPostPhysicsUpdateJobList;
extern JobListOwner JobListManager_pPlayerClothJobList;
extern uint32_t JobListManager_ActorProcessJobListIndex;
extern uint32_t JobListManager_ActorRagdollVelocityUpdateListIndex;
extern uint32_t JobListManager_AfterPhysicsJobListIndex;
extern uint32_t JobListManager_CellAttachJobListIndex;
extern uint32_t JobListManager_DynamicJobListIndex;
extern char JobListManager_MainRenderA[];
extern char JobListManager_AfterActorUpdateA[];
extern char JobListManager_CompositeRenderA[];
extern char JobListManager_PostMainRenderA[];
extern char JobListManager_PostAllRenderA[];
extern char JobListManager_UpdatePhysicsWorld[];
extern char JobListManager_WaitDFComposite[];
extern char JobListManager_CellAttachJobListEnd[];
extern char JobListManager_DynamicJobListEnd[];

void JobListManager_Init()
{
    ContextSave_JobListManager_Init save(0x56);
    BSThreadStagesManager_SetLocalStageIndex(1);
    BSThreadStagesManager_InitStages(BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager, 0, 5);
    BSThreadStagesManager_InitStages(BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager, 1, 8);
    if (BSTSingletonSDMBase_pinstanceS_JobListManager == 0)
        BSTSingletonSDMBase_pinstanceS_JobListManager = JobListManager_ServingThread_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_JobListManager);

    if (!(S38_JobListManager & 1))
    {
        S38_JobListManager |= 1;
        numJobsListManagerThreadsC = 6;
    }
    uint32_t threads = numJobsListManagerThreadsC;

    JobListManager_pJobListA.Push(JobListFactory().JobListManager_lambda_edb63c29_operator_call(JobListManager_MainRenderA, "DuringMainRenderJobList", 0x23, threads));

    void* memory = HeapAllocate(0x18);
    JobList* list = memory ? new (memory) JobList(BSFixedString("ActorUpdateJobList"), threads, 0x200, 4) : 0;
    JobListManager_ActorProcessJobListIndex = JobListManager_pJobListA.PushIndex(list);

    JobListManager_pJobListA.PushIndex(JobListFactory().JobListManager_lambda_edb63c29_operator_call(JobListManager_AfterActorUpdateA, "AfterActorUpdateJobList", 0x23, threads));

    memory = HeapAllocate(0x18);
    list = memory ? new (memory) JobList(BSFixedString("RagdollVelocityJobList"), threads, 0x1000, 0) : 0;
    JobListManager_ActorRagdollVelocityUpdateListIndex = JobListManager_pJobListA.PushIndex(list);
    list->work.table = JobListManager_UpdatePhysicsWorld;

    memory = HeapAllocate(0x18);
    list = memory ? new (memory) JobList(BSFixedString("AfterPhysicsJobList"), threads, 0x200, 0) : 0;
    JobListManager_AfterPhysicsJobListIndex = JobListManager_pJobListA.PushIndex(list);
    list->work.table = JobListManager_WaitDFComposite;

    memory = HeapAllocate(0x18);
    JobListManager_pPostPhysicsUpdateJobList.Set(memory ? new (memory) JobList(BSFixedString("PostPhysicsUpdateJobList"), threads, 0x10, 0) : 0);

    JobListManager_pJobListA.Push(JobListFactory().JobListManager_lambda_edb63c29_operator_call(JobListManager_CompositeRenderA, "Composite/AlphaRenderJobList", 0x23, threads));
    JobListManager_pJobListA.Push(JobListFactory().JobListManager_lambda_edb63c29_operator_call(JobListManager_PostMainRenderA, "PostMainRenderJobList", 0x23, threads));

    memory = HeapAllocate(0x18);
    list = memory ? new (memory) JobList(BSFixedString("CellAttachJobList"), threads, 0x1000, 4) : 0;
    list->work.table = JobListManager_CellAttachJobListEnd;
    JobListManager_CellAttachJobListIndex = JobListManager_pJobListA.PushIndex(list);

    memory = HeapAllocate(0x18);
    list = memory ? new (memory) JobList(BSFixedString("DynamicJobList"), threads, 0x1000, 8) : 0;
    list->work.table = JobListManager_DynamicJobListEnd;
    JobListManager_DynamicJobListIndex = JobListManager_pJobListA.PushIndex(list);

    JobListManager_pJobListA.Push(JobListFactory().JobListManager_lambda_edb63c29_operator_call(JobListManager_PostAllRenderA, "PostAllRenderJobList", 0x23, threads));

    memory = HeapAllocate(0x18);
    JobListManager_pPlayerClothJobList.Set(memory ? new (memory) JobList(BSFixedString("PlayerClothJobList"), threads, 0x1000, 8) : 0);

    save.Restore();
}
}   // namespace ns_JobListManager_Init

// @f4 0x140cbd190  game/misc/JobListManager.cpp:1883
namespace ns_JobListManager_ServingThread_RunJobLists {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);


// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator : public BSTIteratorBase
    {
    public:
        iterator(T* apCur) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        iterator& operator++()
        {
            ++pCur;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: reasoned (JobList completion callback wrapper)
struct JobListCallback
{
    void (*pFunction)(void*);
};

// src: PC_PDB_2019 (BSJobs::JobList)
namespace BSJobs
{
    class JobList
    {
    public:
        void Submit(JobList* apParent, bool abWait);
        bool IsSubmitted() const;

        void* pUnknown00;
        void* hDoneEvent;
        JobListCallback* pCallback;
    };
}

// src: PC_PDB_2019 0x141b50520 (BSJobs::JobList::Reset)
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);

// src: reasoned (global job list array)
extern BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator> JobListManager_pJobListA;




// src: PC_PDB_2019 0x140cbd190
namespace JobListManager
{
    enum RUNNING_STATE
    {
        RUNNING_STATE_STOPPED = 0
    };

    class ServingThread : public BSThread, public BSTSingletonSDM<ServingThread, BSTSingletonSDMOpStaticBuffer>
    {
    private:
        void RunJobLists();

        BSEventFlag NewWork;
        BSEventFlag WorkDone;
        RUNNING_STATE eState;
        volatile bool bShutDown;
        volatile bool bProcessing;
        volatile bool bRunning;
    };
}

// src: PC_PDB_2019 0x140cbd190
void JobListManager::ServingThread::RunJobLists()
{
    bProcessing = true;
    for (BSJobs::JobList* pJobList : JobListManager_pJobListA)
    {
        pJobList->Submit(0, false);
        WaitForSingleObjectEx(pJobList->hDoneEvent, 0xFFFFFFFFu, 0);
        if (pJobList->pCallback)
            pJobList->pCallback->pFunction(0);
    }
    bProcessing = false;
    for (BSJobs::JobList* pJobList : JobListManager_pJobListA)
    {
        if (pJobList->IsSubmitted())
            BSJobs_JobList_Wait(pJobList);
    }
}
}   // namespace ns_JobListManager_ServingThread_RunJobLists

// @f4 0x140cbf610  game/misc/JobListManager.cpp:171
namespace ns_JobListManager_ServingThread_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);

class BSThread
{
public:
    enum StackSize { kStackSize_128K = 0x20000 };

    BSThread();
    virtual ~BSThread();
    bool Initialize(StackSize aeStackSize, const char* apName);

    char pad08[0x50 - 8];
};

namespace BSHavok
{
    void SetHavokStackSize(const BSThread* apThread, unsigned int auiMainStackSize, unsigned int auiSubStackSize);
}

namespace JobListManager { class ServingThread; }
extern JobListManager::ServingThread* BSTSingletonSDMBase_pinstanceS_JobListManager;

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_JobListManager = static_cast<T*>(this); }
    char pad;
};

struct BSEventFlag
{
    BSEventFlag(int manualReset, int initialState) : handle(CreateEventA(0, manualReset, initialState, 0)) {}
    void* handle;
};

namespace JobListManager {
class ServingThread : public BSThread, public BSTSingletonSDM<ServingThread>
{
public:
    ServingThread();
    virtual ~ServingThread();

    BSEventFlag NewWork;        // 0x58
    BSEventFlag WorkDone;       // 0x60
    int eState;                 // 0x68
    volatile bool bShutDown;    // 0x6c
    volatile bool bProcessing;  // 0x6d
    volatile bool bRunning;     // 0x6e
};
}

// src: PC_PDB_2019 0x140cbf610
JobListManager::ServingThread::ServingThread()
    : NewWork(0, 0), WorkDone(1, 1), eState(0), bShutDown(false), bProcessing(false), bRunning(false)
{
    BSHavok::SetHavokStackSize(this, 0x32000, 0);
    Initialize(kStackSize_128K, "JobListManager");
}
}   // namespace ns_JobListManager_ServingThread_ctor
