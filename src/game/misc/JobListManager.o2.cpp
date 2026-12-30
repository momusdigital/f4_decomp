// Functions of game/misc/JobListManager in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "types/TESObjectCELL.h"
#include "types/PlayerCamera.h"
#include "enums/BSJobs.h"

// @f4 0x140cbe130  game/misc/JobListManager.cpp:1297
extern "C" void* pPlayer_2;
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void bhkWorld_FinishClothStep(void* self);
extern "C" void BSClothJobs_Clear();

extern "C" void JobListManager_FinishClothStep()
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pPlayer_2) + 0xB8);
    if (p != nullptr) {
        void* r = TESObjectCELL_GetbhkWorld(p);
        if (r != nullptr) {
            bhkWorld_FinishClothStep(r);
        }
    }
    BSClothJobs_Clear();
}

// @f4 0x140cbe170  game/misc/JobListManager.cpp:1309
extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
    extern float appTimer_fDelta;
}

extern "C" void ProcessLists_UpdateGlobalEffects(void* rcx, float xmm1);

void JobListManager_UpdateProcessListsGlobalEffects() {
    void* rcx = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    float xmm1 = appTimer_fDelta;

    ProcessLists_UpdateGlobalEffects(rcx, xmm1);
}

// @f4 0x140cbe190  game/misc/JobListManager.cpp:1318
extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
    extern float appTimer_fDelta;
}

extern "C" void ProcessLists_UpdateMagicEffects(void* rcx, float xmm1);

void JobListManager_UpdateProcessListsMagicEffects() {
    void* rcx = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    float xmm1 = appTimer_fDelta;

    ProcessLists_UpdateMagicEffects(rcx, xmm1);
}

// @f4 0x140cbe1b0  game/misc/JobListManager.cpp:1324
#pragma push_macro("_VARIADIC_MAX")
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x140cbe1b0
//
// The job that refreshes the terrain around the camera while the world is being streamed:
// it hides the terrain when the camera cell does not resolve, skips the refresh in the
// first-person favored cases, and otherwise updates the terrain manager with the camera
// position.

class BGSTerrainManager;

class TESWorldSpace
{
public:
	BGSTerrainManager* GetTerrainManager(bool abArg);

	char pad_0000[0x88];
	unsigned char uiFlags88;   // 0x88
};


class TES
{
public:
	TESWorldSpace* GetWorldSpace() const;
	TESObjectCELL* GetCurrentCell();

	char pad_0000[0x58];
	TESObjectCELL* m_pField58;   // 0x58
};


class BGSTerrainManager
{
public:
	enum UPDATE_TYPE
	{
		UPDATE_TYPE_NONE = 0,
		UPDATE_TYPE_PARTIAL = 1
	};

	void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abArg);
	static void Hide();
};

extern TES* tes_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

void* ResolveEffectiveObjectReference(void* apObject);

bool PlayerCamera_QCameraEquals(PlayerCamera* apCamera, unsigned int auiCamera);
bool PlayerCamera_GetCameraPosition(PlayerCamera* apCamera, NiPoint3& arPos, bool abArg);

class JobListManager
{
public:
	static void UpdatePartialBGSTerrainManager(void* __formal);
};

void JobListManager::UpdatePartialBGSTerrainManager(void* __formal)
{
	bool bSkip = false;
	if (!tes_2->m_pField58)
	{
		TESWorldSpace* pWorldSpace = tes_2->GetWorldSpace();
		if (pWorldSpace && (pWorldSpace->uiFlags88 & 0x40) != 0)
			bSkip = true;
	}

	TESObjectCELL* pCell = tes_2->GetCurrentCell();
	TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(ResolveEffectiveObjectReference(pCell));
	if (pWorld)
	{
		if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3) || bSkip)
			return;

		BGSTerrainManager* pManager = pWorld->GetTerrainManager(false);
		NiPoint3 cameraPos;
		PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, cameraPos, true);
		BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_TYPE_PARTIAL;
		pManager->Update(cameraPos, eType, false);
	}
	else
	{
		BGSTerrainManager::Hide();
	}
}
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x140cbe290  game/misc/JobListManager.cpp:1355
namespace ns_JobListManager_AudioUpdate {
extern void* appMain;
void Main_OnIdle_UpdateAudio(void*);

void JobListManager_AudioUpdate()
{
    Main_OnIdle_UpdateAudio(appMain);
}
}   // namespace ns_JobListManager_AudioUpdate

// @f4 0x140cbe2b0  game/misc/JobListManager.cpp:1360
void ActorKnowledge_UpdateQueuedDetectionListeners();

void JobListManager_QueuedDetection(void)
{
    ActorKnowledge_UpdateQueuedDetectionListeners();
    return;
}

// @f4 0x140cbe510  game/misc/JobListManager.cpp:1485
extern "C" {
    extern uint32_t JobListManager_CellAttachJobListIndex;
    extern void* JobListManager_pJobListA;
    extern void TESObjectCELL_DispatchQueuedChildAttachesToJobs(void* rcx);
}

void JobListManager_FillCellAttachJobList() {
    uint32_t index = JobListManager_CellAttachJobListIndex;
    void** base_ptr = (void**)JobListManager_pJobListA;
    void* rcx = base_ptr[index];

    TESObjectCELL_DispatchQueuedChildAttachesToJobs(rcx);
}

// @f4 0x140cbe530  game/misc/JobListManager.cpp:1494
namespace ns_JobListManager_ResetDynamicJobLists {
uint64_t BSJobs_JobList_Wait(uint64_t);

extern uint32_t JobListManager_ActorProcessJobListIndex;
extern uint64_t JobListManager_pJobListA;
extern uint32_t JobListManager_ActorRagdollVelocityUpdateListIndex;
extern uint32_t JobListManager_CellAttachJobListIndex;
extern uint32_t JobListManager_DynamicJobListIndex;

void JobListManager_ResetDynamicJobLists()
{
    const uint32_t value1 = JobListManager_ActorProcessJobListIndex;
    const uint64_t value2 = JobListManager_pJobListA;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(value1) * 8));
    BSJobs_JobList_Wait(value3);
    const uint32_t value5 = JobListManager_ActorRagdollVelocityUpdateListIndex;
    const uint64_t value6 = JobListManager_pJobListA;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    BSJobs_JobList_Wait(value7);
    const uint32_t value9 = JobListManager_CellAttachJobListIndex;
    const uint64_t value10 = JobListManager_pJobListA;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + (static_cast<uint64_t>(value9) * 8));
    BSJobs_JobList_Wait(value11);
    const uint32_t value13 = JobListManager_DynamicJobListIndex;
    const uint64_t value14 = JobListManager_pJobListA;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + (static_cast<uint64_t>(value13) * 8));
    BSJobs_JobList_Wait(value15);
    return;
}
}   // namespace ns_JobListManager_ResetDynamicJobLists

// @f4 0x140cbe5a0  game/misc/JobListManager.cpp:1538
void Main_StartOfFrameUpdate(char*);
void JobListManager_ActorAndCellUpdates(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
extern char* appMain;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_AllRenderEndJob()
{
    char* value1 = appMain;
    Main_StartOfFrameUpdate(value1);
    JobListManager_ActorAndCellUpdates(0);
    uint32_t value4 = 6 - 5;
    BSThreadStagesManager_WaitOnThreadStage(value4, 6);
}

// @f4 0x140cbe5d0  game/misc/JobListManager.cpp:1550
namespace ns_JobListManager_FillDynamicJobList {
// addr: 0x140cbe5d0
// src: reasoned from the 2019 symbol name JobListManager::FillDynamicJobList
extern "C" unsigned int JobListManager_DynamicJobListIndex;
extern "C" void** JobListManager_pJobListA;
extern "C" float Main_fFrameAnimTime;
struct RunAnimationsParams {
    float fTime;
    float fZero;
    void* pUnk;
    void* pJobList;
};
extern "C" void BSJobs_JobList_InsertSyncPoint(void* jobList, int syncType);
extern "C" void QueueDeferredCells(const RunAnimationsParams& params);
extern "C" void CELLJobs_BuildParticleUpdateJobList(void* jobList);
extern "C" void JobListManager_BuildClothJobs(void* jobList);
// JobListManager::FillDynamicJobList
void JobListManager_FillDynamicJobList(void*) {
    void* job = JobListManager_pJobListA[JobListManager_DynamicJobListIndex];
    BSJobs_JobList_InsertSyncPoint(job, BSJobs::SYNC_SIGNAL);
    {
        RunAnimationsParams params;
        params.pUnk = 0;
        params.fZero = 0.0f;
        params.fTime = Main_fFrameAnimTime;
        params.pJobList = job;
        QueueDeferredCells(params);
    }
    BSJobs_JobList_InsertSyncPoint(job, BSJobs::SYNC_SYNCHRONIZE);
    CELLJobs_BuildParticleUpdateJobList(job);
    JobListManager_BuildClothJobs(job);
}
}   // namespace ns_JobListManager_FillDynamicJobList

// @f4 0x140cbe650  game/misc/JobListManager.cpp:1581
struct JobListManager_SerializePipboyChanges_Object;
extern JobListManager_SerializePipboyChanges_Object* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService; // a global singleton
void PipboyCompanionService_SendDataUpdate(JobListManager_SerializePipboyChanges_Object* object);

// Reasoned: calls PipboyCompanionService_SendDataUpdate on the singleton when it exists.
void JobListManager_SerializePipboyChanges()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService)
        PipboyCompanionService_SendDataUpdate(BSTSingletonSDMBase_pinstanceS_PipboyCompanionService);
}

// @f4 0x140cbe670  game/misc/JobListManager.cpp:1753
namespace ns_JobListManager_lambda_edb63c29_operator_call {
// <lambda_edb63c29c91c7529cb0f6df6ea9a212b>::operator()  // src: PC_PDB_2019 0x140cbe670
// Counts the entries of a job table (a sig-sync job needs one extra slot, a
// signal job one, a sync job a sync point), creates the job list with its
// wake-up event, then fills it from the table up to the JobListEnd marker.

typedef void* HANDLE;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* lpEventAttributes, int bManualReset,
                                                               int bInitialState, const char* lpName);

typedef void (*JOBFUNC)(void*);

extern const char JobListManager_JOBFUNC_JobListEnd[];    // "JobListEnd"  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager init fence  // src: PDB 1.10.155

// Table markers: SigSync, Signal, Sync.  // src: PDB 1.10.155
extern "C" void JobListManager_JOBFUNC_SigSync(void*);
extern "C" void JobListManager_JOBFUNC_Signal(void*);
extern "C" void JobListManager_JOBFUNC_Sync(void*);

class BSEventFlag;

// One table row: the job function and its name.  // src: PDB 1.10.155
struct JobEntry
{
    JOBFUNC job;      // +0
    const char* name; // +8
};

// BSJobs::JobList, the members this builder touches.  // src: PDB 1.10.155
struct JobList
{
    void* vftable;    // +0
    HANDLE wakeEvent; // +8
    const JobEntry* end; // +0x10
};

enum SyncType
{
    SYNC_SIGNAL = 1,
    SYNC_SYNCHRONIZE = 2
};

extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence); // MemoryManager::UpdateInitState
extern "C" void* MemoryManager_Allocate(void* buffer, unsigned long long size, unsigned int alignment,
                               bool aligned);                            // MemoryManager::Allocate
extern "C" void BSFixedString_ctor_char(BSFixedString* name, const char* text);    // BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* name);                      // BSFixedString::~BSFixedString
extern "C" void BSJobs_JobList_ctor(JobList* list, const BSFixedString* name,
                              unsigned char numThreads, unsigned int numThreads2, unsigned int maxJobs,
                              unsigned int maxSyncs, bool syncEvents, BSEventFlag* wakeEvent,
                              bool flag);                                  // BSJobs::JobList::JobList
extern "C" void BSJobs_JobList_AddJob(JobList* list, JOBFUNC job, JOBFUNC next,
                              const char* name);                           // BSJobs::JobList::AddJob
extern "C" void BSJobs_JobList_InsertSyncPoint(JobList* list, SyncType syncType);         // BSJobs::JobList::InsertSyncPoint

void* JobListManager_lambda_edb63c29_operator_call(void* apJobA, const JobEntry* apName, const char* aPriority, unsigned char aNumThreads,
                    unsigned int aNumThreadsa)
{
    unsigned int maxJobs = 1;
    unsigned int maxSyncs = 1;
    const JobEntry* entry = apName;
    JOBFUNC job = entry->job;

    while (job != nullptr)
    {
        if (job == JobListManager_JOBFUNC_SigSync)
        {
            ++maxJobs;
            ++maxSyncs;
        }
        else if (job == JobListManager_JOBFUNC_Signal)
        {
            ++maxJobs;
        }
        else if (job == JobListManager_JOBFUNC_Sync)
        {
            ++maxSyncs;
        }
        else if (entry->name == JobListManager_JOBFUNC_JobListEnd)
        {
            break;
        }
        ++entry;
        ++maxJobs;
        job = entry->job;
    }

    BSFixedString name;
    BSFixedString_ctor_char(&name, aPriority);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* const memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
    JobList* list = (JobList*)memory;
    if (memory != nullptr)
    {
        void** wakeEvent = (void**)&list->wakeEvent;
        BSJobs_JobList_ctor(list, &name, aNumThreads, aNumThreadsa, maxJobs, maxSyncs, true,
                      (BSEventFlag*)wakeEvent, false);
        *wakeEvent = CreateEventA(nullptr, false, false, nullptr);
        list->end = nullptr;
    }
    else
    {
        list = nullptr;
    }

    for (entry = apName; entry->job != nullptr; ++entry)
    {
        if (entry->job == JobListManager_JOBFUNC_SigSync)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SIGNAL);
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SYNCHRONIZE);
        }
        else if (entry->job == JobListManager_JOBFUNC_Signal)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SIGNAL);
        }
        else if (entry->job == JobListManager_JOBFUNC_Sync)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SYNCHRONIZE);
        }
        else if (entry->name == JobListManager_JOBFUNC_JobListEnd)
        {
            list->end = entry;
            break;
        }
        else
        {
            BSJobs_JobList_AddJob(list, entry->job, nullptr, entry->name);
        }
    }

    BSFixedString_dtor(&name);
    return list;
}
}   // namespace ns_JobListManager_lambda_edb63c29_operator_call

// @f4 0x140cbe850  game/misc/JobListManager.cpp:1823
namespace ns_JobListManager_lambda_edb63c29_helper_func_cdecl {
extern "C" void JobListManager_lambda_edb63c29_operator_call(uint32_t aMode, void* aFirst, void* aSecond, uint8_t aFlag, uint32_t aValue);

// Forwards the call with the mode set to zero.  src: reasoned name
void InvokeWithDefaultMode(void* apJobA, void* apName, uint8_t aPriority, uint32_t aNumThreads)
{
    JobListManager_lambda_edb63c29_operator_call(0, apJobA, apName, aPriority, aNumThreads);
}
}   // namespace ns_JobListManager_lambda_edb63c29_helper_func_cdecl

// @f4 0x140cbe8a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JobListManager_lambda_a348a1d2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool JobListManager_lambda_a348a1d2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_JobListManager_lambda_a348a1d2_operator_call

// @f4 0x140cbe920  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JobListManager_lambda_f0049097_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool JobListManager_lambda_f0049097_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_JobListManager_lambda_f0049097_operator_call

// @f4 0x140cbe9a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JobListManager_lambda_cdb1f2f4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool JobListManager_lambda_cdb1f2f4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_JobListManager_lambda_cdb1f2f4_operator_call

// @f4 0x140cbea20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JobListManager_lambda_ad93d846_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool JobListManager_lambda_ad93d846_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_JobListManager_lambda_ad93d846_operator_call

// @f4 0x140cbeaa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JobListManager_lambda_e8fbcecc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool JobListManager_lambda_e8fbcecc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_JobListManager_lambda_e8fbcecc_operator_call

// @f4 0x140cbeb20  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_ModelDB;
void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* apList, void* apObject, unsigned int auiValue);

bool JobListManager_lambda_1d1cdcb2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(BSTSingletonSDMBase_pinstanceS_ModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140cbeba0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* apList, void* apObject, unsigned int auiValue);

bool JobListManager_lambda_9a0bb38a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSTSmartPointer(BSTSingletonSDMBase_pinstanceS_TRI + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140cbec30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_3cee8ed9_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool JobListManager_lambda_3cee8ed9_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_3cee8ed9_operator_call

// @f4 0x140cbec80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_3cee8ed9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool JobListManager_lambda_3cee8ed9_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_3cee8ed9_helper_func_cdecl

// @f4 0x140cbed00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_9e74b186_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool JobListManager_lambda_9e74b186_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_JobListManager_lambda_9e74b186_operator_call

// @f4 0x140cbed20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_9e74b186_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool JobListManager_lambda_9e74b186_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_JobListManager_lambda_9e74b186_helper_func_cdecl

// @f4 0x140cbed50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_e1059a6a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool JobListManager_lambda_e1059a6a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_e1059a6a_operator_call

// @f4 0x140cbeda0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_e1059a6a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool JobListManager_lambda_e1059a6a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_e1059a6a_helper_func_cdecl

// @f4 0x140cbee00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_ad7a689b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool JobListManager_lambda_ad7a689b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_JobListManager_lambda_ad7a689b_operator_call

// @f4 0x140cbee20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool JobListManager_lambda_ad7a689b_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x140cbee50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_a231e284_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool JobListManager_lambda_a231e284_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_JobListManager_lambda_a231e284_operator_call

// @f4 0x140cbee70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_a231e284_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool JobListManager_lambda_a231e284_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
	return true;
}
}   // namespace ns_JobListManager_lambda_a231e284_helper_func_cdecl

// @f4 0x140cbef80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_442e2362_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_ModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool JobListManager_lambda_442e2362_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_ModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_442e2362_operator_call

// @f4 0x140cbefd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_442e2362_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool JobListManager_lambda_442e2362_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_442e2362_helper_func_cdecl
