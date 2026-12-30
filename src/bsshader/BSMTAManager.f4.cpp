// Functions of bsshader/BSMTAManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x142860790  bsshader/BSMTAManager.cpp:599
namespace ns_BSMTAManager_KillSDM {

// The engine heap.
class MemoryManager
{
public:
    static MemoryManager& Instance();

    void Deallocate(void* block, bool aligned);

protected:
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Frees the block of an array of plain items.
    void FreeAll()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSJobs {
class JobList
{
public:
    ~JobList();

    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
}

// The thread's memory-context id.
extern __declspec(thread) uint32_t etMemContextS;

// One group of the manager's per-stage arrays.
struct BSMTAStageArrays
{
    BSTArray<void*, BSTArrayHeapAllocator> first;   // 00
    BSTArray<void*, BSTArrayHeapAllocator> second;  // 18
    uint64_t unk30;                                  // 30

    void FreeAll()
    {
        first.FreeAll();
        second.FreeAll();
    }
};

extern BSJobs::JobList* BSMTAManager_pJobList;
extern BSTArray<void*, BSTArrayHeapAllocator> BSMTAManager_RegisterObjectTasksA;
extern BSTArray<void*, BSTArrayHeapAllocator> BSMTAManager_CalculateBoneMatricesTasksA;
extern BSMTAStageArrays BSMTAManager_JobDataA[3];
extern BSTArray<void*, BSTArrayHeapAllocator> BSMTAManager_Data;
extern BSTArray<void*, BSTArrayHeapAllocator> BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer;

// Sets the thread's memory-context id for a scope.
struct ScrapMemoryContext
{
    explicit ScrapMemoryContext(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ScrapMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSMTAManager
{
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x142860790
void BSMTAManager::KillSDM()
{
    ScrapMemoryContext context(0x1e);

    for (uint32_t i = 0; i < 3; ++i)
        BSMTAManager_JobDataA[i].FreeAll();
    BSMTAManager_Data.FreeAll();
    BSMTAManager_Data_RegisterGeometryGroupPassA_pBuffer.FreeAll();

    delete BSMTAManager_pJobList;
    BSMTAManager_pJobList = 0;

    BSMTAManager_RegisterObjectTasksA.FreeAll();
    BSMTAManager_CalculateBoneMatricesTasksA.FreeAll();
}
}   // namespace ns_BSMTAManager_KillSDM

// @f4 0x142860ca0  bsshader/BSMTAManager.cpp:398
namespace ns_BSMTAManager_RegisterObjects {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
};

struct BSMTAManager
{
struct JobData
{
    char pad00[0x10];
    uint32_t uiSizeA;           // 0x10  RegisterBatchRendererPassA size
    char pad14[0x14];
    uint32_t uiSizeB;           // 0x28  RegisterGeometryGroupPassA size
};

struct RegisterObjectTask
{
    void Execute();

    char pad00[0x20];
    JobData* pJobData;          // 0x20
    uint32_t uiStartA;          // 0x28
    uint32_t uiCountA;          // 0x2c
    uint32_t uiStartB;          // 0x30
    uint32_t uiCountB;          // 0x34
};

static void RegisterObjects(JobData& arJobData);
};

extern long BSMTAManager_RegisterObjectIndex;
extern uint32_t BSMTAManager_RegisterObjectTasksA_iSize;
extern BSMTAManager::RegisterObjectTask* BSMTAManager_RegisterObjectTasksA;

// src: PC_PDB_2019 0x142860ca0
void BSMTAManager::RegisterObjects(BSMTAManager::JobData& arJobData)
{
    ScopedMemoryContext scope(0x1e);
    uint32_t idx = _InterlockedExchangeAdd(&BSMTAManager_RegisterObjectIndex, 1);
    while (idx < BSMTAManager_RegisterObjectTasksA_iSize)
    {
        RegisterObjectTask& task = BSMTAManager_RegisterObjectTasksA[idx];
        task.pJobData = &arJobData;
        task.uiStartA = arJobData.uiSizeA;
        task.uiStartB = arJobData.uiSizeB;
        task.Execute();
        task.uiCountA = arJobData.uiSizeA - task.uiStartA;
        task.uiCountB = arJobData.uiSizeB - task.uiStartB;
        idx = _InterlockedExchangeAdd(&BSMTAManager_RegisterObjectIndex, 1);
    }
}
}   // namespace ns_BSMTAManager_RegisterObjects

// @f4 0x142c09f20
namespace ns_atexit_BSMTAManager_JobDataA {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes, int bManualReset, int bInitialState, const char* lpName);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    ~BSTArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned uiStart, unsigned uiCount);
};

namespace BSMTAManager {
    class RegisterBatchRendererPassTask;
    class RegisterObjectTask;
}

// BSTArray<BSMTAManager::RegisterObjectTask>::DestructItems
void BSTArray_DestructItems_RegisterGeometryGroupPassTask(BSTArray<BSMTAManager::RegisterObjectTask>* array, unsigned uiStart, unsigned uiCount);

template <>
inline void BSTArray<BSMTAManager::RegisterObjectTask>::DestructItems(unsigned uiStart, unsigned uiCount)
{
    BSTArray_DestructItems_RegisterGeometryGroupPassTask(this, uiStart, uiCount);
}

// An event object that wakes a waiting thread.
class BSEventFlag {
public:
    BSEventFlag() { hEvent = CreateEventA(0, 0, 0, 0); }
    ~BSEventFlag() { CloseHandle(hEvent); }

    void* hEvent;
};

namespace BSMTAManager {
    // The work queued for one render job.
    struct JobData {
        BSTArray<RegisterBatchRendererPassTask> BatchRendererPassTaskA;
        BSTArray<RegisterObjectTask> ObjectTaskA;
        BSEventFlag Event;
    };

    void dynamic_atexit_destructor_for_JobDataA();
}

// BSMTAManager::JobDataA, one entry per render job.
extern BSMTAManager::JobData BSMTAManager_JobDataA[3];

// The exit-time destructor the compiler writes for the JobDataA array: the entries are destroyed from the
// last to the first.
// src: PC_PDB_2019 0x142c09f20
void BSMTAManager::dynamic_atexit_destructor_for_JobDataA()
{
    JobData* pEntry = BSMTAManager_JobDataA + 3;
    int iIndex = 2;
    do {
        --pEntry;
        pEntry->~JobData();
    } while (--iIndex >= 0);
}
}   // namespace ns_atexit_BSMTAManager_JobDataA
