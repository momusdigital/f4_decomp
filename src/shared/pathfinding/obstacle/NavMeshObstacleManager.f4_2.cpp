// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/BSNavmeshObstacleData.h"

// @f4 0x140757fe0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:1457
namespace ns_NavMeshObstacleManager_ForceUpdateAllObstacles {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

// Counts the turns of a wait loop: yields the time slice for the first 10000 turns, then sleeps 1 ms per turn
struct BSSpinCount {
    BSSpinCount() : uiCount(0) {}
    void Yield()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock UpdateLock;

class BSPathManager;

extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void atexit_BSPathManager_QInstance_instance();

class PathManagerImpl;
class BSPathManager {
public:
    BSPathManager();

    // Q14: the function-local static "instance" written out by hand, because the shared symbol map has no names for
    // it or its guard yet
    static BSPathManager* QInstance()
    {
        if (!(BSPathManager_QInstance_local_static_guard & 1)) {
            BSPathManager_QInstance_local_static_guard |= 1;
            new (&BSPathManager_QInstance_instance) BSPathManager;
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }

    void Pause();
    void Resume();

    PathManagerImpl* pImpl;
    __int64 iStartTime;
    __int64 iTimeLimit;
    bool bUnk18;
    bool bUnk19;
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

class NavMeshObstacleManager {
public:
    enum OBSTACLE_MANAGER_BACKGROUND_STATE {
        kIdle
    };

    void ForceUpdateAllObstacles();

private:
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessAllObstacles();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    uint32_t GetBackgroundTaskCount();
    uint32_t GetProcessedTaskCount();

    // Blocks until the background tasks have all been processed
    __forceinline void WaitForTasks()
    {
        BSSpinCount spin;
        while (GetProcessedTaskCount() != GetBackgroundTaskCount())
            spin.Yield();
    }

    // Queues the pending tasks, waits for them and swaps in their results
    __forceinline void FlushTasks()
    {
        QueueTasks();
        uint32_t uiProcessed = GetProcessedTaskCount();
        BSSpinCount spin;
        while (uiProcessed != GetBackgroundTaskCount()) {
            spin.Yield();
            uiProcessed = GetProcessedTaskCount();
        }
        SwapNavmeshes();
        DeleteCurrentTasks();
    }

    Unk200 unk000;
    Unk40 unk200;
    Unk40 unk240;
    void* unk280;
    void* ProcessedTasks_pBuffer;
    void* unk290;
    void* unk298;
    void* unk2A0;
    OBSTACLE_MANAGER_BACKGROUND_STATE eState;
    bool bRequestedPathManagerPause;
    float fTimeToNextSwap;
};

// src: PC_PDB_2019 0x140757fe0
void NavMeshObstacleManager::ForceUpdateAllObstacles()
{
    MemoryContextScope scope(0x4b);
    BSAutoWriteLock lock(UpdateLock);
    WaitForTasks();
    BSPathManager::QInstance()->Pause();
    SwapNavmeshes();
    DeleteCurrentTasks();
    FlushTasks();
    ProcessRemovedReferences();
    ProcessNewReferences();
    ProcessAllObstacles();
    ProcessMovingReferences();
    ProcessOpenDoors();
    ProcessClosedDoors();
    ProcessRemovedDoors();
    FlushTasks();
    if (bRequestedPathManagerPause) {
        BSPathManager::QInstance()->Resume();
        bRequestedPathManagerPause = false;
    }
    eState = kIdle;
    fTimeToNextSwap = 0.5f;
    BSPathManager::QInstance()->Resume();
}
}   // namespace ns_NavMeshObstacleManager_ForceUpdateAllObstacles

// @f4 0x140761ee0  bspathfinding/BSNavmeshObstacleData.h:145
namespace ns_BSNavmeshReferenceObstacleArray_ctor {
// src: PC_PDB_2019 0x140761ee0
// Shared/Pathfinding/Obstacle/NavMeshObstacleManager.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};



class BSNavmeshReferenceObstacleArray : public NiRefObject
{
public:
    BSNavmeshReferenceObstacleArray();
    virtual ~BSNavmeshReferenceObstacleArray();

    unsigned int SourceFormID;
    float SourceScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> Obstacles;
};

BSNavmeshReferenceObstacleArray::BSNavmeshReferenceObstacleArray() : SourceFormID(0xFFFFFFFF), SourceScale(1.0f)
{
}
}   // namespace ns_BSNavmeshReferenceObstacleArray_ctor
