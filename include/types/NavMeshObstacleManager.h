// NavMeshObstacleManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "types/BSPerformanceTimer.h"
#include "types/BSTaskJobber.h"

class BSNavmeshInfo;
class BSNavmeshObstacleData;
class BSNavmeshReferenceObstacleArray;
class IDebugText;
class NiAVObject;
class ObstacleTaskData;
class TESObjectREFR;
class bhkNPCollisionObject;
class bhkWorld;
struct hknpBodyId;
struct hknpEvent;
struct hknpEventHandlerInput;
class hknpWorld;

class NavMeshObstacleManager : public BSTSingletonSDM<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void ClearAllObstacles();
    void AddObstacleForReference(TESObjectREFR *);
    void RemoveObstacleForReference(TESObjectREFR *);
    void OnDoorOpen(TESObjectREFR *);
    void OnDoorClose(TESObjectREFR *);
    void OnDoorRemove(TESObjectREFR *);
    void QueueUpdateAllObstacle();
    void RemoveTasksForNavmesh(const BSNavmeshInfo *);
    void Update();
    void ForceUpdateAllObstacles();
    void RequestPause();
    void Resume();
    void PrintDebugText(IDebugText *);
    void AddProcessedTask(ObstacleTaskData *);
    bool IsDoorInLists(TESObjectREFR *) const;
    static bool AddObstaclesForReference(TESObjectREFR *, NiPointer<BSNavmeshReferenceObstacleArray> &);
    static bool AddObstaclesFor3D(NiAVObject *, NiPointer<BSNavmeshReferenceObstacleArray> &);
    void SubscribeToBodyRemoval(bhkWorld &);
    void AddObstacleToUpdateList(const bhkNPCollisionObject *);
    void RemoveObstacleFromUpdateList(const bhkNPCollisionObject *);
    void OnLostCollisionObject(const bhkNPCollisionObject *);
    void ProcessLostCollisionObjects();
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessActivatedObstacles();
    void ProcessDeactivatedObstacles();
    void ProcessAllObstacles();
    void ProcessAllClosedDoors();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData> &);
    void UpdateObstaclesForReference(unsigned int, TESObjectREFR *);
    ObstacleTaskData *GetTaskForNavMesh(BSNavmeshInfo *);
    bool PushTask(ObstacleTaskData *);
    void ReallyAddObstaclesForReference(TESObjectREFR *);
    void ReallyRemoveObstaclesForReference(unsigned int);
    void AddActivationListener(const bhkNPCollisionObject *);
    void RemoveActivationListener(const bhkNPCollisionObject *);
    void onBodyDeactivatedEvent(const hknpEventHandlerInput &, const hknpEvent &);
    void onBodyRemovedSignal(hknpWorld *, hknpBodyId);
    unsigned int GetProcessedTaskCount();
    unsigned int GetBackgroundTaskCount();
    static bool UpdateObstacleData(BSNavmeshObstacleData *);
    static void UpdateObstacleActiveStatus(NiPointer<BSNavmeshObstacleData> &);

    bool bUpdateAllObstacles;   // 0x1
    __declspec(align(8)) uint8_t FormIDMap[0x30];   // BSTHashMap<unsigned int,NiPointer<BSNavmeshReferenceObstacleArray>,BSTDefaultScatterTable>, 0x8
    BSTArray<TESObjectREFR *,BSTArrayHeapAllocator> QueuedRefsToAddA;   // 0x38
    BSTArray<unsigned int,BSTArrayHeapAllocator> QueuedRefsToRemoveA;   // 0x50
    BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator> ObstaclesUpdateA;   // 0x68
    BSTArray<bhkNPCollisionObject const *,BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;   // 0x80
    BSTArray<bhkNPCollisionObject const *,BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;   // 0x98
    __declspec(align(8)) uint8_t ColObjToObstacleMap[0x30];   // BSTHashMap<bhkNPCollisionObject const *,NiPointer<BSNavmeshObstacleData>,BSTDefaultScatter, 0xb0
    __declspec(align(8)) uint8_t RemoveSignalSet[0x30];   // BSTSet<bhkNPCollisionObject const *,BSTScatterTableDefaultHashPolicy>, 0xe0
    __declspec(align(8)) uint8_t LostCollisionObjectSet[0x30];   // BSTSet<bhkNPCollisionObject const *,BSTScatterTableDefaultHashPolicy>, 0x110
    BSTArray<TESObjectREFR *,BSTArrayHeapAllocator> QueuedClosedDoorA;   // 0x140
    BSTArray<unsigned int,BSTArrayHeapAllocator> QueuedOpenDoorA;   // 0x158
    BSTArray<unsigned int,BSTArrayHeapAllocator> QueuedRemovedDoorA;   // 0x170
    __declspec(align(8)) uint8_t OpenDoorMap[0x30];   // BSTHashMap<unsigned int,NiPointer<BSNavmeshReferenceObstacleArray>,BSTDefaultScatterTable>, 0x188
    __declspec(align(8)) uint8_t ClosedDoorMap[0x30];   // BSTHashMap<unsigned int,NiPointer<BSNavmeshReferenceObstacleArray>,BSTDefaultScatterTable>, 0x1b8
    BSTaskJobber ObstacleTaskletJobber;   // 0x1e8
    __declspec(align(8)) uint8_t CurrentNavMeshTaskMap[0x30];   // BSTHashMap<unsigned int,ObstacleTaskData *,BSTDefaultScatterTable>, 0x240
    BSTArray<ObstacleTaskData *,BSTArrayHeapAllocator> BackgroundTasks;   // 0x270
    BSTArray<ObstacleTaskData *,BSTArrayHeapAllocator> ProcessedTasks;   // 0x288
    BSSpinLock ProcessedTaskLock;   // 0x2a0
    int eState;   // 0x2a8
    bool bRequestedPathManagerPause;   // 0x2ac
    float fTimeToNextSwap;   // 0x2b0
    BSPerformanceTimer MainThreadPerformaceTimer;   // 0x2b4
    BSPerformanceTimer TaskletsPerformaceTimer;   // 0x2b5
};   // 0x2b8
