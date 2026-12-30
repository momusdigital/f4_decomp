// Functions of game/misc/AppMemory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/Handler.h"

// @f4 0x140d0b160  game/misc/AppMemory.cpp:54
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Part;
struct Holder;

extern Holder* NiStaticDataManager_ms_pkInitOptions;

Part* BSNiAllocator_ctor(void* memory);
Holder* NiInitOptions_ctor(void* memory, Part* part);
void NiMemManager_SDMInit();

static inline Part* CreatePart()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 8, 0, false);
    return memory ? BSNiAllocator_ctor(memory) : 0;
}

void MemoryManager_RegisterMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    NiStaticDataManager_ms_pkInitOptions = memory ? NiInitOptions_ctor(memory, CreatePart()) : 0;
    NiMemManager_SDMInit();
}

// @f4 0x140d0b230  game/misc/AppMemory.cpp:68
void MemoryManager_CreatePoolStore(void*, int, int);

void MemoryManager_SpecifyPools(void* apArg1)
{
    MemoryManager_CreatePoolStore(apArg1, 0x40000000, 0x400000);
}

// @f4 0x140d0b250  game/misc/AppMemory.cpp:142
namespace ns_MemoryManager_ProcessMemoryProblemImpl {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class IMemoryHeap;

class MemoryManagerFields {
public:
    bool bInitialized;
    unsigned short iNumHeaps, iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    struct ThreadScrapHeap* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap* pBigAllocHeap;
    IMemoryHeap* pEmergencyHeap;
    class BSSmallBlockAllocator* pSmallBlockAllocator;
    struct CompactingStoreData* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps, bAllowPoolUse;
    unsigned iSysAllocBytes, iMallocBytes, iAlignmentForPools;
    unsigned iMainThreadMemoryProblemPassSignal;
};

struct VisibleActorArray : BSTArrayHeapAllocator, BSTArrayBase {};
class HWND__;
class HINSTANCE__;
class Main {
public:
    virtual ~Main();
    VisibleActorArray sortedVisibleHighActorsA;
    unsigned uiLocalMapRenderDelay;
    bool bQuitGame, bResetGame, bFullReset, bGameActive, bOnIdle, bReloadContent, bFreezeTime, bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    unsigned iThreadID;
};
extern Main* appMain;
class TES {
public:
    void CleanUpUnusedTextures(bool);
    bool ClearOldestBufferedCell();
    void PurgeBufferedCells();
};
extern TES* tes_2;
class BSFaceGenManager { public: void UnloadAllCachedFaceGenData(); };
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
namespace BSFaceGenDB { void FlushReleases(bool); }
namespace BGSCombinedCellGeometryDB { void PurgeCache(bool); }
namespace DeferredDeleter { void EnableDeferredDeleter(bool); void DeleteAll(); }
class NiObjectGarbage { public: static void ClearAll(bool); };
namespace BShkbHkxDB { void PurgeCache(bool); }
namespace BSTextureDB { void CacheClear(bool); }
class BSScaleformFileOpener { public: static void FlushReleases(bool); };
class bhkWorld { public: static void GarbageCollectHavokMemory(); };
extern void MemoryManager_CleanPools(MemoryManager*);
extern void MemoryManager_CleanCompactingStore(MemoryManager*, bool);
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) unsigned ioutofmempasses;


template<size_t StreamerBytes>
struct EntryDatabaseBase {
    void* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
    __declspec(align(128)) unsigned char ECache[128];
    unsigned char EStreamer[StreamerBytes];
    struct QueueStorage { void* firstBucketHead; } ReleaseQueue;
};
template<size_t StreamerBytes>
struct EntryDatabase {
    unsigned char entryInterface[208];
    EntryDatabaseBase<StreamerBytes> entries;
};
extern EntryDatabase<0x88500>* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern void BSResource_EntryBucketQueue_Process_lambda_73303f84(EntryDatabaseBase<0x88500>::QueueStorage*, EntryDatabaseBase<0x88500>**);
extern EntryDatabase<0x22500>* BSTSingletonSDMBase_pinstanceS_BGSBttDB;
extern void BSResource_EntryBucketQueue_Process_lambda_d9da564e(EntryDatabaseBase<0x22500>::QueueStorage*, EntryDatabaseBase<0x22500>**);
extern EntryDatabase<0x14500>* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern void BSResource_EntryBucketQueue_Process_lambda_9cdad771(EntryDatabaseBase<0x14500>::QueueStorage*, EntryDatabaseBase<0x14500>**);
extern EntryDatabase<0x13500>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern void BSResource_EntryBucketQueue_Process_lambda_5244bc72(EntryDatabaseBase<0x13500>::QueueStorage*, EntryDatabaseBase<0x13500>**);
extern EntryDatabase<0x2500>* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern void BSResource_EntryBucketQueue_Process_lambda_b4a8d88a(EntryDatabaseBase<0x2500>::QueueStorage*, EntryDatabaseBase<0x2500>**);
extern EntryDatabase<0x2500>* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern void BSResource_EntryBucketQueue_Process_lambda_7921a9f8(EntryDatabaseBase<0x2500>::QueueStorage*, EntryDatabaseBase<0x2500>**);

// src: PC_PDB_2019 0x140d0b250
unsigned MemoryManager_ProcessMemoryProblemImpl(MemoryManagerFields* manager, IMemoryHeap*, int aiMemoryPass, bool* apbAllowSystemAllocs)
{
    bool mainThread;
    if (appMain) {
        mainThread = GetCurrentThreadId() == appMain->iThreadID;
    } else {
        mainThread = true;
        aiMemoryPass = 6;
    }

    switch (aiMemoryPass) {
    case 0:
        ioutofmempasses = 0;
        if (mainThread)
            tes_2->CleanUpUnusedTextures(false);
        break;
    case 2:
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->UnloadAllCachedFaceGenData();
        BSFaceGenDB::FlushReleases(true);
        break;
    case 5: {
        BGSCombinedCellGeometryDB::PurgeCache(true);
        if (!mainThread)
            break;
        bool wasDisabled = (BGSSaveLoadGame_iThreadSpecificFlags & 1) == 0;
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
        DeferredDeleter::EnableDeferredDeleter(false);
        if (tes_2->ClearOldestBufferedCell())
            aiMemoryPass = 4;
        else
            tes_2->PurgeBufferedCells();
        tes_2->CleanUpUnusedTextures(false);
        DeferredDeleter::EnableDeferredDeleter(true);
        if (!wasDisabled)
            BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        else
            BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    }
    case 4:
        if (hkMemoryRouter::getInstancePtr())
            DeferredDeleter::DeleteAll();
    case 3:
        if (hkMemoryRouter::getInstancePtr()) {
            NiObjectGarbage::ClearAll(true);
            {
                auto* database = &BSTSingletonSDMBase_pinstanceS_BSModelDB->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 512; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_lambda_73303f84(queue, &database);
            }
            BShkbHkxDB::PurgeCache(true);
            {
                auto* database = &BSTSingletonSDMBase_pinstanceS_BGSBttDB->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_lambda_d9da564e(queue, &database);
            }
            {
                auto* database = &BSTSingletonSDMBase_pinstanceS_BGSBtoDB->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_lambda_9cdad771(queue, &database);
            }
            {
                auto* database = &BSTSingletonSDMBase_pinstanceS_BGSBtrDB->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_lambda_5244bc72(queue, &database);
            }
        }
        BSFaceGenDB::FlushReleases(true);
        BSTextureDB::CacheClear(false);
        BSScaleformFileOpener::FlushReleases(true);
        {
            auto* database = &BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB->entries;
            auto* queue = &database->ReleaseQueue;
            for (size_t remaining = 128; remaining; --remaining)
                BSResource_EntryBucketQueue_Process_lambda_b4a8d88a(queue, &database);
        }
        {
            auto* database = &BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->entries;
            auto* queue = &database->ReleaseQueue;
            for (size_t remaining = 2; remaining; --remaining)
                BSResource_EntryBucketQueue_Process_lambda_7921a9f8(queue, &database);
        }
        bhkWorld::GarbageCollectHavokMemory();
        MemoryManager_CleanPools(&MemoryManager::Instance());
        MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
        break;
    case 6:
        if (!*apbAllowSystemAllocs) {
            *apbAllowSystemAllocs = true;
            break;
        }
    case 7:
        MemoryManager_CleanPools(&MemoryManager::Instance());
        MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
        if (!mainThread) {
            manager->iMainThreadMemoryProblemPassSignal = 5;
            if (ioutofmempasses < 5000) {
                Sleep(1);
                ++ioutofmempasses;
                --aiMemoryPass;
            }
        }
        break;
    }
    return aiMemoryPass + 1;
}
}   // namespace ns_MemoryManager_ProcessMemoryProblemImpl

// @f4 0x140d0b620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppMemory_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AppMemory_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppMemory_lambda_3917b636_operator_call

// @f4 0x140d0b690  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppMemory_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140d0b6f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppMemory_lambda_b2ecc3dc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool AppMemory_lambda_b2ecc3dc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppMemory_lambda_b2ecc3dc_operator_call

// @f4 0x140d0b770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppMemory_lambda_48f665e9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* apList, void* apObject, unsigned int auiValue);

bool AppMemory_lambda_48f665e9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSTSmartPointer(BSTSingletonSDMBase_pinstanceS_TRI + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppMemory_lambda_48f665e9_operator_call

// @f4 0x140d0b7f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppMemory_lambda_d5bcfb91_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AppMemory_lambda_d5bcfb91_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppMemory_lambda_d5bcfb91_operator_call

// @f4 0x140d0b870  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppMemory_lambda_7a2d54ef_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_ModelDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool AppMemory_lambda_7a2d54ef_operator_call(void* const* object);
};

bool LocalVisitor::AppMemory_lambda_7a2d54ef_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(BSTSingletonSDMBase_pinstanceS_ModelDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_AppMemory_lambda_7a2d54ef_operator_call

// @f4 0x140d0b900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppMemory_lambda_724e2603_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppMemory_lambda_724e2603_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AppMemory_lambda_724e2603_operator_call

// @f4 0x140d0b950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppMemory_lambda_724e2603_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppMemory_lambda_724e2603_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AppMemory_lambda_724e2603_helper_func_cdecl

// @f4 0x140d0b9d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppMemory_lambda_6a4eed73_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_TRI;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AppMemory_lambda_6a4eed73_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_TRI;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AppMemory_lambda_6a4eed73_operator_call

// @f4 0x140d0ba20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppMemory_lambda_6a4eed73_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140d0bb60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppMemory_lambda_bd9d6df9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AppMemory_lambda_bd9d6df9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AppMemory_lambda_bd9d6df9_operator_call

// @f4 0x140d0bb80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppMemory_lambda_bd9d6df9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool AppMemory_lambda_bd9d6df9_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_AppMemory_lambda_bd9d6df9_helper_func_cdecl

// @f4 0x140d0bbd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppMemory_lambda_174e26df_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppMemory_lambda_174e26df_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AppMemory_lambda_174e26df_operator_call

// @f4 0x140d0bc20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppMemory_lambda_174e26df_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140d0bca0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_5244bc72 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_5244bc72(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_5244bc72

// @f4 0x140d0bd90  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_7921a9f8 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Node {
    uint8_t unk00[0x18];
    Node* next;
};

// One of the two message lists, with its own spin lock.
struct Bucket {
    volatile long lock;
    uint32_t unk04;
    Node* head;
    Node** tail;
};

struct Queue {
    Bucket buckets[2];
    volatile long current;
};


void BSResource_EntryDBBase_ReleaseEntry_LipSynchAnimDB(Handler* handler, Node* node, uint32_t bucketIndex);

// Swaps the active list and hands every queued node of the old one to the handler.
void BSResource_EntryBucketQueue_Process_lambda_7921a9f8(Queue* queue, Handler** aFunctor)
{
    uint32_t index;
    do {
        index = queue->current;
    } while (_InterlockedCompareExchange(&queue->current, (index - 1) & 1, index) != (long)index);

    Bucket* bucket = &queue->buckets[index];
    Node* node = nullptr;
    for (;;) {
        uint32_t spins = 0;
        if (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0);
        }
        _mm_mfence();
        bool found;
        Node* head = bucket->head;
        if (head) {
            node = head;
            bucket->head = head->next;
            head->next = nullptr;
            found = true;
            if (!bucket->head)
                bucket->tail = &bucket->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_LipSynchAnimDB(*aFunctor, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_7921a9f8

// @f4 0x140d0be80  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_9cdad771 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_9cdad771(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_9cdad771

// @f4 0x140d0bf70  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_b4a8d88a {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_b4a8d88a(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_b4a8d88a

// @f4 0x140d0c060  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_d9da564e {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_d9da564e(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_d9da564e

// @f4 0x142a9dcb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppMemory

// @f4 0x142a9dcc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppMemory

// @f4 0x142a9dcd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppMemory

// @f4 0x142a9dce0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppMemory);
}

// @f4 0x142a9dcf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppMemory

// @f4 0x142a9dd00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppMemory

// @f4 0x142a9dd10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppMemory

// @f4 0x142a9dd20  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppMemory);
}

// @f4 0x142a9dd30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppMemory

// @f4 0x142a9dd40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppMemory

// @f4 0x142a9dd50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppMemory

// @f4 0x142a9dd60  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AppMemory);
}

// @f4 0x142a9dd70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AppMemory[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AppMemory()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AppMemory, 0);
}

// @f4 0x142a9dd80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AppMemory {
extern float fHk2BSScaleSC_AppMemory;
extern float fBS2HkScaleSC_AppMemory;

float init_bhkConvert_fBS2HkScaleSC_AppMemory()
{
    fBS2HkScaleSC_AppMemory = 1.0f / fHk2BSScaleSC_AppMemory;
    return 1.0f / fHk2BSScaleSC_AppMemory;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AppMemory

// @f4 0x142a9dda0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AppMemory {
extern float fBS2HkScaleSC_AppMemory;
extern float vBS2HkScaleSC_AppMemory;
extern float vBS2HkScaleSC_m128_f32_1_AppMemory;
extern float vBS2HkScaleSC_m128_f32_2_AppMemory;

void init_bhkConvert_vBS2HkScaleSC_AppMemory()
{
	vBS2HkScaleSC_AppMemory = fBS2HkScaleSC_AppMemory;
	vBS2HkScaleSC_m128_f32_1_AppMemory = fBS2HkScaleSC_AppMemory;
	vBS2HkScaleSC_m128_f32_2_AppMemory = fBS2HkScaleSC_AppMemory;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AppMemory

// @f4 0x142a9ddd0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_AppMemory;
extern float vHk2BSScaleSC_AppMemory;
extern float vHk2BSScaleSC_m128_f32_1_AppMemory;
extern float vHk2BSScaleSC_m128_f32_2_AppMemory;

void init_bhkConvert_vHk2BSScaleSC_AppMemory()
{
	vHk2BSScaleSC_AppMemory = fHk2BSScaleSC_AppMemory;
	vHk2BSScaleSC_m128_f32_1_AppMemory = fHk2BSScaleSC_AppMemory;
	vHk2BSScaleSC_m128_f32_2_AppMemory = fHk2BSScaleSC_AppMemory;
}

// @f4 0x142bd8b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AppMemory

// @f4 0x142bd8b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_AppMemory

// @f4 0x142bd8b40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_AppMemory

// @f4 0x142bd8b50
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_AppMemory()
{
}

// @f4 0x142bd8b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AppMemory

// @f4 0x142bd8b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AppMemory

// @f4 0x142bd8b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_AppMemory

// @f4 0x142bd8b90
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AppMemory()
{
}

// @f4 0x142bd8ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_AppMemory

// @f4 0x142bd8bb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_AppMemory

// @f4 0x142bd8bc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_AppMemory

// @f4 0x142bd8bd0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AppMemory()
{
}
