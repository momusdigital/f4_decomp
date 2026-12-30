#include "f4_common.h"
#include "Actor.h"
#include "types/AnimationFileManagerSingleton.h"
#include "types/BGSFootIkRaycastInterfaceDB.h"
#include "types/BGSRangeFormationsSingleton.h"
#include "types/BGSSceneFillerSingleton.h"
#include "types/Main.h"
#include "types/TESObjectCELL.h"
#include "types/bhkWorld.h"
typedef uint64_t vfunc_t(...);

class CombatManager;
class PlayerCharacter;
class ProcessLists;
class TES;
namespace BSJobs {
class JobList;
enum SyncType {};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
namespace Workshop { void UpdateItemPositions(); }
namespace Workshop { bool QEnabled(); }
void JobListManager_ActorAndCellUpdates(uint8_t *a1);
namespace BSJobs {
class JobList {
public:
    void InsertSyncPoint(::BSJobs::SyncType);
    void Submit(::BSJobs::JobList *, bool);
};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    bool GetQueryLaunched() const;
};
}
class CombatManager {
public:
    void QueueCombatJobs(::BSJobs::JobList &) const;
};
class PlayerCharacter {
public:
    bool HasRequestedPositionPlayer() const;
};
class ProcessLists {
public:
    void RunActorUpdates(float, bool);
    void QueueActorProcesses(::BSJobs::JobList &, ::BSJobs::JobList &);
    void UpdateClothLOD(::Actor &, float, float, unsigned int &, float &);
};
class TES {
public:
    void UpdateCellAnimations(::BSJobs::JobList *);
};

extern char bLaunchVisibilityQueriesInPlayerUpdate_uValue_str;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatManager;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern uint32_t JobListManager_DynamicJobListIndex;
extern uint32_t JobListManager_ActorProcessJobListIndex;
extern uint8_t * JobListManager_pPlayerClothJobList;
extern int64_t JobListManager_pJobListA;
extern uint32_t numJobsListManagerThreadsC;
extern uint32_t S38_JobListManager;
extern uint8_t * appMain;
extern uint8_t * tes_2;
extern uint8_t * pPlayer_2;

uint64_t JobListManager_SkyUD(...);
uint64_t JobListManager_FinishClothStep(...);
uint64_t JobListManager_PlayerClothFilter(...);

void BSJobs_JobList_AddJob(uint8_t *, vfunc_t *, uint8_t *, char *);

void bhkWorld_BuildClothJobsForStep(uint8_t *, uint8_t *, vfunc_t *);

void JobListManager_ActorAndCellUpdates(uint8_t *a1)
{
    uint8_t *self;
    uint8_t *this_00;
    bool v1;
    uint8_t *this_01;
    uint32_t clothInstancesToSimCount;
    float timingUnused;

    ((::ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->RunActorUpdates(0.0f, false);
    ((::BGSSceneFillerSingleton *)(BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton))->UpdateSceneFillers();
    ((::BGSRangeFormationsSingleton *)(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton))->Update();
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton != (uint8_t *)0x0) {
        ((::AnimationFileManagerSingleton *)(BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton))->Update();
    }
    ((::BGSFootIkRaycastInterfaceDB *)(BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB))->ResetFootIKCastResults();
    self = *(uint8_t **)(JobListManager_pJobListA + (uint64_t)JobListManager_ActorProcessJobListIndex * 8);
    this_00 = *(uint8_t **)(JobListManager_pJobListA + (uint64_t)JobListManager_DynamicJobListIndex * 8);
    BSJobs_JobList_AddJob(this_00,JobListManager_SkyUD,(uint8_t *)0x0,"Sky");
    ((::ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->QueueActorProcesses(*(::BSJobs::JobList *)(self), *(::BSJobs::JobList *)(this_00));
    ((::BSJobs::JobList *)(self))->InsertSyncPoint((::BSJobs::SyncType)(1));
    ((::BSJobs::JobList *)(self))->InsertSyncPoint((::BSJobs::SyncType)(2));
    ((::CombatManager *)(BSTSingletonSDMBase_pinstanceS_CombatManager))->QueueCombatJobs(*(::BSJobs::JobList *)(self));
    v1 = ::Workshop::QEnabled();
    if (v1) {
        ::Workshop::UpdateItemPositions();
    }
    ((::TES *)(tes_2))->UpdateCellAnimations((::BSJobs::JobList *)(self));
    ((::Main *)(appMain))->OnIdle_PollControls();
    ((::Main *)(appMain))->OnIdle_UpdatePlayer();
    if ((*(uint8_t **)(pPlayer_2 + 0xb8) != (uint8_t *)0x0) && (this_01 = ((uint8_t *)(((::TESObjectCELL *)(*(uint8_t **)(pPlayer_2 + 0xb8)))->GetbhkWorld())), this_01 != (uint8_t *)0x0)) {
        if ((S38_JobListManager & 1) == 0) {
            S38_JobListManager = S38_JobListManager | 1;
            numJobsListManagerThreadsC = 6;
        }
        clothInstancesToSimCount = 0;
        timingUnused = 0.0f;
        ((::ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->UpdateClothLOD(*(::Actor *)(pPlayer_2), 0.0f, 1.0f / (float)numJobsListManagerThreadsC, *(unsigned int *)(&clothInstancesToSimCount), *(float *)(&timingUnused));
        if (clothInstancesToSimCount > 0) {
            bhkWorld_BuildClothJobsForStep(this_01,JobListManager_pPlayerClothJobList,JobListManager_PlayerClothFilter);
            ((::BSJobs::JobList *)(JobListManager_pPlayerClothJobList))->InsertSyncPoint((::BSJobs::SyncType)(1));
            ((::BSJobs::JobList *)(JobListManager_pPlayerClothJobList))->InsertSyncPoint((::BSJobs::SyncType)(2));
        }
        BSJobs_JobList_AddJob(JobListManager_pPlayerClothJobList,JobListManager_FinishClothStep,(uint8_t *)0x0,(char *)0x0);
        ((::BSJobs::JobList *)(JobListManager_pPlayerClothJobList))->Submit((::BSJobs::JobList *)((uint8_t *)0x0), false);
    }
    if (((bLaunchVisibilityQueriesInPlayerUpdate_uValue_str == '\x01') && (v1 = ((::BSPrecomputedVisibility::MultiCellVisibilityData *)(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData))->GetQueryLaunched(), !v1)) && (v1 = ((::PlayerCharacter *)(pPlayer_2))->HasRequestedPositionPlayer(), !v1)) {
        ((::Main *)(appMain))->LaunchVisibilityQueries();
    }
    return;
}
