// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include <string.h>
#include <atomic>
#include "BSScrapArray.h"
#include "shared/ArenaPage.h"
#include "shared/ArrayCount.h"
#include "shared/BSTPoint2Base.h"
#include "shared/Collector.h"
#include "shared/CountedList.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/Member28_Object.h"
#include "shared/ObjectArena.h"
#include "shared/Part.h"
#include "shared/RefCounted.h"
#include "shared/SortedRange.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/BSTPointDefaultOps.h"
#include "BSFixedString.h"
#include "shared/ActorHandle.h"
#include "BSScaleformExternalTexture.h"
#include "shared/CriticalSection.h"
#include "types/LooksMenuEvent.h"
#include "types/BSPackedTask.h"
#include "types/PositionPlayerEvent.h"
#include "types/TESSleepStartEvent.h"
#include "BSTEventSink.h"
#include "NiAVObject.h"
#include "types/BGSLocation.h"
#include "types/TESObjectCELL.h"
#include "types/NiCamera.h"
#include "types/AttractionObjectLOSManager.h"
#include "types/BSAwardsSystemUtility.h"
#include "types/BSScaleformRenderer.h"
#include "types/ScrapHeap.h"
#include "types/RangeFollowerInfo.h"
#include "types/RangeLeaderInfo.h"
#include "enums/BSContainer.h"
#include "enums/INPUT_DEVICE.h"
#include "enums/JobListManager.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/WARNING_TYPES.h"
#include "types/BSSaveDataSystemUtility.h"
#include "types/ImageSpaceManager.h"

// @f4 0x140d35930  game/misc/Main.cpp:3162
namespace ns_WinMain {
extern void* hInst;
extern void* pCmdLine;

uint8_t Main_StartUp(void*);
void Main_Run();
void Main_Shutdown();

int WinMain(void* ahInstance, void*, void* apCmdLine)
{
    hInst = ahInstance;
    pCmdLine = apCmdLine;
    if (Main_StartUp(ahInstance) != 0) {
        Main_Run();
        Main_Shutdown();
    }
    return 0;
}
}   // namespace ns_WinMain

// @f4 0x140d359f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Main_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Main_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Main_lambda_3917b636_operator_call

// @f4 0x140d35a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Main_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Main_lambda_4b841932_operator_call

// @f4 0x140d35ab0  bsmain/Setting.h:704
namespace ns_Main_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int Main_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_Main_lambda_b4f61d57_operator_call

// @f4 0x140d35b10  bsmain/Setting.h:728
namespace ns_Main_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int Main_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->result &= state->checker->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_8070c6ed_operator_call

// @f4 0x140d35b60  game/ai/AIProcess.h:1380
namespace ns_Main_lambda_2ccfc522_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Main_lambda_2ccfc522_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_2ccfc522_operator_call

// @f4 0x140d35b90  game/ai/AIProcess.h:1395
namespace ns_Main_lambda_99f846e7_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Main_lambda_99f846e7_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_99f846e7_operator_call

// @f4 0x140d35bb0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// Main_lambda_f5be4cdf_operator_call: notify the optional object, then report success.
int Main_lambda_f5be4cdf_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140d35be0  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_Main_lambda_f5be4cdf_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int Main_lambda_f5be4cdf_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_f5be4cdf_helper_func_cdecl

// @f4 0x140d379e0  game/misc/Main.cpp:3367
namespace ns_Main_InitTES {
struct AllocationContextScope {
    int32_t saved;

    void Enter(int32_t context) { saved = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = saved; }
};

struct NiObject {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void* unk20();
};

struct ProviderList {
    uint8_t unk00[0x128];
    NiObject** entries;
    uint16_t unk130;
    uint16_t count;
};

struct SkyState;
struct SceneNode;
struct GameWorld;
struct TreeManager;

extern "C" void MemoryManager_UpdateInitState(void* heap, int* state);
extern "C" void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

extern "C" SkyState* Sky_GetInstance();
extern "C" GameWorld* TES_ctor(GameWorld* self, const char* path,
                                    SceneNode* first, SceneNode* second,
                                    SkyState* sky, SceneNode* third);

extern "C" ProviderList* Main_pLandLOD;
extern "C" SceneNode* Main_pObjectLOD;
extern "C" SkyState* Main_pSky;
extern "C" SceneNode* Main_pWaterLOD;
extern "C" GameWorld* tes_2;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void TES_InitializeWater(GameWorld* self);
extern "C" void* BGSDecalManager_ctor(void* storage);
extern "C" void* BGSDismembermentManager_ctor(void* storage);
extern "C" void* BSTreeManager_ctor(void* storage);
extern "C" void BSTreeManager_SetCullingCamera(TreeManager* manager, void* camera);
extern "C" void BGSDynamicPersistenceManager_Create();
extern "C" void BGSLoadedReferenceCollection_Create();
extern "C" void* CombatManager_ctor(void* storage);
extern "C" void* BGSStoryManager_ctor(void* storage);
extern "C" void* BGSStoryTeller_ctor(void* storage);

extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_MainCullingCamera;
extern "C" void* BSTSingletonSDMOpStaticBuffer_MainCullingCamera_QBuffer_cBuffer;
extern "C" uint8_t MainCullingCamera_vftable[];
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BSTreeManager;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_CombatManager;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer;

struct NiUpdateData {
    uint32_t fTime;
    uint64_t pCamera;
    uint64_t unk10;
    uint32_t FadeNodeDepth;
};

extern "C" void NiAVObject_Update(SceneNode* node, NiUpdateData* data);

struct Entry {
    uint64_t unk00;
    const char* name;
};

extern "C" Entry* testFileA;
extern "C" Entry* pAppClassName;
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void* pBaseESMName;

extern "C" void* TESDataHandler_GetListFile(void* manager, const char* name);
extern "C" void TESFile_SetChecked(void* item, bool flag);
extern "C" bool TESDataHandler_SortAndLoadPluginsFromPluginsFile(void* manager, int mode);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

extern "C" void AppResourceLoaders_InitSDM();
extern "C" void Main_CreatePlayerCharacter();
extern "C" void TESDataHandler_CompileFiles(void* manager, int mode);
extern "C" void BSTextureStreamer_RefreshFromSources();
extern "C" void BSSystemUtility_QInstance();
extern "C" void MemoryManager_CleanCompactingStore(void* heap, int mode);
extern "C" void Main_InitPlayerCharacter();
extern "C" void HavokSystem_SetupEventSinks();
extern "C" void Workshop_InitSDM();
extern "C" void InteractionUtils_InitSDM();

extern "C" float real_447a0000;
extern "C" float appTimer_fClamp;
extern "C" uint32_t iFPSClamp_uValue_str;

class NiNode;
class Main {
public:
    void InitTES(NiNode* pScene);   // src: PC_PDB_2019 0x140d379e0
};

void Main::InitTES(NiNode* pScene)
{
    AllocationContextScope context;

    context.Enter(0x56);
    void* sky = Sky_GetInstance();
    ProviderList* list = Main_pLandLOD;
    SceneNode* scene = Main_pObjectLOD;
    Main_pSky = (SkyState*)sky;
    SceneNode* node = (SceneNode*)list;
    if (node) {
        NiObject* child = list->count > 0 ? list->entries[0] : 0;
        node = child ? (SceneNode*)child->unk20() : 0;
    }

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x138, 0, false);
    GameWorld* tes;
    if (memory != 0)
        tes = TES_ctor((GameWorld*)memory, "DATA\\", scene, node,
                            (SkyState*)Main_pSky, Main_pWaterLOD);
    else
        tes = 0;
    GameWorld* result = tes;
    tes_2 = result;
    context.Leave();

    TES_InitializeWater(result);

    if (BSTSingletonSDMBase_pinstanceS_MainCullingCamera == 0) {
        BSTSingletonSDMOpStaticBuffer_MainCullingCamera_QBuffer_cBuffer = MainCullingCamera_vftable;
        BSTSingletonSDMBase_pinstanceS_MainCullingCamera = (uint64_t)&BSTSingletonSDMOpStaticBuffer_MainCullingCamera_QBuffer_cBuffer;
    }

    context.Enter(0x5c);
    if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager == 0)
        BSTSingletonSDMBase_pinstanceS_BGSDecalManager = (uint64_t)BGSDecalManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer);
    context.Leave();

    if (BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager == 0)
        BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = (uint64_t)BGSDismembermentManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer);

    uint64_t trees = BSTSingletonSDMBase_pinstanceS_BSTreeManager;
    if (trees == 0) {
        trees = (uint64_t)BSTreeManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_BSTreeManager = trees;
    }
    BSTreeManager_SetCullingCamera((TreeManager*)trees, (void*)BSTSingletonSDMBase_pinstanceS_MainCullingCamera);
    BGSDynamicPersistenceManager_Create();
    BGSLoadedReferenceCollection_Create();

    if (BSTSingletonSDMBase_pinstanceS_CombatManager == 0)
        BSTSingletonSDMBase_pinstanceS_CombatManager = (uint64_t)CombatManager_ctor(&BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer);
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryManager == 0)
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager = (uint64_t)BGSStoryManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer);
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryTeller == 0)
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller = (uint64_t)BGSStoryTeller_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer);

    {
        context.Enter(0x68);
        NiUpdateData UpdateData;
        UpdateData.fTime = 0;
        UpdateData.pCamera = 0;
        UpdateData.unk10 = 0;
        UpdateData.FadeNodeDepth = 0;
        NiAVObject_Update(reinterpret_cast<SceneNode*>(pScene), &UpdateData);
        context.Leave();
    }

    bool found = false;
    Entry** it = &testFileA;
    do {
        Entry* entry = *it;
        if (entry->name != 0 && entry->name[0] != 0) {
            void* item = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, entry->name);
            if (item != 0) {
                TESFile_SetChecked(item, true);
                found = true;
            }
        }
        ++it;
    } while (it != &pAppClassName);
    if (!found && !TESDataHandler_SortAndLoadPluginsFromPluginsFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0)) {
        char pmainfile[0x104];
        BSsprintf_char_uint64(pmainfile, 0x104, "%s.ESM", pBaseESMName);
        void* item = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pmainfile);
        if (item != 0)
            TESFile_SetChecked(item, true);
    }

    AppResourceLoaders_InitSDM();
    Main_CreatePlayerCharacter();
    TESDataHandler_CompileFiles(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0);
    BSTextureStreamer_RefreshFromSources();
    BSSystemUtility_QInstance();

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_CleanCompactingStore(&MemoryManager_Instance_cbuffer, 0);
    Main_InitPlayerCharacter();
    HavokSystem_SetupEventSinks();

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_CleanCompactingStore(&MemoryManager_Instance_cbuffer, 0);

    uint32_t value = iFPSClamp_uValue_str;
    if ((uint32_t)(value - 1) <= 0xc6) {
        if (value)
            appTimer_fClamp = real_447a0000 / (float)value;
        else
            *(uint32_t*)&appTimer_fClamp = 0;
    }

    Workshop_InitSDM();
    return InteractionUtils_InitSDM();
}
}   // namespace ns_Main_InitTES

// @f4 0x140d397e0  game/misc/Main.cpp:4407
namespace ns_Main_OnIdle_UpdateIOManager {
extern "C" void CompactingStore_BatchDeallocateOperation_ctor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_BeginBatchDeallocateCompactable(void* self, void* arg);
extern "C" void IOManager_UpdateQueue(void* self);
extern "C" void CompactingStore_BatchDeallocateOperation_dtor(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* pIOManager_2;

extern "C" void Main_OnIdle_UpdateIOManager()
{
    __declspec(align(128)) uint8_t op[0x80];
    CompactingStore_BatchDeallocateOperation_ctor(op);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_BeginBatchDeallocateCompactable(&MemoryManager_Instance_cbuffer, op);
    IOManager_UpdateQueue(pIOManager_2);
    CompactingStore_BatchDeallocateOperation_dtor(op);
}
}   // namespace ns_Main_OnIdle_UpdateIOManager

// @f4 0x140d39850  game/misc/Main.cpp:4529
namespace ns_Main_OnIdle_GeneralUpdate {
void Calendar_Update(char*, float);
void BGSImpactManager_CleanCollisionSoundHistory(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_Calendar;
extern char* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern char* Main_spWorldRoot;
extern char* appTimer_uiLastTime;
extern float appTimer_fDelta;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_OnIdle_GeneralUpdate(char* self)
{
    uint8_t value1 = *((self + 0x1D0));
    if (value1 == 0) {
        uint8_t value2 = *((self + 0x2A));
        if (value2 == 0) {
            char* value3 = Main_spWorldRoot;
            float value4 = appTimer_fDelta;
            char* value5 = *reinterpret_cast<char**>(value3);
            (*reinterpret_cast<void (***)(char*, float)>(value3))[69](value3, value4);
            char* value7 = BSTSingletonSDMBase_pinstanceS_Calendar;
            float value8 = appTimer_fDelta;
            Calendar_Update(value7, value8);
            char* value10 = appTimer_uiLastTime;
            char* value11 = BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
            BGSImpactManager_CleanCollisionSoundHistory(value11, value10);
        }
        return;
    }
}
}   // namespace ns_Main_OnIdle_GeneralUpdate

// @f4 0x140d398c0  game/misc/Main.cpp:4555
namespace ns_Main_OnIdle_TreeUpdate {
// Source: disassembly of 0x140d398c0 + PC_PDB_2019 layout (pdb Main) + the map's decorated name of BSTreeManager::Update

class BSCullingProcess;
class BSTreeManager;

// the tree manager singleton's instance pointer
extern BSTreeManager* BSTSingletonSDMBase_pinstanceS_BSTreeManager;

// Game/Misc/BSTreeManager.h (only what is used here)
class BSTreeManager
{
public:
    // src: reasoned name (the singleton accessor; inline in the game). Q14: the call is spelled through the accessor
    // because the game reads the instance after the bool argument and before the camera call, which a direct read of
    // the global does not do (VS2012 then loads it after the call).
    static BSTreeManager* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_BSTreeManager; }

    void Update(BSCullingProcess* apCuller, bool abPaused);   // PC_PDB_2019 0x140695b50
};

// DrawWorld::Q1stPersonCamera (named in the pack; the symbol map has no binding for it)
BSCullingProcess* DrawWorld_QGeometryListCullingProcess();

// Game/Misc/Main.h (PDB size 0x268; only the members used here)
class Main
{
public:
    void OnIdle_TreeUpdate();

    char cData00[0x2a];   // 0x0: what precedes sortedVisibleHighActorsA (0x8), uiLocalMapRenderDelay, bQuitGame .. bReloadContent
    bool bFreezeTime;   // 0x2a
    bool bFreezeNextFrame;   // 0x2b
    char cData2c[0x1a4];   // 0x2c: hWnd .. pPageCache
    bool bInMenuMode;   // 0x1d0
};

// src: PC_PDB_2019 0x140d398c0
void Main::OnIdle_TreeUpdate()
{
    BSTreeManager::GetSingleton()->Update(DrawWorld_QGeometryListCullingProcess(), bInMenuMode || bFreezeTime);
}
}   // namespace ns_Main_OnIdle_TreeUpdate

// @f4 0x140d39910  game/misc/Main.cpp:4630
char* TES_GetSkyCell(char*);
void TESObjectCELL_CheckSkyCellActorsProcessLevel(char*);
void ProcessLists_ChangeProcessLevelTempList(char*);
void ProcessLists_UpdateFollowerTempList(char*);
void ProcessLists_ProcessInitPackageLocationsQueue(char*);
void ProcessLists_ProcessInitAnimPositionQueue(char*);
void ProcessLists_ProcessSyncPositionQueue(char*);
void ProcessLists_PopIdleChatterActorList(char*);
void ProcessLists_PopRandomDialogueActorList(char*);
extern char* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern char* tes_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_OnIdle_AI(char* self)
{
    uint8_t value1 = *((self + 0x1D0));
    if (value1 == 0) {
        uint8_t value2 = *((self + 0x2A));
        if (value2 == 0) {
            char* value3 = tes_2;
            char* result4 = TES_GetSkyCell(value3);
            if (result4 != 0) {
                TESObjectCELL_CheckSkyCellActorsProcessLevel(result4);
            }
            char* value7 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            ProcessLists_ChangeProcessLevelTempList(value7);
            char* value9 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            ProcessLists_UpdateFollowerTempList(value9);
            char* value11 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            ProcessLists_ProcessInitPackageLocationsQueue(value11);
            char* value13 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            ProcessLists_ProcessInitAnimPositionQueue(value13);
            char* value15 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            ProcessLists_ProcessSyncPositionQueue(value15);
            char* value17 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            ProcessLists_PopIdleChatterActorList(value17);
            char* value19 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            ProcessLists_PopRandomDialogueActorList(value19);
        }
        return;
    }
}

// @f4 0x140d399c0  game/misc/Main.cpp:5391
namespace ns_Main_OnIdle_UpdatePathingAndNavMesh {
// src: PC_PDB_2019 0x140d399c0

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" unsigned int BSPathManager_QInstance_local_static_guard;
extern "C" char BSPathManager_QInstance_instance[];
extern "C" void atexit_BSPathManager_QInstance_instance(void);

namespace BSJobs { class JobList; }
extern "C" void BSPathManager_ctor(void*);
extern "C" void BSPathManager_Update(void*, void*);

class Main {
public:
    void OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList* apPhysicsPathingJobList) throw();
    unsigned char pad0[0x2a];
    unsigned char byte2a;
    unsigned char pad2b[0x100];
};

void Main::OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList* apPhysicsPathingJobList) throw()
{
    typedef struct { unsigned int v; } Saved;
    Saved saved;
    saved.v = etMemContextS;
    etMemContextS = 0x4a;

    if (byte2a == 0)
    {
        unsigned int flags = BSPathManager_QInstance_local_static_guard;
        if ((flags & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard = flags | 1;
            BSPathManager_ctor(BSPathManager_QInstance_instance);
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        BSPathManager_Update(&BSPathManager_QInstance_instance, apPhysicsPathingJobList);
    }

    etMemContextS = saved.v;
}
}   // namespace ns_Main_OnIdle_UpdatePathingAndNavMesh

// @f4 0x140d39b30  game/misc/Main.cpp:4704
namespace ns_Main_OnIdle_ScaleLOD {
extern "C" void* TES_GetWorldSpace(void* self);
extern "C" void* TESWorldSpace_GetParentWorld(void* self, int a);

extern "C" int Main_iSceneIsComplex;
extern "C" void* tes_2;
extern "C" void* pPlayer_2;
extern "C" float fLODFadeOutObjectMultComplex_uValue_str;
extern "C" float fLODFadeOutItemMultComplex_uValue_str;
extern "C" float fLODFadeOutActorMultComplex_uValue_str;
extern "C" float fLODFadeOutObjectMultCity_uValue_str;
extern "C" float fLODFadeOutItemMultCity_uValue_str;
extern "C" float fLODFadeOutActorMultCity_uValue_str;
extern "C" float fLODFadeOutObjectMultInterior_uValue_str;
extern "C" float fLODFadeOutItemMultInterior_uValue_str;
extern "C" float fLODFadeOutActorMultInterior_uValue_str;
extern "C" float BSFadeNode_fLODFadeOutObjectMult;
extern "C" float BSFadeNode_fLODFadeOutItemMult;
extern "C" float BSFadeNode_fLODFadeOutActorMult;

struct Cls {
    uint8_t unk00[0xb8];
    void* unk_b8;
};

struct Cls2 {
    uint8_t unk00[0x40];
    uint8_t flags;
};

extern "C" void Main_OnIdle_ScaleLOD()
{
    if (Main_iSceneIsComplex != 0) {
        BSFadeNode_fLODFadeOutObjectMult = fLODFadeOutObjectMultComplex_uValue_str;
        BSFadeNode_fLODFadeOutItemMult = fLODFadeOutItemMultComplex_uValue_str;
        BSFadeNode_fLODFadeOutActorMult = fLODFadeOutActorMultComplex_uValue_str;
        return;
    }
    void* p = TES_GetWorldSpace(tes_2);
    if (p != nullptr) {
        void* q = TES_GetWorldSpace(tes_2);
        void* r = TESWorldSpace_GetParentWorld(q, 1);
        if (r != nullptr) {
            BSFadeNode_fLODFadeOutObjectMult = fLODFadeOutObjectMultCity_uValue_str;
            BSFadeNode_fLODFadeOutItemMult = fLODFadeOutItemMultCity_uValue_str;
            BSFadeNode_fLODFadeOutActorMult = fLODFadeOutActorMultCity_uValue_str;
            return;
        }
    }
    void* g = pPlayer_2;
    if (g != nullptr) {
        Cls* obj = static_cast<Cls*>(g);
        void* c = obj->unk_b8;
        if (c != nullptr) {
            Cls2* c2 = static_cast<Cls2*>(c);
            if ((c2->flags & 1) != 0) {
                BSFadeNode_fLODFadeOutObjectMult = fLODFadeOutObjectMultInterior_uValue_str;
                BSFadeNode_fLODFadeOutItemMult = fLODFadeOutItemMultInterior_uValue_str;
                BSFadeNode_fLODFadeOutActorMult = fLODFadeOutActorMultInterior_uValue_str;
                return;
            }
        }
    }
    BSFadeNode_fLODFadeOutObjectMult = 1.0f;
    BSFadeNode_fLODFadeOutItemMult = 1.0f;
    BSFadeNode_fLODFadeOutActorMult = 1.0f;
}
}   // namespace ns_Main_OnIdle_ScaleLOD

// @f4 0x140d39c60  game/misc/Main.cpp:4739
// Does nothing (an empty override or callback).
void Main_OnIdle_UpdateMessageBox()
{
}

// @f4 0x140d39c70  game/misc/Main.cpp:4762
namespace ns_Main_OnIdle_UpdateTimer {
struct TimerState;

extern uint8_t bChangeTimeMultSlowly_uValue_str;
extern uint8_t appTimer_bUseGlobalTimeMultiplierTarget;
extern uint64_t appTimer;
extern uint64_t BSTimer_uiFrequency;
extern float fHavokTauRatio_uValue_str;
extern float bhkWorld_fTauRatio;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;
extern uint32_t Main_iSceneIsComplex;
extern uint8_t Main_bGameSystemsShouldUpdate;
extern float Main_fFrameAnimTime;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

void BSTimer_UpdateGlobalTimeMultiplier();
uint64_t BSTimer_GetHighPrecisionTime(void*);
void BSTimer_Update_uint(void*, uint64_t);
void bhkWorld_SetDeltaTime(float, uint8_t, uint8_t);
void GameVM_UpdateTime(void*);

void Main_OnIdle_UpdateTimer(TimerState* timerState)
{
    uint8_t* state = (uint8_t*)timerState;
    appTimer_bUseGlobalTimeMultiplierTarget = bChangeTimeMultSlowly_uValue_str;

    if (state[0x1D0] == 0) {
        BSTimer_UpdateGlobalTimeMultiplier();
    }

    uint64_t now = BSTimer_GetHighPrecisionTime(&appTimer);
    uint64_t elapsed = (now - appTimer) * 1000;
    BSTimer_Update_uint(&appTimer, elapsed / BSTimer_uiFrequency);

    bhkWorld_fTauRatio = fHavokTauRatio_uValue_str;

    if (state[0x1D0] == 0) {
        uint8_t* timerObject = BSTSingletonSDMBase_pinstanceS_VATS;
        float delta = appTimer_fDelta;
        uint8_t isMode1 = (*(uint32_t*)(timerObject + 0x40) == 1);
        uint8_t isFlagSet = (Main_iSceneIsComplex != 0);
        bhkWorld_SetDeltaTime(delta, isFlagSet, isMode1);
    }

    float outDelta;
    if (state[0x1D0] != 0) {
        outDelta = 0.0f;
    } else {
        outDelta = appTimer_fDelta;
    }

    Main_fFrameAnimTime = outDelta;
    if (Main_bGameSystemsShouldUpdate != 0) {
        GameVM_UpdateTime(BSTSingletonSDMBase_pinstanceS_GameVM);
    }
}
}   // namespace ns_Main_OnIdle_UpdateTimer

// @f4 0x140d39d50  game/misc/Main.cpp:4791
namespace ns_Main_OnIdle_PollControls {
extern float appTimer_fRealTimeDelta;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern void* BSTSingletonSDMBase_pinstanceS_GameUIModel;
void GameUIModel_OnIdle_PollControls(void*);
void Console_ProcessHotkeyManagerInput();
void BSInputDeviceManager_PollInputDevices(void*, float);
void BSInputEventQueue_StartInputProcessing(void*, void*);

void Main_OnIdle_PollControls()
{
    BSInputDeviceManager_PollInputDevices(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager, appTimer_fRealTimeDelta);
    Console_ProcessHotkeyManagerInput();
    GameUIModel_OnIdle_PollControls(BSTSingletonSDMBase_pinstanceS_GameUIModel);
    BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_PlayerControls);
    BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher);
}
}   // namespace ns_Main_OnIdle_PollControls

// @f4 0x140d39db0  game/misc/Main.cpp:4810
namespace ns_Main_OnIdle_UpdateAudio {
extern float fAudioRumblePowerAttackAdj_uValue_str;
extern void* pPlayer_2;

void BGSAudioMonitors_Update(float);
void TESAudio_DoUpdates();
uint8_t Actor_IsPowerAttacking(void*);
void BSMusicManager_Update();

void Main_OnIdle_UpdateAudio()
{
    BSMusicManager_Update();
    TESAudio_DoUpdates();
    if (pPlayer_2 != 0) {
        if (Actor_IsPowerAttacking(pPlayer_2) != 0) {
            BGSAudioMonitors_Update(fAudioRumblePowerAttackAdj_uValue_str);
            return;
        }
    }
    BGSAudioMonitors_Update(0.0f);
}
}   // namespace ns_Main_OnIdle_UpdateAudio

// @f4 0x140d39e00  game/misc/Main.cpp:4921
namespace ns_Main_OnIdle_UpdateProcessLists {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* pPlayer_2;
void ProcessLists_UpdateProcessLists(void* p);
void PlayerCharacter_UpdateAutoAimActor(void* p, float f, int z);

struct Main {
    char pad[0x2a];
    bool bFreezeTime;
    char pad2[0x1d0 - 0x2b];
    bool bInMenuMode;
    void Main_OnIdle_UpdateProcessLists();
};

void Main::Main_OnIdle_UpdateProcessLists() {
    if (!bInMenuMode && !bFreezeTime) {
        ProcessLists_UpdateProcessLists(BSTSingletonSDMBase_pinstanceS_ProcessLists);
        return;
    }
    if (bInMenuMode || bFreezeTime) {
        PlayerCharacter_UpdateAutoAimActor(pPlayer_2, 0.0f, 0);
    }
}
}   // namespace ns_Main_OnIdle_UpdateProcessLists

// @f4 0x140d39e40  game/misc/Main.cpp:4948
namespace ns_Main_OnIdle_UpdatePlayer {
class AIProcess;
class Actor;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class VATS;
struct PlayerUpdateEvent {};

struct PlayerVTable {
    void *pad0[0x460 / 8];
    void *(*Get3D)(PlayerCharacter *);
    void *pad1[(0x4f8 - 0x468) / 8];
    void (*UpdateAnimation)(PlayerCharacter *, float);
    void *pad2[(0x600 - 0x500) / 8];
    bool (*IsDead)(PlayerCharacter *, bool);
    void *pad3[(0x678 - 0x608) / 8];
    void (*UpdateCamera)(PlayerCharacter *, float);
};

class PlayerCharacter {
public:
    PlayerVTable *vtable;
    char pad[0x130 - 8];
    unsigned int uiActorStateFlags;
    char pad2[0x300 - 0x134];
    AIProcess *pCurrentProcess;
    unsigned int GetLifeState() const { return (uiActorStateFlags >> 17) & 0xf; }
};

extern float VATS_GetUpdateMult(VATS const *self, TESObjectREFR const *apUpdatingRef) throw();
extern void Actor_UpdateMovement(PlayerCharacter *self, float afTimeDelta) throw();
extern void Actor_UpdatePickNodes(PlayerCharacter *self) throw();
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self) throw();
extern void Actor_UpdateMagic(PlayerCharacter *self, float afDelta) throw();
extern void PlayerCharacter_ProcessSpellExpiredFeedback() throw();
extern void PlayerCharacter_UpdateScenegraph(PlayerCharacter *self) throw();
extern void AIProcess_ResolveEquipmentQueue(AIProcess *self, PlayerCharacter *apActor) throw();
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState) throw();
extern void PlayerCharacter_UpdateFreeCamera(PlayerCharacter *self, float afDelta, bool abFreezeTime) throw();
extern float VATS_GetPlayerUpdateMult(VATS const *self) throw();
extern void PlayerCharacter_Update3rdPSceneGraph(PlayerCharacter *self) throw();
extern void BSTEventSource_PlayerUpdateEvent_Notify(void *self, PlayerUpdateEvent const &arEvent) throw();
extern char *BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(void *self, void *apKillSDMEventSource) throw();

extern PlayerCharacter *pPlayer_2;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float appTimer_fDelta;
extern char *BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent[];
extern char *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

static inline char *GetPlayerUpdateEventSource() {
    if (!BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
    return BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
}

class Main {
public:
    void *vtable;
    char pad[0x2a - 8];
    bool bFreezeTime;
    char pad2[0x1d0 - 0x2b];
    bool bInMenuMode;
    void OnIdle_UpdatePlayer();
};

// src: PC_PDB_2019 0x140d39e40
void Main::OnIdle_UpdatePlayer() {
    if (!bInMenuMode && !bFreezeTime) {
        float fDelta = appTimer_fDelta;
        float fUpdateDelta = VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS, (TESObjectREFR *)pPlayer_2) * fDelta;
        Actor_UpdateMovement(pPlayer_2, fUpdateDelta);
        Actor_UpdatePickNodes(pPlayer_2);
        pPlayer_2->vtable->UpdateAnimation(pPlayer_2, fUpdateDelta);
        if (!pPlayer_2->vtable->IsDead(pPlayer_2, false) && pPlayer_2->GetLifeState() != 1 &&
            !PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
            Actor_UpdateMagic(pPlayer_2, 0.0f);
            PlayerCharacter_ProcessSpellExpiredFeedback();
        }
        PlayerCharacter_UpdateScenegraph(pPlayer_2);
        AIProcess_ResolveEquipmentQueue(pPlayer_2->pCurrentProcess, pPlayer_2);
    }
    if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3)) {
        if (pPlayer_2->vtable->Get3D(pPlayer_2))
            PlayerCharacter_UpdateFreeCamera(pPlayer_2, appTimer_fDelta, bFreezeTime);
    } else if (!bInMenuMode) {
        if (pPlayer_2->vtable->Get3D(pPlayer_2) && !bFreezeTime) {
            PlayerCharacter *pPlayer = pPlayer_2;
            float fDelta = appTimer_fDelta;
            pPlayer->vtable->UpdateCamera(pPlayer, VATS_GetPlayerUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS) * fDelta);
        }
        PlayerCharacter_Update3rdPSceneGraph(pPlayer_2);
    }
    BSTEventSource_PlayerUpdateEvent_Notify(GetPlayerUpdateEventSource() + 16, PlayerUpdateEvent());
}
}   // namespace ns_Main_OnIdle_UpdatePlayer

// @f4 0x140d3a040  game/misc/Main.cpp:5279
namespace ns_Main_OnIdle_UpdateCurrentGridCell {
class Main;
extern "C" uint8_t UpdateCurrentGridCell_PlayerOnFlyingMount(void* self);
extern "C" void TES_UpdateCurrentGridCell(void* a, void* b, uint8_t c, uint32_t d);
extern "C" void* pPlayer_2;
extern "C" void* tes_2;

extern "C" void Main_OnIdle_UpdateCurrentGridCell(Main* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[0x1D0] != 0) {
        return;
    }
    if (p[0x2A] != 0) {
        return;
    }
    if (UpdateCurrentGridCell_PlayerOnFlyingMount(self) != 0) {
        return;
    }
    void* rdx = reinterpret_cast<uint8_t*>(pPlayer_2) + 0xD0;
    void* rcx = tes_2;
    TES_UpdateCurrentGridCell(rcx, rdx, 1, 0);
}
}   // namespace ns_Main_OnIdle_UpdateCurrentGridCell

// @f4 0x140d3a090  game/misc/Main.cpp:5303
namespace ns_Main_OnIdle_UpdateAnimationsAndEffects {
void BSProceduralLightningController_Flush();

void Main_OnIdle_UpdateAnimationsAndEffects(void)
{
    BSProceduralLightningController_Flush();
    return;
}
}   // namespace ns_Main_OnIdle_UpdateAnimationsAndEffects

// @f4 0x140d3a330  game/misc/Main.cpp:5434
namespace ns_Main_OnIdle_UpdateImageSpace {

// An image space modifier instance that is alive in the modifier list.
class ImageSpaceModifierInstance : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual bool IsExpired();
    virtual void Apply();

    void UpdateAge();
    bool GetFlag4() const { return ((m_uiFlags >> 4) & 1) != 0; }

    unsigned int m_unk0c;
    float m_fStrength;
    NiAVObject* m_pTarget;
    float m_fAge;
    unsigned int m_uiFlags;
};

class ImageSpaceModifierInstanceForm {
public:
    static void UpdateCrossFade();
};

class ImageSpaceManager {
public:
    void ResetToBaseData();

    char pad00[0x1a8];
    float fMotionBlurIntensity;
    float fMotionBlurMaxBlur;
};

class ImageSpaceHolder {
public:
    char pad00[0x140];
    void* pBaseData;
};

class ImageSpaceModifierList {
public:
    char pad00[0xa0];
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > lInstances;
};

extern float fMotionBlurIntensity_uValue_str;
extern float fMotionBlurMaxBlur_uValue_str;
extern bool TESImageSpaceModifier_bEnable;
extern void* BSShaderManager_spCamera;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern ImageSpaceHolder* Main_spWorldRoot;
extern ImageSpaceModifierList* tes_2;

extern "C" void BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(void* apNode);
extern "C" void ImageSpaceManager_FinishApplyModifiers(void* apManager);

typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance> > Node;

// Returns the node's memory to the engine heap (its value was destroyed by BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor).
__forceinline void FreeNode(Node* apNode)
{
    BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(apNode);
    MemoryManager::Instance().Deallocate(apNode, false);
}

class Main {
public:
    void OnIdle_UpdateImageSpace(bool abAdvanceTime);
};

// src: PC_PDB_2019 0x140d3a330
void Main::OnIdle_UpdateImageSpace(bool abAdvanceTime)
{
    float fIntensity = fMotionBlurIntensity_uValue_str;
    float fMaxBlur = fMotionBlurMaxBlur_uValue_str;
    ImageSpaceManager_pInstance->fMotionBlurIntensity = fIntensity;
    ImageSpaceManager_pInstance->fMotionBlurMaxBlur = fMaxBlur;

    void* pSaved = BSShaderManager_spCamera;
    BSShaderManager_spCamera = Main_spWorldRoot->pBaseData;
    ImageSpaceModifierInstanceForm::UpdateCrossFade();
    ImageSpaceManager_pInstance->ResetToBaseData();

    Node* pIter = &tes_2->lInstances;
    while (pIter) {
        ImageSpaceModifierInstance* pInstance = pIter->m_item;
        if (pInstance) {
            if (abAdvanceTime)
                pInstance->UpdateAge();
            if (pInstance->IsExpired() || pInstance->GetFlag4()) {
                pInstance->IncRefCount();
                Node* pNext = pIter->m_pkNext;
                if (pNext || pIter->m_item) {
                    Node* pCur = pIter;
                    Node* pPrev = pIter;
                    while (pCur && pCur->m_item != pInstance) {
                        pPrev = pCur;
                        pCur = pCur->m_pkNext;
                    }
                    if (pCur) {
                        if (pCur == pIter) {
                            if (pNext) {
                                pIter->m_pkNext = pNext->m_pkNext;
                                pIter->m_item = pNext->m_item;
                                pNext->m_pkNext = 0;
                                FreeNode(pNext);
                            } else {
                                pIter->m_item = 0;
                            }
                        } else {
                            pPrev->m_pkNext = pCur->m_pkNext;
                            pCur->m_pkNext = 0;
                            FreeNode(pCur);
                        }
                    }
                }
                pInstance->DecRefCount();
                pInstance->m_uiFlags &= ~0x10u;
                continue;
            } else if (TESImageSpaceModifier_bEnable) {
                pInstance->Apply();
            }
        }
        pIter = pIter->m_pkNext;
    }

    ImageSpaceManager_FinishApplyModifiers(ImageSpaceManager_pInstance);
    BSShaderManager_spCamera = pSaved;
}
}   // namespace ns_Main_OnIdle_UpdateImageSpace

// @f4 0x140d3a560  game/misc/Main.cpp:6051
namespace ns_Main_OnIdle_PostThreadsProcess {
extern float fTaskQueueBudgetMS_uValue_str;
extern void* TaskQueueInterface_pInstance;
void Script_RunDelayedScriptActionsOnReferences();
void TaskQueueInterface_ProcessQueues(void*, float, int);

void Main_OnIdle_PostThreadsProcess()
{
    Script_RunDelayedScriptActionsOnReferences();
    TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, fTaskQueueBudgetMS_uValue_str * 0.5f, 8);
}
}   // namespace ns_Main_OnIdle_PostThreadsProcess

// @f4 0x140d3b4e0  game/misc/Main.cpp:4832
namespace ns_Main_UpdateNonRenderSafeAITasks {
extern "C" void TaskQueueInterface_ProcessQueues(void* self, float value, uint32_t count);
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" void BGSStoryEventManager_ProcessEvents(void* self);
extern "C" void Explosion_Manager_Update(void* self);
extern "C" void BGSSynchronizedAnimationManager_ProcessesScenes(void* self);
extern "C" void TESObjectCELL_PerformQueuedLoadedRefArrayOperations();
extern "C" void BGSGrassManager_ProcessAttachQueue(void* self);
extern "C" void BSPortalGraph_ProcessQueue(void* self);
extern "C" void CombatManager_UpdateMainThread(void* self, uint8_t flag);
extern "C" float fTaskQueueBudgetMS_uValue_str;
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void* BSTSingletonSDMBase_pinstanceS_Explosion;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern "C" void* BSShaderManager_St;
extern "C" uint8_t Main_bGameSystemsShouldUpdate;
extern "C" float fCellAppTime;
extern "C" float BGSDestructibleObjectForm_fLastTime;
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatManager;

struct Main {
    uint8_t unk00[0x2a];
    uint8_t bFreezeTime;
    uint8_t unk2b[0x1d0 - 0x2b];
    uint8_t bInMenuMode;
};

extern "C" void Main_UpdateNonRenderSafeAITasks(Main* self)
{
    TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, fTaskQueueBudgetMS_uValue_str, 8);
    void* r = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    BGSStoryEventManager_ProcessEvents(r);
    Explosion_Manager_Update(BSTSingletonSDMBase_pinstanceS_Explosion);
    BGSSynchronizedAnimationManager_ProcessesScenes(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager);
    TESObjectCELL_PerformQueuedLoadedRefArrayOperations();
    BGSGrassManager_ProcessAttachQueue(BSTSingletonSDMBase_pinstanceS_BGSGrassManager);
    void* p = BSShaderManager_St;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x238);
    if (q != nullptr) {
        BSPortalGraph_ProcessQueue(q);
    }
    BGSDestructibleObjectForm_fLastTime = fCellAppTime;
    if (Main_bGameSystemsShouldUpdate != 0) {
        if (self->bInMenuMode != 0 || self->bFreezeTime != 0) {
            CombatManager_UpdateMainThread(BSTSingletonSDMBase_pinstanceS_CombatManager, 1);
            return;
        }
        CombatManager_UpdateMainThread(BSTSingletonSDMBase_pinstanceS_CombatManager, 0);
        return;
    }
}
}   // namespace ns_Main_UpdateNonRenderSafeAITasks

// @f4 0x140d3b5c0  game/misc/Main.cpp:11057
namespace ns_Main_RequestQuitGame {
// An object with a byte flag at +0x24.  src: reasoned name
struct Main {
    char unknown000[0x24];
    uint8_t bQuitGame;

    void Main_RequestQuitGame();
};

void InitGameDataThread_WaitFinished(Main* object);

// Runs the shared step, then sets the flag to 1.
void Main::Main_RequestQuitGame()
{
    InitGameDataThread_WaitFinished(this);
    bQuitGame = 1;
}
}   // namespace ns_Main_RequestQuitGame

// @f4 0x140d3b6f0  game/misc/Main.cpp:9280
extern "C" {
void TESAudio_ApplyAllCategoryPrefSettings();
uint8_t BSAudioManager_QInitialized();
float* TESAudio_QMasterAudioVolumeSetting();
void* BSAudioManager_QInstance();
void BSAudioManager_SetMasterVolume(void* p, float f);
void Rumble_SetRumble(bool b);
void* UserEvents_QMove();
void ControlMap_RemapButton(void* a, void* b, int c, int d);
extern uint8_t bGamePadRumble_G_uValue_str;
extern uint8_t bGamepadEnable_G_uValue_str;
extern uint8_t bInvertMovementThumbstick_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
}

extern "C" void Main_OnSettingsLoaded()
{
    TESAudio_ApplyAllCategoryPrefSettings();
    if (BSAudioManager_QInitialized()) {
        float v = TESAudio_QMasterAudioVolumeSetting()[2];
        BSAudioManager_SetMasterVolume(BSAudioManager_QInstance(), v);
    }
    Rumble_SetRumble(bGamePadRumble_G_uValue_str && bGamepadEnable_G_uValue_str);
    if (bInvertMovementThumbstick_uValue_str) {
        void* p = BSTSingletonSDMBase_pinstanceS_ControlMap;
        if (p) {
            ControlMap_RemapButton(p, UserEvents_QMove(), ID_GAMEPAD, 12);
        }
    }
}

// @f4 0x140d3b790  game/misc/Main.cpp:9299
// Does nothing (an empty override or callback).
void Main_OnGameSettingsLoaded()
{
}

// @f4 0x140d3b7a0  game/misc/Main.cpp:9307
namespace ns_Main_OnInitAllFormsStart {
struct Target;
Target* BSTSingletonImplicit_StageEventSource_QInstance();
void BSTEventSource_MainStatus_StageEvent_Notify(Target* target, uint32_t* value);

// Hands the shared target the value 1.
void Main_OnInitAllFormsStart()
{
    uint32_t value = 1;
    BSTEventSource_MainStatus_StageEvent_Notify(BSTSingletonImplicit_StageEventSource_QInstance(), &value);
}
}   // namespace ns_Main_OnInitAllFormsStart

// @f4 0x140d3b7d0  game/misc/Main.cpp:8870
extern "C" {
    void* BSSystemUtility_QInstance();
}

struct TargetObject {
    uint8_t unk00[0xbd];
    uint8_t flag;
};

extern "C" uint8_t Main_CheckForExit() {
    uint8_t result = 0;
    void* rax = BSSystemUtility_QInstance();
    TargetObject* self = reinterpret_cast<TargetObject*>(rax);

    if (self->flag != 0) {
        result = 1;
    }

    return result;
}

// @f4 0x140d3bef0  game/misc/Main.cpp:9203
namespace ns_Main_HandlePlayerWaitSleep {
// The four global singleton pointers the notification is forwarded to.  Each is
// loaded into rcx before the corresponding call.
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
extern void* BSTSingletonSDMBase_pinstanceS_Hazard;
extern void* BSTSingletonSDMBase_pinstanceS_Projectile;
extern void* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

void Explosion_Manager_Update_float(void* target, double value);
void Hazard_Manager_Update_float(void* target, double value);
void Projectile_Manager_Update_float(void* target, double value);
void NonActorMagicCaster_Manager_Update(void* target, double value, int mode);

// Stand-in for the class that owns this forwarding routine: `this` is unused,
// the only explicit argument is the double carried in xmm1.
struct Main {
    void Main_HandlePlayerWaitSleep(double value);
};

void Main::Main_HandlePlayerWaitSleep(double afDelta) {
    Explosion_Manager_Update_float(BSTSingletonSDMBase_pinstanceS_Explosion, afDelta);
    Hazard_Manager_Update_float(BSTSingletonSDMBase_pinstanceS_Hazard, afDelta);
    Projectile_Manager_Update_float(BSTSingletonSDMBase_pinstanceS_Projectile, afDelta);
    return NonActorMagicCaster_Manager_Update(BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster, afDelta, 0);
}
}   // namespace ns_Main_HandlePlayerWaitSleep

// @f4 0x140d3bf50  game/misc/Main.cpp:4452
namespace ns_Main_StartOfFrameUpdate {
class BSSystemUtility;
class IMessageBoxCallback;
class Main;
class MessageMenuManager;
class TES;
class TESDataHandler;
class TESWorldSpace;
enum WARNING_TYPES {};
namespace BSResource { void Update(); }
class BSSystemUtility {
public:
    static BSSystemUtility & QInstance();
};
class Main {
public:
    void StartOfFrameUpdate();
};
class MessageMenuManager {
public:
    void CreateOKMessage(char const *, char const *, IMessageBoxCallback *, WARNING_TYPES, bool);
};
class TES {
public:
    void UpdateCurrentGridCell(NiPoint3 const &, bool, TESObjectCELL *);
    void HandleQueuedLoadedAreaShift();
    void HideLoadingMenu(BGSLocation *, bool, float, bool);
};
class TESDataHandler {
public:
    TESObjectCELL * GetCellFromWorldCoord(float, float, TESWorldSpace *, bool);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern int TESAudio_RegionSoundUpdateDisabler_iDisablerCount;
extern char Main_bGameDataLoaded;
extern uint8_t * tes_2;
extern uint8_t * pPlayer_2;
extern char MainMenu_AddonsMenuOpen;

uint8_t BSSystemUtility_Update(uint8_t *);

// src: PC_PDB_2019 0x140d3bf50
void Main::StartOfFrameUpdate()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t BVar1;
    uint8_t *this_00;
    bool v2;
    uint8_t *this_01;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;

    if (Main_bGameDataLoaded != '\0') {
        struct { float f0; float f1; float f2; } point;
        this_00 = *(uint8_t **)(pPlayer_2 + 0xb8);
        point.f0 = *(float *)(pPlayer_2 + 0xd0);
        point.f1 = *(float *)(pPlayer_2 + 0xd4);
        point.f2 = *(float *)(pPlayer_2 + 0xd8);
        if ((this_00 != (uint8_t *)0x0) && (((uint8_t)this_00[0x40] & 1) == 0)) {
            v2 = ((TESObjectCELL *)(this_00))->IsPointInCellExterior(*(NiPoint3 const *)(&point.f0));
            if (!v2) {
                v4 = (uint8_t *)0x0;
                v5 = v4;
                if (((uint8_t)this_00[0x40] & 1) == 0) {
                    v5 = *(uint8_t **)(this_00 + 200);
                }
                this_01 = ((uint8_t *)(((TESDataHandler *)(BSTSingletonSDMBase_pinstanceS_TESDataHandler))->GetCellFromWorldCoord(point.f0, point.f1, (TESWorldSpace *)(v5), false)));
                if ((this_01 == (uint8_t *)0x0) || (((uint8_t)(this_01[0x44] - 4) & 0xfb) != 0)) {
                    ((TES *)(tes_2))->UpdateCurrentGridCell(*(NiPoint3 const *)((uint8_t *)&point.f0), false, (TESObjectCELL *)((uint8_t *)0x0));
                    if (((uint8_t)this_00[0x40] & 1) == 0) {
                        v4 = *(uint8_t **)(this_00 + 200);
                    }
                    this_01 = ((uint8_t *)(((TESDataHandler *)(BSTSingletonSDMBase_pinstanceS_TESDataHandler))->GetCellFromWorldCoord(point.f0, point.f1, (TESWorldSpace *)(v4), true)));
                }
                _InterlockedIncrement((long *)&TESAudio_RegionSoundUpdateDisabler_iDisablerCount);
                ((TESObjectCELL *)(this_01))->AddReference((TESObjectREFR *)(pPlayer_2), false);
                _InterlockedDecrement((long *)&TESAudio_RegionSoundUpdateDisabler_iDisablerCount);
            }
        }
        ((TES *)(tes_2))->HandleQueuedLoadedAreaShift();
        if ((tes_2[0xc5] != (uint8_t)0x0) || (tes_2[0xc6] != (uint8_t)0x0)) {
            ((TES *)(tes_2))->HideLoadingMenu((BGSLocation *)((uint8_t *)0x0), false, -1.0f, false);
        }
    }
    v3 = ((uint8_t *)&(BSSystemUtility::QInstance()));
    BSSystemUtility_Update(v3);
    v3 = ((uint8_t *)&(BSSystemUtility::QInstance()));
    BVar1 = v3[0xe5];
    v3[0xe5] = (uint8_t)0x0;
    if ((BVar1 != (uint8_t)0x0) && (MainMenu_AddonsMenuOpen == '\0')) {
        ((MessageMenuManager *)(BSTSingletonSDMBase_pinstanceS_MessageMenuManager))->CreateOKMessage((char const *)(""), (char const *)("$ChangedDLC_WarnReset"), (IMessageBoxCallback *)((uint8_t *)0x0), (WARNING_TYPES)(0x14), true);
    }
    BSResource::Update();
    return;
}
}   // namespace ns_Main_StartOfFrameUpdate

// @f4 0x140d3d1b0  game/misc/Main.cpp:10984
namespace ns_Main_Shutdown_UI_Systems {
extern __declspec(thread) uint32_t etMemContextS;

struct CompositeService {
    uintptr_t unknown;
    uint8_t first[16];
    uint8_t second[8];
    uint32_t setting;
    uint32_t reserved;
    uint8_t last[8];
};
struct EmptyService {
    uintptr_t unknown;
    void* entry;
    uint32_t size;
    uint32_t reserved;
    bool active;
};

struct Service {
    virtual ~Service();
};
struct SubobjectService : Service {
    uintptr_t header;
    Service interfacePart;
};
struct EmbeddedService : Service {
    uint8_t member[8];
};
struct UI {
    virtual void Unknown();
    virtual ~UI();
};

extern Service* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
extern EmptyService* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern CompositeService* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern Service* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern Service* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern Service* BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
extern Service* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern Service* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern Service* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;
extern Service* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern Service* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern Service* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
extern Service* BSTSingletonSDMBase_pinstanceS_GameUIModel;
extern Service* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern Service* BSTSingletonSDMBase_pinstanceS_FlatScreenModel;
extern Service* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;
extern Service* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern Service* BSTSingletonSDMBase_pinstanceS_UIBlurManager;
extern Service* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
extern Service* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern Service* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern Service* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern Service* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern Service* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern Service* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;

void ConsoleLog_dtor(EmptyService*);
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*);
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void*);
void MessageMenuManager_dtor(Service*);
void BSResourceReloadManager_dtor(Service*);
void PipboyDataManager_dtor(Service*);
void BSTEventSource_LooksMenuEvent_dtor(void*);
void BackgroundScreenModel_dtor(Service*);
void UI3DSceneManager_dtor(Service*);
void MenuControls_dtor(Service*);
void BSInputDeviceManager_dtor(Service*);
void UIMessageQueue_dtor(Service*);
void UI_PreShutdown_ForceCloseAllMenus(UI*);
void InteractionUtils_KillSDM();
void Workshop_KillSDM();
void Console_KillSDM();
void Interface3D_Renderer_KillSDM();
void BSScaleformFileOpener_KillSDM();

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    void Restore() const { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: tears down the statically allocated services and clears their singleton pointers.
void ShutdownStaticServices() {
    SavedThreadContext context(0x42);
    UI_PreShutdown_ForceCloseAllMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    InteractionUtils_KillSDM();
    Workshop_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_MultiActivateManager) {
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager->~Service();
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_ConsoleLog) {
        ConsoleLog_dtor(BSTSingletonSDMBase_pinstanceS_ConsoleLog);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_SubtitleManager) {
        CompositeService* service = BSTSingletonSDMBase_pinstanceS_SubtitleManager;
        BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(service->last);
        BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(service->first);
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_MessageMenuManager) {
        MessageMenuManager_dtor(BSTSingletonSDMBase_pinstanceS_MessageMenuManager);
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_UISaveLoadManager) {
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->~Service();
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager) {
        BSResourceReloadManager_dtor(BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager);
        BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager) {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->~Service();
        BSTSingletonSDMBase_pinstanceS_PipboyManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_PipboyDataManager) {
        PipboyDataManager_dtor(BSTSingletonSDMBase_pinstanceS_PipboyDataManager);
        BSTSingletonSDMBase_pinstanceS_PipboyDataManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_HolotapeDataManager) {
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager->~Service();
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_FavoritesManager) {
        Service* service = &static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_FavoritesManager)->interfacePart;
        service->~Service();
        BSTSingletonSDMBase_pinstanceS_FavoritesManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_PlayerControls) {
        Service* service = &static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_PlayerControls)->interfacePart;
        service->~Service();
        BSTSingletonSDMBase_pinstanceS_PlayerControls = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper) {
        BSTEventSource_LooksMenuEvent_dtor(static_cast<EmbeddedService*>(BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper)->member);
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_GameUIModel) {
        BSTSingletonSDMBase_pinstanceS_GameUIModel->~Service();
        BSTSingletonSDMBase_pinstanceS_GameUIModel = 0;
    }
    Console_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_MenuCursor) {
        Service* service = &static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_MenuCursor)->interfacePart;
        service->~Service();
        BSTSingletonSDMBase_pinstanceS_MenuCursor = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_FlatScreenModel) {
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel->~Service();
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_HUDScreenModel) {
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel->~Service();
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel) {
        BackgroundScreenModel_dtor(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel);
        BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_UIBlurManager) {
        BSTSingletonSDMBase_pinstanceS_UIBlurManager->~Service();
        BSTSingletonSDMBase_pinstanceS_UIBlurManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_UI3DSceneManager) {
        UI3DSceneManager_dtor(BSTSingletonSDMBase_pinstanceS_UI3DSceneManager);
        BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher) {
        Service* service = &static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher)->interfacePart;
        service->~Service();
        BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_MenuControls) {
        MenuControls_dtor(BSTSingletonSDMBase_pinstanceS_MenuControls);
        BSTSingletonSDMBase_pinstanceS_MenuControls = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) {
        BSInputDeviceManager_dtor(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->~UI();
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue) {
        UIMessageQueue_dtor(BSTSingletonSDMBase_pinstanceS_UIMessageQueue);
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_HelpMessageManager) {
        Service* service = &static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_HelpMessageManager)->interfacePart;
        service->~Service();
        BSTSingletonSDMBase_pinstanceS_HelpMessageManager = 0;
    }
    BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer = 0;
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformManager) {
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->~Service();
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager = 0;
    }
    Interface3D_Renderer_KillSDM();
    BSScaleformFileOpener_KillSDM();
    context.Restore();
}
}   // namespace ns_Main_Shutdown_UI_Systems

// @f4 0x140d3d4f0  game/misc/Main.cpp:10876
namespace ns_Main_Init_StreamingInstall {
char* BSGameStreamUtility_QInstance();
extern uint8_t bSkipStreamInstall_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_Init_StreamingInstall()
{
    uint8_t value1 = bSkipStreamInstall_uValue_str;
    char* result2 = BSGameStreamUtility_QInstance();
    char* value3 = *reinterpret_cast<char**>(result2);
    (*reinterpret_cast<void (***)(char*, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t, uint8_t)>(result2))[2](result2, value1, 0, 0, 0, 0, 0x0, 0x0);
}
}   // namespace ns_Main_Init_StreamingInstall

// @f4 0x140d3d540  game/misc/Main.cpp:8896
namespace ns_Main_SetCameraFOV {
uint64_t BSShaderUtil_SetCameraFOV_BSSceneGraph(uint64_t, float, uint32_t, uint32_t, uint8_t);
uint64_t BSShaderManager_SetFOV(float);

extern uint64_t BSTSingletonSDMBase_pinstanceS_VATS;
extern uint64_t Main_spWorldRoot;

uint64_t Main_SetCameraFOV(uint64_t self, float afFOV)
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_VATS;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x40);
    if (value2 == 1) {
        return value1;
    }
    const uint64_t value3 = Main_spWorldRoot;
    BSShaderUtil_SetCameraFOV_BSSceneGraph(value3, afFOV, 0, 0, 1);
    const uint64_t callResult2 = BSShaderManager_SetFOV(afFOV);
    return callResult2;
}
}   // namespace ns_Main_SetCameraFOV

// @f4 0x140d3e1c0  game/misc/Main.cpp:6575
namespace ns_Main_CleanUpWorld {
struct SystemA;
struct SystemB;
struct SystemC;
struct SystemD;
struct SystemE;

extern SystemA* BGSTerrainManager_pActiveManager;
extern SystemC* tes_2;
extern SystemD* BSTSingletonSDMBase_pinstanceS_Projectile;
extern SystemE* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

void JobListManager_Reset();
void BGSTerrainManager_UnloadAll(SystemA* system, bool first, bool second);
SystemB* Sky_GetInstance();
void Sky_ResetWeather(SystemB* system);
void TES_UnloadAddonNodes(SystemC* system);
void TES_UnloadDefaultModels(SystemC* system);
void TES_UnPreloadForms(SystemC* system);
void TESQuest_DestroyAliasTestCharacter();
void TESQuest_ClearUnneededChildData();
void Main_ResetTextureUpdate();
void TES_PurgeBufferedCells(SystemC* system);
void Projectile_Manager_ForceCleanup(SystemD* system);
void BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData(SystemE* system);
void BSPrecomputedVisibility_MultiCellVisibilityData_Update(SystemE* system, uint32_t flags);

// Resets a fixed series of global systems in order.
void Main_CleanUpWorld()
{
    JobListManager_Reset();
    if (BGSTerrainManager_pActiveManager)
        BGSTerrainManager_UnloadAll(BGSTerrainManager_pActiveManager, true, true);
    Sky_ResetWeather(Sky_GetInstance());
    TES_UnloadAddonNodes(tes_2);
    TES_UnloadDefaultModels(tes_2);
    TES_UnPreloadForms(tes_2);
    TESQuest_DestroyAliasTestCharacter();
    TESQuest_ClearUnneededChildData();
    Main_ResetTextureUpdate();
    if (tes_2)
        TES_PurgeBufferedCells(tes_2);
    Projectile_Manager_ForceCleanup(BSTSingletonSDMBase_pinstanceS_Projectile);
    BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData);
    BSPrecomputedVisibility_MultiCellVisibilityData_Update(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, 0);
}
}   // namespace ns_Main_CleanUpWorld

// @f4 0x140d3e270  game/misc/Main.cpp:6607
namespace ns_Main_DrawGamePause {
class Main;
struct UI
{
	char unk000[0x248];
	bool bMenuSystemVisible;
	bool bClosingAllMenus;
	bool bFreezeFrameScreenshotReady;
};

struct RenderTarget
{
	void* unk00;
	bool unk08;
};

struct RenderContext
{
	char unk00[0x68];
	RenderTarget* unk68;
};

struct ImageSpaceManager
{
	char unk00[0x18];
	RenderContext* pEffectList_m_pBase;
};

struct NiColorA
{
	void* first;
	void* second;
};

extern void* BSTSingletonSDMBase_pinstanceS_GameUIModel;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern bool bFreezeFrameForced;
extern bool bPauseRoutineInitialized;
extern bool ImageSpaceManager_bEOFEnabled;
extern NiColorA ImageSpaceEffectFullScreenColor_FullScreenColorA;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern char BSGraphics_gRenderer;

bool GameUIModel_GetFaderColor(void* source, NiColorA* out);
bool UI_UseFreezeFrameDuringGamePause(UI* state);
void UI_BeginRender(UI* state);
void DrawWorld_Begin();
void DrawWorld_NotifyDoneRendering();
void DrawWorld_Render_UI();
void DrawWorld_Render_PostUI();
void DrawWorld_ClearSunShadowFocusTargets();
void BSThreadStagesManager_SetThreadStage(int mode);
void BSThreadStagesManager_WaitOnThreadStage(int a, int b);
bool JobListManager_CheckState(int mode);
void BSGraphics_Renderer_Unlock(void* lock);
void BSGraphics_Renderer_Lock(void* lock);
void Main_BeginScaleformRender(void* owner);
void ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager* manager, int a, int b, int c, void* d);
void ImageSpaceManager_Copy(int a, int b);

bool Main_DrawGamePause(Main* owner)
{
	NiColorA faderColor;
	faderColor.first = 0;
	faderColor.second = 0;
	if (GameUIModel_GetFaderColor(BSTSingletonSDMBase_pinstanceS_GameUIModel, &faderColor) && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->bMenuSystemVisible && !bFreezeFrameForced)
	{
		memcpy_s(&ImageSpaceEffectFullScreenColor_FullScreenColorA, sizeof(NiColorA), &faderColor, sizeof(NiColorA));
		ImageSpaceManager_pInstance->pEffectList_m_pBase->unk68->unk08 = true;
	}
	else
	{
		memset(&ImageSpaceEffectFullScreenColor_FullScreenColorA, 0, sizeof(NiColorA));
		ImageSpaceManager_pInstance->pEffectList_m_pBase->unk68->unk08 = false;
	}

	bool result = UI_UseFreezeFrameDuringGamePause(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
	if (result)
	{
		DrawWorld_Begin();
		if (!bPauseRoutineInitialized)
		{
			ImageSpaceManager_bEOFEnabled = false;
			bPauseRoutineInitialized = true;
		}
		DrawWorld_NotifyDoneRendering();
		BSThreadStagesManager_SetThreadStage(5);
		if (bPauseRoutineInitialized && !BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->bFreezeFrameScreenshotReady)
		{
			Main_BeginScaleformRender(owner);
			DrawWorld_Render_UI();
			DrawWorld_Render_PostUI();
			DrawWorld_ClearSunShadowFocusTargets();
			ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, ::ImageSpaceManager::EFFECT_FULLSCREEN_BLUR, 1, 1, 0);
			ImageSpaceManager_Copy(1, 0x36);
			BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->bFreezeFrameScreenshotReady = true;
			return result;
		}
		ImageSpaceManager_Copy(0x36, 1);
		DrawWorld_NotifyDoneRendering();
		if (JobListManager_CheckState(JobListManager::RS_JOBS))
		{
			BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
			BSThreadStagesManager_WaitOnThreadStage(0, 1);
			BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
		}
		UI_BeginRender(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
		DrawWorld_Render_UI();
		DrawWorld_Render_PostUI();
	}
	else if (bPauseRoutineInitialized)
	{
		bool saved = ImageSpaceManager_bEOFEnabled;
		if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->bFreezeFrameScreenshotReady)
			saved = true;
		bPauseRoutineInitialized = false;
		ImageSpaceManager_bEOFEnabled = saved;
		BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->bFreezeFrameScreenshotReady = false;
	}
	return result;
}
}   // namespace ns_Main_DrawGamePause

// @f4 0x140d3e480  game/misc/Main.cpp:6767
namespace ns_Main_BeginScaleformRender {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSGraphics_gRenderer[];

uint8_t JobListManager_CheckState(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(int, uint32_t);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);
void UI_BeginRender(void*);

void Main_BeginScaleformRender()
{
    if (JobListManager_CheckState(JobListManager::RS_JOBS) != 0) {
        BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
        BSThreadStagesManager_WaitOnThreadStage(0, 1);
        BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    }
    UI_BeginRender(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
}
}   // namespace ns_Main_BeginScaleformRender

// @f4 0x140d3e4d0  game/misc/Main.cpp:6781
namespace ns_Main_EndScaleformRender {
struct MenuManager;

extern MenuManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void UI_ScreenSpace_RenderMenus(MenuManager* manager);
void UI_EndRender(MenuManager* manager);

void Main_EndScaleformRender()
{
    UI_ScreenSpace_RenderMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    return UI_EndRender(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
}
}   // namespace ns_Main_EndScaleformRender

// @f4 0x140d3e500  game/misc/Main.cpp:11076
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSGraphics_gRenderer[];

uint8_t JobListManager_CheckState(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(int, uint32_t);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);
void UI_BeginRender(void*);
void DrawWorld_Render_UI();

void Main_RenderUIFunc()
{
    if (JobListManager_CheckState(JobListManager::RS_JOBS) != 0) {
        BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
        BSThreadStagesManager_WaitOnThreadStage(0, 1);
        BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    }
    UI_BeginRender(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    DrawWorld_Render_UI();
}

// @f4 0x140d3e560  game/misc/Main.cpp:1335
namespace ns_MainStatus_RegisterForStageEvents {
void* BSTSingletonImplicit_StageEventSource_QInstance(void*);
void BSTEventSource_MainStatus_StageEvent_RegisterSink(void*, void*);

void MainStatus_RegisterForStageEvents(void* apSink)
{
    if (apSink != 0) {
        BSTEventSource_MainStatus_StageEvent_RegisterSink(BSTSingletonImplicit_StageEventSource_QInstance(apSink), apSink);
    }
}
}   // namespace ns_MainStatus_RegisterForStageEvents

// @f4 0x140d3e590  game/misc/Main.cpp:1341
namespace ns_MainStatus_UnregisterForStageEvents {
void* BSTSingletonImplicit_StageEventSource_QInstance(void*);
void BSTEventSource_MainStatus_StageEvent_UnregisterSink(void*, void*);

void MainStatus_UnregisterForStageEvents(void* apSink)
{
    if (apSink != 0) {
        BSTEventSource_MainStatus_StageEvent_UnregisterSink(BSTSingletonImplicit_StageEventSource_QInstance(apSink), apSink);
    }
}
}   // namespace ns_MainStatus_UnregisterForStageEvents

// @f4 0x140d3e5e0  game/misc/Main.cpp:997
namespace ns_WaitOnUIUpdate {
extern unsigned char BSGraphics_gRenderer[];
void BSThreadStagesManager_WaitOnThreadStage(int, int);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);

void WaitOnUIUpdate()
{
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    BSThreadStagesManager_WaitOnThreadStage(0, 1);
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
}
}   // namespace ns_WaitOnUIUpdate

// @f4 0x140d3e910  game/misc/Main.cpp:7187
namespace ns_Main_PostInitTES {
// The memory-context save slot used by the setup scopes below.
struct MemContextScope
{
    explicit MemContextScope(int context)
        : saved(etMemContextS)
    {
        etMemContextS = context;
    }

    int saved;
};

struct BSTEventSinkBase
{
    void* vtable;
};

struct PlayerCharacter
{
    char pad_0000[0x578];
    char positionPlayerEventSource[0x58];   // 0x578: BSTEventSource<PositionPlayerEvent>
    char pickRefUpdateEventSource[0x58];    // 0x5d0: BSTEventSource<PickRefUpdateEvent>
};
extern PlayerCharacter* pPlayer_2;

extern void* appMain;   // appMain

struct TES
{
    char pad_0000[8];
    BSTEventSinkBase positionPlayerEventSink;   // 8: BSTEventSink<PositionPlayerEvent>
};
extern TES* tes_2;

struct MainRoot
{
    char pad_0000[0x140];
    void* spCamera;   // 0x140
};
extern MainRoot* Main_spWorldRoot;

struct MenuTopicManager
{
    char pad_0000[8];
    BSTEventSinkBase positionPlayerEventSink;   // 8
};
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

struct GameVM
{
    char pad_0000[0x20];
    BSTEventSinkBase positionPlayerEventSink;   // 0x20
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

struct MultiActivateManager
{
    char pad_0000[8];
    BSTEventSinkBase pickRefUpdateEventSink;   // 8
};
extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;

struct Pathing
{
    char pad_0000[0x40];
    BSTEventSinkBase cellAttachDetachEventSink;   // 0x40
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

struct StaticAvoidNodeManager
{
    char pad_0000[8];
    BSTEventSinkBase cellAttachDetachEventSink;   // 8
};
extern StaticAvoidNodeManager* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;

extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists singleton
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler singleton

class NiCamera;
struct BSFaceGenManager
{
    char pad_0000[0x34a8];
    void* pWorldCamera;   // 0x34a8
};
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

extern AttractionObjectLOSManager* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
extern unsigned char BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer[];   // static buffer the manager is built in

extern unsigned __int64 sFaceEmotionalIdlesAsset_uValue_str;   // sFaceEmotionalIdlesAsset (BSFixedString)

extern unsigned char MainSinks_movementAvoidBoxManagerEventAdapter[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter_at_8[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter_at_10[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter_at_18[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter_at_20[];
extern unsigned char MainSinks_characterCollisionPlayerEventAdapter[];
extern unsigned char MainSinks_sleepWaitMovementAdapter[];
extern unsigned char MainSinks_sleepWaitMovementAdapter_at_8[];
extern unsigned char MainSinks_sleepWaitMovementAdapter_at_10[];
extern unsigned char MainSinks_sleepWaitMovementAdapter_at_18[];
extern unsigned char MainSinks_sleepWaitMovementAdapter_at_20[];
extern unsigned char MainSinks_doorObstacleAdapter[];

void BSTEventSource_PositionPlayerEvent_RegisterSink(void* apSource, void* apSink);
void BSTEventSource_PickRefUpdateEvent_RegisterSink(void* apSource, void* apSink);
void DeferredDeleter_RegisterForPositionPlayer(void* apSource);
void TESObjectREFR_Events_RegisterForSleepStartEvent(void* apSink);
void TESObjectREFR_Events_RegisterForSleepStopEvent(void* apSink);
void TESObjectREFR_Events_RegisterForWaitStartEvent(void* apSink);
void TESObjectREFR_Events_RegisterForWaitStopEvent(void* apSink);
void TESObjectREFR_Events_RegisterForOpenCloseEvent(void* apSink);
void CellAttachDetachEventSource_RegisterSink(void* apSink);
void HavokSystem_ApplyEditorData();
void BreakableFXManager_InitSDM();
void DetectionManager_Create();
void* AttractionObjectLOSManager_ctor(void* apBuffer);
void MiscStatManager_InitSDM();
void TESTrackedEvents_InitSDM();
void FaceEmotionalIdles_InitSDM();
void FaceEmotionalIdles_ReadFromFilename(unsigned __int64 aFilename);
void FaceEmotionalIdles_InitVATSFaceIdles();
void NonMorphFaceManagement_InitSDM();
void EyeTrackingService_InitSDM();
void PendingHeadTrackQueue_InitSDM();
void ScreenSplatter_Init();
void BSImagespaceShaderLensFlare_InitLensFlare();
void ArchiveManager_CleanupArchiveStringsAfterStartup();
void TESDataHandler_UpdateAutoCalcNPCs(void* apDataHandler);

namespace
{

// Registers the listeners and initializes the subsystems that need the loaded game data.
// src: PC_PDB_2019 0x140d3e910
void Main_PostInitTES()
{
    float unusedFloat = 0.0f;
    MemContextScope scope(0x66);

    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_movementAvoidBoxManagerEventAdapter);
    DeferredDeleter_RegisterForPositionPlayer(pPlayer_2 ? &pPlayer_2->positionPlayerEventSource : 0);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, appMain);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource,
                  BSTSingletonSDMBase_pinstanceS_MenuTopicManager ? &BSTSingletonSDMBase_pinstanceS_MenuTopicManager->positionPlayerEventSink : 0);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource,
                  tes_2 ? &tes_2->positionPlayerEventSink : 0);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_pathManagerPositionPlayerEventAdapter);
    TESObjectREFR_Events_RegisterForSleepStartEvent(MainSinks_pathManagerPositionPlayerEventAdapter_at_8);
    TESObjectREFR_Events_RegisterForSleepStopEvent(MainSinks_pathManagerPositionPlayerEventAdapter_at_10);
    TESObjectREFR_Events_RegisterForWaitStartEvent(MainSinks_pathManagerPositionPlayerEventAdapter_at_18);
    TESObjectREFR_Events_RegisterForWaitStopEvent(MainSinks_pathManagerPositionPlayerEventAdapter_at_20);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_characterCollisionPlayerEventAdapter);
    TESObjectREFR_Events_RegisterForSleepStartEvent(MainSinks_sleepWaitMovementAdapter);
    TESObjectREFR_Events_RegisterForSleepStopEvent(MainSinks_sleepWaitMovementAdapter_at_8);
    TESObjectREFR_Events_RegisterForWaitStartEvent(MainSinks_sleepWaitMovementAdapter_at_10);
    TESObjectREFR_Events_RegisterForWaitStopEvent(MainSinks_sleepWaitMovementAdapter_at_18);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_sleepWaitMovementAdapter_at_20);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource,
                  BSTSingletonSDMBase_pinstanceS_GameVM ? &BSTSingletonSDMBase_pinstanceS_GameVM->positionPlayerEventSink : 0);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, BSTSingletonSDMBase_pinstanceS_ProcessLists);
    BSTEventSource_PickRefUpdateEvent_RegisterSink(&pPlayer_2->pickRefUpdateEventSource,
                  BSTSingletonSDMBase_pinstanceS_MultiActivateManager ? &BSTSingletonSDMBase_pinstanceS_MultiActivateManager->pickRefUpdateEventSink : 0);
    TESObjectREFR_Events_RegisterForOpenCloseEvent(MainSinks_doorObstacleAdapter);

    etMemContextS = 0x67;

    CellAttachDetachEventSource_RegisterSink(BSTSingletonSDMBase_pinstanceS_Pathing ? &BSTSingletonSDMBase_pinstanceS_Pathing->cellAttachDetachEventSink : 0);
    CellAttachDetachEventSource_RegisterSink(BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager ? &BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager->cellAttachDetachEventSink : 0);

    etMemContextS = scope.saved;

    HavokSystem_ApplyEditorData();
    BreakableFXManager_InitSDM();

    BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->pWorldCamera = Main_spWorldRoot->spCamera;

    DetectionManager_Create();

    if (BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager == 0)
        BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager = (AttractionObjectLOSManager*)AttractionObjectLOSManager_ctor(BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer);

    MiscStatManager_InitSDM();
    TESTrackedEvents_InitSDM();

    MemContextScope scope2(0x65);

    FaceEmotionalIdles_InitSDM();
    FaceEmotionalIdles_ReadFromFilename(sFaceEmotionalIdlesAsset_uValue_str);
    FaceEmotionalIdles_InitVATSFaceIdles();
    NonMorphFaceManagement_InitSDM();
    EyeTrackingService_InitSDM();
    PendingHeadTrackQueue_InitSDM();

    etMemContextS = scope2.saved;

    ScreenSplatter_Init();
    BSImagespaceShaderLensFlare_InitLensFlare();
    ArchiveManager_CleanupArchiveStringsAfterStartup();
    TESDataHandler_UpdateAutoCalcNPCs(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
}

}
}   // namespace ns_Main_PostInitTES

// @f4 0x140d3ec60  game/misc/Main.cpp:7412
namespace ns_Main_PickIniFile {
extern "C" {
__declspec(dllimport) long SHGetFolderPathA(void*, int, void*, unsigned long, char*);
__declspec(dllimport) int strcat_s(char*, size_t, const char*);
__declspec(dllimport) int strcpy_s(char*, size_t, const char*);
__declspec(dllimport) int _access(const char*, int);
__declspec(dllimport) int CreateDirectoryA(const char*, void*);
__declspec(dllimport) int CopyFileA(const char*, const char*, int);
void BSUtilities_SetLocalAppDataPath(char*);
void BSUtilities_SetPersonalPath(char*);
}

int FormatTextBuffer(char*, unsigned __int64, const char*, ...);

extern char* pAppClassName;
extern char* pAppININame;
extern char BSUtilities_pPersonalPath[];

void Main_PickIniFile(char* apPath) // src: PC_PDB_2019 0x140d3ec60
{
    char plocalAppDataPath[0x104];
    char pdefaultiniPath[0x104];

    *apPath = 0;
    SHGetFolderPathA(nullptr, 28, nullptr, 0, plocalAppDataPath);
    FormatTextBuffer(pdefaultiniPath, 0x104, "\\%s\\", pAppClassName);
    strcat_s(plocalAppDataPath, 0x104, pdefaultiniPath);
    CreateDirectoryA(plocalAppDataPath, nullptr);
    BSUtilities_SetLocalAppDataPath(plocalAppDataPath);
    SHGetFolderPathA(nullptr, 5, nullptr, 0, plocalAppDataPath);
    strcat_s(plocalAppDataPath, 0x104, "\\My Games\\");
    CreateDirectoryA(plocalAppDataPath, nullptr);
    FormatTextBuffer(pdefaultiniPath, 0x104, "%s\\", pAppClassName);
    strcat_s(plocalAppDataPath, 0x104, pdefaultiniPath);
    CreateDirectoryA(plocalAppDataPath, nullptr);
    BSUtilities_SetPersonalPath(plocalAppDataPath);
    strcpy_s(apPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(apPath, 0x104, pAppININame);
    if (_access(apPath, 0) == -1) {
        FormatTextBuffer(pdefaultiniPath, 0x104, "%s_default.ini", pAppClassName);
        CopyFileA(pdefaultiniPath, apPath, 1);
    }
}
}   // namespace ns_Main_PickIniFile

// @f4 0x140d3edf0  game/misc/Main.cpp:7475
void BSResource_InitSDM(int);
void BSResource_RegisterGlobalPath(const char*);

void Main_InitResourceSystem()
{
    BSResource_InitSDM(0);
    BSResource_RegisterGlobalPath("DATA");
}

// @f4 0x140d3ee20  game/misc/Main.cpp:7489
namespace ns_Main_InitSystemUtilities {
void* BSSystemUtility_QInstance();
void BSSystemUtility_Initialize(void*, int, int, int, uint8_t, uint8_t, int64_t, int64_t);

void Main_InitSystemUtilities()
{
    BSSystemUtility_Initialize(BSSystemUtility_QInstance(), 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_Main_InitSystemUtilities

// @f4 0x140d3ee60  game/misc/Main.cpp:7495
namespace ns_Main_InitFileCache {
extern "C" uint8_t bEnableFileCaching_uValue_str;
extern "C" void* sEssentialFileCacheList_uValue_str;
extern "C" void* sUnessentialFileCacheList_uValue_str;
extern "C" void Main_EnableTextureUpdate();
extern "C" void AppResourceCaching_Enable(uint8_t flag);
extern "C" void AppResourceCaching_RegisterFileList(void* ptr);

extern "C" void Main_InitFileCache()
{
    uint8_t flag = bEnableFileCaching_uValue_str;
    if (flag == 0) {
        Main_EnableTextureUpdate();
        flag = bEnableFileCaching_uValue_str;
    }
    AppResourceCaching_Enable(flag);
    AppResourceCaching_RegisterFileList(sEssentialFileCacheList_uValue_str);
    AppResourceCaching_RegisterFileList(sUnessentialFileCacheList_uValue_str);
}
}   // namespace ns_Main_InitFileCache

// @f4 0x140d3eeb0  game/misc/Main.cpp:7532
namespace ns_Main_InstallNewDLC {
class BSGameDataSystemUtility
{
public:
    virtual void Unk000();
    virtual void DoMessage();
    virtual void SetEnabled(bool enabled); // 0x10
};

struct Main_InstallNewDLC_Other;
extern Main_InstallNewDLC_Other* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
BSGameDataSystemUtility* BSGameDataSystemUtility_QInstance();
void TESDataHandler_AddDownloadedContentToFileList(Main_InstallNewDLC_Other* other);

// Reasoned: enables the manager, then refreshes the other singleton.
void Main_InstallNewDLC()
{
    BSGameDataSystemUtility_QInstance()->SetEnabled(true);
    TESDataHandler_AddDownloadedContentToFileList(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
}
}   // namespace ns_Main_InstallNewDLC

// @f4 0x140d3eee0  game/misc/Main.cpp:7540
// src: reasoned name

void Main_RegisterResourceArchives();
void* BSTextureStreamer_RefreshFromSources();

void* Main_InitArchive()
{
    Main_RegisterResourceArchives();
    return BSTextureStreamer_RefreshFromSources();
}

// @f4 0x140d3ef60  game/misc/Main.cpp:7546
namespace ns_Main_InitStartUpArchive {
struct Type;

struct Type
{
	unsigned char u0;
};

extern unsigned __int64 sResourceArchiveRetainFileNameList_uValue_str;
extern unsigned __int64 sResourceArchiveMemoryCacheList_uValue_str;
extern unsigned __int64 sResourceStartUpArchiveList_uValue_str;
extern unsigned char bInvalidateOlderFiles_uValue_str;
extern Type* sResourcePrefixList_uValue_str;
extern char str_data[];
void BSResource_RegisterArchiveRetainFileNameList(unsigned __int64);
void BSResource_RegisterArchiveMemoryCacheList(unsigned __int64);
void BSResource_RegisterArchiveList(unsigned __int64, unsigned int, unsigned int);
void BSResource_RegisterPrefixList(Type*, void*, unsigned int);
void BSTextureStreamer_RefreshFromSources();
void BSResource_RegisterPrefix(void*, void*, unsigned int);

void Main_InitStartUpArchive()
{
	BSResource_RegisterArchiveRetainFileNameList(sResourceArchiveRetainFileNameList_uValue_str);
	BSResource_RegisterArchiveMemoryCacheList(sResourceArchiveMemoryCacheList_uValue_str);
	BSResource_RegisterArchiveList(sResourceStartUpArchiveList_uValue_str, 0, 0);
	if (bInvalidateOlderFiles_uValue_str)
	{
	Type* v0 = sResourcePrefixList_uValue_str;
	if (v0)
	{
	if (v0->u0)
	{
	BSResource_RegisterPrefixList(v0, str_data, 0);
	BSTextureStreamer_RefreshFromSources();
	return;
	}
	}
	BSResource_RegisterPrefix(str_data, str_data, 0);
	}
	BSTextureStreamer_RefreshFromSources();
}
}   // namespace ns_Main_InitStartUpArchive

// @f4 0x140d3eff0  game/misc/Main.cpp:7635
namespace ns_Main_InitGameData {
// The thread's memory context (thread-local).
extern __declspec(thread) int32_t etMemContextS;

struct SaveLoadGame {
    uint8_t Reserved[0x360];
    unsigned int iGlobalFlags;   // +0x360
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned __int64 Run();
    uint8_t unk08[0x48];
};

class VMInitThread : public BSThread {
public:
    virtual ~VMInitThread();
    virtual unsigned __int64 Run();
    void* eventHandle;   // +0x50
};


extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;   // Pathing* pinstanceS
extern unsigned char BSPathManager_QInstance_instance[];    // BSPathManager instance
extern unsigned BSPathManager_QInstance_local_static_guard;           // BSPathManager::QInstance guard
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSGrassManager;   // BGSGrassManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;   // NavMeshObstacleManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;   // DynamicNavmesh* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;   // StaticAvoidNodeManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager;   // MovementAvoidanceManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;   // MovementAvoidBoxManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;   // MovementNavmeshBoundsManager* pinstanceS
extern SaveLoadGame* pSaveLoadGame;      // pSaveLoadGame
extern unsigned char Main_bGameDataLoaded;      // Main::bGameDataLoaded
extern unsigned __int64 appMain;   // appMain
extern VMInitThread* VMInitThread_pInstance;      // VMInitThread::pInstance
extern unsigned __int64 Main_spWorldRoot;   // Main::spWorldRoot.m_pObject
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSPathEventManager;   // BSPathEventManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;   // CharacterCollisionHandler* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions;   // MovementControllerSetDescriptions* pinstanceS
extern unsigned char BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer[];    // DynamicNavmesh cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer[];    // BSPathEventManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer[];    // MovementAvoidBoxManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_MovementNavmeshBoundsManager[];    // MovementNavmeshBoundsManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer[];    // BGSGrassManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer[];    // NavMeshObstacleManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer[];    // Pathing cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer[];    // CharacterCollisionHandler cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer[];    // MovementAvoidanceManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_MovementControllerSetDescriptions[];    // MovementControllerSetDescriptions cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer[];    // StaticAvoidNodeManager cBuffer

extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

__int64 BGSGrassManager_ctor(__int64);   // BGSGrassManager::BGSGrassManager
__int64 NavMeshObstacleManager_ctor(__int64);   // NavMeshObstacleManager::NavMeshObstacleManager
__int64 Pathing_ctor(__int64);   // Pathing::Pathing
void AnimationSystemUtils_InitSDM();             // AnimationSystemUtils::InitSDM
void BGSAudio_SetESMDataReady(char);         // BGSAudio::SetESMDataReady
void Main_InitTES(__int64, __int64);  // Main::InitTES
void Main_PostInitTES_2();             // anonymous namespace::Main_PostInitTES
void Main_RegisterResourceArchives();             // anonymous namespace::Main_RegisterResourceArchives
__int64 MovementControllerSetDescriptions_ctor(__int64);   // MovementControllerSetDescriptions::MovementControllerSetDescriptions
void Actor_MessageMapInitSDM();             // Actor::MessageMapInitSDM
__int64 CharacterCollisionHandler_ctor(__int64);   // CharacterCollisionHandler::CharacterCollisionHandler
__int64 MovementAvoidanceManager_ctor(__int64);   // MovementAvoidanceManager::MovementAvoidanceManager
__int64 StaticAvoidNodeManager_ctor(__int64);   // StaticAvoidNodeManager::StaticAvoidNodeManager
void BGSAnimationSystemUtils_InitSDM();             // BGSAnimationSystemUtils::InitSDM
void GameVM_PostThreadInit();             // GameVM::PostThreadInit
BSAwardsSystemUtility* BSAwardsSystemUtility_QInstance();  // BSAwardsSystemUtility::QInstance
void BSTextureStreamer_RefreshFromSources();             // BSTextureStreamer::RefreshFromSources
void BSPathManager_ctor(__int64);      // BSPathManager::BSPathManager
void BSPathManager_Initialize(__int64);      // BSPathManager::Initialize
__int64 DynamicNavmesh_ctor(__int64);   // DynamicNavmesh::DynamicNavmesh
__int64 MovementAvoidBoxManager_ctor(__int64);   // MovementAvoidBoxManager::MovementAvoidBoxManager
__int64 MovementNavmeshBoundsManager_ctor(__int64);   // MovementNavmeshBoundsManager::MovementNavmeshBoundsManager
__int64 BSPathEventManager_ctor(__int64);   // BSPathEventManager::BSPathEventManager
void atexit_atonexit(__int64);      // atexit
void atexit_BSPathManager_QInstance_instance();             // BSPathManager::QInstance dynamic atexit destructor

// src: PC_PDB_2019 0x140d3eff0
namespace {
void Main_InitGameData()
{
    int32_t saved = etMemContextS;
    etMemContextS = 9;
    Main_RegisterResourceArchives();
    BSTextureStreamer_RefreshFromSources();

    etMemContextS = 0x20;
    if (!BSTSingletonSDMBase_pinstanceS_BGSGrassManager)
        BSTSingletonSDMBase_pinstanceS_BGSGrassManager = BGSGrassManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer);
    etMemContextS = saved;

    BSAwardsSystemUtility* awards = BSAwardsSystemUtility_QInstance();
    awards->DoDestroy();
    awards->DoInitialize();
    BSAwardsSystemUtility_QInstance()->DoRegister();
    AnimationSystemUtils_InitSDM();
    BGSAnimationSystemUtils_InitSDM();

    saved = etMemContextS;
    etMemContextS = 0x47;
    if (!BSTSingletonSDMBase_pinstanceS_Pathing)
        BSTSingletonSDMBase_pinstanceS_Pathing = Pathing_ctor((__int64)BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager)
        BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager = MovementAvoidBoxManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler)
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = CharacterCollisionHandler_ctor((__int64)BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_BSPathEventManager)
        BSTSingletonSDMBase_pinstanceS_BSPathEventManager = BSPathEventManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager)
        BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager = MovementNavmeshBoundsManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_MovementNavmeshBoundsManager);
    etMemContextS = 0x4c;
    if (!BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions)
        BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions = MovementControllerSetDescriptions_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_MovementControllerSetDescriptions);
    if (!BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager)
        BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = StaticAvoidNodeManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager)
        BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager = MovementAvoidanceManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer);
    Actor_MessageMapInitSDM();

    unsigned int guard = BSPathManager_QInstance_local_static_guard;
    etMemContextS = 0x4a;
    if ((guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard = guard | 1;
        BSPathManager_ctor((__int64)BSPathManager_QInstance_instance);
        atexit_atonexit((__int64)atexit_BSPathManager_QInstance_instance);
    }
    BSPathManager_Initialize((__int64)BSPathManager_QInstance_instance);

    etMemContextS = 0x47;
    if (!BSTSingletonSDMBase_pinstanceS_DynamicNavmesh)
        BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = DynamicNavmesh_ctor((__int64)BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer);
    etMemContextS = 0x4b;
    if (!BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager)
        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager = NavMeshObstacleManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer);

    VMInitThread* initThread = VMInitThread_pInstance;
    etMemContextS = saved;
    if (initThread)
    {
        WaitForSingleObjectEx(initThread->eventHandle, 0xFFFFFFFF, false);
        delete VMInitThread_pInstance;
        VMInitThread_pInstance = nullptr;
    }

    GameVM_PostThreadInit();
    Main_InitTES(appMain, Main_spWorldRoot);
    Main_PostInitTES_2();
    pSaveLoadGame->iGlobalFlags &= ~1u;
    BGSAudio_SetESMDataReady(1);
    Main_bGameDataLoaded = 1;
}
}
}   // namespace ns_Main_InitGameData

// @f4 0x140d400c0  game/misc/Main.cpp:2347
namespace ns_SystemUtilitySaveDataEventCallback {
char* InterfaceStrings_QConsoleNativeUIMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern uint8_t Main_bSaveDataMenuPauseActive;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SystemUtilitySaveDataEventCallback(int32_t aeSaveDataEvent)
{
    if (aeSaveDataEvent >= BSSaveDataSystemUtility::SAVE_DATA_EVENT_UNSPECIFIED_FAILURE) {
        if (aeSaveDataEvent > BSSaveDataSystemUtility::SAVE_DATA_EVENT_INSUFFICIENT_SPACE_FAILURE) {
            if (aeSaveDataEvent == BSSaveDataSystemUtility::SAVE_DATA_EVENT_POST_OP) {
                uint8_t value4 = Main_bSaveDataMenuPauseActive;
                if (value4 != 0) {
                    char* value5 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                    if (value5 != 0) {
                        char* result6 = InterfaceStrings_QConsoleNativeUIMenu();
                        UIMessageQueue_AddMessage(value5, result6, UIMT_HIDE);
                        Main_bSaveDataMenuPauseActive = 0;
                        return;
                    }
                    return;
                }
            }
        } else {
            uint8_t value1 = Main_bSaveDataMenuPauseActive;
            if (value1 == 0) {
                char* value2 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                if (value2 != 0) {
                    Main_bSaveDataMenuPauseActive = 1;
                    char* result3 = InterfaceStrings_QConsoleNativeUIMenu();
                    UIMessageQueue_AddMessage(value2, result3, UIMT_SHOW);
                }
                return;
            }
        }
    }
}
}   // namespace ns_SystemUtilitySaveDataEventCallback

// @f4 0x140d40170  game/misc/Main.cpp:2378
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int SystemUtilityDialogIdleCallback()
{
    return 0;
}

// @f4 0x140d40780  game/misc/Main.cpp:2675
namespace ns_ShaderError {
extern "C" void* TESObjectREFR_FindReferenceFor3D(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dest, size_t size, const char* src);

struct Obj_140d40780 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCounted_140d40780 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void ShaderError(char* apErrorString, void* apObject)
{
    if (apObject == nullptr) {
        return;
    }
    Obj_140d40780* obj = static_cast<Obj_140d40780*>(TESObjectREFR_FindReferenceFor3D(apObject));
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
        const char* s1 = reinterpret_cast<TESObjectREFR*>(obj)->GetFormEditorID();
        if (s1 != nullptr) {
            const char* s2 = reinterpret_cast<TESObjectREFR*>(obj)->GetFormEditorID();
            char perror[0x100];
            BSsprintf_char_uint64(perror, 0xff, "%s :: %s", s2, apErrorString);
            strcat_s(perror, 0xff, apErrorString);
        }
        RefCounted_140d40780* rc = reinterpret_cast<RefCounted_140d40780*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
        }
    }
}
}   // namespace ns_ShaderError

// @f4 0x140d40840  game/misc/Main.cpp:2701
namespace ns_ShaderTimer {
// `anonymous namespace'::ShaderTimer(int iDelta, bool abMenuMode)
// src: PC_PDB_2019 0x140d40840 (Game/Misc/Main.cpp)
// The time value a shader timer source reads: frame count, two engine timers (zero in menu mode),
// the millisecond clock in seconds, or the game hour in seconds.

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    float GetHour() const { return Calendar_GetHour(); }
    float Calendar_GetHour() const;   // GetHour (not bound yet)
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;            // Calendar::pinstanceS
extern unsigned int uiframeCount;         // uiframeCount
extern float appTimer_fDelta;
extern float appTimer_fRealTimeDelta;
extern unsigned __int64 appTimer_uiLastTime;

namespace
{
    float ShaderTimer(int iDelta, bool abMenuMode)
    {
        if (iDelta == 4)
            return (float)uiframeCount++;
        if (iDelta == 3)
            return appTimer_fRealTimeDelta;
        if (iDelta == 2)
        {
            if (abMenuMode)
                return 0.0f;
            return (float)appTimer_uiLastTime * 0.001f;
        }
        if (iDelta == 1)
        {
            if (abMenuMode)
                return 0.0f;
            return appTimer_fDelta;
        }
        if (iDelta == 0)
        {
            float fSeconds;
            if (BSTSingletonSDMBase_pinstanceS_Calendar)
                fSeconds = BSTSingletonSDMBase_pinstanceS_Calendar->GetHour() * 60.0f * 60.0f;
            else
                fSeconds = 0.0f;
            return fSeconds;
        }
        return 0.0f;
    }
}
}   // namespace ns_ShaderTimer

// @f4 0x140d40910  game/misc/Main.cpp:2739
namespace ns_ShaderGarbageCollectorAdd {
uint64_t NiObjectGarbage_Add(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t ShaderGarbageCollectorAdd(uint64_t apObject)
{
    uint64_t outputValue1;
    outputValue1 = apObject;
    if (!(apObject == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(apObject)->value);
    }
    const uint64_t callResult231 = NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (value281 == 0) {
        return callResult231;
    } else {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (atomicValue381 != 0) {
            return callResult231;
        } else {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            const uint64_t callResult471 = reinterpret_cast<NiRefObject*>(value281)->DeleteThis();
            return callResult471;
        }
    }
}
}   // namespace ns_ShaderGarbageCollectorAdd

// @f4 0x140d40950  game/misc/Main.cpp:2843
namespace ns_InitCopyProtection {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLogicalDriveStringsA(unsigned long, char*);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char*);
extern "C" __declspec(dllimport) int _access(const char*, int);
int FormatTextBuffer(char*, uint64_t, const char*, ...);
extern char cFalloutCDDrive;
bool InitCopyProtection()
{
    char message[0x110];
    char message2[0x104];
    GetLogicalDriveStringsA(0x200, message);
    bool found = false;
    cFalloutCDDrive = 0;
    for (size_t offset = 0; message[offset]; offset += strlen(message + offset) + 1) {
        if (cFalloutCDDrive) break;
        const char* drive = message + offset;
        if (GetDriveTypeA(drive) == 5) {
            FormatTextBuffer(message2, sizeof(message2), "%sFalloutLauncher.exe", drive);
            if (_access(message2, 0) == 0) cFalloutCDDrive = *drive;
            found = true;
        }
    }
    return found;
}
}   // namespace ns_InitCopyProtection

// @f4 0x140d40c00  game/misc/Main.cpp:3064
// Same code as 0x142302720 (matched). Original name unknown.
int NoWin32FaultHandler(void* self) { return 1; }

// @f4 0x140d40c10  game/misc/Main.cpp:3069
namespace ns_ResetScaleformRenderTargets {
struct ScaleformManagerInstance
{
    uint64_t unk00, unk08, unk10;
    BSScaleformRenderer* renderer;  // 0x18
};
extern ScaleformManagerInstance* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;     // the Scaleform manager

// Renderer callback installed by Main_InitRenderer: clears the render targets of the interface.
void ResetScaleformRenderTargets()
{
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformManager)
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->renderer->ClearRenderTargets();
}
}   // namespace ns_ResetScaleformRenderTargets

// @f4 0x140d40c30  game/misc/Main.cpp:3673
namespace ns_Main_lambda_5101354c_operator_call {
typedef uint64_t (*Callback1)(void *);
extern uint32_t Main_iSceneIsComplex;

uint64_t Main_lambda_5101354c_operator_call(uint64_t self,int64_t *spref,uint8_t *abRemove)
{
  int64_t value1;

  if (((int64_t *)*spref == (int64_t *)0x0) ||
      (((value1 = ((Callback1)(*(uint64_t *)(*(int64_t *)*spref + 0x460)))((void *)*spref), value1 == 0 &&
        (*(char *)(*spref + 0x10a) != '\x01')) || (*(int64_t *)(*spref + 0xb8) == 0)))) {
    *abRemove = 1;
    return BSContainer::Continue;
  }
  if (*(char *)(*(int64_t *)(*spref + 0xb8) + 0x44) == '\b') {
    Main_iSceneIsComplex = Main_iSceneIsComplex + 1;
    return BSContainer::Continue;
  }
  return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_5101354c_operator_call

// @f4 0x140d40cb0  game/misc/Main.cpp:3686
namespace ns_Main_lambda_5101354c_helper_func_cdecl {
struct TESObjectCELL {
    char unknown0[0x44];
    uint8_t cCellState;
};

class TESObjectREFR {
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot032();
    virtual void Slot033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot070();
    virtual void Slot071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot08B();
    virtual void* GetOwner();

    char unknownB0[0xb0];
    TESObjectCELL* pParentCell;
    char unknownC0[0x4a];
    uint8_t eModelState;
};

struct Main_lambda_5101354c_helper_func_cdecl_Holder {
    TESObjectREFR* actor;

    int Main_lambda_5101354c_helper_func_cdecl(uint8_t* fallback);
};

extern uint32_t Main_iSceneIsComplex;

// Counts the actor when it has an owner or is in mode 1 and carries a kind-8 marker; otherwise raises the fallback flag.
int Main_lambda_5101354c_helper_func_cdecl_Holder::Main_lambda_5101354c_helper_func_cdecl(uint8_t* abRemove)
{
    if (actor && (actor->GetOwner() || actor->eModelState == 1)) {
        TESObjectCELL* current = actor->pParentCell;
        if (current) {
            if (current->cCellState == 8) {
                Main_iSceneIsComplex++;
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
    }
    *abRemove = 1;
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_5101354c_helper_func_cdecl

// @f4 0x140d40d40  game/misc/Main.cpp:3692
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern void* pSaveLoadManager;
void BGSDynamicPersistenceManager_DemoteQueuedActors(void*);
void BGSSaveLoadManager_UpdateQueuedTasks(void*);

void UpdateSaveLoadQueue()
{
    BGSDynamicPersistenceManager_DemoteQueuedActors(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
    BGSSaveLoadManager_UpdateQueuedTasks(pSaveLoadManager);
}

// @f4 0x140d40d70  game/misc/Main.cpp:3740
namespace ns_PositionPlayerJob_JobFn {
struct Object;

struct Object
{
	unsigned char u0;
};

extern unsigned __int64 pPlayer_2;
unsigned char PlayerCharacter_HandlePositionPlayerRequest(unsigned __int64);

void PositionPlayerJob_JobFn(Object* apData)
{
	unsigned char handlePositionPlayerRequest = PlayerCharacter_HandlePositionPlayerRequest(pPlayer_2);
	unsigned __int64 v0 = handlePositionPlayerRequest;
	apData->u0 = (unsigned char)v0;
}
}   // namespace ns_PositionPlayerJob_JobFn

// @f4 0x140d40db0  game/misc/Main.cpp:3762
namespace ns_PositionPlayerJob_Run {
// src: Windows SDK (winuser.h), declared by hand: the build has no SDK headers
struct HWND__;
typedef HWND__* HWND;

struct tagPOINT
{
    long x;
    long y;
};

struct tagMSG
{
    HWND hwnd;
    unsigned int message;
    unsigned __int64 wParam;
    __int64 lParam;
    unsigned long time;
    tagPOINT pt;
    unsigned long lPrivate;
};
typedef tagMSG MSG;

enum { PM_REMOVE = 0x0001 };

extern "C" __declspec(dllimport) int __stdcall PeekMessageA(MSG* lpMsg, HWND hWnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax, unsigned int wRemoveMsg);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const MSG* lpMsg);
extern "C" __declspec(dllimport) __int64 __stdcall DispatchMessageA(const MSG* lpMsg);

// src: PC_PDB_2019 (BSJobs::JobList, only the functions used here)
namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void (*apJob)(void*), void* apData, const char* apName);
        void Submit(JobList* apWaitFor, bool abHighPriority);
        bool TryWait();
    };
}

// src: PC_PDB_2019 (BSJobs::JobList::Reset; not bound in the shared symbol map yet)
void BSJobs_JobList_Reset(BSJobs::JobList* apList);

// the job list that positions the player
extern BSJobs::JobList PositionPlayerJob_JList;

// src: PC_PDB_2019 0x140d40db0 (Game/Misc/Main.cpp)
// Runs the player-positioning job and pumps the window messages until it is done; returns the job's result.
namespace PositionPlayerJob
{
    void JobFn(void* apData);
    bool Run();

    bool Run()
    {
        bool bres = false;
        PositionPlayerJob_JList.AddJob(JobFn, &bres, 0);
        PositionPlayerJob_JList.Submit(0, false);
        while (!PositionPlayerJob_JList.TryWait())
        {
            MSG kMsg;
            memset(&kMsg, 0, sizeof(kMsg));
            while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&kMsg);
                DispatchMessageA(&kMsg);
            }
        }
        BSJobs_JobList_Reset(&PositionPlayerJob_JList);
        return bres;
    }
}
}   // namespace ns_PositionPlayerJob_Run

// @f4 0x140d414c0  game/misc/Main.cpp:5112
namespace ns_Main_lambda_d5ea5ca5_operator_call {
uint32_t TESObjectCELL_GetQueuedRefCount(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Main_lambda_d5ea5ca5_operator_call(char* self, char* arCell)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint32_t result2 = TESObjectCELL_GetQueuedRefCount(arCell);
    *reinterpret_cast<uint32_t*>(value1) += result2;
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_d5ea5ca5_operator_call

// @f4 0x140d41cb0  game/misc/Main.cpp:7020
namespace ns_LoadINIsFromPluginFile {
// addr: 0x140d41cb0
// src: reasoned from PC_PDB_2019 0x140d41cb0

void BSTArrayBase_ctor(void* self);
void BSTArrayBase_dtor(void* self);
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayHeapAllocator_dtor(void* self);
void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
void BSFixedString_dtor(void* self);
void PluginsFile_CollectFiles(void* files, bool all);
int Main_lambda_18b5f3b7_operator_call(void* loader, void* name);

struct FileArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

void LoadINIsFromPluginFile()
{
    FileArray filenameA;
    char loader[8];
    BSTArrayHeapAllocator_ctor(&filenameA.alloc);
    BSTArrayBase_ctor(&filenameA.base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&filenameA.alloc);
    BSTArrayBase_InitialReserve(&filenameA.base, &functor, 32, 8);
    PluginsFile_CollectFiles(&filenameA, true);
    char* data = static_cast<char*>(filenameA.alloc.data);
    uint32_t n = filenameA.base.size;
    char* it = n == 0 ? 0 : data;
    char* end = n == 0 ? 0 : data + (size_t)n * 8;
    for (; it != end; it += 8) {
        if (Main_lambda_18b5f3b7_operator_call(loader, it) != 1)
            break;
    }
    data = static_cast<char*>(filenameA.alloc.data);
    if (data) {
        n = filenameA.base.size;
        if (n) {
            for (size_t left = n; left != 0; --left) {
                BSFixedString_dtor(data);
                data += 8;
            }
        }
        filenameA.alloc.Deallocate();
        filenameA.base.size = 0;
    }
    BSTArrayBase_dtor(&filenameA.base);
    BSTArrayHeapAllocator_dtor(&filenameA.alloc);
}
}   // namespace ns_LoadINIsFromPluginFile

// @f4 0x140d42030  game/misc/Main.cpp:7058
namespace ns_Main_lambda_cacd573c_operator_call {
void TESDataHandler_RegisterBaseArchivesForFile(void*);
void* BSFixedString_QString(void*);

uint32_t Main_lambda_cacd573c_operator_call(void*, void* arFilename)
{
    TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString(arFilename));
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_cacd573c_operator_call

// @f4 0x140d42060  game/misc/Main.cpp:7063
void TESDataHandler_RegisterBaseArchivesForFile(void*);
void* BSFixedString_QString();

uint32_t Main_lambda_cacd573c_helper_func_cdecl()
{
    TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString());
    return 1;
}

// @f4 0x140d420a0  game/misc/Main.cpp:7085
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual __int64 s2();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8();
};

extern unsigned char BSFlattenedBoneTree_ms_RTTI[];
__int64 BSFlattenedBoneTree_AdjustBonesWorldTranslate(__int64, __int64);

static __forceinline void Help_1(__int64& a0, float& v1009, float& v1010, float& v1011, __int64& v1012)
{
    *(float*)((char*)((__int64)(a0)) + 160) = (float)(v1009);
    *(float*)((char*)((__int64)(a0)) + 164) = (float)(v1010);
    *(float*)((char*)((__int64)(a0)) + 168) = (float)(v1011);
    v1012 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
}

void AdjustWorldTrans(__int64 apObject, __int64 arDelta)
{
    float v1004;
    float v1005;
    float v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    float v1010;
    float v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1028;
    __int64 v1033;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1074;
    __int64 v1079;
    __int64 v1084;
    if ((__int64)(apObject) != (__int64)0) {
        v1004 = (float)(*(float*)((char*)((__int64)(apObject)) + 160));
        v1005 = (float)(*(float*)((char*)((__int64)(arDelta)) + 4));
        v1006 = (float)(*(float*)((char*)((__int64)(arDelta)) + 8));
        std::atomic_signal_fence(std::memory_order_seq_cst);
        v1007 = (__int64)((__int64)(arDelta));
        v1008 = (__int64)((__int64)(apObject));
        v1009 = (float)(v1004 + (float)*(float*)((char*)((__int64)(arDelta))));
        v1010 = (float)(v1005 + (float)*(float*)((char*)((__int64)(apObject)) + 164));
        v1011 = (float)(v1006 + (float)*(float*)((char*)((__int64)(apObject)) + 168));
        Help_1(apObject, v1009, v1010, v1011, v1012);
        v1017 = (__int64)((__int64 (*)(float, float, float))(*(__int64*)((char*)(v1012) + 32)))((float)(v1011), (float)(v1010), (float)(v1009));
        v1026 = (__int64)(v1017);
        if (v1017 != (__int64)0) {
            *(__int64*)((char*)(v1008) + 264) |= (__int64)2048;
            *(int*)((char*)(v1008) + 188) = (int)((int)1065353216);
            (*(__int64*)((char*)(v1017)));
            v1028 = (__int64)(v1017);
            v1033 = (__int64)((vc0*)(v1028))->s2();
            v1042 = (__int64)((__int64)BSFlattenedBoneTree_ms_RTTI);
            if (v1033 == v1042) {
                v1043 = (__int64)(v1007);
                v1044 = (__int64)(v1026);
                v1033 = (__int64)BSFlattenedBoneTree_AdjustBonesWorldTranslate((__int64)(v1044), (__int64)(v1043));
            }
            v1057 = (unsigned int)((unsigned int)0);
            if ((unsigned short)(v1057) < (unsigned short)*(unsigned short*)((char*)(v1026) + 306)) {
                do {
                    v1058 = (__int64)(*(__int64*)((char*)(v1026) + 296));
                    v1059 = (__int64)(v1007);
                    v1060 = (__int64)(*(__int64*)((char*)(v1058) + (v1057)*8));
                    AdjustWorldTrans((__int64)(v1060), (__int64)(v1059));
                    v1074 = (unsigned int)(*(unsigned short*)((char*)(v1026) + 306));
                    v1057 = (unsigned int)((unsigned int)(v1057) + (unsigned int)1);
                } while ((unsigned int)(v1057) < v1074);
            }
        } else {
            (*(__int64*)((char*)(v1008)));
            v1079 = (__int64)(v1008);
            v1084 = (__int64)((vc1*)(v1079))->s8();
            if (v1084 != (__int64)0) {
                *(__int64*)((char*)(v1008) + 264) |= (__int64)2048;
                *(int*)((char*)(v1008) + 188) = (int)((int)1065353216);
            }
        }
    }
    return;
}

// @f4 0x140d421c0  game/misc/Main.cpp:7172
namespace ns_Main_RegisterPlayerForEvents {
// Registers the player object's event sinks.
// src: PDB 1.10.155

extern "C" void BSTEventSource_PositionPlayerEvent_RegisterSink(void* eventSource, void* sink);
extern "C" void BSTEventSource_PickRefUpdateEvent_RegisterSink(void* eventSource, void* sink);

// src: PDB 1.10.155
struct EventSinkHolder8
{
    char pad0[8];
    void* eventSink;
};

struct EventSinkHolder20
{
    char pad0[0x20];
    void* eventSink;
};

// src: PDB 1.10.155
struct PlayerCharacter
{
    char pad0[0x578];
    void* positionPlayerEventSource;
    char pad580[0x50];
    void* pickRefUpdateEventSource;
};

extern "C" PlayerCharacter* pPlayer_2;   // pPlayer.m_pObject
extern "C" void* appMain;              // appMain
extern "C" void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;              // MenuTopicManager::pinstanceS
extern "C" void* tes_2;              // tes
extern "C" void* BSTSingletonSDMBase_pinstanceS_GameVM;              // GameVM::pinstanceS
extern "C" void* BSTSingletonSDMBase_pinstanceS_ProcessLists;              // ProcessLists::pinstanceS
extern "C" void* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;              // MultiActivateManager::pinstanceS
extern "C" unsigned char MainSinks_movementAvoidBoxManagerEventAdapter[];    // movementAvoidBoxManagerEventAdapter
extern "C" unsigned char MainSinks_pathManagerPositionPlayerEventAdapter[];    // pathManagerPositionPlayerEventAdapter
extern "C" unsigned char MainSinks_characterCollisionPlayerEventAdapter[];    // characterCollisionPlayerEventAdapter
extern "C" unsigned char MainSinks_sleepWaitMovementAdapter_at_20[];    // sleepWaitMovementAdapter sink

void Main_RegisterPlayerForEvents()
{
    void* sink;

    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_movementAvoidBoxManagerEventAdapter);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, appMain);

    void* menuTopicManager = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
    if (menuTopicManager != nullptr)
        sink = &((EventSinkHolder8*)menuTopicManager)->eventSink;
    else
        sink = nullptr;
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, sink);

    void* tes = tes_2;
    sink = tes != nullptr ? &((EventSinkHolder8*)tes)->eventSink : nullptr;
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, sink);

    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_pathManagerPositionPlayerEventAdapter);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_characterCollisionPlayerEventAdapter);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_sleepWaitMovementAdapter_at_20);

    void* gameVm = BSTSingletonSDMBase_pinstanceS_GameVM;
    if (gameVm != nullptr)
        sink = &((EventSinkHolder20*)gameVm)->eventSink;
    else
        sink = nullptr;
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, sink);

    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, BSTSingletonSDMBase_pinstanceS_ProcessLists);

    sink = nullptr;
    void* multiActivateManager = BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
    if (multiActivateManager != nullptr)
        sink = &((EventSinkHolder8*)multiActivateManager)->eventSink;
    BSTEventSource_PickRefUpdateEvent_RegisterSink(&pPlayer_2->pickRefUpdateEventSource, sink);
}
}   // namespace ns_Main_RegisterPlayerForEvents

// @f4 0x140d42310  game/misc/Main.cpp:7564
#pragma push_macro("CALLBACK")
namespace ns_Main_InitRenderer {
struct HWND__;
struct HINSTANCE__;
struct HICON__;
typedef HWND__* HWND;
typedef HINSTANCE__* HINSTANCE;
typedef HICON__* HICON;
typedef int64_t (__stdcall* WNDPROC)(HWND, unsigned int, uint64_t, int64_t);
typedef int64_t LRESULT;
typedef unsigned int UINT;
typedef uint64_t WPARAM;
typedef int64_t LPARAM;
#define CALLBACK __stdcall

namespace BSGraphics
{
    struct RendererInitOSData
    {
        HWND hWnd;
        HINSTANCE hInstance;
        WNDPROC pWndProc;
        HICON hIcon;
        const char* pClassName;
        unsigned int uiAdapter;
        int bCreateSwapChainRenderTarget;
    };

    struct RendererInitReturn
    {
        HWND hwnd;
    };

    struct ApplicationWindowProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        int iX;
        int iY;
        unsigned int uiRefreshRate;
        bool bFullScreen;
        bool bBorderless;
        bool bVSync;
        unsigned int uiPresentInterval;
    };

    class Renderer
    {
    public:
        bool bSkipNextPresent;
        void (*pClearRenderTargets)();
        void Init(const RendererInitOSData& arOSData, const ApplicationWindowProperties& arWindowProperties, RendererInitReturn& arReturn);
        void Begin(unsigned int auiFlags);
        void End();
    };
}

namespace BSShaderRenderTargets
{
    void Create();
}

LRESULT CALLBACK WinProc(HWND ahWnd, UINT auiMsg, WPARAM awParam, LPARAM alParam);
void ResetScaleformRenderTargets();
void BSGraphics_Renderer_Lock(BSGraphics::Renderer* apRenderer);
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* apRenderer);

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void (*BSGraphics_gRenderTargetManager_Create)();
extern HINSTANCE hInst;
extern const char* pAppClassName;
extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenWidth;
extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenHeight;
extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosX;
extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosY;
extern SettingT<INIPrefSettingCollection> BSGraphics_bFullScreen;
extern SettingT<INIPrefSettingCollection> BSGraphics_bBorderless;
extern SettingT<INIPrefSettingCollection> BSGraphics_iPresentInterval;

namespace
{
    // src: PC_PDB_2019 0x140d42310
    void Main_InitRenderer(BSGraphics::RendererInitReturn& arRet)
    {
        BSGraphics_gRenderTargetManager_Create = BSShaderRenderTargets::Create;

        BSGraphics::RendererInitOSData osdata;
        osdata.hInstance = hInst;
        osdata.hIcon = NULL;
        osdata.pWndProc = WinProc;
        osdata.uiAdapter = 0;
        osdata.pClassName = pAppClassName;
        osdata.hWnd = NULL;
        osdata.bCreateSwapChainRenderTarget = 1;

        BSGraphics::ApplicationWindowProperties windowdata;
        windowdata.bFullScreen = BSGraphics_bFullScreen.uValue.b;
        windowdata.bBorderless = BSGraphics_bBorderless.uValue.b;
        windowdata.bVSync = BSGraphics_iPresentInterval.uValue.u != 0;
        windowdata.uiWidth = BSGraphics_iINIScreenWidth.uValue.u;
        windowdata.uiHeight = BSGraphics_iINIScreenHeight.uValue.u;
        windowdata.iX = BSGraphics_iINIScreenPosX.uValue.i;
        windowdata.iY = BSGraphics_iINIScreenPosY.uValue.i;
        windowdata.uiPresentInterval = BSGraphics_iPresentInterval.uValue.u;
        if (!windowdata.uiPresentInterval)
            windowdata.uiRefreshRate = 60;
        else
            windowdata.uiRefreshRate = 60 / windowdata.uiPresentInterval;

        memset(&arRet, 0, sizeof(arRet));
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        BSGraphics_gRenderer.Init(osdata, windowdata, arRet);
        BSGraphics_gRenderer.pClearRenderTargets = ResetScaleformRenderTargets;
        BSGraphics_gRenderer.Begin(0);
        BSGraphics_gRenderer.End();
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    }
}
}   // namespace ns_Main_InitRenderer
#pragma pop_macro("CALLBACK")

// @f4 0x140d42440  game/misc/Main.cpp:8378
namespace ns_CheckForNewlyInstalledDLC {
extern "C" void* BSGameDataSystemUtility_QInstance();
extern "C" void* InterfaceStrings_QLevelUpMenu();
extern "C" bool UI_GetMenuOpen_BSFixedString(void* a, void* b);
extern "C" void MessageMenuManager_CreateOKMessage(void* self, const char* a, const char* b, void* callback, int warningType, bool flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern "C" char MainMenu_AddonsMenuOpen;
extern "C" const char str_empty[];
extern "C" const char str_ChangedDLC_WarnReset[];

extern "C" void CheckForNewlyInstalledDLC()
{
    void* mgr = BSGameDataSystemUtility_QInstance();
    if (*(reinterpret_cast<uint8_t*>(mgr) + 0x671) == 0) {
        return;
    }
    void* rbx = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    void* rax = InterfaceStrings_QLevelUpMenu();
    if (UI_GetMenuOpen_BSFixedString(rbx, rax)) {
        return;
    }
    if (MainMenu_AddonsMenuOpen != 0) {
        return;
    }
    MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, str_ChangedDLC_WarnReset, nullptr, WARN_MENUS, true);
    void* mgr2 = BSGameDataSystemUtility_QInstance();
    *(reinterpret_cast<uint8_t*>(mgr2) + 0x671) = 0;
}
}   // namespace ns_CheckForNewlyInstalledDLC

// @f4 0x140d424d0  game/misc/Main.cpp:9268
namespace ns_ThreadEntryFunc {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_SetContext(void*, int);
void hknpBSWorld_RegisterDeferredCommandThread();

void ThreadEntryFunc()
{
    BSGraphics_Renderer_SetContext(BSGraphics_gRenderer, 0);
    hknpBSWorld_RegisterDeferredCommandThread();
}
}   // namespace ns_ThreadEntryFunc

// @f4 0x140d42520  game/misc/Main.cpp:9839
namespace ns_Main_lambda_ae04aed5_helper_func_cdecl {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueNodeDetach(void*, void*);

void Main_lambda_ae04aed5_helper_func_cdecl(void* apObj)
{
    TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, apObj);
}
}   // namespace ns_Main_lambda_ae04aed5_helper_func_cdecl

// @f4 0x140d42550  game/misc/Main.cpp:9840
namespace ns_Main_lambda_499c699e_operator_call {
struct Manager;
extern Manager* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueNodeAttach(Manager* manager, void* a, void* b, bool flag1, bool flag2);

void Main_lambda_499c699e_operator_call(void* self, void* apChild, void* apParent)
{
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, apChild, apParent, true, false);
}
}   // namespace ns_Main_lambda_499c699e_operator_call

// @f4 0x140d42580  game/misc/Main.cpp:9840
namespace ns_Main_lambda_499c699e_helper_func_cdecl {
extern unsigned char* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueNodeAttach(unsigned char* object, void* source, void* destination, uint8_t flag, uint8_t extra);

void Main_lambda_499c699e_helper_func_cdecl(void* apChild, void* apParent)
{
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, apChild, apParent, 1, 0);
}
}   // namespace ns_Main_lambda_499c699e_helper_func_cdecl

// @f4 0x140d425d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Main_lambda_238b8313_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Main_lambda_238b8313_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Main_lambda_238b8313_operator_call

// @f4 0x140d42650  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Main_lambda_27bec282_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Main_lambda_27bec282_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Main_lambda_27bec282_operator_call

// @f4 0x140d426d0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* apList, void* apObject, unsigned int auiValue);

bool Main_lambda_c2a5c3a4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSTSmartPointer(BSTSingletonSDMBase_pinstanceS_TRI + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140d42750  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Main_lambda_f1fa02b4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Main_lambda_f1fa02b4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Main_lambda_f1fa02b4_operator_call

// @f4 0x140d427d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Main_lambda_15a9bc91_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_ModelDB;
void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* apList, void* apObject, unsigned int auiValue);

bool Main_lambda_15a9bc91_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(BSTSingletonSDMBase_pinstanceS_ModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Main_lambda_15a9bc91_operator_call

// @f4 0x140d42850  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Main_lambda_7349a79b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool Main_lambda_7349a79b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Main_lambda_7349a79b_operator_call

// @f4 0x140d428d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Main_lambda_da074075_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool Main_lambda_da074075_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Main_lambda_da074075_operator_call

// @f4 0x140d42960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_0a80aee6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Main_lambda_0a80aee6_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Main_lambda_0a80aee6_operator_call

// @f4 0x140d429b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_0a80aee6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Main_lambda_0a80aee6_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Main_lambda_0a80aee6_helper_func_cdecl

// @f4 0x140d42a30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_39a1ae92_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Main_lambda_39a1ae92_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Main_lambda_39a1ae92_operator_call

// @f4 0x140d42a50  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Main_lambda_39a1ae92_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140d42b60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_80c0d8a5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Main_lambda_80c0d8a5_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Main_lambda_80c0d8a5_operator_call

// @f4 0x140d42bb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_80c0d8a5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Main_lambda_80c0d8a5_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Main_lambda_80c0d8a5_helper_func_cdecl

// @f4 0x140d42c30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_c3d50192_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Main_lambda_c3d50192_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_Main_lambda_c3d50192_operator_call

// @f4 0x140d42c80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_c3d50192_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Main_lambda_c3d50192_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Main_lambda_c3d50192_helper_func_cdecl

// @f4 0x140d42d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_4f38cc69_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_ModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Main_lambda_4f38cc69_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_Main_lambda_4f38cc69_operator_call

// @f4 0x140d42d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_4f38cc69_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Main_lambda_4f38cc69_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Main_lambda_4f38cc69_helper_func_cdecl

// @f4 0x140d42dd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_175850e7_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool Main_lambda_175850e7_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_Main_lambda_175850e7_operator_call

// @f4 0x140d42df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_175850e7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool Main_lambda_175850e7_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_Main_lambda_175850e7_helper_func_cdecl

// @f4 0x140d42e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Main_lambda_4dd27954_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool Main_lambda_4dd27954_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_Main_lambda_4dd27954_operator_call

// @f4 0x140d42e40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool Main_lambda_4dd27954_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, apArg);
	return true;
}

// @f4 0x140d42e90  game/ai/AIProcess.h:1441
namespace ns_Main_lambda_108ae921_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Main_lambda_108ae921_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_108ae921_operator_call

// @f4 0x140d42ed0  game/ai/AIProcess.h:1453
namespace ns_Main_lambda_af76e864_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Main_lambda_af76e864_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Main_lambda_af76e864_operator_call

// @f4 0x140d42f10  game/ai/AIProcess.h:1441
namespace ns_Main_lambda_466bf4bc_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t Main_lambda_466bf4bc_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Main_lambda_466bf4bc_operator_call

// @f4 0x140d42f40  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_float_BSPointerHandle_Actor {
// src: PC_PDB_2019 0x140d42f40


// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x140d42f40
template <>
template <>
unsigned int BSTArray<BSTTuple<float, BSPointerHandle<Actor> >, BSTArrayHeapAllocator>::Add<float, BSPointerHandle<Actor> >(float aP0, BSPointerHandle<Actor> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<float, BSPointerHandle<Actor> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<float, BSPointerHandle<Actor> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_BSTTuple_float_BSPointerHandle_Actor

// @f4 0x140d42fb0  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_BSPointerHandle_BSUntypedPointerHandle_Actor {
struct Arg2;
struct Result0;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	float f0;
	unsigned int u4;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* BSTObjectArena_Reserve_float_BSPointerHandle();

unsigned int BSTObjectArena_Add_BSPointerHandle_BSUntypedPointerHandle_Actor(Object* apThis, float aP0, Arg2* aP1)
{
	Result0* bSPointerHandle = BSTObjectArena_Reserve_float_BSPointerHandle();
	Result0* v0 = bSPointerHandle;
	if (v0)
	{
	unsigned int v1 = aP1->u0;
	v0->f0 = aP0;
	v0->u4 = v1;
	}
	return apThis->u38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSPointerHandle_BSUntypedPointerHandle_Actor

// @f4 0x140d42ff0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator {

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, public Ops
{
public:
    bool operator==(const BSTPoint2& arOther) const { return this->x == arOther.x && this->y == arOther.y; }
};


class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;      // 0x00
    void* pBuffer;              // 0x08
    uint32_t uiBufferSize;      // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return ((T*)this->pBuffer)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return ((const T*)this->pBuffer)[auiIndex]; }
    unsigned int Find(const T& arItem, unsigned int auiStart = 0) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = auiStart; i < size && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

typedef BSTPoint2<int, BSTPointDefaultOps<int> > BSTPoint2Int;

// src: PC_PDB_2019 0x140d42ff0
template <>
unsigned int AddUnique<BSTPoint2Int, BSScrapArrayAllocator>(BSTArray<BSTPoint2Int, BSScrapArrayAllocator>& arArray, const BSTPoint2Int& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == (unsigned int)-1)
        uiIndex = arArray.Add(arValue);
    return uiIndex;
}
}   // namespace ns_AddUnique_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator

// @f4 0x140d43170  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSPointerHandle_Actor {
unsigned int ArrayPartitionRecursive_BSPointerHandle_Actor(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BSPointerHandle_Actor(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_BSPointerHandle_Actor(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_BSPointerHandle_Actor(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSPointerHandle_Actor

// @f4 0x140d43440  bscore/bstsingleton.h:220
namespace ns_BSTSingletonSDMOpStaticBuffer_Create_PlayerRegionState {
extern "C" void* PlayerRegionState_ctor(void* a, void* b);
extern "C" char BSTSingletonSDMOpStaticBuffer_PlayerRegionState_QBuffer_cBuffer;

struct Cls {
    void* unk00;
};

extern "C" void* BSTSingletonSDMOpStaticBuffer_Create_PlayerRegionState(Cls* aArg1)
{
    void* rax = aArg1->unk00;
    void* rdx;
    if (rax != nullptr) {
        rdx = reinterpret_cast<uint8_t*>(rax) + 0x4c8;
    } else {
        rdx = nullptr;
    }
    void* rbx = PlayerRegionState_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerRegionState_QBuffer_cBuffer, rdx);
    void* rcx = aArg1->unk00;
    if (rcx != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return rbx;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Create_PlayerRegionState

// @f4 0x140d434d0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSFootstepEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSFootstepEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSFootstepEvent_ArrayEqualFunctor

// @f4 0x140d43520  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSFootstepEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BGSFootstepEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSFootstepEvent

// @f4 0x140d43570  bscore/bstarrayalg.h:197
namespace ns_Find_MainStatus_StageEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MainStatus_StageEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MainStatus_StageEvent_ArrayEqualFunctor

// @f4 0x140d435c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MainStatus_StageEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MainStatus_StageEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MainStatus_StageEvent

// @f4 0x140d43610  bscore/bstarrayalg.h:197
namespace ns_Find_BSTPoint2_int_BSTPointDefaultOps_ArrayEqualFunctor {
struct KeyPair {
    uint32_t first;
    uint32_t second;
};

struct KeyCollection {
    char prefix[8];
    const KeyPair* keys;
    char state[8];
    uint32_t count;
};

int Find_BSTPoint2_int_BSTPointDefaultOps_ArrayEqualFunctor(const KeyCollection* arArray, const KeyPair* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    for (uint32_t i = aiStartIndex; i < arArray->count && result == -1; ++i) {
        const KeyPair& candidate = arArray->keys[i];
        if (candidate.first == arValue->first && candidate.second == arValue->second)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BSTPoint2_int_BSTPointDefaultOps_ArrayEqualFunctor

// @f4 0x140d43670  bscore/bstarrayalg.h:220
namespace ns_Find_BSTPoint2_int_BSTPointDefaultOps_BSScrapArrayAllocator {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_BSTPoint2_int_BSTPointDefaultOps_BSScrapArrayAllocator(SearchArray* arArray, const SearchValue* arValue)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = arArray->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = arArray->entries;
            if (entry[offset] == arValue->first && entry[offset + 1] == arValue->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_BSTPoint2_int_BSTPointDefaultOps_BSScrapArrayAllocator

// @f4 0x140d436d0  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_18b5f3b7 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int Main_lambda_18b5f3b7_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_18b5f3b7(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = Main_lambda_18b5f3b7_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_18b5f3b7

// @f4 0x140d43740  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_774c3124 {
class Visitor
{
public:
    uint32_t Main_lambda_774c3124_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_lambda_774c3124(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_lambda_774c3124(Visitor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->Main_lambda_774c3124_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_774c3124

// @f4 0x140d437c0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_ac06c835 {
class Visitor
{
public:
    uint32_t Main_lambda_ac06c835_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_lambda_ac06c835(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_lambda_ac06c835(Visitor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->Main_lambda_ac06c835_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ac06c835

// @f4 0x140d43840  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_cacd573c {

const char* BSFixedString_QString(BSFixedString** str);
void TESDataHandler_RegisterBaseArchivesForFile(const char* text);

struct StringArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class StringOwner {
public:
    int Process();

    StringArray strings;
};

int StringOwner::Process()
{
    BSFixedString** it = 0;
    if (strings.size)
        it = static_cast<BSFixedString**>(strings.data);
    BSFixedString** end = 0;
    if (strings.size)
        end = static_cast<BSFixedString**>(strings.data) + strings.size;
    for (; it != end; ++it) {
        TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString(it));
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_cacd573c

// @f4 0x140d43890  shared/fileio/TES.h:549
namespace ns_TES_ForEachBufferedCell_lambda_d5ea5ca5 {
extern "C" int TES_GetInteriorBufferSize(void* self);
extern "C" int TES_GetExteriorBufferSize(void* self);
extern "C" int TESObjectCELL_GetQueuedRefCount(void* self);

struct TES {
    uint8_t unk00[0x60];
    void** pInteriorBuffer;
    void** pExteriorBuffer;
};

extern "C" int TES_ForEachBufferedCell_lambda_d5ea5ca5(TES* self, int** arFunc)
{
    uint32_t i = 0;
    if (TES_GetInteriorBufferSize(self) != 0) {
        do {
            void* p = self->pInteriorBuffer[i];
            if (p != nullptr) {
                int* counter = *arFunc;
                *counter += TESObjectCELL_GetQueuedRefCount(p);
            }
            ++i;
        } while (i < static_cast<uint32_t>(TES_GetInteriorBufferSize(self)));
    }
    uint32_t j = 0;
    if (TES_GetExteriorBufferSize(self) != 0) {
        do {
            void* p = self->pExteriorBuffer[j];
            if (p != nullptr) {
                int* counter = *arFunc;
                *counter += TESObjectCELL_GetQueuedRefCount(p);
            }
            ++j;
        } while (j < static_cast<uint32_t>(TES_GetExteriorBufferSize(self)));
    }
    return BSContainer::Continue;
}
}   // namespace ns_TES_ForEachBufferedCell_lambda_d5ea5ca5

// @f4 0x140d439f0  game/ai/ProcessLists.h:413
namespace ns_ProcessLists_ForHighProcessArray_PlayerSleepWaitMovementControllerAdapter {
class SwitchToLoadedSetControllerFunctor
{
public:
    virtual bool unknown000(uint32_t* value);
};

struct ProcessLists
{
    uint8_t unknown000[0x40];
    uint32_t* HighActorHandleArray_pBuffer;
    uint8_t unknown048[0x8];
    uint32_t HighActorHandleArray_iSize;
    void ForHighProcessArray(SwitchToLoadedSetControllerFunctor* sink);
};

void ProcessLists::ForHighProcessArray(SwitchToLoadedSetControllerFunctor* aVisitor)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < HighActorHandleArray_iSize && keepGoing; ++index)
    {
        uint32_t value = HighActorHandleArray_pBuffer[index];
        keepGoing = aVisitor->unknown000(&value);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_PlayerSleepWaitMovementControllerAdapter

// @f4 0x140d43af0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_PlayerRegionState {
struct NiRefObject
{
    virtual void Reserved();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Object
{
    char pad00[0x20];
    NiRefObject handleRef;      // 0x20
};

struct Smart
{
    Object* ptr;
};

extern void* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;

void* BSTSingletonSDMOpStaticBuffer_Create_PlayerRegionState(Smart* arg);

void BSTSingletonSDMBase_InitSDM_PlayerRegionState(Smart* self)
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerRegionState)
    {
        Object* obj = self->ptr;
        if (obj)
            _InterlockedIncrement(&obj->handleRef.refCount);
        Smart copy;
        copy.ptr = obj;
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState = BSTSingletonSDMOpStaticBuffer_Create_PlayerRegionState(&copy);
    }
    Object* obj = self->ptr;
    if (obj)
    {
        NiRefObject* ref = &obj->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PlayerRegionState

// @f4 0x140d43b60  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSThreadStagesManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager;
void* BSThreadStagesManager_ctor(void*, int);

void BSTSingletonSDM_InitSDM_BSThreadStagesManager(int aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager = BSThreadStagesManager_ctor(BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSThreadStagesManager

// @f4 0x140d43b90  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSThreadStagesManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager;
void* BSThreadStagesManager_ctor(void*, int);

void BSTSingletonSDMBase_InitSDM_BSThreadStagesManager(int aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager = BSThreadStagesManager_ctor(BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSThreadStagesManager

// @f4 0x140d43bc0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSInputEnableManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer[];

void* BSInputEnableManager_ctor(void*, uint32_t);

void BSTSingletonSDM_InitSDM_BSInputEnableManager(uint8_t aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager == 0) {
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager = BSInputEnableManager_ctor(BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSInputEnableManager

// @f4 0x140d43bf0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSInputEnableManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer[];

void* BSInputEnableManager_ctor(void*, uint32_t);

void BSTSingletonSDMBase_InitSDM_BSInputEnableManager(uint8_t aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager == 0) {
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager = BSInputEnableManager_ctor(BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSInputEnableManager

// @f4 0x140d43c20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSFootstepEvent_ArrayEqualFunctor {
// Private type for IsInArray_BGSFootstepEvent (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_BGSFootstepEvent(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BGSFootstepEvent_ArrayEqualFunctor

// @f4 0x140d43c80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSFootstepEvent {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSFootstepEventPtrArray& arArray, BSTEventSinkBGSFootstepEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSFootstepEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSFootstepEvent

// @f4 0x140d43ce0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MainStatus_StageEvent_ArrayEqualFunctor {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent>*, BSTEventSink<MainStatus::StageEvent>*>: tells whether two items are the same.
struct BSTEventSinkMainStatus_StageEventEqualFunctor {
    bool operator()(const BSTEventSinkMainStatus_StageEvent* a, const BSTEventSinkMainStatus_StageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& arArray, BSTEventSinkMainStatus_StageEvent*& arValue, BSTEventSinkMainStatus_StageEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMainStatus_StageEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MainStatus_StageEvent_ArrayEqualFunctor

// @f4 0x140d43d40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MainStatus_StageEvent {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& arArray, BSTEventSinkMainStatus_StageEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMainStatus_StageEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MainStatus_StageEvent

// @f4 0x140d43da0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTPoint2_int_BSTPointDefaultOps_ArrayEqualFunctor {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_BSTPoint2_int_BSTPointDefaultOps_ArrayEqualFunctor(SearchArray* arArray, Entry* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (arArray->entries[index].first == arValue->first &&
                arArray->entries[index].second == arValue->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSTPoint2_int_BSTPointDefaultOps_ArrayEqualFunctor

// @f4 0x140d43e00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTPoint2_int_BSTPointDefaultOps_BSScrapArrayAllocator {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_BSTPoint2_int_BSTPointDefaultOps_BSScrapArrayAllocator(SearchArray* arArray, Entry* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (arArray->entries[index].first == arValue->first &&
                arArray->entries[index].second == arValue->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSTPoint2_int_BSTPointDefaultOps_BSScrapArrayAllocator

// @f4 0x140d43e60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_Main {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_Main(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_Main

// @f4 0x140d43f20  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_Main_2 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_Main_2(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_Main_2

// @f4 0x140d43fe0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_DoBeforeNewOrLoadCompletedEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_DoBeforeNewOrLoadCompletedEvent[];
Manager* BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor(void* storage, void* source);
void BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_DoBeforeNewOrLoadCompletedEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_DoBeforeNewOrLoadCompletedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent = manager;
    }
    BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_DoBeforeNewOrLoadCompletedEvent

// @f4 0x140d44030  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PlayerUpdateEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent;
Owner* BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PlayerUpdateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PlayerUpdateEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PlayerUpdateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerUpdateEvent

// @f4 0x140d44080  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDSubtitleDisplayEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent[];
Manager* BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDSubtitleDisplayEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDSubtitleDisplayEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent = manager;
    }
    BSTEventSource_HUDSubtitleDisplayEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDSubtitleDisplayEvent

// @f4 0x140d440d0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BSPointerHandle_Actor {
uint32_t ArrayPartitionRecursive_BSPointerHandle_Actor(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BSPointerHandle_Actor(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BSPointerHandle_Actor(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BSPointerHandle_Actor(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BSPointerHandle_Actor(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_BSPointerHandle_Actor(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BSPointerHandle_Actor

// @f4 0x140d441c0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_ctor

// @f4 0x140d441f0  bssystem/BSTMessageQueue.h:542
namespace ns_BSScrapHeapQueueElem_BSPackedTask_ctor {
void memset_2(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScrapHeapQueueElem_BSPackedTask_ctor(char* self)
{
    *reinterpret_cast<char**>(self) = 0;
    memset_2((self + 0x8), 0, 0x80);
    return self;
}
}   // namespace ns_BSScrapHeapQueueElem_BSPackedTask_ctor

// @f4 0x140d44220  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CountChangedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_CountChangedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_CountChangedEvent

// @f4 0x140d44240  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ActorEquipManagerEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ActorEquipManagerEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ActorEquipManagerEvent

// @f4 0x140d44260  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_FavoriteChangedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_FavoriteChangedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_FavoriteChangedEvent

// @f4 0x140d44280  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140d442a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESDataHandlerPostBuildFileListEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESDataHandlerPostBuildFileListEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESDataHandlerPostBuildFileListEvent

// @f4 0x140d442c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140d442e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_float_Actor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_float_Actor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_float_Actor

// @f4 0x140d44300  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_ctor

// @f4 0x140d44320  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_ctor

// @f4 0x140d44340  bscore/BSTArray.inl:43
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ctor

// @f4 0x140d44360  bscore/BSTArray.inl:43
namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_ctor

// @f4 0x140d44380  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_Explosion {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Explosion(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Explosion

// @f4 0x140d443a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_ctor

// @f4 0x140d443d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ctor

// @f4 0x140d443f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_ctor

// @f4 0x140d445c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D445C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D445C0();
};

// Starts unlocked with empty lists.
LockedLists140D445C0::LockedLists140D445C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_ctor

// @f4 0x140d44630  bscore/bstevent.h:126
namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44630 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44630();
};

// Starts unlocked with empty lists.
LockedLists140D44630::LockedLists140D44630() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_ctor

// @f4 0x140d446a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D446A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D446A0();
};

// Starts unlocked with empty lists.
LockedLists140D446A0::LockedLists140D446A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_ctor

// @f4 0x140d44710  bscore/bstevent.h:126
namespace ns_BSTEventSource_MainStatus_StageEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44710 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44710();
};

// Starts unlocked with empty lists.
LockedLists140D44710::LockedLists140D44710() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_ctor

// @f4 0x140d44780  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44780();
};

// Starts unlocked with empty lists.
LockedLists140D44780::LockedLists140D44780() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_ctor

// @f4 0x140d447f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_LooksMenuEvent_ctor {
// BSTEventSource_LooksMenuEvent_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_LooksMenuEvent_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_LooksMenuEvent_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_LooksMenuEvent_ctor

// @f4 0x140d44910  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSTTuple {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSTTuple(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSTTuple

// @f4 0x140d44950  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSPointerHandle_Actor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSPointerHandle_Actor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSPointerHandle_Actor

// @f4 0x140d44990  bscore/BSTOptional.h:155
namespace ns_BSTOptional_HUDSubtitleDisplayData_ctor_Main {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* BSTOptional_HUDSubtitleDisplayData_ctor_Main(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* arValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self, arValue);
    BSFixedStringCS_ctor_2(&self->unk08, &arValue->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_ctor_Main

// @f4 0x140d44f20  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_HUDSubtitleDisplayData_ctor {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* BSTValueEvent_HUDSubtitleDisplayData_ctor(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* arEventValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self, arEventValue);
    BSFixedStringCS_ctor_2(&self->unk08, &arEventValue->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_BSTValueEvent_HUDSubtitleDisplayData_ctor

// @f4 0x140d44f70  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ctor {
extern "C" void* BSTValueEventSource_HUDSubtitleDisplayEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDSubtitleDisplayEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDSubtitleDisplayEvent_6 value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent + 0x10, this);
    BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ctor

// @f4 0x140d45040  bsmain/Setting.h:1028
void SettingT_INISettingCollection_InitCollection();
extern __declspec(thread) uint32_t etMemContextS;
extern char SettingT_INISettingCollection_vftable[];
extern char* SettingT_INISettingCollection_pCollection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* SettingT_INISettingCollection_ctor_uchar(char* self, char* apID, uint8_t acValue)
{
    *reinterpret_cast<char**>((self + 0x10)) = apID;
    *reinterpret_cast<uint32_t*>((self + 0x8)) = 0;
    *((self + 0x8)) = acValue;
    *reinterpret_cast<char**>(self) = SettingT_INISettingCollection_vftable;
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    char* value3 = SettingT_INISettingCollection_pCollection;
    char* value4 = *reinterpret_cast<char**>(value3);
    (*reinterpret_cast<void (***)(char*, char*)>(value3))[1](value3, self);
    etMemContextS = value1;
    return self;
}

// @f4 0x140d450c0  bsmain/Setting.h:992
namespace ns_SettingT_RegSettingCollection_ctor {
extern "C" {
    extern void* SettingT_RegSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_RegSettingCollection_InitCollection();
}

struct Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" Coll* SettingT_RegSettingCollection_pCollection;

struct Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    Setting(void* a2, void* a3);
};

Setting::Setting(void* apID, void* apString)
    : defVal(apID), name(apString), vtbl(SettingT_RegSettingCollection_vftable)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_RegSettingCollection_InitCollection();
    SettingT_RegSettingCollection_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace ns_SettingT_RegSettingCollection_ctor

// @f4 0x140d45140
namespace ns_ActorEquipManager_ctor {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace ActorEquipManagerEvent { class Event {}; }

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45140
class ActorEquipManager :
    public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<ActorEquipManagerEvent::Event>
{
public:
    ActorEquipManager();
};

ActorEquipManager::ActorEquipManager() {}
}   // namespace ns_ActorEquipManager_ctor

// @f4 0x140d45280  shared/misc/BGSInventoryInterface.h:127
namespace ns_BGSInventoryInterface_ctor {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// An array holds its heap allocator first, then its element-count base.  src: PDB 1.10.155
struct EventArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EventArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// The lock of one event source starts out clear.  src: PDB 1.10.155
struct EventLock {
    BSSpinLock lock;

    EventLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        (void)lock;
    }
};

// One event source: a clear lock, three listener arrays and a notification flag.  src: PDB 1.10.155
struct EventSource : EventLock {
    EventArray sinks;
    EventArray pendingRegisters;
    EventArray pendingUnregisters;
    uint8_t notifying;

    EventSource() { notifying = 0; }
};

// The singleton base publishes the instance pointer.  src: PDB 1.10.155
struct SingletonBase {
    uint64_t reserved;

    SingletonBase() { BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface = (unsigned __int64)this; }
};

// BGSInventoryInterface  // src: PC_PDB_2019 0x140d45280
struct BGSInventoryInterface : SingletonBase {
    EventSource countChanged;      // src: PDB 1.10.155
    EventSource favoriteChanged;   // src: PDB 1.10.155
    EventArray agentArray;         // src: PDB 1.10.155

    BGSInventoryInterface(); // src: PC_PDB_2019 0x140d45280
};

BGSInventoryInterface::BGSInventoryInterface() {} // src: PC_PDB_2019 0x140d45280
}   // namespace ns_BGSInventoryInterface_ctor

// @f4 0x140d45360
namespace ns_BGSRangeFormationsSingleton_ctor {
// src: PC_PDB_2019 0x140d45360
// BGSRangeFormationsSingleton::BGSRangeFormationsSingleton (Game/Misc/Main.cpp): registers the singleton, then
// constructs the maps lock and the two empty handle -> follower/leader info maps.

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    unsigned int uiWriterThread;   // 00
    volatile unsigned int uiLock;  // 04
};



extern const unsigned int BSTScatterTableKernel_deadbeef_RangeFollowerInfo;   // 0xdeadbeef: end-of-chain sentinel of the follower map type
extern const unsigned int BSTScatterTableKernel_deadbeef_RangeLeaderInfo;   // 0xdeadbeef: end-of-chain sentinel of the leader map type

// the per-type sentinel of a BSTScatterTable instantiation
template <class V>
struct ScatterTableSentinel;

template <>
struct ScatterTableSentinel<RangeFollowerInfo*>
{
    static const void* Get() { return &BSTScatterTableKernel_deadbeef_RangeFollowerInfo; }
};

template <>
struct ScatterTableSentinel<RangeLeaderInfo*>
{
    static const void* Get() { return &BSTScatterTableKernel_deadbeef_RangeLeaderInfo; }
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced to its empty construction)
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(ScatterTableSentinel<V>::Get()), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;   // 0c
    unsigned int uiFree;       // 10
    unsigned int uiLastFree;   // 14
    const void* pSentinel;     // 18
    char pad20[0x28 - 0x20];
    void* pEntries;            // 28
};

class BGSRangeFormationsSingleton;
extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;   // BSTSingletonSDM<BGSRangeFormationsSingleton>::pinstanceS

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>, reduced)
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = static_cast<T*>(this); }

    char bInitialized;   // 00
};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton>
{
public:
    BGSRangeFormationsSingleton();

    BSReadWriteLock MapsLock;                                // 04
    BSTHashMap<ActorHandle, RangeFollowerInfo*> FollowerInfoMap;   // 10
    BSTHashMap<ActorHandle, RangeLeaderInfo*> LeaderInfoMap;       // 40
};

BGSRangeFormationsSingleton::BGSRangeFormationsSingleton()
{
}
}   // namespace ns_BGSRangeFormationsSingleton_ctor

// @f4 0x140d453c0
namespace ns_BGSSceneFillerSingleton_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class BGSSceneFillerSingleton;
// The one BGSSceneFillerSingleton.  src: reasoned (.data)
extern BGSSceneFillerSingleton* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

// Keeps the actors chosen to fill scenes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, &BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton> {
public:
    BGSSceneFillerSingleton();

    uint64_t unknown00;
    BSTArray fillers;
};

// src: modding community (Buffout 4 PDB)
BGSSceneFillerSingleton::BGSSceneFillerSingleton()
{
}
}   // namespace ns_BGSSceneFillerSingleton_ctor

// @f4 0x140d45420  bsaudio/bsaudiodefines.h:87
namespace ns_BSAudioInit_ctor {
void BSFixedString_ctor(char*);
extern char BSAudioCallbacks_DoNothingPostProcessFunc[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSAudioInit_ctor(char* self)
{
    *reinterpret_cast<char**>((self + 0x10)) = BSAudioCallbacks_DoNothingPostProcessFunc;
    *reinterpret_cast<char**>(self) = 0;
    *reinterpret_cast<char**>((self + 0x8)) = 0;
    BSFixedString_ctor((self + 0x18));
    BSFixedString_ctor((self + 0x20));
    *reinterpret_cast<char**>((self + 0x28)) = 0;
    *reinterpret_cast<char**>((self + 0x30)) = 0;
    *reinterpret_cast<char**>((self + 0x38)) = 0;
    *reinterpret_cast<uint32_t*>((self + 0x40)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((self + 0x44)) = 0x3F800000;
    *reinterpret_cast<uint16_t*>((self + 0x48)) = static_cast<uint16_t>(0);
    *((self + 0x4A)) = static_cast<uint8_t>(0);
    return self;
}
}   // namespace ns_BSAudioInit_ctor

// @f4 0x140d45490  bsmenu/BSGFxEventBuffer.h:31
namespace ns_BSGFxEventBuffer_ctor {
namespace Scaleform { namespace GFx {

// Event classes used by BSGFxEventBuffer. The layouts follow the original
// headers: a leading event-type word, a one-byte flag or character code, and
// then the per-event payload.

class KeyEvent
{
public:
    int Type;                 // +0x00
    bool IsEnabled;           // +0x04
    int KeyCode;              // +0x08
    unsigned char AsciiCode;  // +0x0c
    int KeyModifiers;         // +0x10
    unsigned char IsRepeat;   // +0x14

    void Clear()
    {
        IsEnabled = false;
        Type = 0;
        KeyCode = 0;
        AsciiCode = 0;
        KeyModifiers = 0;
        IsRepeat = 0;
    }
};

class CharEvent
{
public:
    int Type;                 // +0x00
    unsigned char AsciiCode;  // +0x04
    int KeyCode;              // +0x08
    unsigned char IsRepeat;   // +0x0c

    void Clear()
    {
        AsciiCode = 0;
        Type = 29;
        KeyCode = 0;
        IsRepeat = 0;
    }
};

class MouseEvent
{
public:
    int Type;                 // +0x00
    unsigned char Button;     // +0x04
    float X;                  // +0x08
    float Y;                  // +0x0c
    float Z;                  // +0x10
    int WheelDelta;           // +0x14
    int ButtonState;          // +0x18

    void Clear()
    {
        Button = 0;
        Type = 0;
        WheelDelta = 0;
        Z = 0.0f;
        X = 0.0f;
        Y = 0.0f;
        ButtonState = 0;
    }
};

class GamePadAnalogEvent
{
public:
    int Type;                 // +0x00
    unsigned char PadIndex;   // +0x04
    int PadKeyCode;           // +0x08
    unsigned char IsRepeat;   // +0x0c
    float X;                  // +0x10
    float Y;                  // +0x14

    void Clear()
    {
        PadIndex = 0;
        Type = 18;
        PadKeyCode = 0;
        IsRepeat = 0;
        X = 0.0f;
        Y = 0.0f;
    }
};

}}

class BSGFxEventBuffer
{
public:
    int unk00;                                   // +0x000
    unsigned int uiTopKeyEventIndex;             // +0x004
    unsigned int uiTopCharEventIndex;            // +0x008
    unsigned int uiTopMouseEventIndex;           // +0x00c
    unsigned int uiTopGamePadAnalogEventIndex;   // +0x010
    Scaleform::GFx::KeyEvent KeyEventsA[32];     // +0x014
    Scaleform::GFx::CharEvent CharEventsA[32];   // +0x314
    Scaleform::GFx::MouseEvent MouseEventsA[16]; // +0x514
    Scaleform::GFx::GamePadAnalogEvent GamePadAnalogEventsA[4]; // +0x6d4

    BSGFxEventBuffer();
};

extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;

// src: PC_PDB_2019 0x140d45490
BSGFxEventBuffer::BSGFxEventBuffer()
{
    BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer = this;
    int nChar = 32;
    uiTopKeyEventIndex = 0;
    uiTopCharEventIndex = 0;
    uiTopMouseEventIndex = 0;
    uiTopGamePadAnalogEventIndex = 0;

    int i = 0;
    int nKey = nChar;
    while (--nChar >= 0)
    {
        KeyEventsA[i].Clear();
        ++i;
    }

    i = 0;
    while (--nKey >= 0)
    {
        CharEventsA[i].Clear();
        ++i;
    }

    i = 0;
    int nMouse = 16;
    while (--nMouse >= 0)
    {
        MouseEventsA[i].Clear();
        ++i;
    }

    GamePadAnalogEventsA[0].PadIndex = 0;
    GamePadAnalogEventsA[0].Type = 18;
    GamePadAnalogEventsA[0].PadKeyCode = 0;
    GamePadAnalogEventsA[0].IsRepeat = 0;
    GamePadAnalogEventsA[0].X = 0.0f;
    GamePadAnalogEventsA[0].Y = 0.0f;
    GamePadAnalogEventsA[1].PadIndex = 0;
    GamePadAnalogEventsA[1].Type = 18;
    GamePadAnalogEventsA[1].PadKeyCode = 0;
    GamePadAnalogEventsA[1].IsRepeat = 0;
    GamePadAnalogEventsA[1].X = 0.0f;
    GamePadAnalogEventsA[1].Y = 0.0f;
    BSGFxEventBuffer* self = this;
    self->GamePadAnalogEventsA[2].PadIndex = 0;
    GamePadAnalogEventsA[2].Type = 18;
    GamePadAnalogEventsA[2].PadKeyCode = 0;
    GamePadAnalogEventsA[2].IsRepeat = 0;
    GamePadAnalogEventsA[2].X = 0.0f;
    GamePadAnalogEventsA[2].Y = 0.0f;
    self->GamePadAnalogEventsA[3].PadIndex = 0;
    GamePadAnalogEventsA[3].Type = 18;
    GamePadAnalogEventsA[3].PadKeyCode = 0;
    GamePadAnalogEventsA[3].IsRepeat = 0;
    GamePadAnalogEventsA[3].X = 0.0f;
    GamePadAnalogEventsA[3].Y = 0.0f;
}
}   // namespace ns_BSGFxEventBuffer_ctor

// @f4 0x140d455d0  bssystem/BSPackedTaskQueue.h:48
namespace ns_BSPackedTask_ctor {
void memset_2(char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSPackedTask_ctor(char* self)
{
    memset_2(self, 0, 0x80);
    return self;
}
}   // namespace ns_BSPackedTask_ctor

// @f4 0x140d456a0  game/misc/Main.cpp:7910
void BSFixedString_ctor_char(void*, void*);

void* FindStartingWorld_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_char(apArg1, apArg2);
    return temp;
}

// @f4 0x140d45700  game/interface/SubtitleManager.h:42
namespace ns_HUDSubtitleDisplayEvent_ctor {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* HUDSubtitleDisplayEvent_ctor(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationsModel_Struct* arValue)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_2(self, arValue);
    BSFixedStringCS_ctor_2(&self->unk08, &arValue->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_HUDSubtitleDisplayEvent_ctor

// @f4 0x140d45750  game/interface/HelpMessageManager.h:43
namespace ns_HelpMessageManager_ctor {
// addr: 0x140d45750
// src: reasoned; PC_PDB_2019 0x140d45750 (HelpMessageManager constructor)

extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern class Mid* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern void* HelpMessageManager_vftable_BSInputEventReceiver[];
extern void* HelpMessageManager_vftable_BSTEventSink[];

struct LocalBSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    LocalBSTArray() throw() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};

struct SpinLock {
    BSSpinLock lock;
    SpinLock() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

template <class T>
struct Singleton {
    void* pad18;
    Singleton() throw() {
        BSTSingletonSDMBase_pinstanceS_HelpMessageManager = static_cast<T*>(this);
    }
};

struct Receiver {
    void* vtable;
    int field08;
    int pad0c;
    void* sinkVtable;
};

class Mid : public Receiver, public Singleton<Mid> {
public:
    Mid() throw() {
        field08 = -1;
        vtable = HelpMessageManager_vftable_BSInputEventReceiver;
        sinkVtable = HelpMessageManager_vftable_BSTEventSink;
    }
};

class HMM : public Mid {
public:
    HMM() throw();

    LocalBSTArray messages;  // +0x20
    int currentIndex;             // +0x38
    int currentGroup;             // +0x3c
    SpinLock arrayLock; // +0x40
    bool queueRefresh;            // +0x48
};

HMM::HMM() throw() : currentIndex(-1), currentGroup(0) {
    queueRefresh = false;
}
}   // namespace ns_HelpMessageManager_ctor

// @f4 0x140d45800  game/misc/BGSImpactManager.h:193
namespace ns_BGSImpactManager_ImpactDebugDataManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace BGSImpactManager {
// Keeps impact data for debugging.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ImpactDebugDataManager {
public:
    ImpactDebugDataManager();

    BSTArray impacts;
    BSReadWriteLock lock;
    uint32_t count;
    uint32_t nextID;
    bool enabled;
    bool paused;
};

// src: modding community (Buffout 4 PDB)
ImpactDebugDataManager::ImpactDebugDataManager() : count(0), nextID(1), enabled(false), paused(false)
{
}
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_ctor

// @f4 0x140d45840  game/misc/Main.cpp:1232
namespace ns_InitGameDataThread_ctor {
extern "C" void BSThread_ctor(void* self);
extern "C" void* InitGameDataThread_vftable;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attr, int manualReset, int initialState, const char* name);

struct InitGameDataThread {
    void* vtable;
    uint64_t unk08[9];
    void* event;
};

extern "C" InitGameDataThread* InitGameDataThread_ctor(InitGameDataThread* self)
{
    BSThread_ctor(self);
    self->vtable = &InitGameDataThread_vftable;
    self->event = CreateEventA(nullptr, 1, 0, nullptr);
    return self;
}
}   // namespace ns_InitGameDataThread_ctor

// @f4 0x140d45920
namespace ns_LooksMenuEventHelper_ctor {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};


template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45920
class LooksMenuEventHelper :
    public BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<LooksMenuEvent>
{
public:
    LooksMenuEventHelper();
};

LooksMenuEventHelper::LooksMenuEventHelper() {}
}   // namespace ns_LooksMenuEventHelper_ctor

// @f4 0x140d459e0  game/ai/combat/Explosion.h:224
namespace ns_Explosion_Manager_ctor {
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

struct HandleLock {
    HandleLock() : owner(0), count(0) {}

    volatile uint32_t owner;
    volatile uint32_t count;
};

struct HandleManager;
extern HandleManager* BSTSingletonSDMBase_pinstanceS_Explosion;

struct HandleArray {
    HandleArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct HandleManager;
struct HandleManagerSingleton {
    HandleManagerSingleton();

    uint32_t unk00;
};

struct HandleManager : HandleManagerSingleton {
    HandleManager();

    HandleLock lock;
    HandleArray active;
    HandleArray freed;
};

inline HandleManagerSingleton::HandleManagerSingleton() {
    BSTSingletonSDMBase_pinstanceS_Explosion = static_cast<HandleManager*>(this);
}

HandleManager::HandleManager() {
}
}   // namespace ns_Explosion_Manager_ctor

// @f4 0x140d45a40  game/ai/combat/Hazard.h:81
namespace ns_Hazard_Manager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace Hazard {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* BSTSingletonSDMBase_pinstanceS_Hazard;

// Keeps the hazards in the world.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &BSTSingletonSDMBase_pinstanceS_Hazard> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray hazards;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace ns_Hazard_Manager_ctor

// @f4 0x140d45af0
namespace ns_MovementControllerSetDescriptions_ctor {
void LoadedSetForHighActorDescription_ctor(char*);
void LoadedSetForHighActorWithFlightDescription_ctor(char*);
void LoadedSetForLowActorDescription_ctor(char*);
void LoadedSetForLowActorWithFlightDescription_ctor(char*);
void ActiveSetForMotionDrivenActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor(char*);
void ActiveSetForNodeFollowingActorDescription_ctor(char*);
void ActiveSetForDirectControlActorDescription_ctor(char*);
void ActiveSetForPlannerDirectControlActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForMotionDrivenLandLowActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightLowActorDescription_ctor(char*);
void ActiveSetForStaticPathDescription_ctor(char*);
extern char* BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MovementControllerSetDescriptions_ctor(char* self)
{
    BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions = self;
    LoadedSetForHighActorDescription_ctor((self + 0x8));
    LoadedSetForHighActorWithFlightDescription_ctor((self + 0x168));
    LoadedSetForLowActorDescription_ctor((self + 0x2C8));
    LoadedSetForLowActorWithFlightDescription_ctor((self + 0x428));
    ActiveSetForMotionDrivenActorDescription_ctor((self + 0x588));
    ActiveSetForMotionDrivenFlightActorDescription_ctor((self + 0xBD0));
    ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor((self + 0x11F0));
    ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor((self + 0x1830));
    ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor((self + 0x1E70));
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor((self + 0x24A8));
    ActiveSetForNodeFollowingActorDescription_ctor((self + 0x2AD0));
    ActiveSetForDirectControlActorDescription_ctor((self + 0x30F0));
    ActiveSetForPlannerDirectControlActorDescription_ctor((self + 0x3710));
    ActiveSetForMotionDrivenControlsActorDescription_ctor((self + 0x3D40));
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor((self + 0x4368));
    ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor((self + 0x4990));
    ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor((self + 0x4FD8));
    ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor((self + 0x5620));
    ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor((self + 0x5C48));
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor((self + 0x6270));
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor((self + 0x6890));
    ActiveSetForMotionDrivenLandLowActorDescription_ctor((self + 0x6EB0));
    ActiveSetForMotionDrivenFlightLowActorDescription_ctor((self + 0x73D0));
    ActiveSetForStaticPathDescription_ctor((self + 0x78F0));
    return self;
}
}   // namespace ns_MovementControllerSetDescriptions_ctor

// @f4 0x140d45d50
namespace ns_StageEventSource_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D45D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D45D50();
};

// Starts unlocked with empty lists.
LockedLists140D45D50::LockedLists140D45D50() : flag(false)
{
}
}   // namespace ns_StageEventSource_ctor

// @f4 0x140d45dc0  game/interface/SubtitleManager.h:64
namespace ns_SubtitleManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class SubtitleManager;
// The one SubtitleManager.  src: reasoned (.data)
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t handle;
};

// The events this manager sends.  src: reasoned
class EventSource {
public:
    EventSource();

    void* unknown00[10];
};

// Keeps the subtitles shown on screen.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SubtitleManager : public BSTSingletonSDM<SubtitleManager, &BSTSingletonSDMBase_pinstanceS_SubtitleManager> {
public:
    SubtitleManager();

    uint64_t unknown00;
    BSTArray subtitles;
    ObjectRefHandle speaker;
    EventSource events;
};

// src: modding community (Buffout 4 PDB)
SubtitleManager::SubtitleManager()
{
}
}   // namespace ns_SubtitleManager_ctor

// @f4 0x140d45e30
namespace ns_TESDataHandlerPostBuildFileListSource_ctor {
extern void* BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

struct BSSpinLock {
    BSSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct TESDataHandlerPostBuildFileListSourceSinkArray {
    TESDataHandlerPostBuildFileListSourceSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESDataHandlerPostBuildFileListSource {
public:
    TESDataHandlerPostBuildFileListSource();
    BSSpinLock lock;
    TESDataHandlerPostBuildFileListSourceSinkArray sinks;
    TESDataHandlerPostBuildFileListSourceSinkArray pendingRegisters;
    TESDataHandlerPostBuildFileListSourceSinkArray pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 0x140d45e30
TESDataHandlerPostBuildFileListSource::TESDataHandlerPostBuildFileListSource() : notifying(false)
{
    TESDataHandlerPostBuildFileListSource* self = reinterpret_cast<TESDataHandlerPostBuildFileListSource*>(reinterpret_cast<uint8_t*>(this) + 0x58);
    if (self)
        BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource = reinterpret_cast<uint8_t*>(self) - 0x58;
    else
        BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource = 0;
}
}   // namespace ns_TESDataHandlerPostBuildFileListSource_ctor

// @f4 0x140d45ed0  game/interface/UISaveLoadManager.h:47
namespace ns_UISaveLoadManager_ctor {
extern "C" void* UISaveLoadManager_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern "C" void BSScaleformExternalTexture_ctor(void* self);

struct UISaveLoadManager {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* SaveLoadEntryList_pObjectInterface;
    uint32_t SaveLoadEntryList_Type;
    uint32_t unk34;
    uint64_t SaveLoadEntryList_mValue;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t uiCurrIndex;
    uint32_t unk4c;
    void* uiLastBatchUpdateTime;
    uint32_t unk58;
};

extern "C" UISaveLoadManager* UISaveLoadManager_ctor(UISaveLoadManager* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rax = p + 8;
    if (rax != nullptr) {
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = rax - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = nullptr;
    }
    self->vtable = &UISaveLoadManager_vftable;
    BSScaleformExternalTexture_ctor(p + 0x10);
    self->SaveLoadEntryList_pObjectInterface = nullptr;
    (&self->SaveLoadEntryList_Type)[0] = 0;
    self->uiCurrIndex = 0;
    self->uiLastBatchUpdateTime = nullptr;
    self->unk58 = 0;
    return self;
}
}   // namespace ns_UISaveLoadManager_ctor

// @f4 0x140d45f30  game/misc/Main.cpp:1086
namespace ns_VMInitThread_ctor {
void BSThread_ctor();
extern char VMInitThread_vftable[];
extern void* imp_CreateEventA;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* VMInitThread_ctor(char* self)
{
    BSThread_ctor();
    *reinterpret_cast<char**>(self) = VMInitThread_vftable;
    char* result2 = reinterpret_cast<char* (*)(uint32_t, uint32_t, uint32_t, uint32_t)>(imp_CreateEventA)(0, 0, 0, 0);
    *reinterpret_cast<char**>((self + 0x50)) = result2;
    return self;
}
}   // namespace ns_VMInitThread_ctor

// @f4 0x140d45f70
namespace ns_BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_dtor

// @f4 0x140d45fb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CountChangedEvent {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_CountChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_dtor_CountChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_CountChangedEvent

// @f4 0x140d45ff0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ActorEquipManagerEvent {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ActorEquipManagerEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::BSTArray_dtor_ActorEquipManagerEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ActorEquipManagerEvent

// @f4 0x140d46030  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_FavoriteChangedEvent {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_FavoriteChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_dtor_FavoriteChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_FavoriteChangedEvent

// @f4 0x140d46070  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMainStatus_StageEventPtrArray::BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140d460b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESDataHandlerPostBuildFileListEvent {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESDataHandlerPostBuildFileListEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::BSTArray_dtor_TESDataHandlerPostBuildFileListEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESDataHandlerPostBuildFileListEvent

// @f4 0x140d460f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InputEnableLayerDestroyedEvent {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_InputEnableLayerDestroyedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::BSTArray_dtor_InputEnableLayerDestroyedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_InputEnableLayerDestroyedEvent

// @f4 0x140d46130  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLooksMenuEventPtrArray::BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140d46170  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOtherEventEnabledEventPtrArray::BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140d461b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkUserEventEnabledEventPtrArray::BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140d461f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_float_Actor {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_float_Actor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_float_Actor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_float_Actor

// @f4 0x140d46230  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_dtor {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInventoryInterface_AgentArray::BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_dtor

// @f4 0x140d46270  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_dtor {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSImpactManagerDebugDatumArray::BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_dtor

// @f4 0x140d463d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor {
struct EntryName {
    void BSFixedStringCS_dtor();

    void* data;
};

struct Entry {
    uint64_t unk00;
    EntryName name;
    uint64_t unk10;
    uint64_t unk18;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor();
};

// Destroys the array.
void EntryArray::BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor() {
    if (data) {
        uint32_t count = size;
        if (count) {
            Entry* current = static_cast<Entry*>(data);
            size_t remaining = count;
            do {
                current->name.BSFixedStringCS_dtor();
                ++current;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor

// @f4 0x140d46440  bscore/BSTArray.inl:155
namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_dtor {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_Manager_TransientRefDataArray::BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_dtor

// @f4 0x140d46480  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_Explosion {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Explosion();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::BSTArray_dtor_Explosion()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Explosion

// @f4 0x140d464c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_dtor

// @f4 0x140d464f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSInputEnableLayer {
void BSTArray_Clear_BSInputEnableLayer(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BSInputEnableLayer(void* apArg1)
{
    BSTArray_Clear_BSInputEnableLayer(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BSInputEnableLayer

// @f4 0x140d46520  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_dtor {
struct BGSSceneFillerData;  // BGSSceneFillerData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSceneFillerDataArray::BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_dtor

// @f4 0x140d46560  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct Elem {
    uint8_t bytes[8];
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[256];
    };
    uint32_t size;

    void* Data() { return local ? inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void SmallArr::Clear() {
    if (Data()) {
        uint32_t n = size;
        Elem* p = (Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor

// @f4 0x140d465e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x38];
    uint32_t count;
};

extern "C" void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(Cls* self)
{
    uint32_t flag = self->flags >> 31;
    void* ptr;
    if (flag != 0) {
        ptr = &self->data;
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        uint32_t count = self->count;
        void** items;
        if (flag != 0) {
            items = &self->data;
        } else {
            items = static_cast<void**>(self->data);
        }
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(items);
                ++items;
                --n;
            } while (n != 0);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor

// @f4 0x140d46660  bscore/BSTArray.inl:155
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  if (*self != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value1 = *self + 0x10;
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor

// @f4 0x140d466e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_dtor {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSInputEnableManager_EnableLayerArray::BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_dtor

// @f4 0x140d467d0  bssystem/BSTMessageQueue.h:616
namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor {

// The message queue.
struct Self
{
    void** vtable;            // 0x00
    volatile long lock;       // 0x08
};

extern "C" void* BSTCommonScrapHeapMessageQueue_BSPackedTask_vftable[];
extern "C" void* BSTMessageQueue_BSPackedTask_vftable[];

// Drains the queue through the derived process virtual.
extern "C" void BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(Self* self)
{
    self->vtable = BSTCommonScrapHeapMessageQueue_BSPackedTask_vftable;

    BSPackedTask dummyMessage;
    memset(&dummyMessage, 0, sizeof(dummyMessage));

    long zero = 0;
    bool more;
    do
    {
        bool acquired = _InterlockedCompareExchange((long*)(void*)&self->lock, 1, zero) == 0;
        if (!acquired)
            break;

        _mm_mfence();
        more = ((bool (*)(Self*, BSPackedTask*))self->vtable[6])(self, &dummyMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)(void*)&self->lock, zero, 1);
    }
    while (more);

    self->vtable = BSTMessageQueue_BSPackedTask_vftable;
}
}   // namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor

// @f4 0x140d46900
namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InventoryInterface_CountChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_dtor

// @f4 0x140d469a0
namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ActorEquipManagerEvent_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_dtor

// @f4 0x140d46a40
namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor

// @f4 0x140d46ae0
namespace ns_BSTEventSource_MainStatus_StageEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MainStatus_StageEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_dtor

// @f4 0x140d46b80
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor

// @f4 0x140d46c20
namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InputEnableLayerDestroyedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_dtor

// @f4 0x140d46cc0
namespace ns_BSTEventSource_LooksMenuEvent_dtor {
// Releases the three guarded arrays held by the owner, from last to first.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

struct GuardedArray {
    BSTArrayHeapAllocator allocator; // 0x0
    BSSpinLock lock;                 // 0x10
};

struct Owner {
    uint64_t reserved;               // 0x0
    GuardedArray arrays[3];          // 0x8, 0x20, 0x38
};

void BSTEventSource_LooksMenuEvent_dtor(Owner* self)
{
    GuardedArray* a2 = &self->arrays[2];
    if (a2->allocator.data) {
        a2->allocator.Deallocate();
        a2->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a2->lock);
    BSTArrayHeapAllocator_dtor(&a2->allocator);

    GuardedArray* a1 = &self->arrays[1];
    if (a1->allocator.data) {
        a1->allocator.Deallocate();
        a1->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a1->lock);
    BSTArrayHeapAllocator_dtor(&a1->allocator);

    GuardedArray* a0 = &self->arrays[0];
    if (a0->allocator.data) {
        a0->allocator.Deallocate();
        a0->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a0->lock);
    BSTArrayHeapAllocator_dtor(&a0->allocator);
}
}   // namespace ns_BSTEventSource_LooksMenuEvent_dtor

// @f4 0x140d46d60
namespace ns_BSTEventSource_OtherEventEnabledEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_OtherEventEnabledEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_OtherEventEnabledEvent_dtor

// @f4 0x140d46e00
namespace ns_BSTEventSource_UserEventEnabledEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_UserEventEnabledEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_UserEventEnabledEvent_dtor

// @f4 0x140d46ee0  bscore/bstlist.inl:138
namespace ns_BSTList_dtor_BGSImpactManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_Clear_BGSImpactManager(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor_BGSImpactManager(void* apArg1)
{
    BSTList_Clear_BGSImpactManager(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSTList_dtor_BGSImpactManager

// @f4 0x140d46f50  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_float_TESObjectREFR {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_BSTTuple(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_float_TESObjectREFR

// @f4 0x140d47070  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSPointerHandle_Actor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining uint32 items and releases all active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSPointerHandle_Actor

// @f4 0x140d471b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_RangeFollowerInfo {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_RangeFollowerInfo(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_RangeFollowerInfo(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_RangeFollowerInfo(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_RangeFollowerInfo

// @f4 0x140d47280  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_RangeLeaderInfo {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_RangeLeaderInfo(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_RangeLeaderInfo(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_RangeLeaderInfo(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_RangeLeaderInfo

// @f4 0x140d47880
namespace ns_BSTValueEvent_HUDSubtitleDisplayData_dtor {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEvent_HUDSubtitleDisplayData_dtor(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_BSTValueEvent_HUDSubtitleDisplayData_dtor

// @f4 0x140d47940  bsmain/Setting.h:1033
namespace ns_SettingT_RegSettingCollection_dtor {
void SettingT_RegSettingCollection_InitCollection(char*);
void Setting_dtor(char*);
extern char SettingT_RegSettingCollection_vftable[];
extern char* SettingT_RegSettingCollection_pCollection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void SettingT_RegSettingCollection_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = SettingT_RegSettingCollection_vftable;
    SettingT_RegSettingCollection_InitCollection(self);
    char* value2 = SettingT_RegSettingCollection_pCollection;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, self);
    Setting_dtor(self);
}
}   // namespace ns_SettingT_RegSettingCollection_dtor

// @f4 0x140d47980
namespace ns_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor {
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_1024(uint8_t* field);
void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void* object);

struct ActiveSetForAnimationDrivenAllowControlsRotationActorDescription
{
    uint8_t unknown000[0x110];
    uint8_t unknown110;
};

void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor(ActiveSetForAnimationDrivenAllowControlsRotationActorDescription* object)
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(&object->unknown110);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(object);
}
}   // namespace ns_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor

// @f4 0x140d479b0
namespace ns_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor

// @f4 0x140d479e0
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}

// @f4 0x140d47a10
namespace ns_ActiveSetForDirectControlActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForDirectControlActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForDirectControlActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForDirectControlActorDescription_dtor

// @f4 0x140d47a40
namespace ns_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor

// @f4 0x140d47a70
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor

// @f4 0x140d47aa0
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor

// @f4 0x140d47ad0
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor

// @f4 0x140d47b00
namespace ns_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor

// @f4 0x140d47b30
namespace ns_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor

// @f4 0x140d47b60
namespace ns_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor {
struct ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription {
    unsigned char ownerState[0x110];
    void* activeTask;
};

extern "C" {
    extern ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription;
    void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void**);
    void BSTArray_dtor_MovementControllerActiveSetDescription_Description(ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription*);
}

void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor(ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription* state)
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(&state->activeTask);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(state);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor

// @f4 0x140d47b90
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForMotionDrivenActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}

// @f4 0x140d47bc0
namespace ns_ActiveSetForMotionDrivenControlsActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForMotionDrivenControlsActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenControlsActorDescription_dtor

// @f4 0x140d47bf0
namespace ns_ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsWithTweenerActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsWithTweenerActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor

// @f4 0x140d47c20
namespace ns_ActiveSetForMotionDrivenFlightActorDescription_dtor {
struct CachedRecord
{
    const char* name;
    const char* source;
    uint64_t payload[2];
};

template<size_t Capacity>
struct InlineRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        CachedRecord* heapRecords;
        CachedRecord inlineRecords[Capacity];
    };
    uint32_t count;
};

struct ActiveSetForMotionDrivenFlightActorDescription
{
    InlineRecordArray<8> primaryRecords;
    InlineRecordArray<32> secondaryRecords;

    void ActiveSetForMotionDrivenFlightActorDescription_dtor();
};

extern ActiveSetForMotionDrivenFlightActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightActorDescription;
void BSTArray_dtor_MovementControllerActiveSetDescription_Description(InlineRecordArray<8>* records);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(InlineRecordArray<32>* records);

void ActiveSetForMotionDrivenFlightActorDescription::ActiveSetForMotionDrivenFlightActorDescription_dtor()
{
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(&secondaryRecords);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(&primaryRecords);
}
}   // namespace ns_ActiveSetForMotionDrivenFlightActorDescription_dtor

// @f4 0x140d47c50
namespace ns_ActiveSetForMotionDrivenFlightLowActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightLowActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForMotionDrivenFlightLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightLowActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenFlightLowActorDescription_dtor

// @f4 0x140d47c80
namespace ns_ActiveSetForMotionDrivenLandLowActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenLandLowActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForMotionDrivenLandLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenLandLowActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenLandLowActorDescription_dtor

// @f4 0x140d47cb0
namespace ns_ActiveSetForNodeFollowingActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForNodeFollowingActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForNodeFollowingActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForNodeFollowingActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForNodeFollowingActorDescription_dtor

// @f4 0x140d47ce0
namespace ns_ActiveSetForPlannerDirectControlActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForPlannerDirectControlActorDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForPlannerDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForPlannerDirectControlActorDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForPlannerDirectControlActorDescription_dtor

// @f4 0x140d47d10
namespace ns_ActiveSetForStaticPathDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_ActiveSetForStaticPathDescription;

void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void*);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void*);

void ActiveSetForStaticPathDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_ActiveSetForStaticPathDescription = 0;
    BSTArray_dtor_MovementControllerActiveSetDescription_1024(adjustedPtr);
    BSTArray_dtor_MovementControllerActiveSetDescription_Description(apArg1);
}
}   // namespace ns_ActiveSetForStaticPathDescription_dtor

// @f4 0x140d47d40
extern "C" void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
}

extern "C" void ActorEquipManager_dtor(void* self)
{

    BSTEventSource_ActorEquipManagerEvent_Event_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager = 0;
}

// @f4 0x140d47d80
namespace ns_BGSImpactManager_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ImpactDebugDataManager : BSTArrayHeapAllocator {
    BSTArrayBase items;           // 0x10

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct BGSImpactManager {
    void* footstepVtable;         // 0x00
    void* combatImpactVtable;     // 0x08
    void* collisionSoundVtable;   // 0x10
    uint8_t unk18[8];
    void* CollisionSoundHistory;                  // 0x20
    ImpactDebugDataManager items;    // 0x28
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern void* BSTEventSink_BGSFootstepEvent_vftable[];
extern void* BSTEventSink_BGSCombatImpactEvent_vftable[];
extern void* BSTEventSink_BGSCollisionSoundEvent_vftable[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTList_Clear_BGSImpactManager(void** slot);

void BGSImpactManager_dtor(BGSImpactManager* sinks)
{
    sinks->items.Destroy();
    BSTList_Clear_BGSImpactManager(&sinks->CollisionSoundHistory);
    void* block = sinks->CollisionSoundHistory;
    if (block) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        sinks->CollisionSoundHistory = 0;
    }
    BSTSingletonSDMBase_pinstanceS_BGSImpactManager = 0;
    sinks->collisionSoundVtable = BSTEventSink_BGSCollisionSoundEvent_vftable;
    sinks->combatImpactVtable = BSTEventSink_BGSCombatImpactEvent_vftable;
    sinks->footstepVtable = BSTEventSink_BGSFootstepEvent_vftable;
}
}   // namespace ns_BGSImpactManager_dtor

// @f4 0x140d47e40
namespace ns_BGSInventoryInterface_dtor {
// Destructor of a singleton manager (class name unknown): shuts it down (ControlMap_ClearControlMap), destroys its array (+0x128)
// and its member at +0x110 (BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_dtor), then the singleton base clears the instance pointer (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase
{
    ~SingletonBase() throw() { BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface = 0; }
};

struct FirstPart
{
    ~FirstPart() throw() { BSTEventSource_InventoryInterface_CountChangedEvent_dtor(); }
    void BSTEventSource_InventoryInterface_CountChangedEvent_dtor() throw();

    char unk00[0x58];
};

struct SecondPart
{
    ~SecondPart() throw() { BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor(); }
    void BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor() throw();

    char unk00[0x58];
};

struct PodArray
{
    ~PodArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager : SingletonBase
{
    ~Manager();

    void* unk00;                  // 00
    FirstPart first;     // 08
    SecondPart second;   // 60
    PodArray items;      // b8
};

Manager::~Manager()
{
}
}   // namespace ns_BGSInventoryInterface_dtor

// @f4 0x140d47eb0
namespace ns_BGSRangeFormationsSingleton_dtor {
struct Part18 { char data[0x30]; };
struct Part48 { char data[8]; };

void BSTScatterTableBase_dtor_RangeLeaderInfo(Part48* part) throw();
void BSTScatterTableBase_dtor_RangeFollowerInfo(Part18* part) throw();

struct BGSRangeFormationsSingleton
{
    void BGSRangeFormationsSingleton_dtor();

    char pad00[0x18];
    Part18 part18;    // 0x18
    Part48 part48;    // 0x48
};

extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// Shuts the manager down and clears the global instance pointer.
void BGSRangeFormationsSingleton::BGSRangeFormationsSingleton_dtor()
{
    BSTScatterTableBase_dtor_RangeLeaderInfo(&part48);
    BSTScatterTableBase_dtor_RangeFollowerInfo(&part18);
    BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = 0;
}
}   // namespace ns_BGSRangeFormationsSingleton_dtor

// @f4 0x140d47ee0
namespace ns_BGSSceneFillerSingleton_dtor {
struct Array
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct BGSSceneFillerSingleton
{
    void* unknown00;                    // 0x00
    Array SceneFillers;              // 0x08
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

// Tears down the owner's array and clears the singleton pointer BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton.
void BGSSceneFillerSingleton_dtor(BGSSceneFillerSingleton* owner)
{
    Array* items = &owner->SceneFillers;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = 0;
}
}   // namespace ns_BGSSceneFillerSingleton_dtor

// @f4 0x140d47f30
namespace ns_BSAudioInit_dtor {
// src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x18 and +0x20.  src: reasoned name
struct BSAudioInit {
    char unknown000[0x18];
    BSFixedString SystemName;
    char unknown019[0x7];
    Second MissingAssetSoundFile;

    void BSAudioInit_dtor();
};

void BSFixedString_dtor(Second* second);
void BSFixedString_dtor(BSFixedString* first);

// Tears the members down, last first.
void BSAudioInit::BSAudioInit_dtor()
{
    BSFixedString_dtor(&MissingAssetSoundFile);
    BSFixedString_dtor(&SystemName);
}
}   // namespace ns_BSAudioInit_dtor

// @f4 0x140d47f60
namespace ns_BSInputEnableManager_dtor {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class FixedStringArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~FixedStringArray() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                BSFixedString* e = (BSFixedString*)data;
                uint64_t i = n;
                do {
                    e->~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class PlainArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~PlainArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class CustomArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    void BSTArray_Clear_BSInputEnableLayer(bool flag) throw();
    ~CustomArray() throw()
    {
        BSTArray_Clear_BSInputEnableLayer(true);
    }
};

struct PartA { ~PartA() throw(); };
struct PartB { ~PartB() throw(); };
struct PartC { ~PartC() throw(); };

extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void BSTEventSource_InputEnableLayerDestroyedEvent_dtor(void* p) throw();
void BSTEventSource_OtherEventEnabledEvent_dtor(void* p) throw();
void BSTEventSource_UserEventEnabledEvent_dtor(void* p) throw();

struct BSInputEnableManager
{
    char pad00[8];
    char partC[0x58];                       // 0x08
    char partB[0x58];                       // 0x60
    char partA[0x78];                       // 0xb8
    PlainArray kLayers;             // 0x130
    CustomArray kLayerWrappers;           // 0x148
    FixedStringArray kDebugNames;       // 0x160

    void BSInputEnableManager_dtor();
};

void BSInputEnableManager::BSInputEnableManager_dtor()
{
    kDebugNames.~FixedStringArray();
    kLayerWrappers.~CustomArray();
    kLayers.~PlainArray();
    BSTEventSource_InputEnableLayerDestroyedEvent_dtor(partA);
    BSTEventSource_OtherEventEnabledEvent_dtor(partB);
    BSTEventSource_UserEventEnabledEvent_dtor(partC);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager = 0;
}
}   // namespace ns_BSInputEnableManager_dtor

// @f4 0x140d48060  bssystem/BSPackedTaskQueue.h:134
namespace ns_BSPackedTaskQueue_dtor {
void* memset_2(void* destination, int value, size_t size); // memset (the statically linked CRT copy)

struct BSPackedTaskQueue;
void BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(BSPackedTaskQueue* reader);

struct BSPackedTaskQueue
{
    virtual void unk00();
    virtual void Push();
    virtual void TryPush();
    virtual void Pop();
    virtual bool ReadLine(char* buffer); // slot 4

    void BSPackedTaskQueue_dtor(); // skip to the end
};

void BSPackedTaskQueue::BSPackedTaskQueue_dtor()
{
    {
        char buffer[0x80];
        memset_2(buffer, 0, sizeof(buffer));
        while (ReadLine(buffer))
        {
        }
    }
    BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(this);
}
}   // namespace ns_BSPackedTaskQueue_dtor

// @f4 0x140d480d0
namespace ns_ConsoleLog_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleLog_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        int value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        *reinterpret_cast<char**>((self + 0x8)) = 0;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog = 0;
        return;
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog = 0;
}
}   // namespace ns_ConsoleLog_dtor

// @f4 0x140d48140
namespace ns_HelpMessageManager_Data_dtor {
void BSFixedString_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_Data_dtor(char* self)
{
    BSFixedString_dtor((self + 0x18));
    BSFixedString_dtor((self + 0x10));
    BSFixedString_dtor((self + 0x8));
}
}   // namespace ns_HelpMessageManager_Data_dtor

// @f4 0x140d48170
namespace ns_MovementControllerActiveSetDescription_Description_dtor {
struct Description {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Description* obj);

void MovementControllerActiveSetDescription_Description_dtor(Description* obj)
{
    BSFixedString_dtor(reinterpret_cast<Description*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_MovementControllerActiveSetDescription_Description_dtor

// @f4 0x140d481b0
namespace ns_HUDSubtitleDisplayEvent_dtor {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDSubtitleDisplayEvent_dtor(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_HUDSubtitleDisplayEvent_dtor

// @f4 0x140d481e0
namespace ns_HelpMessageManager_dtor {
void BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor(char*);
extern char BSTEventSink_ControlsRemappedEvent_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_dtor(char* self)
{
    BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor((self + 0x20));
    *reinterpret_cast<char**>((self + 0x10)) = BSTEventSink_ControlsRemappedEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HelpMessageManager = 0;
}
}   // namespace ns_HelpMessageManager_dtor

// @f4 0x140d48220
namespace ns_BGSImpactManager_ImpactDebugDataManager_dtor {
struct ImpactDebugDataManager : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(ImpactDebugDataManager* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSImpactManager_ImpactDebugDataManager_dtor(ImpactDebugDataManager* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_dtor

// @f4 0x140d48260
namespace ns_InitGameDataThread_dtor {
void BSThread_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void InitGameDataThread_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x50));
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    BSThread_dtor(self);
}
}   // namespace ns_InitGameDataThread_dtor

// @f4 0x140d48280
namespace ns_LoadedSetForHighActorDescription_dtor {
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

extern "C" uint64_t BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorDescription;

void LoadedSetForHighActorDescription_dtor(void* param) {
    BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorDescription = 0;
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)param + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(param);
}
}   // namespace ns_LoadedSetForHighActorDescription_dtor

// @f4 0x140d482b0
namespace ns_LoadedSetForHighActorWithFlightDescription_dtor {
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

extern "C" uint64_t BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorWithFlightDescription;

void LoadedSetForHighActorWithFlightDescription_dtor(void* param) {
    BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorWithFlightDescription = 0;
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)param + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(param);
}
}   // namespace ns_LoadedSetForHighActorWithFlightDescription_dtor

// @f4 0x140d482e0
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

extern "C" uint64_t BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorDescription;

void LoadedSetForLowActorDescription_dtor(void* param) {
    BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorDescription = 0;
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)param + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(param);
}

// @f4 0x140d48310
namespace ns_LoadedSetForLowActorWithFlightDescription_dtor {
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

extern "C" uint64_t BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorWithFlightDescription;

void LoadedSetForLowActorWithFlightDescription_dtor(void* param) {
    BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorWithFlightDescription = 0;
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)param + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(param);
}
}   // namespace ns_LoadedSetForLowActorWithFlightDescription_dtor

// @f4 0x140d48340
namespace ns_LooksMenuEventHelper_dtor {
extern "C" void BSTEventSource_LooksMenuEvent_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
}

extern "C" void LooksMenuEventHelper_dtor(void* self)
{

    BSTEventSource_LooksMenuEvent_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = 0;
}
}   // namespace ns_LooksMenuEventHelper_dtor

// @f4 0x140d48380  game/ai/combat/Explosion.h:225
namespace ns_Explosion_Manager_dtor {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Manager {
    uint8_t pad0[0x10];
    PtrArr listData;
    PtrArr TransientRefA;
};

extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    BSTArrayBase_dtor((BSTArrayBase*)a);
    BSTArrayHeapAllocator_dtor(a);
}

void Explosion_Manager_dtor(Manager* apArg1)
{
    DestroyArr(&apArg1->TransientRefA);
    DestroyArr(&apArg1->listData);
    BSTSingletonSDMBase_pinstanceS_Explosion = 0;
}
}   // namespace ns_Explosion_Manager_dtor

// @f4 0x140d48400  game/ai/combat/Hazard.h:82
namespace ns_Hazard_Manager_dtor {
// Hazard_Manager_dtor: tears down the given object, the one BSTSingletonSDMBase_pinstanceS_Hazard points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Manager
{
    uint8_t unknown000[0x8];
    HeapArray listData;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_Hazard;

void Hazard_Manager_dtor(Manager* registry)
{
    registry->~Manager();
    BSTSingletonSDMBase_pinstanceS_Hazard = 0;
}
}   // namespace ns_Hazard_Manager_dtor

// @f4 0x140d48450  game/magic/NonActorMagicCaster.h:64
namespace ns_NonActorMagicCaster_Manager_dtor {
// NonActorMagicCaster_Manager_dtor: tears down the given object, the one BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Manager
{
    uint8_t unknown000[0x8];
    HeapArray listData;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

void NonActorMagicCaster_Manager_dtor(Manager* registry)
{
    registry->~Manager();
    BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = 0;
}
}   // namespace ns_NonActorMagicCaster_Manager_dtor

// @f4 0x140d484c0
// MovementControllerActiveSetDescription_dtor: runs BSTArray_dtor_MovementControllerActiveSetDescription_1024 on its part at +0x110, then BSTArray_dtor_MovementControllerActiveSetDescription_Description on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTArray_dtor_MovementControllerActiveSetDescription_1024();
};

struct MovementControllerActiveSetDescription {
    uint64_t unk00;  // 00
    uint64_t Arbiters_ExtendedBuffer_Core_Buffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    Inner part;  // 110

    void BSTArray_dtor_MovementControllerActiveSetDescription_Description();
    void MovementControllerActiveSetDescription_dtor();
};

void MovementControllerActiveSetDescription::MovementControllerActiveSetDescription_dtor()
{
    part.BSTArray_dtor_MovementControllerActiveSetDescription_1024();
    BSTArray_dtor_MovementControllerActiveSetDescription_Description();
}

// @f4 0x140d484f0
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

void MovementControllerLoadedSetDescription_dtor(void* self) {
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)self + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(self);
}

// @f4 0x140d48510
namespace ns_MovementControllerSetDescriptions_dtor {
void BSTArray_dtor_MovementControllerActiveSetDescription_Description(void* storage);
void BSTArray_dtor_MovementControllerActiveSetDescription_1024(void* storage);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* storage);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* storage);

struct StorageRegistry;
extern StorageRegistry* BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions;
extern void* BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorWithFlightDescription;
extern void* BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorWithFlightDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForNodeFollowingActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForDirectControlActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForPlannerDirectControlActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsWithTweenerActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenLandLowActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightLowActorDescription;
extern void* BSTSingletonExplicit_pInstanceS_ActiveSetForStaticPathDescription;

struct SmallStoragePair {
    uint8_t first[0x50];
    uint8_t second[0x110];

    void Clear(void*& active) {
        active = 0;
        BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(second);
        BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(first);
    }
};

template<size_t TailSize>
struct LargeStoragePair {
    uint8_t first[0x110];
    uint8_t second[TailSize];

    void Clear(void*& active) {
        active = 0;
        BSTArray_dtor_MovementControllerActiveSetDescription_1024(second);
        BSTArray_dtor_MovementControllerActiveSetDescription_Description(first);
    }
};

struct StorageRegistry {
    uint8_t unknown00[8];
    SmallStoragePair small[4];
    LargeStoragePair<0x538> group4;
    LargeStoragePair<0x510> group5;
    LargeStoragePair<0x530> group6;
    LargeStoragePair<0x530> group7;
    LargeStoragePair<0x528> group8;
    LargeStoragePair<0x518> group9;
    LargeStoragePair<0x510> group10;
    LargeStoragePair<0x510> group11;
    LargeStoragePair<0x520> group12;
    LargeStoragePair<0x518> group13;
    LargeStoragePair<0x518> group14;
    LargeStoragePair<0x538> group15;
    LargeStoragePair<0x538> group16;
    LargeStoragePair<0x518> group17;
    LargeStoragePair<0x518> group18;
    LargeStoragePair<0x510> group19;
    LargeStoragePair<0x510> group20;
    LargeStoragePair<0x410> group21;
    LargeStoragePair<0x410> group22;
    LargeStoragePair<0x410> group23;
};

// src: clears the active storage pointers and releases both containers of each group in reverse order.
void ReleaseStorageGroups(StorageRegistry* registry) {
    registry->group23.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForStaticPathDescription);
    registry->group22.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightLowActorDescription);
    registry->group21.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenLandLowActorDescription);
    registry->group20.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription);
    registry->group19.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription);
    registry->group18.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription);
    registry->group17.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription);
    registry->group16.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription);
    registry->group15.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription);
    registry->group14.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsWithTweenerActorDescription);
    registry->group13.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenControlsActorDescription);
    registry->group12.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForPlannerDirectControlActorDescription);
    registry->group11.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForDirectControlActorDescription);
    registry->group10.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForNodeFollowingActorDescription);
    registry->group9.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription);
    registry->group8.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription);
    registry->group7.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription);
    registry->group6.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription);
    registry->group5.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightActorDescription);
    registry->group4.Clear(BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenActorDescription);
    registry->small[3].Clear(BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorWithFlightDescription);
    registry->small[2].Clear(BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorDescription);
    registry->small[1].Clear(BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorWithFlightDescription);
    registry->small[0].Clear(BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorDescription);
    BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions = 0;
}
}   // namespace ns_MovementControllerSetDescriptions_dtor

// @f4 0x140d488d0
namespace ns_SubtitleManager_dtor {
struct SubtitleManager;

struct Member8_Object
{
	char data[0x20];
};

struct SubtitleManager
{
	char pad00[0x8];
	Member8_Object SubtitlePriorityArray;
	Member28_Object k28;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_SubtitleManager;
unsigned __int64 BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*);
unsigned __int64 BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void*);

void SubtitleManager_dtor(SubtitleManager* apThis)
{
	unsigned __int64 k282 = BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(&apThis->k28);
	unsigned __int64 v0 = k282;
	unsigned __int64 r1 = BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(&apThis->SubtitlePriorityArray);
	unsigned __int64 v1 = r1;
	BSTSingletonSDMBase_pinstanceS_SubtitleManager = 0;
}
}   // namespace ns_SubtitleManager_dtor

// @f4 0x140d48920  game/interface/UISaveLoadManager.h:48
namespace ns_UISaveLoadManager_dtor {
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, void* value, void* data) throw();
void BSScaleformExternalTexture_dtor(void* value) throw();

// src: community, Scaleform GFx::Value; the managed bit lives in bit 6 of the type.
class NiTexture;
struct BSScaleformExternalTexture
{
    ~BSScaleformExternalTexture() throw() { BSScaleformExternalTexture_dtor(this); }
    NiTexture* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    void* value;
};

struct Value
{
    ~Value() throw()
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, value);
            objectInterface = 0;
        }
        type = 0;
    }
    bool IsManaged() const { return ((type >> 6) & 1) == 1; }
    void* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    void* value;
};

extern class UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

struct Singleton
{
    ~Singleton() throw() { BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = 0; }
    void* unknown08;
};

// src: RTTI (class name)
class UISaveLoadManager : public Singleton
{
public:
    virtual ~UISaveLoadManager() throw();

    BSScaleformExternalTexture first;     // 0x10
    Value second;            // 0x28
};

UISaveLoadManager::~UISaveLoadManager() throw()
{
}
}   // namespace ns_UISaveLoadManager_dtor

// @f4 0x140d48980
namespace ns_VMInitThread_dtor {
extern "C" {
    void* imp_CloseHandle[];
    void BSThread_dtor(void* self);
}

struct VMInitThread {
    uint8_t unk00[0x50];
    void* WorkDoneEvent;
};

void VMInitThread_dtor(VMInitThread* self) {
    void* handle = self->WorkDoneEvent;
    typedef int32_t (__stdcall *CloseHandleFunc)(void*);
    CloseHandleFunc CloseHandle = (CloseHandleFunc)imp_CloseHandle[0];

    CloseHandle(handle);
    BSThread_dtor(self);
}
}   // namespace ns_VMInitThread_dtor

// @f4 0x140d489a0  game/ai/PlayerCharacter.h:488
namespace ns_PlayerCharacter_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* PlayerCharacter_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_PlayerCharacter_operator_new

// @f4 0x140d489f0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSParticleSystemManager_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSParticleSystemManager_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSParticleSystemManager_operator_assign

// @f4 0x140d48a30  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_SceneGraph_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_SceneGraph_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_SceneGraph_operator_assign

// @f4 0x140d48d10  game/misc/Main.cpp:7914
namespace ns_FindStartingWorld_operator_call {
extern "C" void BSFixedString_ctor(void* self);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);

struct Cls {
    void* unk00;
    void* unk08;
};

struct BSFixedString {
    void* data;
};

extern "C" uint32_t FindStartingWorld_operator_call(Cls* self, void* apForm)
{
    BSFixedString str;
    uint32_t result = 1;
    BSFixedString_ctor(&str);
    void** vtbl = *reinterpret_cast<void***>(apForm);
    const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0x1d0 / 8])(apForm);
    BSFixedString_operator_shl(&str, name);
    if (str.data == self->unk08) {
        self->unk00 = apForm;
        result = 0;
    }
    BSFixedString_dtor(&str);
    return result;
}
}   // namespace ns_FindStartingWorld_operator_call

// @f4 0x140d48d80  game/misc/Main.cpp:2910
namespace ns_MessageMenuCallback_operator_call {
void MessageMenuManager_DisableCurrentWarningContext(char*);
extern char* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MessageMenuCallback_operator_call(char* arg0, uint8_t acButtonPressed)
{
    if (acButtonPressed == 2) {
        char* value1 = BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
        MessageMenuManager_DisableCurrentWarningContext(value1);
    }
}
}   // namespace ns_MessageMenuCallback_operator_call

// @f4 0x140d48da0  game/misc/Main.cpp:1985
namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSetControllerFunctor_operator_call {
struct Object;
struct MovementControllerNPC;
struct Object3;
struct NiRefObject;

struct Object
{
    MovementControllerNPC* m0;
};

struct MovementControllerNPC
{
    virtual void* unk0(int);
    int uiRefCount;
    uint8_t padc[0x11c];
    unsigned char m128;
};

struct Object3
{
    virtual void unk0();
    virtual void RegisterInterface();
    virtual void* unk10();
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object4
{
    uint8_t pad0[0x20];
};

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
Object* Actor_QMovementControllerNPC(void*);
void* MovementControllerNPC_OnMoveToHigh(void*);

bool PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSetControllerFunctor_operator_call(void* apArg1, void* ahActor)
{
    Object4* spactor;
    spactor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &spactor);
    if (spactor != 0)
    {
        Object* result2 = Actor_QMovementControllerNPC(spactor);
        MovementControllerNPC* value4 = result2->m0;
        if (result2->m0 != 0)
        {
            void* value3 = result2->m0;
            _InterlockedIncrement((long*)&result2->m0->uiRefCount);
            value4 = (MovementControllerNPC*)value3;
        }
        if (value4 != 0)
        {
            MovementControllerNPC_OnMoveToHigh(value4);
            Object3* sub = (Object3*)&value4->m128;
            sub->unk10();
            if (_InterlockedDecrement((long*)&value4->uiRefCount) == 0)
            {
                value4->unk0(-1 + 2);
            }
        }
        NiRefObject* sub2 = (NiRefObject*)&spactor[1];
        long result6 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
        if ((result6 & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
    }
    return true;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSetControllerFunctor_operator_call

// @f4 0x140d48e40  game/misc/Main.cpp:2017
void MovementControllerNPC_OnMoveToNotHigh(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_operator_call(void* arg0, char* arg1)
{
    MovementControllerNPC_OnMoveToNotHigh(arg1);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x128));
    (*reinterpret_cast<void (***)(char*)>((arg1 + 0x128)))[2]((arg1 + 0x128));
    return 1;
}

// @f4 0x140d48ef0
namespace ns_Scaleform_GFx_CharEvent_default_ctor_closure {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Scaleform_GFx_CharEvent_default_ctor_closure(char* arg0)
{
    *((arg0 + 0x4)) = 0x0;
    *reinterpret_cast<uint32_t*>(arg0) = 0x1D;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0x0;
    *((arg0 + 0xC)) = 0x0;
}
}   // namespace ns_Scaleform_GFx_CharEvent_default_ctor_closure

// @f4 0x140d48f10
// Layout of the object this routine initializes.
struct InitObject {
    uint32_t kind;
    uint8_t state;
    uint32_t value;
    uint8_t flags;
    uint64_t handle;
};

// Initialize a freshly allocated object to its default state.
void Scaleform_GFx_GamePadAnalogEvent_default_ctor_closure(InitObject* self)
{
    uint8_t& state = self->state;
    state = 0;
    self->kind = 0x12;
    self->value = 0;
    self->flags = 0;
    self->handle = 0;
}

// @f4 0x140d48f30
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields4And0And8AndCAnd10And14(uint8_t* fields) {
    fields[4] = 0x0;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    fields[12] = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    fields[20] = 0;
}

// @f4 0x140d48f50
namespace ns_BSScrapHeapQueueElem_BSPackedTask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScrapHeapQueueElem_BSPackedTask_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScrapHeapQueueElem_BSPackedTask_scalar_deleting_dtor

// @f4 0x140d48fa0
namespace ns_BSTCommonMessageQueue_BSPackedTask_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTCommonMessageQueue_BSPackedTask_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTCommonMessageQueue_BSPackedTask_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_scalar_deleting_dtor

// @f4 0x140d48ff0
namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTCommonScrapHeapMessageQueue_BSPackedTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_scalar_deleting_dtor

// @f4 0x140d49050
namespace ns_BSTEventSink_BGSCollisionSoundEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCollisionSoundEvent;

// src: RTTI (BSTEventSink<BGSCollisionSoundEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSCollisionSoundEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCollisionSoundEvent>::BSTEventSink_BGSCollisionSoundEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSCollisionSoundEvent_scalar_deleting_dtor

// @f4 0x140d490a0
namespace ns_BSTEventSink_BGSCombatImpactEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCombatImpactEvent;

// src: RTTI (BSTEventSink<BGSCombatImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSCombatImpactEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCombatImpactEvent>::BSTEventSink_BGSCombatImpactEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSCombatImpactEvent_scalar_deleting_dtor

// @f4 0x140d490f0
namespace ns_BSTEventSink_BGSFootstepEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSFootstepEvent;

// src: RTTI (BSTEventSink<BGSFootstepEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSFootstepEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSFootstepEvent>::BSTEventSink_BGSFootstepEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSFootstepEvent_scalar_deleting_dtor

// @f4 0x140d49140
namespace ns_BSTEventSink_TESSleepStartEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStartEvent;

// src: RTTI (BSTEventSink<TESSleepStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESSleepStartEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStartEvent>::BSTEventSink_TESSleepStartEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESSleepStartEvent_scalar_deleting_dtor

// @f4 0x140d49190
namespace ns_BSTEventSink_TESSleepStopEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStopEvent;

// src: RTTI (BSTEventSink<TESSleepStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESSleepStopEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStopEvent>::BSTEventSink_TESSleepStopEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESSleepStopEvent_scalar_deleting_dtor

// @f4 0x140d491e0
namespace ns_BSTEventSink_TESWaitStartEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStartEvent;

// src: RTTI (BSTEventSink<TESWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESWaitStartEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStartEvent>::BSTEventSink_TESWaitStartEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESWaitStartEvent_scalar_deleting_dtor

// @f4 0x140d49230
namespace ns_BSTEventSink_TESWaitStopEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStopEvent;

// src: RTTI (BSTEventSink<TESWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESWaitStopEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStopEvent>::BSTEventSink_TESWaitStopEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESWaitStopEvent_scalar_deleting_dtor

// @f4 0x140d49280
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDSubtitleDisplayEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class HUDSubtitleDisplayEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VHUDSubtitleDisplayEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDSubtitleDisplayEvent

// @f4 0x140d492d0
namespace ns_BSTMessageQueue_BSPackedTask_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTMessageQueue_BSPackedTask_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTMessageQueue_BSPackedTask_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTMessageQueue_BSPackedTask_scalar_deleting_dtor

// @f4 0x140d49320
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSInputEnableLayer {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
int BSInputEnableLayer_DecRef(void*, int);

Object* BSTSmartPointer_scalar_deleting_dtor_BSInputEnableLayer(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    if (apArg1->m0 != 0 && (BSInputEnableLayer_DecRef(apArg1->m0, apArg2)) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSInputEnableLayer

// @f4 0x140d493c0
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_HUDSubtitleDisplayEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_scalar_deleting_dtor

// @f4 0x140d49420
namespace ns_SettingT_RegSettingCollection_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void Add();
    virtual void* Remove(void*);
};

extern Object2* SettingT_RegSettingCollection_pCollection;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char SettingT_RegSettingCollection_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* SettingT_RegSettingCollection_InitCollection(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* Setting_dtor(void*);

void* SettingT_RegSettingCollection_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = SettingT_RegSettingCollection_vftable;
    SettingT_RegSettingCollection_InitCollection(apArg1, apArg2);
    SettingT_RegSettingCollection_pCollection->Remove(apArg1);
    Setting_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_SettingT_RegSettingCollection_scalar_deleting_dtor

// @f4 0x140d494a0
namespace ns_ActorEquipManager_scalar_deleting_dtor {
extern "C" void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

extern "C" void* ActorEquipManager_scalar_deleting_dtor(void* self, uint32_t flags)
{
    BSTEventSource_ActorEquipManagerEvent_Event_dtor(static_cast<uint8_t*>(self) + 8);
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_ActorEquipManager_scalar_deleting_dtor

// @f4 0x140d49510
namespace ns_AnimationObjects_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AnimationObjects_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationObjects_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AnimationObjects_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AnimationObjects_scalar_deleting_dtor

// @f4 0x140d49570
namespace ns_AttractionObjectLOSManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AttractionObjectLOSManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AttractionObjectLOSManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AttractionObjectLOSManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AttractionObjectLOSManager_scalar_deleting_dtor

// @f4 0x140d495d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSAIOperationsMeter_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140d49620
namespace ns_BGSDecalManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDecalManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDecalManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSDecalManager_scalar_deleting_dtor

// @f4 0x140d49680
namespace ns_BGSDismembermentManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDismembermentManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDismembermentManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDismembermentManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSDismembermentManager_scalar_deleting_dtor

// @f4 0x140d496e0
namespace ns_BGSGrassManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSGrassManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSGrassManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSGrassManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSGrassManager_scalar_deleting_dtor

// @f4 0x140d49740
namespace ns_BGSImpactManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSImpactManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSImpactManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSImpactManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSImpactManager_scalar_deleting_dtor

// @f4 0x140d497a0
namespace ns_BGSInventoryInterface_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSInventoryInterface_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSInventoryInterface_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSInventoryInterface_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSInventoryInterface_scalar_deleting_dtor

// @f4 0x140d49800
namespace ns_BGSRangeFormationsSingleton_scalar_deleting_dtor {
extern "C" void BSTScatterTableBase_dtor_RangeLeaderInfo(void* self);
extern "C" void BSTScatterTableBase_dtor_RangeFollowerInfo(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void* BGSRangeFormationsSingleton_scalar_deleting_dtor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_RangeLeaderInfo(p + 0x48);
    BSTScatterTableBase_dtor_RangeFollowerInfo(p + 0x18);
    BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSRangeFormationsSingleton_scalar_deleting_dtor

// @f4 0x140d49870
namespace ns_BGSSceneFillerSingleton_scalar_deleting_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct BGSSceneFillerSingleton {
    void* unk00;
    ItemArray items;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

BGSSceneFillerSingleton* BGSSceneFillerSingleton_scalar_deleting_dtor(BGSSceneFillerSingleton* object, int flags)
{
    object->items.Destroy();
    BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = 0;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_BGSSceneFillerSingleton_scalar_deleting_dtor

// @f4 0x140d49900
namespace ns_BSFaceGenManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSFaceGenManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFaceGenManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSFaceGenManager_scalar_deleting_dtor

// @f4 0x140d49960
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSGFxEventBuffer_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140d499b0
namespace ns_BSInputDeviceManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSInputDeviceManager_dtor(void*, int);

void* BSInputDeviceManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSInputDeviceManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSInputDeviceManager_scalar_deleting_dtor

// @f4 0x140d49a10
namespace ns_BSInputEnableManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSInputEnableManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSInputEnableManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSInputEnableManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSInputEnableManager_scalar_deleting_dtor

// @f4 0x140d49a70
namespace ns_BSMaterialManager_scalar_deleting_dtor {
struct MemoryManager;
struct BSMaterialManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSMaterialManager_dtor(BSMaterialManager* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSMaterialManager
{
    BSMaterialManager* BSMaterialManager_scalar_deleting_dtor(uint32_t flags);
};

BSMaterialManager* BSMaterialManager::BSMaterialManager_scalar_deleting_dtor(uint32_t flags)
{
    BSMaterialManager_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSMaterialManager_scalar_deleting_dtor

// @f4 0x140d49ad0
namespace ns_BSResourceReloadManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResourceReloadManager_dtor(void*, int);

void* BSResourceReloadManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResourceReloadManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResourceReloadManager_scalar_deleting_dtor

// @f4 0x140d49b30
namespace ns_BSThreadStagesManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThreadStagesManager_dtor(void*, int);

void* BSThreadStagesManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSThreadStagesManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSThreadStagesManager_scalar_deleting_dtor

// @f4 0x140d49b90
namespace ns_BSTreeManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTreeManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTreeManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTreeManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTreeManager_scalar_deleting_dtor

// @f4 0x140d49bf0
namespace ns_BackgroundScreenModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BackgroundScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BackgroundScreenModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BackgroundScreenModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BackgroundScreenModel_scalar_deleting_dtor

// @f4 0x140d49c50
namespace ns_Calendar_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Calendar_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Calendar_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Calendar_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Calendar_scalar_deleting_dtor

// @f4 0x140d49cb0
namespace ns_CharacterCollisionMessagePlayerAdapter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PositionPlayerEvent;

// src: RTTI (BSTEventSink<PositionPlayerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* CharacterCollisionMessagePlayerAdapter_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PositionPlayerEvent>::CharacterCollisionMessagePlayerAdapter_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CharacterCollisionMessagePlayerAdapter_scalar_deleting_dtor

// @f4 0x140d49d00
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140d49d60
namespace ns_ConsoleLog_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ConsoleLog_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleLog_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ConsoleLog_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ConsoleLog_scalar_deleting_dtor

// @f4 0x140d49dc0
namespace ns_ControlMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ControlMap_dtor(void*, int);

void* ControlMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ControlMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ControlMap_scalar_deleting_dtor

// @f4 0x140d49e20
namespace ns_HelpMessageManager_Data_scalar_deleting_dtor {
struct Data;

struct Data
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* HelpMessageManager_Data_scalar_deleting_dtor(Data* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HelpMessageManager_Data_scalar_deleting_dtor

// @f4 0x140d49e90
namespace ns_MovementControllerActiveSetDescription_Description_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementControllerActiveSetDescription_Description_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementControllerActiveSetDescription_Description_scalar_deleting_dtor

// @f4 0x140d49f00
namespace ns_DoorObstacleAdapter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESOpenCloseEvent;

// src: RTTI (BSTEventSink<TESOpenCloseEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* DoorObstacleAdapter_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESOpenCloseEvent>::DoorObstacleAdapter_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_DoorObstacleAdapter_scalar_deleting_dtor

// @f4 0x140d49f50
namespace ns_DynamicNavmesh_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_dtor(void*, int);

void* DynamicNavmesh_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DynamicNavmesh_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DynamicNavmesh_scalar_deleting_dtor

// @f4 0x140d49fb0
namespace ns_FileFinder_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void FileFinder_dtor(void*, int);

void* FileFinder_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FileFinder_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_FileFinder_scalar_deleting_dtor

// @f4 0x140d4a010
namespace ns_HelpMessageManager_scalar_deleting_dtor {
struct HelpMessageManager;

struct HelpMessageManager
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_ControlsRemappedEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
void* BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* HelpMessageManager_scalar_deleting_dtor(HelpMessageManager* apArg1, int apArg2)
{
    BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor(&apArg1->m20, apArg2);
    apArg1->m10 = BSTEventSink_ControlsRemappedEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HelpMessageManager = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HelpMessageManager_scalar_deleting_dtor

// @f4 0x140d4a080
namespace ns_IMovementControllerNPCFunctor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IMovementControllerNPCFunctor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IMovementControllerNPCFunctor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMovementControllerNPCFunctor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IMovementControllerNPCFunctor_scalar_deleting_dtor

// @f4 0x140d4a0e0
namespace ns_BSTreeManager_IQueryCullingCamera_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIQueryCullingCamera@BSTreeManager@@)
namespace BSTreeManager {
    class IQueryCullingCamera {
    public:
        virtual ~IQueryCullingCamera() {}
    };
}

// src: RTTI (slot 0 of BSTreeManager::IQueryCullingCamera's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTreeManager::IQueryCullingCamera* object, unsigned int flags)
{
    object->BSTreeManager::IQueryCullingCamera::~IQueryCullingCamera();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTreeManager_IQueryCullingCamera_scalar_deleting_dtor

// @f4 0x140d4a130
namespace ns_InitGameDataThread_scalar_deleting_dtor {
struct InitGameDataThread;

struct InitGameDataThread
{
    uint8_t pad0[0x50];
    void* WorkDone; // +0x50
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* InitGameDataThread_scalar_deleting_dtor(InitGameDataThread* apArg1, int apArg2)
{
    CloseHandle(apArg1->WorkDone);
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_InitGameDataThread_scalar_deleting_dtor

// @f4 0x140d4a1a0
namespace ns_LooksMenuEventHelper_scalar_deleting_dtor {
extern "C" void BSTEventSource_LooksMenuEvent_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;

extern "C" void* LooksMenuEventHelper_scalar_deleting_dtor(void* self, uint32_t flags)
{
    BSTEventSource_LooksMenuEvent_dtor(static_cast<uint8_t*>(self) + 8);
    BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_LooksMenuEventHelper_scalar_deleting_dtor

// @f4 0x140d4a210
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Main_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Main_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Main_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140d4a270
namespace ns_MainCullingCamera_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char BSTreeManager_IQueryCullingCamera_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_MainCullingCamera;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MainCullingCamera_scalar_deleting_dtor(char* arg0, uint8_t arg1)
{
    BSTSingletonSDMBase_pinstanceS_MainCullingCamera = 0;
    *reinterpret_cast<char**>(arg0) = BSTreeManager_IQueryCullingCamera_vftable;
    if ((arg1 & 1) != 0) {
        int value1 = MemoryManager_Instance_uiinitFence;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace ns_MainCullingCamera_scalar_deleting_dtor

// @f4 0x140d4a2d0
namespace ns_Explosion_Manager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Explosion_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Explosion_Manager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Explosion_Manager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Explosion_Manager_scalar_deleting_dtor

// @f4 0x140d4a330
namespace ns_Hazard_Manager_scalar_deleting_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Manager {
    uint64_t unk00;
    ItemArray listData;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t BSTSingletonSDMBase_pinstanceS_Hazard;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

Manager* Hazard_Manager_scalar_deleting_dtor(Manager* object, int flags)
{
    object->listData.Destroy();
    BSTSingletonSDMBase_pinstanceS_Hazard = 0;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_Hazard_Manager_scalar_deleting_dtor

// @f4 0x140d4a3c0
namespace ns_NonActorMagicCaster_Manager_scalar_deleting_dtor {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct ArrayHolder : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Manager {
    void* unk00;
    ArrayHolder listData;
};

Manager* NonActorMagicCaster_Manager_scalar_deleting_dtor(Manager* owner, int flags)
{
    owner->listData.Destroy();

    BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = 0;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(owner, false);
    }

    return owner;
}
}   // namespace ns_NonActorMagicCaster_Manager_scalar_deleting_dtor

// @f4 0x140d4a450
namespace ns_Projectile_Manager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Projectile_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Projectile_Manager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Projectile_Manager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Projectile_Manager_scalar_deleting_dtor

// @f4 0x140d4a4b0
namespace ns_MenuControls_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MenuControls_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MenuControls_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MenuControls_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MenuControls_scalar_deleting_dtor

// @f4 0x140d4a510
namespace ns_MessageMenuCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* MessageMenuCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::MessageMenuCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MessageMenuCallback_scalar_deleting_dtor

// @f4 0x140d4a560
namespace ns_MessageMenuManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MessageMenuManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MessageMenuManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MessageMenuManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MessageMenuManager_scalar_deleting_dtor

// @f4 0x140d4a5c0
namespace ns_MovementAvoidBoxEventAdapter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PositionPlayerEvent;

// src: RTTI (BSTEventSink<PositionPlayerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* MovementAvoidBoxEventAdapter_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PositionPlayerEvent>::MovementAvoidBoxEventAdapter_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementAvoidBoxEventAdapter_scalar_deleting_dtor

// @f4 0x140d4a610
namespace ns_MovementAvoidBoxManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAvoidBoxManager_dtor(void*, int);

void* MovementAvoidBoxManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementAvoidBoxManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MovementAvoidBoxManager_scalar_deleting_dtor

// @f4 0x140d4a670
namespace ns_MovementControllerSetDescriptions_scalar_deleting_dtor {
extern void MovementControllerSetDescriptions_dtor(void *thisPtr);                          // MovementControllerSetDescriptions::~MovementControllerSetDescriptions  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);     // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager initFence

// MovementControllerSetDescriptions::`scalar deleting destructor'  // src: PDB 1.10.155
void *MovementControllerSetDescriptions_scalar_deleting_dtor(void *thisPtr, int shouldDeallocate)
{
    MovementControllerSetDescriptions_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace ns_MovementControllerSetDescriptions_scalar_deleting_dtor

// @f4 0x140d4a6d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementNavmeshBoundsManager_dtor(void*, int);

void* MovementNavmeshBoundsManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementNavmeshBoundsManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140d4a730
namespace ns_NavMeshObstacleManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NavMeshObstacleManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshObstacleManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshObstacleManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NavMeshObstacleManager_scalar_deleting_dtor

// @f4 0x140d4a790
namespace ns_PathManagerPositionPlayerAdapter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;


// src: RTTI (.?AV?$BSTEventSink@UPositionPlayerEvent@@@@)
template <>
class BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStartEvent@@@@)
template <>
class BSTEventSink<TESSleepStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStopEvent@@@@)
template <>
class BSTEventSink<TESSleepStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStartEvent@@@@)
template <>
class BSTEventSink<TESWaitStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStopEvent@@@@)
template <>
class BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPathManagerPositionPlayerAdapter@@ and its base classes, in vtable order)
class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>, public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~PathManagerPositionPlayerAdapter() {}
};

// src: RTTI (slot 0 of PathManagerPositionPlayerAdapter's vtable: its scalar deleting destructor, written out). Runs the destructor chain, which
// only restores the five base vtables, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PathManagerPositionPlayerAdapter* object, unsigned int flags)
{
    object->PathManagerPositionPlayerAdapter::~PathManagerPositionPlayerAdapter();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_scalar_deleting_dtor

// @f4 0x140d4a810
namespace ns_PipboyDataManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyDataManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyDataManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyDataManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PipboyDataManager_scalar_deleting_dtor

// @f4 0x140d4a870
namespace ns_PlayerSleepWaitMovementControllerAdapter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPositionPlayerEvent@@@@)
template <>
class BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStartEvent@@@@)
template <>
class BSTEventSink<TESSleepStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStopEvent@@@@)
template <>
class BSTEventSink<TESSleepStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStartEvent@@@@)
template <>
class BSTEventSink<TESWaitStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStopEvent@@@@)
template <>
class BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPlayerSleepWaitMovementControllerAdapter@@ and its base classes, in vtable order)
class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~PlayerSleepWaitMovementControllerAdapter() {}
};

// src: RTTI (slot 0 of PlayerSleepWaitMovementControllerAdapter's vtable: its scalar deleting destructor, written out). Runs the destructor chain, which
// only restores the five base vtables, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerSleepWaitMovementControllerAdapter* object, unsigned int flags)
{
    object->PlayerSleepWaitMovementControllerAdapter::~PlayerSleepWaitMovementControllerAdapter();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_scalar_deleting_dtor

// @f4 0x140d4a8f0
namespace ns_RegSettingCollection_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void SettingCollectionList_Setting_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RegSettingCollection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    SettingCollectionList_Setting_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_RegSettingCollection_scalar_deleting_dtor

// @f4 0x140d4a950
namespace ns_SubtitleInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* SubtitleInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_SubtitleInfo_scalar_deleting_dtor

// @f4 0x140d4a9b0
namespace ns_SubtitleManager_scalar_deleting_dtor {
struct SubtitleManager;

struct SubtitleManager
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    unsigned char m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
void* BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void*);
void* BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SubtitleManager_scalar_deleting_dtor(SubtitleManager* apArg1, int apArg2)
{
    BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(&apArg1->m28, apArg2);
    BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(&apArg1->m8);
    BSTSingletonSDMBase_pinstanceS_SubtitleManager = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_SubtitleManager_scalar_deleting_dtor

// @f4 0x140d4aa20
namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementControllerNPCFunctor_dtor(void* object);

namespace PlayerSleepWaitMovementControllerAdapter
{
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor, vtable slot 0 is its scalar deleting destructor)
	class SwitchToUnloadedSetControllerFunctor
	{
	public:
		virtual ~SwitchToUnloadedSetControllerFunctor() { IMovementControllerNPCFunctor_dtor(this); }

		void* PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_deleting_dtor(unsigned int flags);
	};

	void* SwitchToUnloadedSetControllerFunctor::PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_deleting_dtor(unsigned int flags)
	{
		this->SwitchToUnloadedSetControllerFunctor::~SwitchToUnloadedSetControllerFunctor();
		if (flags & 1) {
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
		}
		return this;
	}
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_deleting_dtor

// @f4 0x140d4aa80
namespace ns_TESPageCache_scalar_deleting_dtor {
struct MemoryManager;
struct TESPageCache;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void TESPageCache_dtor(TESPageCache* function);

struct TESPageCache
{
    TESPageCache* TESPageCache_scalar_deleting_dtor(uint32_t deleteFlags);
};

TESPageCache* TESPageCache::TESPageCache_scalar_deleting_dtor(uint32_t deleteFlags)
{
    TESPageCache_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_TESPageCache_scalar_deleting_dtor

// @f4 0x140d4aae0
namespace ns_UI3DSceneManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void UI3DSceneManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* UI3DSceneManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    UI3DSceneManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_UI3DSceneManager_scalar_deleting_dtor

// @f4 0x140d4ab40
namespace ns_UIMessageQueue_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UIMessageQueue_dtor(void*, int);

void* UIMessageQueue_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    UIMessageQueue_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_UIMessageQueue_scalar_deleting_dtor

// @f4 0x140d4aba0
namespace ns_UISaveLoadManager_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const UISaveLoadManager_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};


class UISaveLoadManager;
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

class UISaveLoadManager
{
public:
    void* Destroy(unsigned int flags);

private:
    const void* const* managerVtable;
    uint64_t singletonBase;
    BSScaleformExternalTexture ScreenshotTexture;
    Scaleform::GFx::Value SaveLoadEntryList;
};

// src: PC_PDB_2019 0x140d4aba0 (UISaveLoadManager scalar deleting destructor)
void* UISaveLoadManager::Destroy(unsigned int flags)
{
    managerVtable = UISaveLoadManager_vftable;
    SaveLoadEntryList.Reset();
    ScreenshotTexture.~BSScaleformExternalTexture();
    BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = 0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_UISaveLoadManager_scalar_deleting_dtor

// @f4 0x140d4ac50
namespace ns_VMInitThread_scalar_deleting_dtor {
typedef void* Handle;
extern "C" __declspec(dllimport) int CloseHandle(Handle handle);


struct ThreadState
{
    const void* vtable;
    CriticalSection handleLock;
    Handle threadHandle;
    uint32_t threadId;
    uint32_t affinityMask;
    const char* name;
    bool running;
};

struct VMInitThread : ThreadState
{
    Handle wakeEvent;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSThread_dtor(ThreadState* thread);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

VMInitThread* VMInitThread_scalar_deleting_dtor(VMInitThread* worker, uint32_t deleteFlags)
{
    CloseHandle(worker->wakeEvent);
    BSThread_dtor(worker);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, worker, false);
    }
    return worker;
}
}   // namespace ns_VMInitThread_scalar_deleting_dtor

// @f4 0x140d4ace0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Add

// @f4 0x140d4ad40  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Add

// @f4 0x140d4ada0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_Add {
// BSTPoint2<int,BSTPointDefaultOps<int>>
struct BSTPoint2IntBSTPointDefaultOpsInt {
    BSTPoint2IntBSTPointDefaultOpsInt(const BSTPoint2IntBSTPointDefaultOpsInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTPoint2IntBSTPointDefaultOpsInt& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::Add(const BSTPoint2IntBSTPointDefaultOpsInt& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTPoint2IntBSTPointDefaultOpsInt));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTPoint2IntBSTPointDefaultOpsInt*>(data)[index]) BSTPoint2IntBSTPointDefaultOpsInt(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_Add

// @f4 0x140d4ae10  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_Main {
void* BSTObjectArena_Reserve_BSPointerHandle_Actor(void*, void*);

int BSTObjectArena_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_Main(void* apArg1, void* amValue)
{
    void* result = BSTObjectArena_Reserve_BSPointerHandle_Actor(apArg1, amValue);
    if (result != 0)
    {
        *(int*)result = *(int*)amValue;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_Main

// @f4 0x140d4ae40  bscore/BSTObjectArena.h:176
void* BSTObjectArena_Reserve_BSPointerHandle_Actor(void*, void*);

int BSTObjectArena_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_Main_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_BSPointerHandle_Actor(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}

// @f4 0x140d4ae90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSFootstepEvent {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSFootstepEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSFootstepEvent
