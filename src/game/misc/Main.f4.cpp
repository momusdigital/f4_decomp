// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdlib.h>
#include <string.h>
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include <windows.h>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/NiFrustum.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSTSingletonImplicit.h"
#include "ActorValue.h"
#include "NiAVObject.h"
#include "BSFixedString.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTOptional.h"
#include "shared/BSTValueEvent.h"
#include "types/PositionPlayerEvent.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSLocation.h"
#include "types/BSAudioManager.h"
#include "types/BGSTerrainManager.h"
#include "types/BSFogProperty.h"
#include "types/NiCamera.h"
#include "types/UI.h"
#include "types/ScrapHeap.h"
#include "types/PlayerRegionState.h"
#include "types/ShadowSceneNode.h"
#include "types/HUDSubtitleDisplayEvent.h"

// @f4 0x140d36e50  game/misc/Main.cpp:10141
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Main_Shutdown {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

class VBase {
public:
    virtual ~VBase() {}
};

class MainInstance : public VBase {
public:
    uint8_t pad_08[0x20];
    bool bActive;
};

class TES : public VBase {
public:
    uint8_t pad_08[0x90];
    void* pSky;
};

class BSTaskletManager {
public:
    virtual void Slot0();
    virtual void SetTaskletThreadPriority();
    virtual void ShutdownAllTasks();
};

class BSGameStreamUtility {
public:
    virtual void Slot0();
    virtual void IsChunkInstalled();
    virtual void doInitialize();
    virtual void doDestroy();
};

class SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~SimpleArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class ArraySingleton {
public:
    void* pUnk00;
    SimpleArray items;
};

class INIPrefAccess : public SettingT<INIPrefSettingCollection> {
public:
    static __forceinline void WritePrefs() {
        InitCollection();
        INIPrefSettingCollection* pSrc = pCollection;
        InitCollection();
        const char* pName = pSrc->pSettingFile;
        INIPrefSettingCollection* pDst = pCollection;
        if (pName) {
            if (pName != pDst->pSettingFile)
                strcpy_s(pDst->pSettingFile, 0x104, pName);
        } else {
            pDst->pSettingFile[0] = 0;
        }
        if (pDst->Open(true)) {
            (pDst);
            // WriteSettings is protected on SettingCollection; call via helper
            WriteProtected(pDst);
            pDst->Close();
        }
    }
    struct CollectionAccess : public SettingCollection<Setting> {
        static __forceinline void CallWrite(SettingCollection<Setting>* p) {
            static_cast<CollectionAccess*>(p)->WriteSettings();
        }
    };
    static __forceinline void WriteProtected(SettingCollection<Setting>* p) {
        CollectionAccess::CallWrite(p);
    }
};

class GameSettingAccess : public SettingT<GameSettingCollection> {
public:
    static __forceinline void ClearSettings() {
        InitCollection();
        pCollection->Clear();
    }
};

static __forceinline void ReleaseNiRef(NiRefObject*& apPtr) {
    NiRefObject* p = apPtr;
    if (p) {
        apPtr = 0;
        p->DecRefCount();
    }
}

struct ScopedMemContext {
    uint32_t uiPrev;
    __forceinline ScopedMemContext(uint32_t auiCtx) { uiPrev = etMemContextS; etMemContextS = auiCtx; }
    __forceinline ~ScopedMemContext() { etMemContextS = uiPrev; }
};

class Main {
public:
    static void Shutdown();
};

extern MainInstance* appMain;
extern void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
extern void* pIOManager_2;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern uint8_t BSPathManager_QInstance_instance;
extern "C" void atexit_BSPathManager_QInstance_instance();
extern void* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern uint8_t TaskQueueInterface_bActive;
extern void* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
extern VBase* BSTSingletonSDMBase_pinstanceS_VATS;
extern VBase* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_Projectile;
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
extern ArraySingleton* BSTSingletonSDMBase_pinstanceS_Hazard;
extern VBase* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern NiRefObject* Main_spMenuRoot;
extern NiRefObject* Main_sp3DMenuRoot;
extern TES* tes_2;
extern VBase* Sky_pInstance;
extern VBase* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern NiRefObject* BSParticleSystemManager_spInstance;
extern VBase* BSTSingletonSDMBase_pinstanceS_GameVM;
extern VBase* BSTSingletonSDMBase_pinstanceS_Pathing;
extern VBase* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
extern ArraySingleton* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern void* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
extern VBase* BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;
extern VBase* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;
extern void* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;
extern void* BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions;
extern VBase* BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager;
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
extern VBase* BSTSingletonSDMBase_pinstanceS_MainCullingCamera;
extern void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* FileFinder_pFinder;
extern VBase* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;
extern void* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern VBase* BSTSingletonSDMBase_pinstanceS_ActorMediator;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern VBase* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern VBase* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern uint8_t BSGraphics_gRenderer;
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern ArraySingleton* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;

void BSCompanionAutodiscover_KillSDM();
void BSSocket_KillSDM();
void PipboyCompanionService_KillSDM();
void BSPlatform_BSBethesdaPlatform_KillSDM();
void DeferredDeleter_EnableDeferredDeleter(bool);
void DeferredDeleter_DeleteAll();
void IOManager_Pause(void*);
void ModelLoader_Shutdown(void*);
void IOManager_Shutdown(void*);
void VatsEffectControl_Disable(bool);
void Main_ShutdownTextureUpdate();
void* BSPathManager_ctor(void*);
void BSPathManager_CancelCurrentPathsAndPause(void*);
void DynamicNavmesh_dtor(void*);
void FaceEmotionalIdles_KillVATSFaceIdles();
void FaceEmotionalIdles_KillSDM();
void NonMorphFaceManagement_KillSDM();
void EyeTrackingService_KillSDM();
void PendingHeadTrackQueue_KillSDM();
void* BSTSingletonImplicit_StageEventSource_QInstance();
void BSTEventSource_MainStatus_StageEvent_Notify(void*, void*);
void TESTrackedEvents_KillSDM();
void MiscStatManager_KillSDM();
void WorldCameraMode_ReturnAllToNormal();
void WorldCameraMode_KillSDM();
void JobListManager_Kill();
void AttractionObjectLOSManager_dtor(void*);
void* BSGameStreamUtility_QInstance();
void DetectionManager_Destroy();
void VatsEffectControl_KillSDM();
void BGSScene_KillSDM();
void BGSMoviePlayer_Destroy();
void Projectile_Manager_dtor(void*);
void Explosion_Manager_dtor(void*);
void DestructibleObjectMapManager_KillSDM();
void AttachMapManager_KillSDM();
void TESTopicInfo_KillSDM();
void BGSRefAlias_KillSDM();
void BGSKeyword_KillSDM();
void BreakableFXManager_KillSDM();
void ProcessLists_DetachTempEffects(void*, bool);
void ScreenSplatter_Shutdown();
void BSImagespaceShaderLensFlare_ShutdownLensFlare();
void RadioManager_KillSDM();
void BGSAudioMonitors_KillSDM();
void TESAudio_KillSDM();
void BSAudioManager_Shutdown(void*);
void* BSAudioManager_QInstance();
void BGSAcousticSpaceListener_KillSDM();
void NiAVObject_AttachParent(void*, void*);
void Main_Shutdown_UI_Systems();
void GameVM_BeginShutdown(void*);
void BGSPerk_Kill();
void CellAttachDetachEventSource_UnregisterSink(void*);
void BSMTAManager_KillSDM();
void BSDynamicObjectQueryManager_KillSDM();
void LoadedAreaBound_KillSDM();
void BGSTerrainManager_DeallocateStaticNodes();
void BGSInventoryInterface_dtor(void*);
void BGSDecalManager_dtor(void*);
void BGSDismembermentManager_dtor(void*);
void Calendar_dtor(void*);
void MovementAvoidBoxManager_dtor(void*);
void MovementNavmeshBoundsManager_dtor(void*);
void MovementControllerSetDescriptions_dtor(void*);
void Actor_MessageMapKillSDM();
void NavMeshObstacleManager_dtor(void*);
void BSPathManager_Release(void*);
void BSFaceGenManager_dtor(void*);
void CombatManager_dtor(void*);
void BGSDynamicPersistenceManager_Destroy();
void* BSTaskletManager_QInstance();
void BSTreeManager_dtor(void*);
void BGSLoadedReferenceCollection_Destroy();
void EffectSettingCollection_Reset();
void BGSGrassManager_dtor(void*);
void TESObjectLAND_KillStatics();
void BSTempEffectWeaponBlood_ClearAllEffects();
void Rumble_KillSDM();
void ControlMap_dtor(void*);
void BSInputEnableManager_dtor(void*);
void BGSTerrainManager_KillSDM();
void TESModelDB_KillSDM();
void BSStaticTriShapeDB_KillSDM();
void BSShaderSDM_KillSDM();
void BSBatchRenderer_KillSDM();
void BSProceduralLightningController_KillSDM();
void BSCullingGroup_KillSDM();
void BSTextureArray_KillSDM();
void FileFinder_dtor(void*);
void AppResourceCaching_KillSDM();
void AppResourceLoaders_KillSDM();
void BSFaceGenDB_KillSDM();
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*);
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void*);
void BGSPackageProcedureSDM_KillSDM();
void AnimationObjects_dtor(void*);
void BGSAnimationSystemUtils_KillSDM();
void AnimationSystemUtils_KillSDM();
void BSMusicManager_KillSDM();
void BSAudioManager_KillSDM();
void LipSynchAnimDB_KillSDM();
void BGSTerrainVisibilityDataDB_KillSDM();
void TESTopic_KillSDM();
void TES_KillSDM();
void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void*);
void DeferredDeleter_Shutdown();
void HandleManager_KillSDM();
void bhkVisualDebugger_KillSDM();
void BGSAttachTechniques_KillSDM();
void BSShaderManager_Free(bool);
void BSGraphics_Renderer_ClearResources(void*);
void BSMaterialManager_dtor(void*);
void BSTextureStreamer_KillSDM();
void BSTextureDB_KillSDM();
void BSTScatterTableBase_dtor_RangeLeaderInfo(void*);
void BSTScatterTableBase_dtor_RangeFollowerInfo(void*);
void BGSLocalizedStrings_KillSDM();
void BGSAudio_KillSDM();
void BShkbHkxDB_KillSDM();
void BSResource_KillSDM();
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Shutdown(void*);
void BSGraphics_Renderer_Unlock(void*);
void NVFlex_Shutdown();
void HavokSystem_Kill();
void NiStaticDataManager_Shutdown();
void BSStringPool_KillSDM();
void BSCore_KillSDM();
void BSJobs_ShutdownSystem();
void BSSystemFileStreamer_Enable(bool);

// src: PC_PDB_2019 0x140d36e50
void Main::Shutdown() {
    ScopedMemContext kMainCtx(0x56);
    appMain->bActive = false;
    if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover)
        BSCompanionAutodiscover_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
    BSPlatform_BSBethesdaPlatform_KillSDM();
    DeferredDeleter_EnableDeferredDeleter(false);
    DeferredDeleter_DeleteAll();
    if (pIOManager_2)
        IOManager_Pause(pIOManager_2);
    if (BSTSingletonSDMBase_pinstanceS_ModelLoader)
        ModelLoader_Shutdown(BSTSingletonSDMBase_pinstanceS_ModelLoader);
    if (pIOManager_2)
        IOManager_Shutdown(pIOManager_2);
    VatsEffectControl_Disable(true);
    Main_ShutdownTextureUpdate();
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0) {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(&BSPathManager_QInstance_instance);
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    BSPathManager_CancelCurrentPathsAndPause(&BSPathManager_QInstance_instance);
    {
        ScopedMemContext kCtx47(0x47);
        if (BSTSingletonSDMBase_pinstanceS_DynamicNavmesh) {
            DynamicNavmesh_dtor(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh);
            BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = 0;
        }
    }
    TaskQueueInterface_bActive = 0;
    FaceEmotionalIdles_KillVATSFaceIdles();
    FaceEmotionalIdles_KillSDM();
    NonMorphFaceManagement_KillSDM();
    EyeTrackingService_KillSDM();
    PendingHeadTrackQueue_KillSDM();
    {
        unsigned int uiStage = 3;
        void* pStageSrc = BSTSingletonImplicit_StageEventSource_QInstance();
        BSTEventSource_MainStatus_StageEvent_Notify(pStageSrc, &uiStage);
    }
    TESTrackedEvents_KillSDM();
    MiscStatManager_KillSDM();
    WorldCameraMode_ReturnAllToNormal();
    WorldCameraMode_KillSDM();
    JobListManager_Kill();
    if (BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager) {
        AttractionObjectLOSManager_dtor(BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager);
        BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager = 0;
    }
    static_cast<BSGameStreamUtility*>(BSGameStreamUtility_QInstance())->doDestroy();
    DetectionManager_Destroy();
    if (BSTSingletonSDMBase_pinstanceS_VATS) {
        BSTSingletonSDMBase_pinstanceS_VATS->~VBase();
        BSTSingletonSDMBase_pinstanceS_VATS = 0;
    }
    VatsEffectControl_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager) {
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->~VBase();
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager = 0;
    }
    BGSScene_KillSDM();
    BGSMoviePlayer_Destroy();
    if (BSTSingletonSDMBase_pinstanceS_Projectile) {
        Projectile_Manager_dtor(BSTSingletonSDMBase_pinstanceS_Projectile);
        BSTSingletonSDMBase_pinstanceS_Projectile = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_Explosion) {
        Explosion_Manager_dtor(BSTSingletonSDMBase_pinstanceS_Explosion);
        BSTSingletonSDMBase_pinstanceS_Explosion = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_Hazard) {
        BSTSingletonSDMBase_pinstanceS_Hazard->~ArraySingleton();
        BSTSingletonSDMBase_pinstanceS_Hazard = 0;
    }
    DestructibleObjectMapManager_KillSDM();
    AttachMapManager_KillSDM();
    TESTopicInfo_KillSDM();
    BGSRefAlias_KillSDM();
    BGSKeyword_KillSDM();
    BreakableFXManager_KillSDM();
    ProcessLists_DetachTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, true);
    ReleaseNiRef(Main_spMenuRoot);
    ReleaseNiRef(Main_sp3DMenuRoot);
    if (tes_2->pSky) {
        delete Sky_pInstance;
        Sky_pInstance = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_PlayerRegionState) {
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState->~VBase();
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState = 0;
    }
    ScreenSplatter_Shutdown();
    BSImagespaceShaderLensFlare_ShutdownLensFlare();
    RadioManager_KillSDM();
    BGSAudioMonitors_KillSDM();
    TESAudio_KillSDM();
    BSAudioManager_Shutdown(BSAudioManager_QInstance());
    BGSAcousticSpaceListener_KillSDM();
    NiAVObject_AttachParent(BSParticleSystemManager_spInstance, 0);
    ReleaseNiRef(BSParticleSystemManager_spInstance);
    Main_Shutdown_UI_Systems();
    GameVM_BeginShutdown(BSTSingletonSDMBase_pinstanceS_GameVM);
    BGSPerk_Kill();
    CellAttachDetachEventSource_UnregisterSink(BSTSingletonSDMBase_pinstanceS_Pathing ? static_cast<char*>(static_cast<void*>(BSTSingletonSDMBase_pinstanceS_Pathing)) + 0x40 : 0);
    CellAttachDetachEventSource_UnregisterSink(BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager ? static_cast<char*>(static_cast<void*>(BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager)) + 0x08 : 0);
    BSMTAManager_KillSDM();
    BSDynamicObjectQueryManager_KillSDM();
    LoadedAreaBound_KillSDM();
    delete tes_2;
    tes_2 = 0;
    BGSTerrainManager_DeallocateStaticNodes();
    if (BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster) {
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster->~ArraySingleton();
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface) {
        BGSInventoryInterface_dtor(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface);
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager) {
        BGSDecalManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSDecalManager);
        BSTSingletonSDMBase_pinstanceS_BGSDecalManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager) {
        BGSDismembermentManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager);
        BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_Calendar) {
        Calendar_dtor(BSTSingletonSDMBase_pinstanceS_Calendar);
        BSTSingletonSDMBase_pinstanceS_Calendar = 0;
    }
    {
        ScopedMemContext kCtx12(0x12);
        if (BSTSingletonSDMBase_pinstanceS_GameVM) {
            BSTSingletonSDMBase_pinstanceS_GameVM->~VBase();
            BSTSingletonSDMBase_pinstanceS_GameVM = 0;
        }
        etMemContextS = 0x47;
        if (BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager) {
            MovementAvoidBoxManager_dtor(BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager);
            BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler) {
            BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler->~VBase();
            BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_BSPathEventManager) {
            BSTSingletonSDMBase_pinstanceS_BSPathEventManager->~VBase();
            BSTSingletonSDMBase_pinstanceS_BSPathEventManager = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager) {
            MovementNavmeshBoundsManager_dtor(BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager);
            BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager = 0;
        }
        etMemContextS = 0x4c;
        if (BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions) {
            MovementControllerSetDescriptions_dtor(BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions);
            BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager) {
            BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager->~VBase();
            BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager) {
            BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager->~VBase();
            BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager = 0;
        }
        Actor_MessageMapKillSDM();
        etMemContextS = 0x4b;
        if (BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager) {
            NavMeshObstacleManager_dtor(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager);
            BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager = 0;
        }
        etMemContextS = 0x4a;
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0) {
            BSPathManager_QInstance_local_static_guard |= 1;
            BSPathManager_ctor(&BSPathManager_QInstance_instance);
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        BSPathManager_Release(&BSPathManager_QInstance_instance);
        if (BSTSingletonSDMBase_pinstanceS_Pathing) {
            BSTSingletonSDMBase_pinstanceS_Pathing->~VBase();
            BSTSingletonSDMBase_pinstanceS_Pathing = 0;
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_BSFaceGenManager) {
        BSFaceGenManager_dtor(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_CombatManager) {
        CombatManager_dtor(BSTSingletonSDMBase_pinstanceS_CombatManager);
        BSTSingletonSDMBase_pinstanceS_CombatManager = 0;
    }
    BGSDynamicPersistenceManager_Destroy();
    static_cast<BSTaskletManager*>(BSTaskletManager_QInstance())->ShutdownAllTasks();
    if (BSTSingletonSDMBase_pinstanceS_BSTreeManager) {
        BSTreeManager_dtor(BSTSingletonSDMBase_pinstanceS_BSTreeManager);
        BSTSingletonSDMBase_pinstanceS_BSTreeManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_MainCullingCamera) {
        BSTSingletonSDMBase_pinstanceS_MainCullingCamera->~VBase();
        BSTSingletonSDMBase_pinstanceS_MainCullingCamera = 0;
    }
    BGSLoadedReferenceCollection_Destroy();
    EffectSettingCollection_Reset();
    if (BSTSingletonSDMBase_pinstanceS_BGSGrassManager) {
        BGSGrassManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSGrassManager);
        BSTSingletonSDMBase_pinstanceS_BGSGrassManager = 0;
    }
    TESObjectLAND_KillStatics();
    BSTempEffectWeaponBlood_ClearAllEffects();
    delete appMain;
    appMain = 0;
    Rumble_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_ControlMap) {
        ControlMap_dtor(BSTSingletonSDMBase_pinstanceS_ControlMap);
        BSTSingletonSDMBase_pinstanceS_ControlMap = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager) {
        BSInputEnableManager_dtor(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager = 0;
    }
    INIPrefAccess::WritePrefs();
    BGSTerrainManager_KillSDM();
    TESModelDB_KillSDM();
    BSStaticTriShapeDB_KillSDM();
    BSShaderSDM_KillSDM();
    BSBatchRenderer_KillSDM();
    BSProceduralLightningController_KillSDM();
    BSCullingGroup_KillSDM();
    BSTextureArray_KillSDM();
    void* pFileFinder = FileFinder_pFinder;
    if (pFileFinder) {
        FileFinder_dtor(pFileFinder);
        MemoryManager::Instance().Deallocate(pFileFinder, false);
    }
    if (BSTSingletonSDMBase_pinstanceS_FOCollisionListener) {
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener->~VBase();
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener = 0;
    }
    AppResourceCaching_KillSDM();
    AppResourceLoaders_KillSDM();
    BSFaceGenDB_KillSDM();
    {
        ScopedMemContext kCtx42(0x42);
        void* pSubtitles = BSTSingletonSDMBase_pinstanceS_SubtitleManager;
        if (pSubtitles) {
            BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(static_cast<char*>(pSubtitles) + 0x28);
            BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(static_cast<char*>(pSubtitles) + 0x08);
            BSTSingletonSDMBase_pinstanceS_SubtitleManager = 0;
        }
    }
    BGSPackageProcedureSDM_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_ActorMediator) {
        BSTSingletonSDMBase_pinstanceS_ActorMediator->~VBase();
        BSTSingletonSDMBase_pinstanceS_ActorMediator = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_AnimationObjects) {
        AnimationObjects_dtor(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
        BSTSingletonSDMBase_pinstanceS_AnimationObjects = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_ProcessLists) {
        BSTSingletonSDMBase_pinstanceS_ProcessLists->~VBase();
        BSTSingletonSDMBase_pinstanceS_ProcessLists = 0;
    }
    BGSAnimationSystemUtils_KillSDM();
    AnimationSystemUtils_KillSDM();
    BSMusicManager_KillSDM();
    BSAudioManager_KillSDM();
    LipSynchAnimDB_KillSDM();
    BGSTerrainVisibilityDataDB_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryManager) {
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager->~VBase();
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryTeller) {
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->~VBase();
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller = 0;
    }
    TESTopic_KillSDM();
    TES_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_ActorEquipManager) {
        BSTEventSource_ActorEquipManagerEvent_Event_dtor(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ActorEquipManager) + 0x08);
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager = 0;
    }
    DeferredDeleter_Shutdown();
    HandleManager_KillSDM();
    bhkVisualDebugger_KillSDM();
    BGSAttachTechniques_KillSDM();
    BSShaderManager_Free(true);
    BSGraphics_Renderer_ClearResources(&BSGraphics_gRenderer);
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialManager) {
        BSMaterialManager_dtor(BSTSingletonSDMBase_pinstanceS_BSMaterialManager);
        BSTSingletonSDMBase_pinstanceS_BSMaterialManager = 0;
    }
    BSTextureStreamer_KillSDM();
    BSTextureDB_KillSDM();
    void* pRange = BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
    if (pRange) {
        BSTScatterTableBase_dtor_RangeLeaderInfo(static_cast<char*>(pRange) + 0x48);
        BSTScatterTableBase_dtor_RangeFollowerInfo(static_cast<char*>(pRange) + 0x18);
        BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton->~ArraySingleton();
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = 0;
    }
    BGSLocalizedStrings_KillSDM();
    BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter = 0;
    BGSAudio_KillSDM();
    BShkbHkxDB_KillSDM();
    BSResource_KillSDM();
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Shutdown(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    NVFlex_Shutdown();
    HavokSystem_Kill();
    NiStaticDataManager_Shutdown();
    GameSettingAccess::ClearSettings();
    BSStringPool_KillSDM();
    BSCore_KillSDM();
    CoUninitialize();
    BSJobs_ShutdownSystem();
    BSSystemFileStreamer_Enable(false);
}
}   // namespace ns_Main_Shutdown
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140d37830  game/misc/Main.cpp:3319
namespace ns_Main_Main_AudioInit {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char *apString);
    ~BSFixedString();
    BSFixedString &operator=(BSFixedString &&aRhs);

    void *pData;
};

extern void BSAudioCallbacks_DoNothingPostProcessFunc();
extern void TESAudio_AudioThreadPostProc();
extern void BGSAudio_ResolveSoundID();
extern void BGSAudio_ResolveSoundName();

struct BSAudioCallbacks
{
    void (*pGetSoundByID)();
    void (*pGetSoundByName)();
    void (*pPostProcess)();
    BSAudioCallbacks() : pGetSoundByID(0), pGetSoundByName(0), pPostProcess(BSAudioCallbacks_DoNothingPostProcessFunc) {}
};

extern const float real_3f800000;

struct BSAudioInit
{
    BSAudioCallbacks Callbacks;
    BSFixedString SystemName;
    BSFixedString MissingAssetSoundFile;
    void *pUserData;
    unsigned int uiAudioCacheSize;
    unsigned int uiMaxAudioCacheSize;
    unsigned int uiMaxSizeForCachedSound;
    unsigned int uiAudioHWThread;
    unsigned int uiStreamingThreshold;
    float fMasterVolume;
    bool bUseNullImpl;
    bool bDisableAudioCache;
    bool bAsyncLoads;
    BSAudioInit()
        : pUserData(0), uiAudioCacheSize(0), uiMaxAudioCacheSize(0), uiMaxSizeForCachedSound(0),
          uiAudioHWThread(0), uiStreamingThreshold(0xffffffff), fMasterVolume(real_3f800000),
          bUseNullImpl(false), bDisableAudioCache(false), bAsyncLoads(false) {}
};

class BSAudioManager
{
public:
    static void InitSDM();
    void Initialize(BSAudioInit &arAudioInitializer);
    void SetMasterVolume(float afNewVol);
    unsigned char pad[0x214];
    unsigned char ucMaxSounds;
};
extern BSAudioManager &BSAudioManager_QInstance();   // BSAudioManager::QPlatformInstance

namespace LipSynchAnimDB {
class LipAudioInterface;
LipAudioInterface *QLipAudioInterface();
}

namespace TESAudio {
SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting();
}

extern SettingT<INISettingCollection> sAudioAPI;
extern SettingT<INISettingCollection> bEnableAudio;
extern SettingT<INISettingCollection> bEnableFileStreamer;
extern SettingT<INISettingCollection> bEnableAsyncLoads;
extern SettingT<INISettingCollection> uMaxSizeForCachedSound;
extern SettingT<INISettingCollection> fDefaultMasterVolume;
extern SettingT<INISettingCollection> uiAudioHWThread;
extern SettingT<INISettingCollection> uiInitialCacheSize;
extern SettingT<INISettingCollection> uiMaxAudioCacheSize;
extern SettingT<INISettingCollection> sMissingAssetSoundFile;
extern SettingT<INISettingCollection> uStreamingThreshold;
extern SettingT<INISettingCollection> hAsyncReadPriorityThreshold;

class Main
{
public:
    void Main_AudioInit();
};

// src: PC_PDB_2019 0x140d37830
void Main::Main_AudioInit()
{
    BSAudioInit audioInit;
    audioInit.SystemName = BSFixedString(sAudioAPI.uValue.str);
    audioInit.bAsyncLoads = bEnableAsyncLoads.uValue.b;
    audioInit.uiAudioCacheSize = uiInitialCacheSize.uValue.u;
    audioInit.uiMaxAudioCacheSize = uiMaxAudioCacheSize.uValue.u;
    audioInit.uiAudioHWThread = uiAudioHWThread.uValue.u;
    audioInit.uiMaxSizeForCachedSound = uMaxSizeForCachedSound.uValue.u;
    audioInit.uiStreamingThreshold = uStreamingThreshold.uValue.u;
    audioInit.fMasterVolume = fDefaultMasterVolume.uValue.f;
    audioInit.bUseNullImpl = !bEnableAudio.uValue.b;
    audioInit.bDisableAudioCache = !bEnableFileStreamer.uValue.b;
    audioInit.MissingAssetSoundFile = BSFixedString(sMissingAssetSoundFile.uValue.str);
    audioInit.pUserData = LipSynchAnimDB::QLipAudioInterface();
    audioInit.Callbacks.pGetSoundByID = BGSAudio_ResolveSoundID;
    audioInit.Callbacks.pGetSoundByName = BGSAudio_ResolveSoundName;
    audioInit.Callbacks.pPostProcess = TESAudio_AudioThreadPostProc;
    BSAudioManager::InitSDM();
    BSAudioManager_QInstance().Initialize(audioInit);
    unsigned char ucMaxSounds = hAsyncReadPriorityThreshold.uValue.h < 0xff ? hAsyncReadPriorityThreshold.uValue.h : 0xff;
    BSAudioManager_QInstance().ucMaxSounds = ucMaxSounds;
    float fMasterVolume = TESAudio::QMasterAudioVolumeSetting().uValue.f;
    BSAudioManager_QInstance().SetMasterVolume(fMasterVolume);
}
}   // namespace ns_Main_Main_AudioInit

// @f4 0x140d37db0  game/misc/Main.cpp:3540
namespace ns_Main_InitSceneGraph {
// Builds the world scene graph at start-up: the world root, the shadow scene
// node, the sky and weather nodes, and the LOD root nodes.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = old; }
    uint32_t old;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);

static inline void* HeapAllocate(size_t size, uint32_t alignment, bool aligned)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, alignment, aligned);
}

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

struct Flags64 { void Set(uint64_t m) { bits |= m; } uint64_t bits; };
struct SceneObj
{
    void NiObjectNET_SetName_2(const BSFixedString& name);
    void SetName(const char* name) { NiObjectNET_SetName_2(BSFixedString(name)); }
    void SetFadeNode() { flags.Set(0x800); fade = 1.0f; }
    void SetNoCull() { flags.Set(0x2000); }
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            ((void (*)(SceneObj*))vtbl[1])(this);
    }
    void AttachChild(SceneObj* child, bool first) { ((void (*)(SceneObj*, SceneObj*, bool))vtbl[58])(this, child, first); }
    void SetAt(int index, SceneObj* child) { ((void (*)(SceneObj*, int, SceneObj*))vtbl[65])(this, index, child); }
    SceneObj* GetAt(uint16_t index) { return count <= index ? 0 : children[index]; }

    void**     vtbl;             // +0x00
    long       refCount;         // +0x08
    uint8_t    unk0c[0x1c];
    uint16_t   flags28;          // +0x28
    uint8_t    unk2a[0x36];
    float      translate[3];     // +0x60
    uint8_t    unk6c[0x50];
    float      fade;             // +0xbc
    uint8_t    unkc0[0x48];
    Flags64    flags;            // +0x108
    uint8_t    unk110[0x10];
    uint8_t    unk120[8];        // +0x120
    SceneObj** children;         // +0x128
    uint16_t   capacity;         // +0x130
    uint16_t   count;            // +0x132
    uint8_t    unk134[0xc];
    SceneObj*  camera;           // +0x140
    uint32_t   unk148;           // +0x148
    uint8_t    unk14c[0x38];
    uint32_t   viewport[4];      // +0x184
    uint8_t    unk194[0x90];
    uint8_t    unk224;           // +0x224
};

struct ObjPtr
{
    SceneObj* operator->() const { return ptr; }
    operator SceneObj*() const { return ptr; }
    void Set(SceneObj* obj)
    {
        if (ptr != obj)
        {
            SceneObj* old = ptr;
            if (obj)
                obj->IncRef();
            ptr = obj;
            if (old)
                old->DecRef();
        }
    }
    SceneObj* ptr;
};

struct UpdateData
{
    UpdateData() : time(0.0f), unk08(0), unk10(0), flags(0) {}
    float    time;
    void*    unk08;
    void*    unk10;
    uint32_t flags;
};

extern ObjPtr Main_spWorldRoot;
extern ObjPtr BSShaderManager_spMainCamera;
extern ObjPtr Main_spFog;
extern ObjPtr Main_spSkyRoot;
extern ObjPtr Main_spWeatherRoot;
extern ObjPtr BGSTerrainManager_spWaterNode;
extern ObjPtr BGSTerrainManager_spTreeNode;
extern ObjPtr BSParticleSystemManager_spInstance;
extern SceneObj* Main_pLandLOD;
extern SceneObj* Main_pWaterLOD;
extern SceneObj* Main_pObjectLOD;
extern uint32_t BSShaderManager_kFramebufferViewport;
extern uint32_t BSShaderManager_kFramebufferViewport_m_right;
extern uint32_t BSShaderManager_kFramebufferViewport_m_top;
extern uint32_t BSShaderManager_kFramebufferViewport_m_bottom;
extern float fLODLandDropAmount_uValue_str;
extern float BSShaderManager_fLODLandDrop;

SceneObj* SceneGraph_ctor(void* mem, const char* name, int a, int b);
SceneObj* ShadowSceneNode_ctor(void* mem, int a, int b);
SceneObj* BSFogProperty_ctor(void* mem);
SceneObj* BSMultiBoundNode_ctor(void* mem);
SceneObj* NiNode_ctor(void* mem, int count);
SceneObj* BSClearZNode_ctor(void* mem);
SceneObj* BSParticleSystemManager_ctor(void* mem);
void NiTArray_SetSize_NiAVObject_NiTNewInterface(void* a, int b);
void BSShaderManager_Initialize();
void BSShaderManager_SetShadowSceneNode(int index, SceneObj* node);
void DrawWorld_InitShadowSceneNode(SceneObj* node);
void BSFogProperty_SetDepth(SceneObj* node, float a);
void BSShaderManager_SetFogProperty(int index, SceneObj* node);
void Main_CreateMenuRootNode();
void Main_CreateMenuRootNode3D();
void NiAVObject_Update(SceneObj* node, UpdateData* data);

void Main_InitSceneGraph(void* owner, void* arg)
{
    ContextScope scope(0x68);

    void* mem = HeapAllocate(0x170, 0x10, true);
    SceneObj* world = mem ? SceneGraph_ctor(mem, "World", 0, 0) : 0;
    Main_spWorldRoot.Set(world);

    mem = HeapAllocate(0x330, 0x10, true);
    SceneObj* shadow = mem ? ShadowSceneNode_ctor(mem, 0x100, 4) : 0;
    NiTArray_SetSize_NiAVObject_NiTNewInterface(shadow->unk120, 0xb);
    BSShaderManager_Initialize();
    SceneObj* camera = Main_spWorldRoot->camera;
    camera->viewport[0] = BSShaderManager_kFramebufferViewport;
    camera->viewport[1] = BSShaderManager_kFramebufferViewport_m_right;
    camera->viewport[2] = BSShaderManager_kFramebufferViewport_m_top;
    camera->viewport[3] = BSShaderManager_kFramebufferViewport_m_bottom;
    shadow->unk224 = 0;
    BSShaderManager_SetShadowSceneNode(0, shadow);
    BSShaderManager_SetShadowSceneNode(0, shadow);
    DrawWorld_InitShadowSceneNode(shadow);
    BSShaderManager_spMainCamera.Set(Main_spWorldRoot->camera);
    Main_spWorldRoot->AttachChild(shadow, true);

    mem = HeapAllocate(0x88, 0, false);
    Main_spFog.Set(mem ? BSFogProperty_ctor(mem) : 0);
    Main_spFog->flags28 |= 1;
    BSFogProperty_SetDepth(Main_spFog, 1.0f);
    BSShaderManager_SetFogProperty(0, Main_spFog);

    mem = HeapAllocate(0x150, 0x10, true);
    Main_spSkyRoot.Set(mem ? BSMultiBoundNode_ctor(mem) : 0);
    Main_spSkyRoot->unk148 = 1;
    Main_spSkyRoot->SetNoCull();
    Main_spSkyRoot->NiObjectNET_SetName_2(BSFixedString("Sky"));
    shadow->SetAt(0, Main_spSkyRoot);

    mem = HeapAllocate(0x140, 0x10, true);
    Main_spWeatherRoot.Set(mem ? NiNode_ctor(mem, 0) : 0);
    Main_spWeatherRoot->SetFadeNode();
    Main_spWeatherRoot->SetNoCull();
    Main_spWeatherRoot->NiObjectNET_SetName_2(BSFixedString("Weather"));
    shadow->SetAt(1, Main_spWeatherRoot);

    Main_CreateMenuRootNode();
    Main_CreateMenuRootNode3D();

    mem = HeapAllocate(0x150, 0x10, true);
    Main_pLandLOD = mem ? BSClearZNode_ctor(mem) : 0;
    Main_pLandLOD->NiObjectNET_SetName_2(BSFixedString("LODRoot"));
    shadow->SetAt(2, Main_pLandLOD);

    mem = HeapAllocate(0x140, 0x10, true);
    SceneObj* landLOD = mem ? NiNode_ctor(mem, 0) : 0;
    landLOD->SetFadeNode();
    landLOD->SetNoCull();
    landLOD->NiObjectNET_SetName_2(BSFixedString("LandAndObjectLOD"));
    Main_pLandLOD->AttachChild(landLOD, true);

    BSShaderManager_fLODLandDrop = fLODLandDropAmount_uValue_str;

    mem = HeapAllocate(0x140, 0x10, true);
    Main_pWaterLOD = mem ? NiNode_ctor(mem, 0) : 0;
    Main_pWaterLOD->SetFadeNode();
    Main_pWaterLOD->SetNoCull();
    Main_pWaterLOD->NiObjectNET_SetName_2(BSFixedString("WaterLOD"));
    Main_pLandLOD->AttachChild(Main_pWaterLOD, true);
    BGSTerrainManager_spWaterNode.Set(Main_pWaterLOD);

    mem = HeapAllocate(0x140, 0x10, true);
    SceneObj* trees = mem ? NiNode_ctor(mem, 0) : 0;
    trees->SetFadeNode();
    trees->SetNoCull();
    trees->NiObjectNET_SetName_2(BSFixedString("LOD Trees"));
    landLOD->AttachChild(trees, true);
    BGSTerrainManager_spTreeNode.Set(trees);

    mem = HeapAllocate(0x140, 0x10, true);
    Main_pObjectLOD = mem ? NiNode_ctor(mem, 0) : 0;
    Main_pObjectLOD->SetFadeNode();
    Main_pObjectLOD->SetNoCull();
    Main_pObjectLOD->NiObjectNET_SetName_2(BSFixedString("ObjectLODRoot"));
    shadow->SetAt(3, Main_pObjectLOD);

    mem = HeapAllocate(0x160, 0x10, true);
    SceneObj* extra = mem ? BSParticleSystemManager_ctor(mem) : 0;
    extra->SetFadeNode();
    BSParticleSystemManager_spInstance.Set(extra);
    shadow->SetAt(5, extra);

    SceneObj* first = Main_spWorldRoot->GetAt(0);
    first->translate[0] = 0.0f;
    first->translate[1] = 0.0f;
    first->translate[2] = 128.0f;

    UpdateData data;
    NiAVObject_Update(Main_spWorldRoot, &data);
}
}   // namespace ns_Main_InitSceneGraph

// @f4 0x140d39a60  game/misc/Main.cpp:4653
namespace ns_Main_OnIdle_MultiBoundCulling {

class NiCamera {
public:
    uint64_t fields00[44];
    NiFrustum frustum;
};

class NiCullingProcess {
public:
    uint64_t fields00[3];
    NiCamera* pCamera;

    void SetFrustum(const NiFrustum& frustum);
};

class BSCullingProcess : public NiCullingProcess {
};

class TES {
public:
    void ResetAllMultiBoundNodes(BSCullingProcess* apCuller, bool abResetVisible, bool abResetFrustum);
    void UpdateMultiBoundVisibility(BSCullingProcess* apCuller);
};

class ShadowSceneNode {
public:
    void UpdateOcclusionPlaneVisibility(NiCamera* apCamera);
};

struct SceneGraphRoot {
    uint64_t fields00[40];
    NiCamera* pCamera;
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern SceneGraphRoot* Main_spWorldRoot;
    extern TES* tes_2;
    extern bool Main_bGameSystemsShouldUpdate;
    extern ShadowSceneNode* BSShaderManager_St;
    extern bool BSCompoundFrustum_bAllocateFromCache;
    BSCullingProcess* DrawWorld_QGeometryListCullingProcess();
}

class Main {
public:
    void OnIdle_MultiBoundCulling();
};

struct ScopedContextGuard {
    uint32_t oldContext;
    ScopedContextGuard(uint32_t newContext) : oldContext(etMemContextS) {
        etMemContextS = newContext;
    }
    ~ScopedContextGuard() {
        etMemContextS = oldContext;
    }
};

// src: PC_PDB_2019 0x140d39a60
void Main::OnIdle_MultiBoundCulling() {
    ScopedContextGuard guard(30);
    NiCamera* camera = Main_spWorldRoot->pCamera;
    BSCullingProcess* culler = DrawWorld_QGeometryListCullingProcess();
    tes_2->ResetAllMultiBoundNodes(culler, true, true);
    if (Main_bGameSystemsShouldUpdate) {
        BSShaderManager_St->UpdateOcclusionPlaneVisibility(camera);
        culler->pCamera = camera;
        culler->SetFrustum(camera->frustum);
        BSCompoundFrustum_bAllocateFromCache = true;
        tes_2->UpdateMultiBoundVisibility(culler);
        BSCompoundFrustum_bAllocateFromCache = false;
    }
}
}   // namespace ns_Main_OnIdle_MultiBoundCulling

// @f4 0x140d3a5a0  game/misc/Main.cpp:6128
namespace ns_Main_OnIdle_UpdateVegetationCollisions {
class TESBoundObject;
class TESObjectREFR;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void Release() {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->Release();
    }
    void Set(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old)
                old->Release();
        }
    }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
    BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xd0 - 0x30];
    float fPosX;
    float fPosY;
    char padd8[0xe0 - 0xd8];
    TESBoundObject *pBaseObject;
    bool GetInterior() const;
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class Actor : public TESObjectREFR {
public:
    ActorHandle GetActorHandle();
    bool IsRunning() const;
};

class TESBoundObject {
public:
    float GetBoundSize() const;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor &arActor);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle, NiPointer<T> &out) {
        if (handle.value) {
            unsigned index = handle.value & 0x1fffff;
            unsigned age = handle.value & 0x3e00000;
            HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            out.Set(static_cast<T *>(entry.object));
            if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
                out.Set(0);
                handle.value = 0;
            }
        } else
            out.Set(0);
        return out.ptr != 0;
    }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;



template <class T>
struct ArenaPage {
    T entries[32];
    ArenaPage *next;
};

struct VisibleActorEntry {
    float fDistance;
    ActorHandle hActor;
};

template <class T>
struct ActorArena : BSTObjectArenaScrapAlloc {
    typedef ArenaPage<T> Page;
    Page *head;
    Page **tailLink;
    Page *tail;
    Page *spare;
    T *write;
    T *read;
    unsigned count;
    struct Iterator {
        T *entry;
        Page *block;
        Iterator(T *p, Page *b) : entry(p), block(b) {}
        Iterator(const Iterator &other) : entry(other.entry), block(other.block) {}
        void advance() {
            if (++entry >= block->entries + 32) {
                block = block->next;
                if (block)
                    entry = block->entries;
            }
        }
    };
    __forceinline ActorArena() : head(0), tailLink(&head), tail(0), spare(0), write(0), read(0), count(0) {}
    __forceinline void Push(const T &value) {
        if (!tail || write == tail->entries + 32) {
            Page *page = spare;
            if (page)
                spare = page->next;
            else
                page = static_cast<Page *>(Allocate(sizeof(Page)));
            if (page) {
                page->next = 0;
                *tailLink = page;
                tailLink = &page->next;
                tail = page;
            } else {
                page = 0;
                tail = 0;
            }
            write = tail->entries;
            if (!read)
                read = tail->entries;


        }
        T *slot = write++;
        ++count;
        if (slot)
            new (slot) T(value);
    }
    __forceinline Iterator end() const {
        T *limit = write;
        if (tail && limit >= tail->entries + 32 && tail->next)
            limit = tail->next->entries;
        return Iterator(limit, 0);
    }
    __forceinline Iterator begin() const {
        return read == write ? end() : Iterator(head ? read : 0, head);
    }
};

extern void BSTObjectArena_dtor_BSPointerHandle_Actor(void *self);

struct VegetationCollisionSlot {
    float fX;
    float fY;
    float fRadius;
    float fHeight;
};

class Main {
public:
    virtual ~Main();
    BSTArrayHeapAllocator sortedVisibleHighActorsAAlloc;
    BSTArrayBase sortedVisibleHighActorsABase;
    char pad1c[0x1d0 - 0x1c];
    bool bFlag1d0;
    void OnIdle_UpdateVegetationCollisions();
};

extern bool Main_bGameDataLoaded;
extern Actor *pPlayer_2;
extern VegetationCollisionSlot BSShaderManager_actorVegetationCollisionsS[4];
extern float fMaxActorVegetationCollisionDistance_uValue_str;
extern float fVegetationCollisionActorBaseInfluence_uValue_str;
extern float fVegetationCollisionRunningAttenuation_uValue_str;
extern float fVegetationCollisionPAMultiplier_uValue_str;

// src: PC_PDB_2019 0x140d3a5a0
void Main::OnIdle_UpdateVegetationCollisions() {
    if (!Main_bGameDataLoaded || bFlag1d0 || pPlayer_2->GetInterior()) {
        for (unsigned i = 0; i < 4; ++i) {
            BSShaderManager_actorVegetationCollisionsS[i].fRadius = 1.0f;
            BSShaderManager_actorVegetationCollisionsS[i].fHeight = -1.0f;
        }
        return;
    }
    ActorArena<ActorHandle> actorsA;
    actorsA.Push(pPlayer_2->GetActorHandle());
    float fMaxDistSq = fMaxActorVegetationCollisionDistance_uValue_str * fMaxActorVegetationCollisionDistance_uValue_str;
    unsigned uiSize = sortedVisibleHighActorsABase.size;
    if (uiSize) {
        unsigned uiCount = uiSize < 4 ? uiSize : 4;
        for (unsigned i = 0; i < uiCount; ++i) {
            if (fMaxDistSq > static_cast<VisibleActorEntry *>(sortedVisibleHighActorsAAlloc.data)[i].fDistance)
                actorsA.Push(static_cast<VisibleActorEntry *>(sortedVisibleHighActorsAAlloc.data)[i].hActor);
        }
    }
    ActorArena<ActorHandle>::Iterator it = actorsA.begin();
    for (unsigned i = 0; i < 4; ++i) {
        VegetationCollisionSlot &slot = BSShaderManager_actorVegetationCollisionsS[i];
        if (i < actorsA.count) {
            NiPointer<Actor> spActor;
            ActorManager::GetSmartPointer(*it.entry, spActor);
            Actor *pActor = spActor.ptr;
            if (pActor) {
                slot.fX = pActor->fPosX;
                slot.fY = pActor->fPosY;
                slot.fRadius = fVegetationCollisionActorBaseInfluence_uValue_str;
                slot.fHeight = pActor->pBaseObject->GetBoundSize();
                if (pActor->IsRunning())
                    slot.fRadius -= fVegetationCollisionRunningAttenuation_uValue_str;
                if (PowerArmor::QActorInPowerArmor(*pActor))
                    slot.fHeight *= fVegetationCollisionPAMultiplier_uValue_str;
            }
            it.advance();
        } else {
            slot.fRadius = 1.0f;
            slot.fHeight = -1.0f;
        }
    }
    BSTObjectArena_dtor_BSPointerHandle_Actor(&actorsA);
}
}   // namespace ns_Main_OnIdle_UpdateVegetationCollisions

// @f4 0x140d3b600  game/misc/Main.cpp:8404
namespace ns_Main_ChangeSignedInPlayer {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char* path, void* attributes);

extern const char BSUtilities_pPersonalPath[];
extern const char* sLocalSavePath_uValue_str;
extern const char* pAppPrefININame;

class Main
{
public:
    void ChangeSignedInPlayer();
};

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

struct INIPrefReader : INIPrefSettingCollection
{
    void ReadAll() { ReadSettings(); }
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 0x140d3b600
void Main::ChangeSignedInPlayer()
{
    char piniPath[260];
    strcpy_s(piniPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(piniPath, 0x104, sLocalSavePath_uValue_str);
    CreateDirectoryA(piniPath, 0);
    strcat_s(piniPath, 0x104, pAppPrefININame);
    INIPrefSettingCollection* pCollection = INIPrefAccess::Get();
    ScopedMemoryContext scope(0x63);
    if (piniPath != pCollection->pSettingFile)
        strcpy_s(pCollection->pSettingFile, 0x104, piniPath);
    if (pCollection->Open(false))
    {
        static_cast<INIPrefReader*>(pCollection)->ReadAll();
        pCollection->Close();
    }
}
}   // namespace ns_Main_ChangeSignedInPlayer

// @f4 0x140d3b800  game/misc/Main.cpp:8451
#pragma push_macro("SLOTS8")
namespace ns_Main_PerformGameReset {
#define SLOTS8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7();

class NiNode;
class bhkCharacterController;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
	unsigned short GetSize() const { return m_usSize; }
	T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

	void* m_pVtable;             // 0x00 (the array's vtable; not modelled)
	T* m_pBase;                  // 0x08
	unsigned short m_usMaxSize;  // 0x10
	unsigned short m_usSize;     // 0x12
	unsigned short m_usESize;    // 0x14
	unsigned short m_usGrowBy;   // 0x16
};

class NiAVObject
{
public:
	virtual void Slot00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Slot03();
	virtual NiNode* IsNode();

	char unk08[0x20];
	NiNode* pParent;
};

class NiNode : public NiAVObject
{
public:
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	virtual void PostAttachUpdate();
	virtual void OnVisible();
	virtual void AttachChild();
	virtual void InsertChildAt();
	virtual void Slot60();
	virtual void DetachChild(NiAVObject* apChild);

	void DetachAllChildren();

	unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
	NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

	char unk30[0xF0];
	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class bhkWorld
{
public:
	bool UnregisterCharacterForNextUpdate(bhkCharacterController& arController);
};

class bhkCharacterController
{
public:
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	SLOTS8(SlotG)
	SLOTS8(SlotH)
	virtual bhkWorld* GetWorld();
};

class TESObjectCELL
{
public:
	void RemoveReference(TESObjectREFR* apReference);
};

class TESObjectREFR
{
public:
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	SLOTS8(SlotG)
	SLOTS8(SlotH)
	SLOTS8(SlotI)
	SLOTS8(SlotJ)
	SLOTS8(SlotK)
	SLOTS8(SlotL)
	SLOTS8(SlotM)
	SLOTS8(SlotN)
	SLOTS8(SlotO)
	SLOTS8(SlotP)
	SLOTS8(SlotQ)
	virtual void Set3D(NiAVObject* apObject, bool abQueueTasks);
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual NiAVObject* Get3D(bool abFirstPerson);

	void InitScripts();

	char unk08[0xB0];
	TESObjectCELL* pParentCell;
};

class Actor : public TESObjectREFR
{
public:
	bhkCharacterController* GetCharController() const;
};

class PlayerCharacter : public Actor
{
public:
	void StopLowHealthIMod();
	void Show1stPerson(bool abShow);
	static void ClearLowHealthIMod();
};

namespace SendHUDMessage
{
	void CloseHUD();
}

namespace TESAudio
{
	void StopPlayerHeartbeatSound();
}

namespace TESObjectREFRSync
{
	void ClearSyncControllerFrom3D(NiAVObject* apObject);
}

namespace DeferredDeleter
{
	void DeleteAll();
}

namespace BSMusicManager
{
	void Reset();
}

namespace BGSAudio
{
	void SetESMDataReady(bool abReady);
}

namespace BreakableFXManager
{
	void KillSDM();
	void InitSDM();
}

namespace BSSystemFileStreamer
{
	void UncacheAll(bool abForce);
}

namespace BSTextureStreamer
{
	void RefreshFromSources();
}

namespace BSResource
{
	namespace Archive2
	{
		struct ClearRegistryEvent
		{
			ClearRegistryEvent()
			{
			}
		};
	}

	void NotifyClearArchiveRegistry(const Archive2::ClearRegistryEvent& arEvent);
}

class PipboyDataManager
{
public:
	void Clear();
};

class TES
{
public:
	void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag, bool abFullReset);
	void HideLoadingMenu(BGSLocation* apLocation, bool abFlag, float afDelay, bool abOther);
	void CancelMasterFileLoads();
	void ResumeMasterFileLoads();
	void ClearAllCells(bool abFirst, bool abSecond);
	void ClearTransitionCells();
	void CleanupTemporaryParticleCache();
	void PurgeBufferedCells();
	static void ClearOptimizationData();

	char unk00[0x48];
	int iCurrentGridX;
	int iCurrentGridY;
};

enum IO_TASK_PRIORITY
{
	IO_TASK_PRIORITY_5 = 5
};

class IOManager
{
public:
	void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class GameVM
{
public:
	GameVM();
	virtual ~GameVM();
	void StartSaveLoad();
	void EndSaveLoad();
	static void PostThreadInit();
};


class VATS
{
public:
	enum VATS_MODE_ENUM
	{
		VATS_MODE_NONE = 0
	};

	void SetMode(VATS_MODE_ENUM aeMode);
	void ClearVATSActors();
};

// BSPathManager's function-local static instance, written by hand at its game addresses (the map names neither):
// the object's buffer and its construction guard
extern char BSPathManager_QInstance_instance[];
extern unsigned int BSPathManager_QInstance_local_static_guard;
void atexit_BSPathManager_QInstance_instance();   // the instance's atexit destructor stub

class BSPathManager
{
public:
	BSPathManager();

	~BSPathManager();

	static BSPathManager& QInstance()
	{
		if (!(BSPathManager_QInstance_local_static_guard & 1)) {
			BSPathManager_QInstance_local_static_guard |= 1;
			new (BSPathManager_QInstance_instance) BSPathManager;
			atexit(&atexit_BSPathManager_QInstance_instance);
		}
		return *reinterpret_cast<BSPathManager*>(BSPathManager_QInstance_instance);
	}

	void CancelCurrentPathsAndPause();
	void Resume();

	char unk00[0x20];
};

class ProcessLists
{
public:
	void ChangeProcessLevelTempList();
	void ProcessInitPackageLocationsQueue();
};

class NavMeshObstacleManager
{
public:
	void ClearAllObstacles();
};

class NiObjectGarbage
{
public:
	static void ClearAll(bool abFlag);
};

class BGSSaveLoadGame
{
public:
	void RevertAllChanges();

	bool GetChangesAllowed() const
	{
		return !(uiFlags & 1);
	}

	void SetChangesBlocked(bool abBlocked)
	{
		if (abBlocked) {
			uiFlags |= 1;
		} else {
			uiFlags &= ~1;
		}
	}

	char unk00[0x360];
	unsigned int uiFlags;
};

class TESDataHandler
{
public:
	void UpdateAutoCalcNPCs();
	bool ClearData();
	void CloseAllTES(bool abForce);
	void AddDownloadedContentToFileList();
	bool CompileFiles(bool abFlag);
};


class TaskQueueInterface
{
public:
	void FlushQueues();
};

class EffectSettingCollection
{
public:
	static void Reset();
};

namespace BSFile
{
	class PageCache;
}

class TESPageCache
{
public:
	explicit TESPageCache(unsigned int auiSize);
	~TESPageCache();

	static void* operator new(size_t auiSize)
	{
		return MemoryManager::Instance().Allocate(auiSize, 0, false);
	}

	static void operator delete(void* apMemory)
	{
		MemoryManager::Instance().Deallocate(apMemory, false);
	}

	BSFile::PageCache* spPageCache;   // 0x0 (held through a reference-counting smart pointer: its constructor 0x14012d650
	                                  // stores it and increments the count)
};

class DynamicNavmesh
{
public:
	DynamicNavmesh();
	~DynamicNavmesh();
};

class Calendar
{
public:
	~Calendar();
};

class TESWaterSystem
{
public:
	bool DisableWaterSystem(bool abFirst, bool abSecond);
};

class MovementNavmeshBoundsManager
{
public:
	void RemoveAllPendingOperations();
};

class TESImageSpaceModifier
{
public:
	static void ClearCachedModifiers();
};

class BSGameDataSystemUtility
{
public:
	virtual void Slot00();
	virtual void DoMessage();
	virtual void Reset(bool abFlag);

	static BSGameDataSystemUtility& QInstance();
};



class PlayerCamera
{
public:
	virtual void Slot00();
	virtual void SetCameraRoot(NiAVObject* apRoot);
};

namespace MainStatus
{
	struct StageEvent
	{
		StageEvent(int aeStage) :
			eStage(aeStage)
		{
		}

		int eStage;
	};
}

template <class T>
class BSTEventSource
{
public:
	void Notify(const T& arEvent);
};

class MainMenu
{
public:
	static void OpenMainMenu(bool abFlag);
};

class Main
{
public:
	void PerformGameReset();

	void ClearResetRequest()
	{
		bResetGame = false;
		bReloadContent = false;
	}

	char unk00[0x25];
	bool bResetGame;
	bool bFullReset;
	bool bGameActive;
	bool bOnIdle;
	bool bReloadContent;
	char unk2A[0x19E];
	TESPageCache* pPageCache;

protected:
	void CleanUpWorld();
};

BSAudioManager* BSAudioManager_QInstance();
void BSResource_RegisterArchiveList(void*, void*, void*);
namespace
{
	void Main_RegisterResourceArchives();
	void Main_CreatePlayerCharacter();
	void Main_InitPlayerCharacter();
	void Main_RegisterPlayerForEvents();
}
namespace
{
	struct StageEventSource : public BSTEventSource<MainStatus::StageEvent>
	{
	};
}

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern TES* tes_2;
extern IOManager* pIOManager_2;
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern PlayerCharacter* pPlayer_2;
extern BGSSaveLoadGame* pSaveLoadGame;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;
extern Main* appMain;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern unsigned int uESMPageCacheMaxPageCount_uValue_str;
extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern MovementNavmeshBoundsManager* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;
extern NiNode* BSParticleSystemManager_spInstance;
extern void* sResourceStartUpArchiveList_uValue_str;
extern char BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer[];
extern char BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer[];
// The scene root the camera attaches to.  src: reasoned (a smart-pointer global: its child is read through
// NiPointer's operator->, as the engine's scene-graph roots are held)
// Q14: declared as NiPointer<NiNode> because the raw-pointer form gives a different temporary register (rax for rdx)
extern NiPointer<NiNode> Main_spWorldRoot;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern bool Main_bDoneNewOrLoad;
extern __declspec(thread) unsigned int etMemContextS;
extern const float real_bf800000;

// Detaches the player's 3D from its parent and clears its sync controller.  src: reasoned name (inline helper used
// for both the first- and third-person 3D)
inline void DetachPlayer3D(NiAVObject* apObject)
{
	if (apObject) {
		NiNode* pNode = apObject->IsNode();
		if (pNode && pNode->pParent) {
			pNode->pParent->DetachChild(apObject);
		}
	}
	TESObjectREFRSync::ClearSyncControllerFrom3D(apObject);
}

// src: PC_PDB_2019 0x140d3b800
void Main::PerformGameReset()
{
	bool bWasOnIdle = bOnIdle;
	bOnIdle = false;
	SendHUDMessage::CloseHUD();
	BSTSingletonSDMBase_pinstanceS_PipboyDataManager->Clear();
	tes_2->ShowLoadingMenu(0, false, bFullReset);
	if (bFullReset) {
		pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_5);
	}
	tes_2->CancelMasterFileLoads();
	BSTSingletonSDMBase_pinstanceS_GameVM->StartSaveLoad();
	TESAudio::StopPlayerHeartbeatSound();
	pPlayer_2->StopLowHealthIMod();
	bool bChangesAllowed = pSaveLoadGame->GetChangesAllowed();
	pSaveLoadGame->SetChangesBlocked(true);
	BSAudioManager_QInstance()->KillAll(false, 1000);
	BSTSingletonSDMBase_pinstanceS_VATS->SetMode(VATS::VATS_MODE_NONE);
	BSPathManager::QInstance().CancelCurrentPathsAndPause();
	if (pPlayer_2->pParentCell) {
		pPlayer_2->pParentCell->RemoveReference(pPlayer_2);
	}
	DetachPlayer3D(pPlayer_2->Get3D(true));
	DetachPlayer3D(pPlayer_2->Get3D(false));
	bhkCharacterController* pController = pPlayer_2->GetCharController();
	if (pController && pController->GetWorld()) {
		pController->GetWorld()->UnregisterCharacterForNextUpdate(*pController);
	}
	tes_2->ClearAllCells(false, false);
	tes_2->ClearTransitionCells();
	BSTSingletonSDMBase_pinstanceS_ProcessLists->ChangeProcessLevelTempList();
	tes_2->iCurrentGridX = 0x7FFFFFFF;
	tes_2->iCurrentGridY = 0x7FFFFFFF;
	unsigned int uiOldContext = etMemContextS;
	etMemContextS = 0x4B;
	BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->ClearAllObstacles();
	etMemContextS = uiOldContext;
	DeferredDeleter::DeleteAll();
	NiObjectGarbage::ClearAll(false);
	pPlayer_2->Show1stPerson(true);
	pPlayer_2->Set3D(0, true);
	if (!bFullReset) {
		pSaveLoadGame->RevertAllChanges();
		BSTSingletonSDMBase_pinstanceS_ProcessLists->ChangeProcessLevelTempList();
		BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitPackageLocationsQueue();
		BSTSingletonSDMBase_pinstanceS_TESDataHandler->UpdateAutoCalcNPCs();
	}
	tes_2->CleanupTemporaryParticleCache();
	if (BGSTerrainManager_pActiveManager) {
		BGSTerrainManager_pActiveManager->UnloadAll(true, false);
	}
	tes_2->PurgeBufferedCells();
	pSaveLoadGame->SetChangesBlocked(!bChangesAllowed);
	appMain->ClearResetRequest();
	appMain->bOnIdle = bWasOnIdle;
	BSTSingletonSDMBase_pinstanceS_GameVM->EndSaveLoad();
	tes_2->ResumeMasterFileLoads();
	if (bFullReset) {
		TaskQueueInterface_pInstance->FlushQueues();
		pSaveLoadGame->SetChangesBlocked(true);
		BSMusicManager::Reset();
		BSAudioManager_QInstance()->KillAll(true, 5000);
		bool bCacheEnabled = BSAudioManager_QInstance()->GetCacheEnabled();
		BSAudioManager_QInstance()->SetCacheEnabled(false);
		BSAudioManager_QInstance()->SetCacheEnabled(bCacheEnabled);
		BGSAudio::SetESMDataReady(false);
		BSTSingletonSDMBase_pinstanceS_VATS->ClearVATSActors();
		BreakableFXManager::KillSDM();
		BSTSingletonSDMBase_pinstanceS_TESDataHandler->ClearData();
		EffectSettingCollection::Reset();
		if (BSTSingletonSDMBase_pinstanceS_GameVM) {
			BSTSingletonSDMBase_pinstanceS_GameVM->~GameVM();
			BSTSingletonSDMBase_pinstanceS_GameVM = 0;
		}
		BSTSingletonSDMBase_pinstanceS_TESDataHandler->CloseAllTES(true);
		BSSystemFileStreamer::UncacheAll(true);
		TESPageCache* pCache = appMain->pPageCache;
		if (pCache) {
			delete pCache;
			appMain->pPageCache = 0;
		}
		if (uESMPageCacheMaxPageCount_uValue_str != 0) {
			appMain->pPageCache = new TESPageCache(uESMPageCacheMaxPageCount_uValue_str);
		}
		if (BSTSingletonSDMBase_pinstanceS_DynamicNavmesh) {
			BSTSingletonSDMBase_pinstanceS_DynamicNavmesh->~DynamicNavmesh();
			BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = 0;
		}
		if (BSTSingletonSDMBase_pinstanceS_Calendar) {
			BSTSingletonSDMBase_pinstanceS_Calendar->~Calendar();
			BSTSingletonSDMBase_pinstanceS_Calendar = 0;
		}
		BSTSingletonSDMBase_pinstanceS_TESWaterSystem->DisableWaterSystem(true, true);
		BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager->RemoveAllPendingOperations();
		BSParticleSystemManager_spInstance->DetachAllChildren();
		TES::ClearOptimizationData();
		TESImageSpaceModifier::ClearCachedModifiers();
		PlayerCharacter::ClearLowHealthIMod();
		BSGameDataSystemUtility::QInstance().Reset(true);
		BSTSingletonSDMBase_pinstanceS_TESDataHandler->AddDownloadedContentToFileList();
		BSResource::NotifyClearArchiveRegistry(BSResource::Archive2::ClearRegistryEvent());
		BSResource_RegisterArchiveList(sResourceStartUpArchiveList_uValue_str, 0, 0);
		Main_RegisterResourceArchives();
		BSTextureStreamer::RefreshFromSources();
		if (!BSTSingletonSDMBase_pinstanceS_GameVM) {
			BSTSingletonSDMBase_pinstanceS_GameVM = new (BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer) GameVM;
		}
		GameVM::PostThreadInit();
		ActorValue::QInstance().RegisterActorValues();
		Main_CreatePlayerCharacter();
		BSTSingletonSDMBase_pinstanceS_TESDataHandler->CompileFiles(false);
		BGSAudio::SetESMDataReady(true);
		Main_InitPlayerCharacter();
		Main_RegisterPlayerForEvents();
		PlayerCamera* pCamera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
		NiAVObject* pChild = 0;
		if (Main_spWorldRoot->GetArrayCount() > 0)
			pChild = Main_spWorldRoot->GetAt(0);
		pCamera->SetCameraRoot(pChild);
		pPlayer_2->InitScripts();
		BSTextureStreamer::RefreshFromSources();
		BSTSingletonImplicit<StageEventSource>::QInstance().Notify(MainStatus::StageEvent(2));
		if (!BSTSingletonSDMBase_pinstanceS_DynamicNavmesh) {
			BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = new (BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer) DynamicNavmesh;
		}
		BreakableFXManager::InitSDM();
		pSaveLoadGame->SetChangesBlocked(!bChangesAllowed);
		bResetGame = false;
		bFullReset = false;
	}
	MainMenu::OpenMainMenu(false);
	tes_2->HideLoadingMenu(0, false, real_bf800000, false);
	BSPathManager::QInstance().Resume();
	CleanUpWorld();
	Main_bDoneNewOrLoad = false;
}
}   // namespace ns_Main_PerformGameReset
#pragma pop_macro("SLOTS8")

// @f4 0x140d3c380  game/misc/Main.cpp:8745
namespace ns_Main_InitSky {
class NiDirectionalLight {
public:
  virtual ~NiDirectionalLight();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      _InterlockedIncrement(&p->m_uiRefCount);
  }
  NiPointer(const NiPointer &rhs) {
    T *p = rhs.m_pObject;
    if (p)
      _InterlockedIncrement(&p->m_uiRefCount);
    m_pObject = p;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

struct NiUpdateData {
  float fTime;
  NiCamera* pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
};
class BSMultiBoundNode;
struct NiNodeOps {
  void *objectMethods[58];
  void (*AttachChild)(BSMultiBoundNode *, NiAVObject *, bool);
};
class BSMultiBoundNode {
public:
  NiNodeOps *ops;
};
struct Sun {
  void *skyObject[2];
  NiAVObject *spSunBaseNode, *spSunGlareNode, *spSunBase, *spSunQuery,
      *spSunGlare;
  NiPointer<NiDirectionalLight> spLight, spCloudLight;
};
struct Sky {
  char rootAndWeather[128];
  Sun *pSun;
};
extern Sky *Main_pSky;
extern BSMultiBoundNode *Main_spSkyRoot, *Main_spWeatherRoot;
extern BSFogProperty *Main_spFog;
extern ShadowSceneNode *BSShaderManager_St;
extern void Sky_Initialize(Sky *, BSMultiBoundNode *, BSFogProperty *);
extern void ShadowSceneNode_SetSunLight(ShadowSceneNode *, NiDirectionalLight *);
extern void ShadowSceneNode_SetCloudSunLight(ShadowSceneNode *, NiDirectionalLight *);
extern void NiAVObject_Update(BSMultiBoundNode *, NiUpdateData &);
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned c) : previous(etMemContextS) { etMemContextS = c; }
  ~MemoryContext() { etMemContextS = previous; }
};
class Main {
public:
  static void InitSky();
};

// src: PC_PDB_2019 0x140d3c380
void Main::InitSky() {
  MemoryContext context(90);
  Sky_Initialize(Main_pSky, Main_spSkyRoot, Main_spFog);
  Main_spWeatherRoot->ops->AttachChild(Main_spWeatherRoot,
                                  Main_pSky->pSun->spSunGlareNode, true);
  ShadowSceneNode_SetSunLight(BSShaderManager_St, Main_pSky->pSun
                                   ? Main_pSky->pSun->spLight
                                   : NiPointer<NiDirectionalLight>());
  ShadowSceneNode_SetCloudSunLight(BSShaderManager_St, Main_pSky->pSun
                                   ? Main_pSky->pSun->spCloudLight
                                   : NiPointer<NiDirectionalLight>());
  NiUpdateData SkyUpdateData;
  NiAVObject_Update(Main_spSkyRoot, SkyUpdateData);
  NiUpdateData WeatherUpdateData;
  NiAVObject_Update(Main_spWeatherRoot, WeatherUpdateData);
}
}   // namespace ns_Main_InitSky

// @f4 0x140d3cbe0  game/misc/Main.cpp:6439
namespace ns_Main_DrawWorld_And_UI {
extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_RENDER = 0x18 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};



extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

bool IsDwordAt1ECPositive(const unsigned int* apValue);


namespace InterfaceStrings { const BSFixedString& QPipboyMenu(); }
namespace nsPipboy_LocalMap { void RenderLocalMap(); }

namespace DrawWorld
{
    void Begin();
    void Render_PreUI();
    void NotifyDoneRendering();
    void Render_UI();
    void Render_PostUI();
    void ClearSunShadowFocusTargets();
}

class ImageSpaceManager
{
public:
    static void Copy(int aiSource, int aiTarget);
};

namespace JobListManager
{
    enum RUNNING_STATE { RS_NONE = 0, RS_RUNNING = 1 };
    bool CheckState(RUNNING_STATE aeState);
}

class BSThreadStagesManager
{
public:
    static void SetThreadStage(unsigned int auiStage);
    static void WaitOnThreadStage(unsigned int auiThread, unsigned int auiStage);
};

class Renderer_BSGraphics_gRenderer
{
public:
    void BSGraphics_Renderer_Unlock();
    void BSGraphics_Renderer_Lock();
};

extern Renderer_BSGraphics_gRenderer BSGraphics_gRenderer;


class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
    static char MemoryManager_Instance_cbuffer[];
    static unsigned int MemoryManager_Instance_uiinitFence;
};

extern bool BSCompoundFrustum_bAllocateFromCache;
extern bool bPauseMenuDrawOptimization_uValue_str;
extern bool bFreezeFrameForced;
extern bool taaSavedS;
extern bool bFreezeFrameTargetCopied;
extern int taaPreviousValueS;
extern int BSGraphics_gState_TaaState;

class Main
{
public:
    void DrawWorld_And_UI(bool abBackground);
protected:
    bool DrawGamePause();

    void* pVTable;
    char pad08[0x18];
    unsigned int uiLocalMapRenderDelay;
};

// src: PC_PDB_2019 0x140d3cbe0
void Main::DrawWorld_And_UI(bool abBackground)
{
    {
        AutoMemContext context(MEM_CONTEXT_RENDER);
        BSCompoundFrustum_bAllocateFromCache = true;
        if (!DrawGamePause())
        {
            DrawWorld::Begin();
            bool bFreezeFrame;
            if (!(bPauseMenuDrawOptimization_uValue_str && IsDwordAt1ECPositive((const unsigned int*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)) && !bFreezeFrameForced)
            {
                bFreezeFrame = false;
                if (taaSavedS)
                {
                    taaSavedS = false;
                    BSGraphics_gState_TaaState = taaPreviousValueS;
                }
            }
            else
            {
                bFreezeFrame = true;
                if (!taaSavedS)
                {
                    taaSavedS = true;
                    taaPreviousValueS = BSGraphics_gState_TaaState;
                    BSGraphics_gState_TaaState = 0;
                }
            }
            if (!bFreezeFrame || !bFreezeFrameTargetCopied)
            {
                DrawWorld::Render_PreUI();
                if (bFreezeFrame)
                    ImageSpaceManager::Copy(1, 15);
            }
            bFreezeFrameTargetCopied = bFreezeFrame;
            if (!abBackground)
            {
                DrawWorld::NotifyDoneRendering();
                BSThreadStagesManager::SetThreadStage(5);
            }
            if (bFreezeFrameTargetCopied)
                ImageSpaceManager::Copy(15, 1);
            if (JobListManager::CheckState(JobListManager::RS_RUNNING))
            {
                BSGraphics_gRenderer.BSGraphics_Renderer_Unlock();
                BSThreadStagesManager::WaitOnThreadStage(0, 1);
                BSGraphics_gRenderer.BSGraphics_Renderer_Lock();
            }
            BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->BeginRender();
            DrawWorld::Render_UI();
            if (uiLocalMapRenderDelay && --uiLocalMapRenderDelay == 0)
            {
                UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
                if (pUI->GetMenuOpen(InterfaceStrings::QPipboyMenu()))
                    nsPipboy_LocalMap::RenderLocalMap();
            }
            DrawWorld::Render_PostUI();
            DrawWorld::ClearSunShadowFocusTargets();
        }
        else
        {
            DrawGamePause();
        }
    }
    BSCompoundFrustum_bAllocateFromCache = false;
    if (!abBackground)
        MemoryManager::GetSingleton().GetThreadScrapHeap()->ClearKeepPages();
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->ScreenSpace_RenderMenus();
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->EndRender();
}
}   // namespace ns_Main_DrawWorld_And_UI

// @f4 0x140d3e620  game/misc/Main.cpp:7132
namespace ns_Main_CreatePlayerCharacter {
extern __declspec(thread) uint32_t etMemContextS;

struct AllocatorContext
{
    AllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocatorContext() { etMemContextS = saved; }

    uint32_t saved;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

template <class T>
class NiPointer
{
public:
    NiPointer(T* object = 0)
    {
        if (object) object->IncRef();
        ptr = object;
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRef(); }
    ~NiPointer() { if (ptr) ptr->DecRef(); }

    NiPointer& operator=(T* object)
    {
        if (ptr != object) {
            T* old = ptr;
            if (object) object->IncRef();
            ptr = object;
            if (old) old->DecRef();
        }
        return *this;
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};


class Actor : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
};

class UnkActorSink
{
public:
    virtual ~UnkActorSink();
};

class ObjectRefHandle
{
public:
    ObjectRefHandle();

    uint32_t handle;
};

class PlayerCharacter : public Actor, public UnkActorSink
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0x10, true);
    }
    void operator delete(void* memory);

    PlayerCharacter();

    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t pSinksA_pBuffer;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t CrimeGoldMap_pTerminator;
    uint64_t unk658;
    uint64_t CrimeGoldMap_pTable;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t StolenItemValueMap_pTerminator;
    uint64_t unk688;
    uint64_t StolenItemValueMap_pTable;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6E8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t CurrentMapMarkers_pBuffer;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t VelocityArray_pBuffer;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t RunesCast_pBuffer;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t pAnimationImageSpaceModifierA_pBuffer;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t QuestTargets_pTerminator;
    uint64_t unk810;
    uint64_t QuestTargets_pTable;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t CurrentSayOnceInfosMap_pTerminator;
    uint64_t unk840;
    uint64_t CurrentSayOnceInfosMap_pTable;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t CurrentSpeechRepeatMap_pTerminator;
    uint64_t unk870;
    uint64_t CurrentSpeechRepeatMap_pTable;
    uint64_t unk880;
    uint64_t DroppedRefList_m_pkNext;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;
    uint64_t unk8A8;
    uint64_t pCachedWorldspace;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t kQueuedTargetLoc_pWorld;
    uint64_t kQueuedTargetLoc_pInterior;
    uint64_t kQueuedTargetLoc_pTransitionTel;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;
    uint64_t kQueuedTargetLoc_iArrivalFuncData;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t QueuedFlightLoc_pWorld;
    uint64_t QueuedFlightLoc_pInterior;
    uint64_t QueuedFlightLoc_pTransitionTel;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t QueuedFlightLoc_pWalkThroughDoor;
    uint64_t QueuedFlightLoc_pfnArrivalFunc;
    uint64_t QueuedFlightLoc_iArrivalFuncData;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t pFlightMountPathingSolution;
    uint64_t pFlightMountPreloadCell;
    uint64_t unk9D0;
    uint64_t RumorTopicInfoList_pBuffer;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t pClosestConversation;
    uint64_t pAIConversationRunning;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t spIronsightsDOFInstance_m_pObject;
    uint64_t pCurrentPrisonFaction;
    uint64_t unkA30;
    uint64_t spAutoAimDebugSphere_m_pObject;
    uint64_t pCurrHolotape;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t GrabSpringA_pBuffer;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t sp1stPersonBipedAnim_pPtr;
    uint64_t sp1stPerson3D_m_pObject;
    uint64_t p1stPersonTorso;
    uint64_t p1stPersonEye;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t pPlayerMarkerPath;
    uint64_t unkBD0;
    uint64_t pDefaultClass;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t pPendingPoison;
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint64_t unkC18;
    uint64_t pLastKnownGoodLocation;
    uint64_t sp1stPersonLight_m_pObject;
    uint64_t sp3rdPersonLight_m_pObject;
    uint64_t spPipboyLight_m_pObject;
    uint64_t spNiPipboyLight_m_pObject;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t spTargeted3D_m_pObject;
    uint64_t pCombatGroup;
    uint64_t ActorsToDisplayOnTheHUDArray_pBuffer;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t LastOneHandItemArray_pBuffer;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t pCurrentLocation;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t pResistArrestCrime;
    uint64_t pTintingData;
    uint64_t pComplexion;
    uint64_t pCharGenRace;
    uint64_t pCurrentAlchemyEffect;
    uint64_t pCurrentTemperingInventoryItem;
    uint64_t pCommandTarget;
    uint64_t pWalkThroughDoor;
    uint64_t unkD38;
    uint64_t pStimpakTarget;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t pAllowDialogueCameraScene;
    uint64_t unkD78;
    uint64_t pWeaponAmmoRef;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t pLastUsedPowerArmorMarkerPath;
    uint64_t pLastUsedThrownWeapon;
    uint64_t unkDA8;
    uint64_t LockedTerminalsA_pBuffer;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t BoneMapping1stTo3rdA_pBuffer;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint16_t unkE00;
    bool unkE02_0 : 1;
    bool unkE02_1 : 1;
    bool unkE02_2 : 1;
    bool unkE02_3 : 1;
    bool unkE02_4 : 1;
    bool unkE02_5 : 1;
    bool unkE02_6 : 1;
    bool unkE02_7 : 1;
    uint8_t unkE03;
    uint32_t unkE04;
    uint64_t unkE08;
};

class PlayerRegionState
{
public:
    virtual void Unk00(uint32_t flags);
};

class UnkManager;

extern NiPointer<PlayerCharacter> pPlayer_2;
extern ObjectRefHandle hPlayer_2;
extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void TESForm_SetInGameFormFlags(TESForm* form, uint16_t flags, bool set);
ObjectRefHandle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor* actor);
void BSTSingletonSDM_InitSDM_PlayerRegionState(NiPointer<PlayerCharacter> player);
UnkManager* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
void BGSPlayerMusicChanger_SetPlayer(UnkManager* manager, PlayerCharacter* player);
void TESAudio_InitSDM(UnkActorSink* sink);
bool TESDataHandler_CheckModsLoaded(void* object, uint32_t arg);

void Main_CreatePlayerCharacter()
{
    AllocatorContext context(0x66);
    pPlayer_2 = new PlayerCharacter();
    TESForm_SetInGameFormFlags(pPlayer_2, 0x40, true);
    hPlayer_2 = BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(pPlayer_2);
    pPlayer_2->SetFormID(0x14, true);
    if (BSTSingletonSDMBase_pinstanceS_PlayerRegionState) {
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState->Unk00(0);
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState = 0;
    }
    BSTSingletonSDM_InitSDM_PlayerRegionState(pPlayer_2.ptr);
    BGSPlayerMusicChanger_SetPlayer(BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance(), pPlayer_2);
    TESAudio_InitSDM(pPlayer_2);
    PlayerCharacter* player = pPlayer_2;
    player->unkE02_6 = TESDataHandler_CheckModsLoaded(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0);
}
}   // namespace ns_Main_CreatePlayerCharacter

// @f4 0x140d3f290  game/misc/Main.cpp:7784
namespace ns_Main_RegisterResourceArchives {

class BSFixedString
{
public:
	const char* QString() const;

	void* pData;   // 00
};


// A string in a fixed buffer of N characters.
template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

	bool Set(const T* apString, unsigned __int64 auiLength);
	void MakeLowerCase()
	{
		if (pString)
			_strlwr_s(pString, sLen + 1);
	}
	const T* c_str() const { return pString ? pString : ""; }

	T cBuffer[N];             // 000
	T* pString;               // 108
	unsigned short sLen;      // 110
	unsigned short sMaxLen;   // 112
};

namespace BSResource
{
	class Location;
	class ArchiveFoundStreamCB;

	void RegisterArchive(const char* apName, Location* apLocation, ArchiveFoundStreamCB* apCallback);
	void RegisterArchive2(const char* apName, Location* apLocation, ArchiveFoundStreamCB* apCallback);
	bool Exists(const char* apName, Location* apLocation);
	void RegisterPrefix(const char* apPrefix, const char* apPath, Location* apLocation);
	void RegisterPrefixList(const char* apPrefixList, const char* apPath, Location* apLocation);
}

namespace BSStaticTriShapeDB
{
	void RegisterList(const char* apList);
}

namespace BGSCombinedCellGeometryDB
{
	void RegisterResourceIndexList(const char* apList, unsigned __int64 auiUnknown);
}

namespace NVFlex
{
	bool IsEnabled();
}

void RegisterBSAsFromPluginFile();

class BSSystemUtility
{
public:
	static BSSystemUtility& QInstance();
};

class BSGameDataSystemUtility
{
public:
	static BSGameDataSystemUtility& QInstance();
	static unsigned int GetCCFileCount();
	static const char* GetCCFile(unsigned int auiIndex);

	unsigned char unk000[0x6b0];                                    // 000
	BSTArray<BSFixedString, BSTArrayHeapAllocator> ArchiveNamesA;   // 6B0
};

class TESDataHandler
{
public:
	static void RegisterBaseArchivesForFile(const char* apFileName);

	// Listens for archives being registered while the game registers its archives.
	struct ArchiveRegistrationListener
	{
		virtual int ProcessEvent(const void* apEvent, void* apSource);
	};
};

class _RTL_CRITICAL_SECTION_DEBUG;
class BSThread
{
public:
	enum StackSize : int
	{
	};

	BSThread();
	virtual ~BSThread();
	virtual unsigned int ThreadProc();

	bool Initialize(StackSize aeStackSize, const char* apName);

	_RTL_CRITICAL_SECTION_DEBUG* CriticalSection_CriticalSection_DebugInfo;   // 08
	void* unk10;   // 10
	void* CriticalSection_CriticalSection_OwningThread;   // 18
	void* CriticalSection_CriticalSection_LockSemaphore;   // 20
	void* CriticalSection_CriticalSection_SpinCount;   // 28
	void* m_ThreadHandle;   // 30
	void* m_ParentHandle;   // 38
	void* unk40;   // 40
	void* unk48;   // 48
};

namespace
{
	// The thread that starts the script virtual machine while the game loads.
	class VMInitThread : public BSThread
	{
	public:
		void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
		void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

		VMInitThread() { hDoneEvent = CreateEventA(0, FALSE, FALSE, 0); }
		virtual ~VMInitThread();
		virtual unsigned int ThreadProc();

		HANDLE hDoneEvent;   // 50
	};
}

extern SettingT<INISettingCollection> bInvalidateOlderFiles;
extern SettingT<INISettingCollection> sResourcePrefixList;

// archive and file list settings whose names are not in the symbol map (their string values)
extern const char* sResourceIndexFileList_uValue_str;
extern const char* sResourceArchiveList_uValue_str;
extern const char* sResourceArchive2List_uValue_str;
extern const char* sResourceArchiveList2_uValue_str;
extern const char* sResourceDataDirsFinal_uValue_str;
extern const char* sGeometryPackageList_uValue_str;
extern const char* sCellResourceIndexFileList_uValue_str;

extern bool bfirstinit;              // the VM init thread still has to be started
extern VMInitThread* VMInitThread_pInstance;     // the VM init thread


inline BSFixedString* begin(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray)
{
	BSFixedString* pItem = 0;
	if (arArray.size)
		pItem = static_cast<BSFixedString*>(arArray.data);
	return pItem;
}
inline BSFixedString* end(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray)
{
	if (!arArray.size)
		return 0;
	return static_cast<BSFixedString*>(arArray.data) + arArray.size;
}

void BSResource_RegisterArchiveList(const char* apList, void* apUnknown1, void* apUnknown2);
void BSResource_RegisterArchive2List(const char* apList, void* apUnknown1, void* apUnknown2);
void BSResource_RegisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* apListener);
void BSResource_UnregisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* apListener);
void MemoryManager_CleanCompactingStore(MemoryManager* apManager, bool abUnknown);   // MemoryManager::CleanCompactingStore

namespace
{
	// src: PC_PDB_2019 0x140d3f290
	void Main_RegisterResourceArchives()
	{
		BSResource_RegisterArchiveList(sResourceArchiveList_uValue_str, 0, 0);
		BSResource_RegisterArchiveList(sResourceArchiveList2_uValue_str, 0, 0);
		BSResource_RegisterArchive2List(sResourceIndexFileList_uValue_str, 0, 0);
		BSResource_RegisterArchive2List(sResourceArchive2List_uValue_str, 0, 0);

		{
			TESDataHandler::ArchiveRegistrationListener registrationListener;
			BSResource_RegisterArchive2RegisteredEvent(&registrationListener);

			BSSystemUtility::QInstance();
			BSGameDataSystemUtility& rUtility = BSGameDataSystemUtility::QInstance();
			for (BSFixedString& rName : rUtility.ArchiveNamesA)
				BSResource::RegisterArchive2(rName.QString(), 0, 0);

			for (unsigned int i = 0; i < BSGameDataSystemUtility::GetCCFileCount(); ++i)
			{
				const char* pFile = BSGameDataSystemUtility::GetCCFile(i);
				BSStringT<char, 260, FixedLengthMemoryManagementPol> dataName;
				dataName.Set(pFile, 0);
				dataName.MakeLowerCase();
				if (BSResource::Exists(dataName.c_str(), 0))
					TESDataHandler::RegisterBaseArchivesForFile(pFile);
			}

			BSResource_UnregisterArchive2RegisteredEvent(&registrationListener);
		}

		RegisterBSAsFromPluginFile();
		BSStaticTriShapeDB::RegisterList(sGeometryPackageList_uValue_str);
		BGSCombinedCellGeometryDB::RegisterResourceIndexList(sCellResourceIndexFileList_uValue_str, 0);
		if (NVFlex::IsEnabled())
			BSResource::RegisterArchive("Fallout4 - Nvflex.ba2", 0, 0);

		if (bInvalidateOlderFiles.uValue.b)
		{
			const char* pPrefixList = sResourcePrefixList.uValue.str;
			if (pPrefixList && *pPrefixList)
				BSResource::RegisterPrefixList(pPrefixList, "data\\", 0);
			else
				BSResource::RegisterPrefix("data\\", "data\\", 0);
		}
		else
		{
			const char* pPrefixList = sResourceDataDirsFinal_uValue_str;
			if (pPrefixList && *pPrefixList)
				BSResource::RegisterPrefixList(pPrefixList, "data\\", 0);
		}

		if (bfirstinit)
		{
			VMInitThread_pInstance = new VMInitThread;
			VMInitThread_pInstance->Initialize(static_cast<BSThread::StackSize>(0x10000), "VMInitThread");
			bfirstinit = false;
		}

		MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);

	}
}
}   // namespace ns_Main_RegisterResourceArchives

// @f4 0x140d41330  game/misc/Main.cpp:5100
namespace ns_ApplyPlayerFlyMountSpeedScaling {
namespace {

struct Vec3
{
    float x;
    float y;
    float z;
};

struct Target
{
    virtual void Release(uint32_t flags) = 0;
    virtual void unk08() = 0;
    virtual float unk10() = 0;
    virtual float unk18() = 0;
    virtual float unk20() = 0;
    virtual void unk28(Vec3* out) = 0;

    long refCount;
    uint32_t unk0c;
    float positionX;
    float positionY;
    float positionZ;
    float blend;
    float value20;
    float value24;
    float value28;
};

struct TargetRef
{
    TargetRef(Target* object) : target(object)
    {
        if (target)
            _InterlockedIncrement(&target->refCount);
    }
    ~TargetRef()
    {
        if (_InterlockedDecrement(&target->refCount) == 0)
            target->Release(1);
    }
    Target* target;
};

struct Source
{
    void* provider;
};

struct Link
{
    uint8_t unk00[0x100];
    Target* target;
};

struct Holder
{
    Link* link;
};

struct CountRef
{
    uint32_t* count;
};

} // namespace

extern "C" {
extern uint8_t bUsePlayerFlyMountSpeedScale_uValue_str;
extern float fPlayerFlyMountMinSpeed_uValue_str;
extern float real_3f800000;
extern int32_t iPlayerFlyMountHighQueuedRefCount_uValue_str;
extern void* tes_2;
float Actor_GetNormalizedSpeedFromMoveMode(void* provider, uint32_t first, uint32_t second);
void TES_ForEachBufferedCell_lambda_d5ea5ca5(void* manager, CountRef* out);
}

// src: PC_PDB_2019 0x140d41330
void ApplyPlayerFlyMountSpeedScaling(Source* aspMount, Holder* aspRequest)
{
    if (bUsePlayerFlyMountSpeedScale_uValue_str != 1)
        return;
    if (aspRequest->link == 0)
        return;

    float value = Actor_GetNormalizedSpeedFromMoveMode(aspMount->provider, 0, 0);
    if (!(value > fPlayerFlyMountMinSpeed_uValue_str))
        return;

    uint32_t queuedRefCount = 0;
    CountRef countRef;
    countRef.count = &queuedRefCount;
    TES_ForEachBufferedCell_lambda_d5ea5ca5(tes_2, &countRef);

    int32_t maxCount = iPlayerFlyMountHighQueuedRefCount_uValue_str;
    queuedRefCount = queuedRefCount < static_cast<uint32_t>(maxCount) ? queuedRefCount : static_cast<uint32_t>(maxCount);

    float factor = real_3f800000;
    float delta = value - fPlayerFlyMountMinSpeed_uValue_str;
    float ratio = static_cast<float>(queuedRefCount) / static_cast<float>(maxCount);
    float blend = (factor - ratio) * delta + fPlayerFlyMountMinSpeed_uValue_str;

    Target* target = aspRequest->link->target;
    TargetRef targetRef(target);
    Vec3 rotSpeedMult;
    target->unk28(&rotSpeedMult);
    float a = target->unk20();
    float b = target->unk18();
    float c = target->unk10();
    target->blend = blend;
    target->value24 = b;
    target->value20 = c;
    Vec3* pp = target ? (Vec3*)&target->positionX : 0;
    pp->x = rotSpeedMult.x;
    pp->y = rotSpeedMult.y;
    pp->z = rotSpeedMult.z;
    float* end = &target->value28;
    *end = a;
}
}   // namespace ns_ApplyPlayerFlyMountSpeedScaling

// @f4 0x140d41c00  game/misc/Main.cpp:6236
namespace ns_Main_lambda_ac06c835_operator_call {
template <unsigned Bits, unsigned Age>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public U {
};


class TESNPC {
public:
    char pad[0x108];
    unsigned long long flags;
    bool IsFlagSet() const { return ((flags >> 39) & 1) != 0; }
};

class Actor {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4c();
    virtual void Unk4d();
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
    virtual void Unk70();
    virtual void Unk71();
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
    virtual void Unk8b();
    virtual TESNPC* GetNPC();
    char pad8[0x18];
    BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    T* m_pObject;
};


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct Main_lambda_ac06c835_operator_call_lambda {
    bool* pbResult;
    BSContainer::ForEachResult Main_lambda_ac06c835_operator_call(BSPointerHandle<Actor>& aActor) const;
};

BSContainer::ForEachResult Main_lambda_ac06c835_operator_call_lambda::Main_lambda_ac06c835_operator_call(BSPointerHandle<Actor>& aActor) const
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aActor, spactor);
    *pbResult = spactor.m_pObject && spactor.m_pObject->GetNPC() && !spactor.m_pObject->GetNPC()->IsFlagSet();
    return *pbResult ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_Main_lambda_ac06c835_operator_call

// @f4 0x140d43200  bscore/BSTArray.h:614
struct Cell {
    uint8_t pad0[0x44];
    uint8_t state;
};

struct ObjectRef {
    void** vtable;
    uint8_t pad8[0xb0];
    Cell* cell;
    uint8_t padc0[0x4a];
    uint8_t flag;
};

struct RefIterator {
    ObjectRef** ptr;

    RefIterator(ObjectRef** p) : ptr(p) {}
    ~RefIterator() {}

    bool operator!=(const RefIterator& other) const {
        return ptr != other.ptr;
    }

    RefIterator& operator++() {
        ++ptr;
        return *this;
    }

    ObjectRef*& operator*() const {
        return *ptr;
    }
};

struct RefArray {
    ObjectRef** data;
    uint8_t pad8[0x8];
    uint32_t size;

    bool empty() const { return size == 0; }
    RefIterator begin() const { return RefIterator(empty() ? 0 : data); }
    RefIterator end() const { return RefIterator(empty() ? 0 : data + size); }
};

static inline bool AlwaysTrue() {
    return true;
}

extern uint32_t Main_iSceneIsComplex;
extern void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(RefArray* arr, uint32_t index, uint32_t count);
extern void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(RefArray* arr, uint32_t index, uint32_t count);

void BSTArray_ConditionalRemove_lambda_5101354c(RefArray* arr, void*, bool removeFast) {
    RefIterator it = arr->begin();
    while (AlwaysTrue() && it != arr->end()) {
        if (*it && (((void* (*)(ObjectRef*))(*it)->vtable[0x460 / 8])(*it) != 0 || (*it)->flag == 1) && (*it)->cell) {
            if ((*it)->cell->state == 8) {
                ++Main_iSceneIsComplex;
            }
            ++it;
        } else {
            uint32_t index = (uint32_t)(it.ptr - arr->data);
            if (removeFast) {
                BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(arr, index, 1);
                if (arr->empty()) {
                    it.ptr = 0;
                } else {
                    it.ptr = arr->data + index;
                }
            } else {
                BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(arr, index, 1);
                if (arr->empty()) {
                    it.ptr = 0;
                } else {
                    it.ptr = arr->data + index;
                }
            }
        }
    }
}

// @f4 0x140d43940  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_FindStartingWorld {
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::FindStartingWorld>
// src: PC_PDB_2019 0x140d43940
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const char* apString) throw();
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
    void* pData;
};


template <class T> class Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : (T*)data; }
    T* end() { return size == 0 ? NULL : (T*)data + size; }
};

namespace {
struct FindStartingWorld
{
    TESForm* pWorld;
    BSFixedString kName;
    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        BSFixedString kEditorID;
        kEditorID = apForm->GetFormEditorID();
        if (kEditorID == kName)
        {
            pWorld = apForm;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }
};
}

class TESDataHandler
{
public:
    char pad[0x68];
    Array<TESForm*> formArrays[0x80]; // +0x68
    template <class F> void ForEachFormOfType(int aeType, F& arFunctor);
};

template <class F> void TESDataHandler::ForEachFormOfType(int aeType, F& arFunc)
{
    Array<TESForm*>& arr = formArrays[aeType];
    for (TESForm** it = arr.begin(), **last = arr.end(); it != last; ++it)
    {
        if (*it)
        {
            if (arFunc(*it) == BSContainer::kStop)
                break;
        }
    }
}

template void TESDataHandler::ForEachFormOfType<FindStartingWorld>(int, FindStartingWorld&);
}   // namespace ns_TESDataHandler_ForEachFormOfType_FindStartingWorld

// @f4 0x140d43a50  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_PlayerRegionState {
// src: PC_PDB_2019 0x140d43a50

class NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    virtual void Unused();
    virtual void DeleteThis();

    volatile long m_refCount;
};

class PlayerCharacter
{
public:
    unsigned char m_reserved[0x20];
    NiRefObject m_refObject;
};

template <class T>
class NiPointer
{
public:
    NiPointer(NiPointer const& aCopy)
    {
        T* pObject = aCopy.mpObject;
        if (pObject)
            pObject->m_refObject.IncRefCount();

        mpObject = pObject;
    }

    ~NiPointer()
    {
        if (mpObject)
            mpObject->m_refObject.DecRefCount();
    }

    T* mpObject;
};


template <class T>
class BSTSingletonSDMOpStaticBuffer
{
public:
    template <class Arg>
    static T* Create(Arg aArg);
};

template <class T, template <class> class Op>
class BSTSingletonSDM
{
public:
    template <class Arg>
    static void InitSDM(Arg aArg);
};

extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;

template <class T, template <class> class Op>
template <class Arg>
void BSTSingletonSDM<T, Op>::InitSDM(Arg aArg1)
{
    Arg pArg = aArg1;

    if (!BSTSingletonSDMBase_pinstanceS_PlayerRegionState)
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState = Op<T>::Create(pArg);
}

template void BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer>::InitSDM<NiPointer<PlayerCharacter> >(
    NiPointer<PlayerCharacter>);
}   // namespace ns_BSTSingletonSDM_InitSDM_PlayerRegionState

// @f4 0x140d478b0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_dtor {
void BSFixedStringCS_dtor(void* a_string);

// The other one-pointer string kind the value holds; its destructor is the routine at 0x141b427e0.
struct PooledStringB
{
	~PooledStringB() { BSFixedStringCS_dtor(this); }

	const char* m_data;
};

// The value this source holds: two one-pointer strings (layout from this destructor).
class HUDSubtitleDisplayEvent
{
public:
	PooledStringB m_first;
	PooledStringB m_second;
};


template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};


// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;

void BSTEventSource_UnregisterSink_HUDSubtitleDisplayEvent(void* a_sinks, void* a_sink);
void BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValue(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock after the value).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDSubtitleDisplayEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValue, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDSubtitleDisplayEvent>::~BSTValueEventSource()
{
	if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent)
		BSTEventSource_UnregisterSink_HUDSubtitleDisplayEvent(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent->m_sinks, this);
	BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValue(this);
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_dtor

// @f4 0x140d4b470  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MovementControllerActiveSetDescription_1024 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct NamePairEntry
{
    BSFixedString name;
    BSFixedString value;
    uint64_t unk10;
    uint64_t unk18;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t IsLocal() const { return capacity >> 31; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct NamePairArray : BSTSmallArrayHeapAllocator<0x400>
{
    NamePairEntry* GetData() { return static_cast<NamePairEntry*>(IsLocal() ? static_cast<void*>(local) : heap); }

    void BSTArray_Clear_MovementControllerActiveSetDescription_1024(bool freeMemory);

    uint32_t size;
};

void NamePairArray::BSTArray_Clear_MovementControllerActiveSetDescription_1024(bool abFreeMemory)
{
    if (GetData())
    {
        uint32_t count = size;
        NamePairEntry* item = GetData();
        for (uint32_t i = 0; i < count; ++i)
        {
            item->~NamePairEntry();
            ++item;
        }
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementControllerActiveSetDescription_1024

// @f4 0x140d4bdf0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDSubtitleDisplayEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValue

// @f4 0x140d515e0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDSubtitleDisplayEvent>::ProcessEvent(const BSTValueRequestEvent<HUDSubtitleDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDSubtitleDisplayEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDSubtitleDisplayEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDSubtitleDisplayEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ProcessEvent

// @f4 0x140d51870  game/misc/Main.cpp:1878
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_PositionPlayerEvent {

enum BSEventNotifyControl { kContinue };


// Only the first of its five sink bases is needed here.
class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

class BSPathManager
{
public:
    BSPathManager();
    static BSPathManager* QInstance();
    void CompleteAllBackgroundPaths();

    // Layout from the constructor (0x1424a4830): it clears 0x00, 0x08, 0x10 and the flag at 0x19.
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint8_t uiUnknown18;
    bool bUnknown19; // set on event type 1, cleared on type 2; meaning unknown
};

extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned int BSPathManager_QInstance_local_static_guard;
void atexit_BSPathManager_QInstance_instance();

inline BSPathManager* BSPathManager::QInstance()
{
    if (!(BSPathManager_QInstance_local_static_guard & 1))
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        new (&BSPathManager_QInstance_instance) BSPathManager;
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    return &BSPathManager_QInstance_instance;
}

// Memory-context guard name is inferred.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x140d51870
BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(
    const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*)
{
    MemoryContextScope context(71);
    if (arEvent.eType == PositionPlayerEvent::POSITION_PLAYER_PRE_UPDATE_PACKAGES)
    {
        BSPathManager::QInstance()->bUnknown19 = true;
    }
    else if (arEvent.eType == PositionPlayerEvent::POSITION_PLAYER_POST_UPDATE_PACKAGES)
    {
        BSPathManager::QInstance()->CompleteAllBackgroundPaths();
        BSPathManager::QInstance()->bUnknown19 = false;
    }
    return kContinue;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_PositionPlayerEvent

// @f4 0x142a9f730  game/misc/Main.cpp:1680
namespace ns_init_bAllowMergeInstancing {
// src: PC_PDB_2019 0x142a9f730: bAllowMergeInstancing. One definition, two functions: its dynamic initializer 0x142a9f730 and its atexit
// destructor 0x142bd9a60.
SettingT<INISettingCollection> bAllowMergeInstancing("bAllowMergeInstancing:Display", true);
}   // namespace ns_init_bAllowMergeInstancing

// @f4 0x142a9f790  game/misc/Main.cpp:527
// src: PC_PDB_2019 0x142a9f790: bAllowTextureFallback. One definition, two functions: its dynamic initializer 0x142a9f790 and its atexit
// destructor 0x142bd9aa0.
SettingT<INISettingCollection> bAllowTextureFallback("bAllowTextureFallback:General", true);

// @f4 0x142a9f7f0  game/misc/Main.cpp:3038
namespace ns_init_bAllowYesToAll {
// src: PC_PDB_2019 0x142a9f7f0: bAllowYesToAll. One definition, two functions: its dynamic initializer 0x142a9f7f0 and its atexit
// destructor 0x142bd9ae0.
SettingT<INISettingCollection> bAllowYesToAll("bAllowYesToAll:MESSAGES", true);
}   // namespace ns_init_bAllowYesToAll

// @f4 0x142a9f850  game/misc/Main.cpp:1431
// src: PC_PDB_2019 0x142a9f850: bAlwaysActive. One definition, two functions: its dynamic initializer 0x142a9f850 and its atexit
// destructor 0x142bd9b20.
SettingT<INISettingCollection> bAlwaysActive("bAlwaysActive:General", false);

// @f4 0x142a9f8b0  game/misc/Main.cpp:442
namespace ns_init_bAutoloadDLC {
// src: PC_PDB_2019 0x142a9f8b0: bAutoloadDLC. One definition, two functions: its dynamic initializer 0x142a9f8b0 and its atexit
// destructor 0x142bd9b60.
SettingT<INISettingCollection> bAutoloadDLC("bAutoloadDLC:General", true);
}   // namespace ns_init_bAutoloadDLC

// @f4 0x142a9f910  game/misc/Main.cpp:2894
// src: PC_PDB_2019 0x142a9f910: bBlockMessageBoxes. One definition, two functions: its dynamic initializer 0x142a9f910 and its atexit
// destructor 0x142bd9ba0.
SettingT<INISettingCollection> bBlockMessageBoxes("bBlockMessageBoxes:MESSAGES", true);

// @f4 0x142a9f970  game/misc/Main.cpp:1706
namespace ns_init_bBuildPrimitives {
// src: PC_PDB_2019 0x142a9f970: bBuildPrimitives. One definition, two functions: its dynamic initializer 0x142a9f970 and its atexit
// destructor 0x142bd9be0.
SettingT<INISettingCollection> bBuildPrimitives("bBuildPrimitives:Display", false);
}   // namespace ns_init_bBuildPrimitives

// @f4 0x142a9f9d0  game/misc/Main.cpp:1433
// src: PC_PDB_2019 0x142a9f9d0: bCRTMemoryChecks. One definition, two functions: its dynamic initializer 0x142a9f9d0 and its atexit
// destructor 0x142bd9c20.
SettingT<INISettingCollection> bCRTMemoryChecks("bCRTMemoryChecks:General", false);

// @f4 0x142a9fa30  game/misc/Main.cpp:1557
namespace ns_init_bCameraPathRecord {
// src: PC_PDB_2019 0x142a9fa30: bCameraPathRecord. One definition, two functions: its dynamic initializer 0x142a9fa30 and its atexit
// destructor 0x142bd9c60.
SettingT<INISettingCollection> bCameraPathRecord("bRecord:CameraPath", false);
}   // namespace ns_init_bCameraPathRecord

// @f4 0x142a9fa90  game/misc/Main.cpp:1556
// src: PC_PDB_2019 0x142a9fa90: bCameraPathStart. One definition, two functions: its dynamic initializer 0x142a9fa90 and its atexit
// destructor 0x142bd9ca0.
SettingT<INISettingCollection> bCameraPathStart("bStart:CameraPath", false);

// @f4 0x142a9faf0  game/misc/Main.cpp:1501
namespace ns_init_bChangeTimeMultSlowly {
// src: PC_PDB_2019 0x142a9faf0: bChangeTimeMultSlowly. One definition, two functions: its dynamic initializer 0x142a9faf0 and its atexit
// destructor 0x142bd9ce0.
SettingT<INISettingCollection> bChangeTimeMultSlowly("bChangeTimeMultSlowly:General", true);
}   // namespace ns_init_bChangeTimeMultSlowly

// @f4 0x142a9fb50  game/misc/Main.cpp:1631
// src: PC_PDB_2019 0x142a9fb50: bCheckRuntimeCollisions. One definition, two functions: its dynamic initializer 0x142a9fb50 and its atexit
// destructor 0x142bd9d20.
SettingT<INISettingCollection> bCheckRuntimeCollisions("bCheckRuntimeCollisions:Archive", false);

// @f4 0x142a9fbb0  game/misc/Main.cpp:2896
namespace ns_init_bDisableAssertQueuing {
// src: PC_PDB_2019 0x142a9fbb0: bDisableAssertQueuing. One definition, two functions: its dynamic initializer 0x142a9fbb0 and its atexit
// destructor 0x142bd9d60.
SettingT<INISettingCollection> bDisableAssertQueuing("bDisableAssertQueuing:MESSAGES", true);
}   // namespace ns_init_bDisableAssertQueuing

// @f4 0x142a9fc10  game/misc/Main.cpp:1552
// src: PC_PDB_2019 0x142a9fc10: bDisplayBoundingVolumes. One definition, two functions: its dynamic initializer 0x142a9fc10 and its atexit
// destructor 0x142bd9da0.
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);

// @f4 0x142a9fc70  game/misc/Main.cpp:1570
namespace ns_init_bDisplayLODLandINI {
// src: PC_PDB_2019 0x142a9fc70: bDisplayLODLandINI. One definition, two functions: its dynamic initializer 0x142a9fc70 and its atexit
// destructor 0x142bd9de0.
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);
}   // namespace ns_init_bDisplayLODLandINI

// @f4 0x142a9fcd0  game/misc/Main.cpp:1654
// src: PC_PDB_2019 0x142a9fcd0: bDynamicObjectQueryManager. One definition, two functions: its dynamic initializer 0x142a9fcd0 and its atexit
// destructor 0x142bd9e20.
SettingT<INISettingCollection> bDynamicObjectQueryManager("bDynamicObjectQueryManager:Display", true);

// @f4 0x142a9fd30  game/misc/Main.cpp:1523
namespace ns_init_bEnableAsyncLoads {
// src: PC_PDB_2019 0x142a9fd30: bEnableAsyncLoads. One definition, two functions: its dynamic initializer 0x142a9fd30 and its atexit
// destructor 0x142bd9e60.
SettingT<INISettingCollection> bEnableAsyncLoads("bEnableAsyncLoads:Audio", true);
}   // namespace ns_init_bEnableAsyncLoads

// @f4 0x142a9fd90  game/misc/Main.cpp:1522
// src: PC_PDB_2019 0x142a9fd90: bEnableAudio. One definition, two functions: its dynamic initializer 0x142a9fd90 and its atexit
// destructor 0x142bd9ea0.
SettingT<INISettingCollection> bEnableAudio("bEnableAudio:Audio", true);

// @f4 0x142a9fdf0  game/misc/Main.cpp:1553
namespace ns_init_bEnableBoundingVolumeOcclusion {
// src: PC_PDB_2019 0x142a9fdf0: bEnableBoundingVolumeOcclusion. One definition, two functions: its dynamic initializer 0x142a9fdf0 and its atexit
// destructor 0x142bd9ee0.
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", true);
}   // namespace ns_init_bEnableBoundingVolumeOcclusion

// @f4 0x142a9fe50  game/misc/Main.cpp:1434
// src: PC_PDB_2019 0x142a9fe50: bEnableFileCaching. One definition, two functions: its dynamic initializer 0x142a9fe50 and its atexit
// destructor 0x142bd9f20.
SettingT<INISettingCollection> bEnableFileCaching("bEnableFileCaching:General", false);

// @f4 0x142a9feb0  game/misc/Main.cpp:1486
namespace ns_init_bEnableFileStreamer {
// src: PC_PDB_2019 0x142a9feb0: bEnableFileStreamer. One definition, two functions: its dynamic initializer 0x142a9feb0 and its atexit
// destructor 0x142bd9f60.
SettingT<INISettingCollection> bEnableFileStreamer("bEnableFileStreamer:General", true);
}   // namespace ns_init_bEnableFileStreamer

// @f4 0x142a9ff10  game/misc/Main.cpp:1711
// src: PC_PDB_2019 0x142a9ff10: bEnableLayerDebugging. One definition, two functions: its dynamic initializer 0x142a9ff10 and its atexit
// destructor 0x142bd9fa0.
SettingT<INISettingCollection> bEnableLayerDebugging("bEnableLayerDebugging:Controls", true);

// @f4 0x142a9ff70  game/misc/Main.cpp:1640
namespace ns_init_bInvalidateOlderFiles {
// src: PC_PDB_2019 0x142a9ff70: bInvalidateOlderFiles. One definition, two functions: its dynamic initializer 0x142a9ff70 and its atexit
// destructor 0x142bd9fe0.
SettingT<INISettingCollection> bInvalidateOlderFiles("bInvalidateOlderFiles:Archive", false);
}   // namespace ns_init_bInvalidateOlderFiles

// @f4 0x142a9ffd0  game/misc/Main.cpp:480
// src: PC_PDB_2019 0x142a9ffd0: bLaunchVisibilityQueriesInPlayerUpdate. One definition, two functions: its dynamic initializer 0x142a9ffd0 and its atexit
// destructor 0x142bda020.
SettingT<INISettingCollection> bLaunchVisibilityQueriesInPlayerUpdate("bLaunchVisibilityQueriesInPlayerUpdate:General", true);

// @f4 0x142aa0030  game/misc/Main.cpp:1702
namespace ns_init_bLoadMarkers {
// src: PC_PDB_2019 0x142aa0030: bLoadMarkers. One definition, two functions: its dynamic initializer 0x142aa0030 and its atexit
// destructor 0x142bda060.
SettingT<INISettingCollection> bLoadMarkers("bLoadMarkers:Display", true);
}   // namespace ns_init_bLoadMarkers

// @f4 0x142aa0090  game/misc/Main.cpp:1681
// src: PC_PDB_2019 0x142aa0090: bMergeInstancingOnAllCombinedMeshes. One definition, two functions: its dynamic initializer 0x142aa0090 and its atexit
// destructor 0x142bda0a0.
SettingT<INISettingCollection> bMergeInstancingOnAllCombinedMeshes("bMergeInstancingOnAllCombinedMeshes:Display", false);

// @f4 0x142aa00f0  game/misc/Main.cpp:1655
namespace ns_init_bMultiThreadedAccumulation {
// src: PC_PDB_2019 0x142aa00f0: bMultiThreadedAccumulation. One definition, two functions: its dynamic initializer 0x142aa00f0 and its atexit
// destructor 0x142bda0e0.
SettingT<INISettingCollection> bMultiThreadedAccumulation("bMultiThreadedAccumulation:Display", true);
}   // namespace ns_init_bMultiThreadedAccumulation

// @f4 0x142aa0150  game/misc/Main.cpp:1649
// src: PC_PDB_2019 0x142aa0150: bMultiThreadedRendering. One definition, two functions: its dynamic initializer 0x142aa0150 and its atexit
// destructor 0x142bda120.
SettingT<INISettingCollection> bMultiThreadedRendering("bMultiThreadedRendering:Display", false);

// @f4 0x142aa01b0  game/misc/Main.cpp:1650
namespace ns_init_bMultiThreadedRenderingDFL {
// src: PC_PDB_2019 0x142aa01b0: bMultiThreadedRenderingDFL. One definition, two functions: its dynamic initializer 0x142aa01b0 and its atexit
// destructor 0x142bda160.
SettingT<INISettingCollection> bMultiThreadedRenderingDFL("bMultiThreadedRenderingDFL:Display", false);
}   // namespace ns_init_bMultiThreadedRenderingDFL

// @f4 0x142aa0210  game/misc/Main.cpp:1651
// src: PC_PDB_2019 0x142aa0210: bMultiThreadedRenderingFWD. One definition, two functions: its dynamic initializer 0x142aa0210 and its atexit
// destructor 0x142bda1a0.
SettingT<INISettingCollection> bMultiThreadedRenderingFWD("bMultiThreadedRenderingFWD:Display", false);

// @f4 0x142aa0270  game/misc/Main.cpp:1653
namespace ns_init_bMultiThreadedRenderingPPLD {
// src: PC_PDB_2019 0x142aa0270: bMultiThreadedRenderingPPLD. One definition, two functions: its dynamic initializer 0x142aa0270 and its atexit
// destructor 0x142bda1e0.
SettingT<INISettingCollection> bMultiThreadedRenderingPPLD("bMultiThreadedRenderingPPLD:Display", false);
}   // namespace ns_init_bMultiThreadedRenderingPPLD

// @f4 0x142aa02d0  game/misc/Main.cpp:1652
// src: PC_PDB_2019 0x142aa02d0: bMultiThreadedRenderingPPM. One definition, two functions: its dynamic initializer 0x142aa02d0 and its atexit
// destructor 0x142bda220.
SettingT<INISettingCollection> bMultiThreadedRenderingPPM("bMultiThreadedRenderingPPM:Display", false);

// @f4 0x142aa0330  game/misc/Main.cpp:1656
namespace ns_init_bMultiThreadedRenderingUNP {
// src: PC_PDB_2019 0x142aa0330: bMultiThreadedRenderingUNP. One definition, two functions: its dynamic initializer 0x142aa0330 and its atexit
// destructor 0x142bda260.
SettingT<INISettingCollection> bMultiThreadedRenderingUNP("bMultiThreadedRenderingUNP:Display", true);
}   // namespace ns_init_bMultiThreadedRenderingUNP

// @f4 0x142aa0390  game/misc/Main.cpp:482
// src: PC_PDB_2019 0x142aa0390: bPauseMenuDrawOptimization. One definition, two functions: its dynamic initializer 0x142aa0390 and its atexit
// destructor 0x142bda2a0.
SettingT<INISettingCollection> bPauseMenuDrawOptimization("bPauseMenuDrawOptimization:Display", true);

// @f4 0x142aa0450  game/misc/Main.cpp:490
namespace ns_init_bPipboyCompanionEnabled {
// src: PC_PDB_2019 0x142aa0450: bPipboyCompanionEnabled. One definition, two functions: its dynamic initializer 0x142aa0450 and its atexit
// destructor 0x142bda320.
SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled("bPipboyCompanionEnabled:General", false);
}   // namespace ns_init_bPipboyCompanionEnabled

// @f4 0x142aa04b0  game/misc/Main.cpp:1565
// src: PC_PDB_2019 0x142aa04b0: bPreCullActors. One definition, two functions: its dynamic initializer 0x142aa04b0 and its atexit
// destructor 0x142bda360.
SettingT<INISettingCollection> bPreCullActors("bPreCullActors:General", true);

// @f4 0x142aa0510  game/misc/Main.cpp:1673
namespace ns_init_bPreloadPlayerFlyMountPathCells {
// src: PC_PDB_2019 0x142aa0510: bPreloadPlayerFlyMountPathCells. One definition, two functions: its dynamic initializer 0x142aa0510 and its atexit
// destructor 0x142bda3a0.
SettingT<INISettingCollection> bPreloadPlayerFlyMountPathCells("bPreloadPlayerFlyMountPathCells:General", true);
}   // namespace ns_init_bPreloadPlayerFlyMountPathCells

// @f4 0x142aa0570  game/misc/Main.cpp:1499
// src: PC_PDB_2019 0x142aa0570: bRunVTuneTest. One definition, two functions: its dynamic initializer 0x142aa0570 and its atexit
// destructor 0x142bda3e0.
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);

// @f4 0x142aa05d0  game/misc/Main.cpp:1701
namespace ns_init_bShowMarkersGame {
// src: PC_PDB_2019 0x142aa05d0: bShowMarkersGame. One definition, two functions: its dynamic initializer 0x142aa05d0 and its atexit
// destructor 0x142bda420.
SettingT<INISettingCollection> bShowMarkersGame("bShowMarkers:Display", false);
}   // namespace ns_init_bShowMarkersGame

// @f4 0x142aa0630  game/misc/Main.cpp:457
// src: PC_PDB_2019 0x142aa0630: bSkipStreamInstall. One definition, two functions: its dynamic initializer 0x142aa0630 and its atexit
// destructor 0x142bda460.
SettingT<INISettingCollection> bSkipStreamInstall("bSkipStreamInstall:StreamInstall", true);

// @f4 0x142aa0690  game/misc/Main.cpp:1430
namespace ns_init_bUseArchives {
// src: PC_PDB_2019 0x142aa0690: bUseArchives. One definition, two functions: its dynamic initializer 0x142aa0690 and its atexit
// destructor 0x142bda4a0.
SettingT<INISettingCollection> bUseArchives("bUseArchives:Archive", true);
}   // namespace ns_init_bUseArchives

// @f4 0x142aa06f0  game/misc/Main.cpp:1597
// src: PC_PDB_2019 0x142aa06f0: bUseBackgroundFileLoader. One definition, two functions: its dynamic initializer 0x142aa06f0 and its atexit
// destructor 0x142bda4e0.
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);

// @f4 0x142aa0750  game/misc/Main.cpp:1564
namespace ns_init_bUseHardDriveCache {
// src: PC_PDB_2019 0x142aa0750: bUseHardDriveCache. One definition, two functions: its dynamic initializer 0x142aa0750 and its atexit
// destructor 0x142bda520.
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);
}   // namespace ns_init_bUseHardDriveCache

// @f4 0x142aa07b0  game/misc/Main.cpp:1670
// src: PC_PDB_2019 0x142aa07b0: bUsePlayerFlyMountCellNextCellQueue. One definition, two functions: its dynamic initializer 0x142aa07b0 and its atexit
// destructor 0x142bda560.
SettingT<INISettingCollection> bUsePlayerFlyMountCellNextCellQueue("bUsePlayerFlyMountCellNextCellQueue:General", true);

// @f4 0x142aa0810  game/misc/Main.cpp:1671
namespace ns_init_bUsePlayerFlyMountCellUpdateCustomGridCenter {
// src: PC_PDB_2019 0x142aa0810: bUsePlayerFlyMountCellUpdateCustomGridCenter. One definition, two functions: its dynamic initializer 0x142aa0810 and its atexit
// destructor 0x142bda5a0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateCustomGridCenter("bUsePlayerFlyMountCellUpdateCustomGridCenter:General", true);
}   // namespace ns_init_bUsePlayerFlyMountCellUpdateCustomGridCenter

// @f4 0x142aa0870  game/misc/Main.cpp:1669
// src: PC_PDB_2019 0x142aa0870: bUsePlayerFlyMountCellUpdateLogic. One definition, two functions: its dynamic initializer 0x142aa0870 and its atexit
// destructor 0x142bda5e0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateLogic("bUsePlayerFlyMountCellUpdateLogic:General", true);

// @f4 0x142aa08d0  game/misc/Main.cpp:1676
namespace ns_init_bUsePlayerFlyMountSpeedScale {
// src: PC_PDB_2019 0x142aa08d0: bUsePlayerFlyMountSpeedScale. One definition, two functions: its dynamic initializer 0x142aa08d0 and its atexit
// destructor 0x142bda620.
SettingT<INISettingCollection> bUsePlayerFlyMountSpeedScale("bUsePlayerFlyMountSpeedScale:General", true);
}   // namespace ns_init_bUsePlayerFlyMountSpeedScale

// @f4 0x142aa0930  game/misc/Main.cpp:1692
// src: PC_PDB_2019 0x142aa0930: bUseSunbeams. One definition, two functions: its dynamic initializer 0x142aa0930 and its atexit
// destructor 0x142bda660.
SettingT<INISettingCollection> bUseSunbeams("bUseSunbeams:Display", false);

// @f4 0x142aa0990  game/misc/Main.cpp:1504
namespace ns_init_bUseThreadedMorpher {
// src: PC_PDB_2019 0x142aa0990: bUseThreadedMorpher. One definition, two functions: its dynamic initializer 0x142aa0990 and its atexit
// destructor 0x142bda6a0.
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);
}   // namespace ns_init_bUseThreadedMorpher

// @f4 0x142aa09f0  game/misc/Main.cpp:1503
// src: PC_PDB_2019 0x142aa09f0: bUseThreadedParticleSystem. One definition, two functions: its dynamic initializer 0x142aa09f0 and its atexit
// destructor 0x142bda6e0.
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);

// @f4 0x142aa0a50  game/misc/Main.cpp:1502
namespace ns_init_bUseThreadedTempEffects {
// src: PC_PDB_2019 0x142aa0a50: bUseThreadedTempEffects. One definition, two functions: its dynamic initializer 0x142aa0a50 and its atexit
// destructor 0x142bda720.
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", true);
}   // namespace ns_init_bUseThreadedTempEffects

// @f4 0x142aa0ab0  game/misc/Main.cpp:2895
// src: PC_PDB_2019 0x142aa0ab0: bUseWindowsMessageBox. One definition, two functions: its dynamic initializer 0x142aa0ab0 and its atexit
// destructor 0x142bda760.
SettingT<INISettingCollection> bUseWindowsMessageBox("bUseWindowsMessageBox:MESSAGES", false);

// @f4 0x142aa1750  game/misc/Main.cpp:1549
namespace ns_init_hAsyncReadPriorityThreshold {
// src: PC_PDB_2019 0x142aa1750: hAsyncReadPriorityThreshold. One definition, two functions: its dynamic initializer 0x142aa1750 and its atexit
// destructor 0x142bdae30.
SettingT<INISettingCollection> hAsyncReadPriorityThreshold("hAsyncReadPriorityThreshold:Audio", (unsigned char)64);
}   // namespace ns_init_hAsyncReadPriorityThreshold

// @f4 0x142aa17b0  game/misc/Main.cpp:1560
// src: PC_PDB_2019 0x142aa17b0: iCameraPathFPS. One definition, two functions: its dynamic initializer 0x142aa17b0 and its atexit
// destructor 0x142bdae70.
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 30);

// @f4 0x142aa1810  game/misc/Main.cpp:1562
namespace ns_init_iCameraPathTake {
// src: PC_PDB_2019 0x142aa1810: iCameraPathTake. One definition, two functions: its dynamic initializer 0x142aa1810 and its atexit
// destructor 0x142bdaeb0.
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);
}   // namespace ns_init_iCameraPathTake

// @f4 0x142aa1870  game/misc/Main.cpp:1645
// src: PC_PDB_2019 0x142aa1870: iDebugTextSubPage. One definition, two functions: its dynamic initializer 0x142aa1870 and its atexit
// destructor 0x142bdaef0.
SettingT<INISettingCollection> iDebugTextSubPage("iDebugTextSubPage:Display", 0);

// @f4 0x142aa18d0  game/misc/Main.cpp:1500
namespace ns_init_iFPSClamp {
// src: PC_PDB_2019 0x142aa18d0: iFPSClamp. One definition, two functions: its dynamic initializer 0x142aa18d0 and its atexit
// destructor 0x142bdaf30.
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);
}   // namespace ns_init_iFPSClamp

// @f4 0x142aa1990  game/misc/Main.cpp:1628
// src: PC_PDB_2019 0x142aa1990: iMaxDesiredParticles. One definition, two functions: its dynamic initializer 0x142aa1990 and its atexit
// destructor 0x142bdafb0.
SettingT<INIPrefSettingCollection> iMaxDesiredParticles("iMaxDesired:Particles", 750);

// @f4 0x142aa19f0  game/misc/Main.cpp:518
namespace ns_init_iMaxJobThreads {
// src: PC_PDB_2019 0x142aa19f0: iMaxJobThreads. One definition, two functions: its dynamic initializer 0x142aa19f0 and its atexit
// destructor 0x142bdaff0.
SettingT<INISettingCollection> iMaxJobThreads("iMaxJobThreads:General", 32);
}   // namespace ns_init_iMaxJobThreads

// @f4 0x142aa1a50  game/misc/Main.cpp:1716
// src: PC_PDB_2019 0x142aa1a50: iMultiplexDecompressionBufferSize. One definition, two functions: its dynamic initializer 0x142aa1a50 and its atexit
// destructor 0x142bdb030.
SettingT<INISettingCollection> iMultiplexDecompressionBufferSize("iMultiplexDecompressionBufferSize:Archive", 65536);

// @f4 0x142aa1ab0  game/misc/Main.cpp:1677
namespace ns_init_iPlayerFlyMountHighQueuedRefCount {
// src: PC_PDB_2019 0x142aa1ab0: iPlayerFlyMountHighQueuedRefCount. One definition, two functions: its dynamic initializer 0x142aa1ab0 and its atexit
// destructor 0x142bdb070.
SettingT<INISettingCollection> iPlayerFlyMountHighQueuedRefCount("iPlayerFlyMountHighQueuedRefCount:General", 200);
}   // namespace ns_init_iPlayerFlyMountHighQueuedRefCount

// @f4 0x142aa1b10  game/misc/Main.cpp:1674
// src: PC_PDB_2019 0x142aa1b10: iPreloadPlayerFlyMountPathCellsGridSize. One definition, two functions: its dynamic initializer 0x142aa1b10 and its atexit
// destructor 0x142bdb0b0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsGridSize("iPreloadPlayerFlyMountPathCellsGridSize:General", 3);

// @f4 0x142aa1b70  game/misc/Main.cpp:1675
namespace ns_init_iPreloadPlayerFlyMountPathCellsMax {
// src: PC_PDB_2019 0x142aa1b70: iPreloadPlayerFlyMountPathCellsMax. One definition, two functions: its dynamic initializer 0x142aa1b70 and its atexit
// destructor 0x142bdb0f0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsMax("iPreloadPlayerFlyMountPathCellsMax:General", 6);
}   // namespace ns_init_iPreloadPlayerFlyMountPathCellsMax

// @f4 0x142aa1bd0  game/misc/Main.cpp:1632
// src: PC_PDB_2019 0x142aa1bd0: iRetainDirectoryStringTable. One definition, two functions: its dynamic initializer 0x142aa1bd0 and its atexit
// destructor 0x142bdb130.
SettingT<INISettingCollection> iRetainDirectoryStringTable("iRetainDirectoryStringTable:Archive", 1);

// @f4 0x142aa1c30  game/misc/Main.cpp:1634
namespace ns_init_iRetainFilenameOffsetTable {
// src: PC_PDB_2019 0x142aa1c30: iRetainFilenameOffsetTable. One definition, two functions: its dynamic initializer 0x142aa1c30 and its atexit
// destructor 0x142bdb170.
SettingT<INISettingCollection> iRetainFilenameOffsetTable("iRetainFilenameOffsetTable:Archive", 1);
}   // namespace ns_init_iRetainFilenameOffsetTable

// @f4 0x142aa1c90  game/misc/Main.cpp:1633
// src: PC_PDB_2019 0x142aa1c90: iRetainFilenameStringTable. One definition, two functions: its dynamic initializer 0x142aa1c90 and its atexit
// destructor 0x142bdb1b0.
SettingT<INISettingCollection> iRetainFilenameStringTable("iRetainFilenameStringTable:Archive", 1);

// @f4 0x142aa1d00  game/misc/Main.cpp:2880
namespace ns_init_pAbortText {
// src: PC_PDB_2019 0x142aa1d00: pAbortText. One definition, two functions: its dynamic initializer 0x142aa1d00 and its atexit
// destructor 0x142bdb210.
SettingT<GameSettingCollection> pAbortText("sAbortText", "Abort");
}   // namespace ns_init_pAbortText

// @f4 0x142aa1d60  game/misc/Main.cpp:2884
// src: PC_PDB_2019 0x142aa1d60: pContinueText. One definition, two functions: its dynamic initializer 0x142aa1d60 and its atexit
// destructor 0x142bdb250.
SettingT<GameSettingCollection> pContinueText("sContinueText", "Continue Running Executable?");

// @f4 0x142aa1dc0  game/misc/Main.cpp:2882
namespace ns_init_pIgnoreText {
// src: PC_PDB_2019 0x142aa1dc0: pIgnoreText. One definition, two functions: its dynamic initializer 0x142aa1dc0 and its atexit
// destructor 0x142bdb290.
SettingT<GameSettingCollection> pIgnoreText("sIgnoreText", "Ignore");
}   // namespace ns_init_pIgnoreText

// @f4 0x142aa1e20  game/misc/Main.cpp:2878
// src: PC_PDB_2019 0x142aa1e20: pNoText. One definition, two functions: its dynamic initializer 0x142aa1e20 and its atexit
// destructor 0x142bdb2d0.
SettingT<GameSettingCollection> pNoText("sNoText", "No");

// @f4 0x142aa1e80  game/misc/Main.cpp:2883
namespace ns_init_pOKText {
// src: PC_PDB_2019 0x142aa1e80: pOKText. One definition, two functions: its dynamic initializer 0x142aa1e80 and its atexit
// destructor 0x142bdb310.
SettingT<GameSettingCollection> pOKText("sOKText", "OK");
}   // namespace ns_init_pOKText

// @f4 0x142aa1ef0  game/misc/Main.cpp:2881
// src: PC_PDB_2019 0x142aa1ef0: pRetryText. One definition, two functions: its dynamic initializer 0x142aa1ef0 and its atexit
// destructor 0x142bdb380.
SettingT<GameSettingCollection> pRetryText("sRetryText", "Retry");

// @f4 0x142aa1f50  game/misc/Main.cpp:2877
namespace ns_init_pYesText {
// src: PC_PDB_2019 0x142aa1f50: pYesText. One definition, two functions: its dynamic initializer 0x142aa1f50 and its atexit
// destructor 0x142bdb3c0.
SettingT<GameSettingCollection> pYesText("sYesText", "Yes");
}   // namespace ns_init_pYesText

// @f4 0x142aa1fb0  game/misc/Main.cpp:2879
// src: PC_PDB_2019 0x142aa1fb0: pYesToAllText. One definition, two functions: its dynamic initializer 0x142aa1fb0 and its atexit
// destructor 0x142bdb400.
SettingT<GameSettingCollection> pYesToAllText("sYesToAllText", "Yes to All");

// @f4 0x142aa2020  game/misc/Main.cpp:1635
namespace ns_init_sArchiveInvalidationFile {
// src: PC_PDB_2019 0x142aa2020: sArchiveInvalidationFile. One definition, two functions: its dynamic initializer 0x142aa2020 and its atexit
// destructor 0x142bdb490.
SettingT<INISettingCollection> sArchiveInvalidationFile("sInvalidationFile:Archive", "ArchiveInvalidation.txt");
}   // namespace ns_init_sArchiveInvalidationFile

// @f4 0x142aa2080  game/misc/Main.cpp:1519
// src: PC_PDB_2019 0x142aa2080: sAudioAPI. One definition, two functions: its dynamic initializer 0x142aa2080 and its atexit
// destructor 0x142bdb4d0.
SettingT<INISettingCollection> sAudioAPI("sAudioAPI:Audio", "XAudio2");

// @f4 0x142aa2170  game/misc/Main.cpp:1558
namespace ns_init_sCameraOffsetID {
// src: PC_PDB_2019 0x142aa2170: sCameraOffsetID. One definition, two functions: its dynamic initializer 0x142aa2170 and its atexit
// destructor 0x142bdb560.
SettingT<INISettingCollection> sCameraOffsetID("sOffsetID:CameraPath", "");
}   // namespace ns_init_sCameraOffsetID

// @f4 0x142aa21d0  game/misc/Main.cpp:1561
// src: PC_PDB_2019 0x142aa21d0: sCameraPathDir. One definition, two functions: its dynamic initializer 0x142aa21d0 and its atexit
// destructor 0x142bdb5a0.
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");

// @f4 0x142aa2230  game/misc/Main.cpp:1559
namespace ns_init_sCameraPathNif {
// src: PC_PDB_2019 0x142aa2230: sCameraPathNif. One definition, two functions: its dynamic initializer 0x142aa2230 and its atexit
// destructor 0x142bdb5e0.
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Cameras\\CameraTest.nif");
}   // namespace ns_init_sCameraPathNif

// @f4 0x142aa22f0  game/misc/Main.cpp:1594
// src: PC_PDB_2019 0x142aa22f0: sCopyProtectionMessage2. One definition, two functions: its dynamic initializer 0x142aa22f0 and its atexit
// destructor 0x142bdb660.
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Fallout4 Disc.");

// @f4 0x142aa2350  game/misc/Main.cpp:1592
namespace ns_init_sCopyProtectionMessage {
// src: PC_PDB_2019 0x142aa2350: sCopyProtectionMessage. One definition, two functions: its dynamic initializer 0x142aa2350 and its atexit
// destructor 0x142bdb6a0.
SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings", "Unable to find a CD-ROM/DVD drive on this computer.");
}   // namespace ns_init_sCopyProtectionMessage

// @f4 0x142aa23b0  game/misc/Main.cpp:1593
// src: PC_PDB_2019 0x142aa23b0: sCopyProtectionTitle2. One definition, two functions: its dynamic initializer 0x142aa23b0 and its atexit
// destructor 0x142bdb6e0.
SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Fallout4 Disc Not Found");

// @f4 0x142aa2410  game/misc/Main.cpp:1591
namespace ns_init_sCopyProtectionTitle {
// src: PC_PDB_2019 0x142aa2410: sCopyProtectionTitle. One definition, two functions: its dynamic initializer 0x142aa2410 and its atexit
// destructor 0x142bdb720.
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");
}   // namespace ns_init_sCopyProtectionTitle

// @f4 0x142aa2470  game/misc/Main.cpp:1644
// src: PC_PDB_2019 0x142aa2470: sDebugText. One definition, two functions: its dynamic initializer 0x142aa2470 and its atexit
// destructor 0x142bdb760.
SettingT<INISettingCollection> sDebugText("sDebugText:Display", "VATS");

// @f4 0x142aa2500  game/misc/Main.cpp:1439
namespace ns_init_sEssentialFileCacheList {
// src: PC_PDB_2019 0x142aa2500: sEssentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa2500 and its atexit
// destructor 0x142bdb7b0.
SettingT<INISettingCollection> sEssentialFileCacheList("sEssentialFileCacheList:General", "");
}   // namespace ns_init_sEssentialFileCacheList

// @f4 0x142aa2560  game/misc/Main.cpp:1490
// src: PC_PDB_2019 0x142aa2560: sFaceEmotionalIdlesAsset. One definition, two functions: its dynamic initializer 0x142aa2560 and its atexit
// destructor 0x142bdb7f0.
SettingT<INISettingCollection> sFaceEmotionalIdlesAsset("sFaceEmotionalIdlesAsset:FaceGen", "Misc\\FaceEmotions.bin");

// @f4 0x142aa2620  game/misc/Main.cpp:1646
namespace ns_init_sHideTexturePath {
// src: PC_PDB_2019 0x142aa2620: sHideTexturePath. One definition, two functions: its dynamic initializer 0x142aa2620 and its atexit
// destructor 0x142bdb870.
SettingT<INISettingCollection> sHideTexturePath("sHideTexturePath:Display", "");
}   // namespace ns_init_sHideTexturePath

// @f4 0x142aa2680  game/misc/Main.cpp:1442
// src: PC_PDB_2019 0x142aa2680: sMasterArchiveList. One definition, two functions: its dynamic initializer 0x142aa2680 and its atexit
// destructor 0x142bdb8b0.
SettingT<INISettingCollection> sMasterArchiveList("sArchiveList:Archive", "");

// @f4 0x142aa26e0  game/misc/Main.cpp:1539
namespace ns_init_sMissingAssetSoundFile {
// src: PC_PDB_2019 0x142aa26e0: sMissingAssetSoundFile. One definition, two functions: its dynamic initializer 0x142aa26e0 and its atexit
// destructor 0x142bdb8f0.
SettingT<INISettingCollection> sMissingAssetSoundFile("sMissingAssetSoundFile:Audio", "");
}   // namespace ns_init_sMissingAssetSoundFile

// @f4 0x142aa2a70  game/misc/Main.cpp:1492
// src: PC_PDB_2019 0x142aa2a70: sStartingCell. One definition, two functions: its dynamic initializer 0x142aa2a70 and its atexit
// destructor 0x142bdbb40.
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");

// @f4 0x142aa2ad0  game/misc/Main.cpp:1495
namespace ns_init_sStartingCellX {
// src: PC_PDB_2019 0x142aa2ad0: sStartingCellX. One definition, two functions: its dynamic initializer 0x142aa2ad0 and its atexit
// destructor 0x142bdbb80.
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");
}   // namespace ns_init_sStartingCellX

// @f4 0x142aa2b30  game/misc/Main.cpp:1496
// src: PC_PDB_2019 0x142aa2b30: sStartingCellY. One definition, two functions: its dynamic initializer 0x142aa2b30 and its atexit
// destructor 0x142bdbbc0.
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");

// @f4 0x142aa2b90  game/misc/Main.cpp:1497
namespace ns_init_sStartingConsoleCommand {
// src: PC_PDB_2019 0x142aa2b90: sStartingConsoleCommand. One definition, two functions: its dynamic initializer 0x142aa2b90 and its atexit
// destructor 0x142bdbc00.
SettingT<INISettingCollection> sStartingConsoleCommand("sStartingConsoleCommand:General", "");
}   // namespace ns_init_sStartingConsoleCommand

// @f4 0x142aa2bf0  game/misc/Main.cpp:1494
// src: PC_PDB_2019 0x142aa2bf0: sStartingWorld. One definition, two functions: its dynamic initializer 0x142aa2bf0 and its atexit
// destructor 0x142bdbc40.
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");

// @f4 0x142aa2c80  game/misc/Main.cpp:1483
namespace ns_init_sTestFile10 {
// src: PC_PDB_2019 0x142aa2c80: sTestFile10. One definition, two functions: its dynamic initializer 0x142aa2c80 and its atexit
// destructor 0x142bdbc90.
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");
}   // namespace ns_init_sTestFile10

// @f4 0x142aa2ce0  game/misc/Main.cpp:1474
// src: PC_PDB_2019 0x142aa2ce0: sTestFile1. One definition, two functions: its dynamic initializer 0x142aa2ce0 and its atexit
// destructor 0x142bdbcd0.
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");

// @f4 0x142aa2d40  game/misc/Main.cpp:1475
namespace ns_init_sTestFile2 {
// src: PC_PDB_2019 0x142aa2d40: sTestFile2. One definition, two functions: its dynamic initializer 0x142aa2d40 and its atexit
// destructor 0x142bdbd10.
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");
}   // namespace ns_init_sTestFile2

// @f4 0x142aa2da0  game/misc/Main.cpp:1476
// src: PC_PDB_2019 0x142aa2da0: sTestFile3. One definition, two functions: its dynamic initializer 0x142aa2da0 and its atexit
// destructor 0x142bdbd50.
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");

// @f4 0x142aa2e00  game/misc/Main.cpp:1477
namespace ns_init_sTestFile4 {
// src: PC_PDB_2019 0x142aa2e00: sTestFile4. One definition, two functions: its dynamic initializer 0x142aa2e00 and its atexit
// destructor 0x142bdbd90.
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");
}   // namespace ns_init_sTestFile4

// @f4 0x142aa2e60  game/misc/Main.cpp:1478
// src: PC_PDB_2019 0x142aa2e60: sTestFile5. One definition, two functions: its dynamic initializer 0x142aa2e60 and its atexit
// destructor 0x142bdbdd0.
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");

// @f4 0x142aa2ec0  game/misc/Main.cpp:1479
namespace ns_init_sTestFile6 {
// src: PC_PDB_2019 0x142aa2ec0: sTestFile6. One definition, two functions: its dynamic initializer 0x142aa2ec0 and its atexit
// destructor 0x142bdbe10.
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");
}   // namespace ns_init_sTestFile6

// @f4 0x142aa2f20  game/misc/Main.cpp:1480
// src: PC_PDB_2019 0x142aa2f20: sTestFile7. One definition, two functions: its dynamic initializer 0x142aa2f20 and its atexit
// destructor 0x142bdbe50.
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");

// @f4 0x142aa2f80  game/misc/Main.cpp:1481
namespace ns_init_sTestFile8 {
// src: PC_PDB_2019 0x142aa2f80: sTestFile8. One definition, two functions: its dynamic initializer 0x142aa2f80 and its atexit
// destructor 0x142bdbe90.
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");
}   // namespace ns_init_sTestFile8

// @f4 0x142aa2fe0  game/misc/Main.cpp:1482
// src: PC_PDB_2019 0x142aa2fe0: sTestFile9. One definition, two functions: its dynamic initializer 0x142aa2fe0 and its atexit
// destructor 0x142bdbed0.
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");

// @f4 0x142aa3040  game/misc/Main.cpp:1440
namespace ns_init_sUnessentialFileCacheList {
// src: PC_PDB_2019 0x142aa3040: sUnessentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa3040 and its atexit
// destructor 0x142bdbf10.
SettingT<INISettingCollection> sUnessentialFileCacheList("sUnessentialFileCacheList:General", "");
}   // namespace ns_init_sUnessentialFileCacheList

// @f4 0x142aa30f0  game/misc/Main.cpp:1508
// src: PC_PDB_2019 0x142aa30f0: uESMPageCacheMaxPageCount. One definition, two functions: its dynamic initializer 0x142aa30f0 and its atexit
// destructor 0x142bdc000.
SettingT<INISettingCollection> uESMPageCacheMaxPageCount("uESMPageCacheMaxPageCount:General", 5000u);

// @f4 0x142aa3150  game/misc/Main.cpp:1526
namespace ns_init_uMaxSizeForCachedSound {
// src: PC_PDB_2019 0x142aa3150: uMaxSizeForCachedSound. One definition, two functions: its dynamic initializer 0x142aa3150 and its atexit
// destructor 0x142bdc040.
SettingT<INISettingCollection> uMaxSizeForCachedSound("uMaxSizeForCachedSound:Audio", 262144u);
}   // namespace ns_init_uMaxSizeForCachedSound

// @f4 0x142aa31b0  game/misc/Main.cpp:1541
// src: PC_PDB_2019 0x142aa31b0: uStreamingThreshold. One definition, two functions: its dynamic initializer 0x142aa31b0 and its atexit
// destructor 0x142bdc080.
SettingT<INISettingCollection> uStreamingThreshold("uStreamingThreshold:Audio", 4194304u);

// @f4 0x142aa3210  game/misc/Main.cpp:1536
namespace ns_init_uiAudioHWThread {
// src: PC_PDB_2019 0x142aa3210: uiAudioHWThread. One definition, two functions: its dynamic initializer 0x142aa3210 and its atexit
// destructor 0x142bdc0c0.
SettingT<INISettingCollection> uiAudioHWThread("uiAudioHWThread:Audio", 2u);
}   // namespace ns_init_uiAudioHWThread

// @f4 0x142aa3270  game/misc/Main.cpp:1537
// src: PC_PDB_2019 0x142aa3270: uiInitialCacheSize. One definition, two functions: its dynamic initializer 0x142aa3270 and its atexit
// destructor 0x142bdc100.
SettingT<INISettingCollection> uiInitialCacheSize("uiInitialCacheSize:Audio", 1048576u);

// @f4 0x142aa32d0  game/misc/Main.cpp:1538
namespace ns_init_uiMaxAudioCacheSize {
// src: PC_PDB_2019 0x142aa32d0: uiMaxAudioCacheSize. One definition, two functions: its dynamic initializer 0x142aa32d0 and its atexit
// destructor 0x142bdc140.
SettingT<INISettingCollection> uiMaxAudioCacheSize("uiMaxAudioCacheSize:Audio", 2097152u);
}   // namespace ns_init_uiMaxAudioCacheSize

// @f4 0x142bd9a60
// src: PC_PDB_2019 0x142a9f730: bAllowMergeInstancing. One definition, two functions: its dynamic initializer 0x142a9f730 and its atexit
// destructor 0x142bd9a60.
SettingT<INISettingCollection> bAllowMergeInstancing("bAllowMergeInstancing:Display", true);

// @f4 0x142bd9aa0
namespace ns_atexit_bAllowTextureFallback {
// src: PC_PDB_2019 0x142a9f790: bAllowTextureFallback. One definition, two functions: its dynamic initializer 0x142a9f790 and its atexit
// destructor 0x142bd9aa0.
SettingT<INISettingCollection> bAllowTextureFallback("bAllowTextureFallback:General", true);
}   // namespace ns_atexit_bAllowTextureFallback

// @f4 0x142bd9ae0
// src: PC_PDB_2019 0x142a9f7f0: bAllowYesToAll. One definition, two functions: its dynamic initializer 0x142a9f7f0 and its atexit
// destructor 0x142bd9ae0.
SettingT<INISettingCollection> bAllowYesToAll("bAllowYesToAll:MESSAGES", true);

// @f4 0x142bd9b20
namespace ns_atexit_bAlwaysActive {
// src: PC_PDB_2019 0x142a9f850: bAlwaysActive. One definition, two functions: its dynamic initializer 0x142a9f850 and its atexit
// destructor 0x142bd9b20.
SettingT<INISettingCollection> bAlwaysActive("bAlwaysActive:General", false);
}   // namespace ns_atexit_bAlwaysActive

// @f4 0x142bd9b60
// src: PC_PDB_2019 0x142a9f8b0: bAutoloadDLC. One definition, two functions: its dynamic initializer 0x142a9f8b0 and its atexit
// destructor 0x142bd9b60.
SettingT<INISettingCollection> bAutoloadDLC("bAutoloadDLC:General", true);

// @f4 0x142bd9ba0
namespace ns_atexit_bBlockMessageBoxes {
// src: PC_PDB_2019 0x142a9f910: bBlockMessageBoxes. One definition, two functions: its dynamic initializer 0x142a9f910 and its atexit
// destructor 0x142bd9ba0.
SettingT<INISettingCollection> bBlockMessageBoxes("bBlockMessageBoxes:MESSAGES", true);
}   // namespace ns_atexit_bBlockMessageBoxes

// @f4 0x142bd9be0
// src: PC_PDB_2019 0x142a9f970: bBuildPrimitives. One definition, two functions: its dynamic initializer 0x142a9f970 and its atexit
// destructor 0x142bd9be0.
SettingT<INISettingCollection> bBuildPrimitives("bBuildPrimitives:Display", false);

// @f4 0x142bd9c20
namespace ns_atexit_bCRTMemoryChecks {
// src: PC_PDB_2019 0x142a9f9d0: bCRTMemoryChecks. One definition, two functions: its dynamic initializer 0x142a9f9d0 and its atexit
// destructor 0x142bd9c20.
SettingT<INISettingCollection> bCRTMemoryChecks("bCRTMemoryChecks:General", false);
}   // namespace ns_atexit_bCRTMemoryChecks

// @f4 0x142bd9c60
// src: PC_PDB_2019 0x142a9fa30: bCameraPathRecord. One definition, two functions: its dynamic initializer 0x142a9fa30 and its atexit
// destructor 0x142bd9c60.
SettingT<INISettingCollection> bCameraPathRecord("bRecord:CameraPath", false);

// @f4 0x142bd9ca0
namespace ns_atexit_bCameraPathStart {
// src: PC_PDB_2019 0x142a9fa90: bCameraPathStart. One definition, two functions: its dynamic initializer 0x142a9fa90 and its atexit
// destructor 0x142bd9ca0.
SettingT<INISettingCollection> bCameraPathStart("bStart:CameraPath", false);
}   // namespace ns_atexit_bCameraPathStart

// @f4 0x142bd9ce0
// src: PC_PDB_2019 0x142a9faf0: bChangeTimeMultSlowly. One definition, two functions: its dynamic initializer 0x142a9faf0 and its atexit
// destructor 0x142bd9ce0.
SettingT<INISettingCollection> bChangeTimeMultSlowly("bChangeTimeMultSlowly:General", true);

// @f4 0x142bd9d20
namespace ns_atexit_bCheckRuntimeCollisions {
// src: PC_PDB_2019 0x142a9fb50: bCheckRuntimeCollisions. One definition, two functions: its dynamic initializer 0x142a9fb50 and its atexit
// destructor 0x142bd9d20.
SettingT<INISettingCollection> bCheckRuntimeCollisions("bCheckRuntimeCollisions:Archive", false);
}   // namespace ns_atexit_bCheckRuntimeCollisions

// @f4 0x142bd9d60
// src: PC_PDB_2019 0x142a9fbb0: bDisableAssertQueuing. One definition, two functions: its dynamic initializer 0x142a9fbb0 and its atexit
// destructor 0x142bd9d60.
SettingT<INISettingCollection> bDisableAssertQueuing("bDisableAssertQueuing:MESSAGES", true);

// @f4 0x142bd9da0
namespace ns_atexit_bDisplayBoundingVolumes {
// src: PC_PDB_2019 0x142a9fc10: bDisplayBoundingVolumes. One definition, two functions: its dynamic initializer 0x142a9fc10 and its atexit
// destructor 0x142bd9da0.
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);
}   // namespace ns_atexit_bDisplayBoundingVolumes

// @f4 0x142bd9de0
// src: PC_PDB_2019 0x142a9fc70: bDisplayLODLandINI. One definition, two functions: its dynamic initializer 0x142a9fc70 and its atexit
// destructor 0x142bd9de0.
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);

// @f4 0x142bd9e20
namespace ns_atexit_bDynamicObjectQueryManager {
// src: PC_PDB_2019 0x142a9fcd0: bDynamicObjectQueryManager. One definition, two functions: its dynamic initializer 0x142a9fcd0 and its atexit
// destructor 0x142bd9e20.
SettingT<INISettingCollection> bDynamicObjectQueryManager("bDynamicObjectQueryManager:Display", true);
}   // namespace ns_atexit_bDynamicObjectQueryManager

// @f4 0x142bd9e60
// src: PC_PDB_2019 0x142a9fd30: bEnableAsyncLoads. One definition, two functions: its dynamic initializer 0x142a9fd30 and its atexit
// destructor 0x142bd9e60.
SettingT<INISettingCollection> bEnableAsyncLoads("bEnableAsyncLoads:Audio", true);

// @f4 0x142bd9ea0
namespace ns_atexit_bEnableAudio {
// src: PC_PDB_2019 0x142a9fd90: bEnableAudio. One definition, two functions: its dynamic initializer 0x142a9fd90 and its atexit
// destructor 0x142bd9ea0.
SettingT<INISettingCollection> bEnableAudio("bEnableAudio:Audio", true);
}   // namespace ns_atexit_bEnableAudio

// @f4 0x142bd9ee0
// src: PC_PDB_2019 0x142a9fdf0: bEnableBoundingVolumeOcclusion. One definition, two functions: its dynamic initializer 0x142a9fdf0 and its atexit
// destructor 0x142bd9ee0.
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", true);

// @f4 0x142bd9f20
namespace ns_atexit_bEnableFileCaching {
// src: PC_PDB_2019 0x142a9fe50: bEnableFileCaching. One definition, two functions: its dynamic initializer 0x142a9fe50 and its atexit
// destructor 0x142bd9f20.
SettingT<INISettingCollection> bEnableFileCaching("bEnableFileCaching:General", false);
}   // namespace ns_atexit_bEnableFileCaching

// @f4 0x142bd9f60
// src: PC_PDB_2019 0x142a9feb0: bEnableFileStreamer. One definition, two functions: its dynamic initializer 0x142a9feb0 and its atexit
// destructor 0x142bd9f60.
SettingT<INISettingCollection> bEnableFileStreamer("bEnableFileStreamer:General", true);

// @f4 0x142bd9fa0
namespace ns_atexit_bEnableLayerDebugging {
// src: PC_PDB_2019 0x142a9ff10: bEnableLayerDebugging. One definition, two functions: its dynamic initializer 0x142a9ff10 and its atexit
// destructor 0x142bd9fa0.
SettingT<INISettingCollection> bEnableLayerDebugging("bEnableLayerDebugging:Controls", true);
}   // namespace ns_atexit_bEnableLayerDebugging

// @f4 0x142bd9fe0
// src: PC_PDB_2019 0x142a9ff70: bInvalidateOlderFiles. One definition, two functions: its dynamic initializer 0x142a9ff70 and its atexit
// destructor 0x142bd9fe0.
SettingT<INISettingCollection> bInvalidateOlderFiles("bInvalidateOlderFiles:Archive", false);

// @f4 0x142bda020
namespace ns_atexit_bLaunchVisibilityQueriesInPlayerUpdate {
// src: PC_PDB_2019 0x142a9ffd0: bLaunchVisibilityQueriesInPlayerUpdate. One definition, two functions: its dynamic initializer 0x142a9ffd0 and its atexit
// destructor 0x142bda020.
SettingT<INISettingCollection> bLaunchVisibilityQueriesInPlayerUpdate("bLaunchVisibilityQueriesInPlayerUpdate:General", true);
}   // namespace ns_atexit_bLaunchVisibilityQueriesInPlayerUpdate

// @f4 0x142bda060
// src: PC_PDB_2019 0x142aa0030: bLoadMarkers. One definition, two functions: its dynamic initializer 0x142aa0030 and its atexit
// destructor 0x142bda060.
SettingT<INISettingCollection> bLoadMarkers("bLoadMarkers:Display", true);

// @f4 0x142bda0a0
namespace ns_atexit_bMergeInstancingOnAllCombinedMeshes {
// src: PC_PDB_2019 0x142aa0090: bMergeInstancingOnAllCombinedMeshes. One definition, two functions: its dynamic initializer 0x142aa0090 and its atexit
// destructor 0x142bda0a0.
SettingT<INISettingCollection> bMergeInstancingOnAllCombinedMeshes("bMergeInstancingOnAllCombinedMeshes:Display", false);
}   // namespace ns_atexit_bMergeInstancingOnAllCombinedMeshes

// @f4 0x142bda0e0
// src: PC_PDB_2019 0x142aa00f0: bMultiThreadedAccumulation. One definition, two functions: its dynamic initializer 0x142aa00f0 and its atexit
// destructor 0x142bda0e0.
SettingT<INISettingCollection> bMultiThreadedAccumulation("bMultiThreadedAccumulation:Display", true);

// @f4 0x142bda120
namespace ns_atexit_bMultiThreadedRendering {
// src: PC_PDB_2019 0x142aa0150: bMultiThreadedRendering. One definition, two functions: its dynamic initializer 0x142aa0150 and its atexit
// destructor 0x142bda120.
SettingT<INISettingCollection> bMultiThreadedRendering("bMultiThreadedRendering:Display", false);
}   // namespace ns_atexit_bMultiThreadedRendering

// @f4 0x142bda160
// src: PC_PDB_2019 0x142aa01b0: bMultiThreadedRenderingDFL. One definition, two functions: its dynamic initializer 0x142aa01b0 and its atexit
// destructor 0x142bda160.
SettingT<INISettingCollection> bMultiThreadedRenderingDFL("bMultiThreadedRenderingDFL:Display", false);

// @f4 0x142bda1a0
namespace ns_atexit_bMultiThreadedRenderingFWD {
// src: PC_PDB_2019 0x142aa0210: bMultiThreadedRenderingFWD. One definition, two functions: its dynamic initializer 0x142aa0210 and its atexit
// destructor 0x142bda1a0.
SettingT<INISettingCollection> bMultiThreadedRenderingFWD("bMultiThreadedRenderingFWD:Display", false);
}   // namespace ns_atexit_bMultiThreadedRenderingFWD

// @f4 0x142bda1e0
// src: PC_PDB_2019 0x142aa0270: bMultiThreadedRenderingPPLD. One definition, two functions: its dynamic initializer 0x142aa0270 and its atexit
// destructor 0x142bda1e0.
SettingT<INISettingCollection> bMultiThreadedRenderingPPLD("bMultiThreadedRenderingPPLD:Display", false);

// @f4 0x142bda220
namespace ns_atexit_bMultiThreadedRenderingPPM {
// src: PC_PDB_2019 0x142aa02d0: bMultiThreadedRenderingPPM. One definition, two functions: its dynamic initializer 0x142aa02d0 and its atexit
// destructor 0x142bda220.
SettingT<INISettingCollection> bMultiThreadedRenderingPPM("bMultiThreadedRenderingPPM:Display", false);
}   // namespace ns_atexit_bMultiThreadedRenderingPPM

// @f4 0x142bda260
// src: PC_PDB_2019 0x142aa0330: bMultiThreadedRenderingUNP. One definition, two functions: its dynamic initializer 0x142aa0330 and its atexit
// destructor 0x142bda260.
SettingT<INISettingCollection> bMultiThreadedRenderingUNP("bMultiThreadedRenderingUNP:Display", true);

// @f4 0x142bda2a0
namespace ns_atexit_bPauseMenuDrawOptimization {
// src: PC_PDB_2019 0x142aa0390: bPauseMenuDrawOptimization. One definition, two functions: its dynamic initializer 0x142aa0390 and its atexit
// destructor 0x142bda2a0.
SettingT<INISettingCollection> bPauseMenuDrawOptimization("bPauseMenuDrawOptimization:Display", true);
}   // namespace ns_atexit_bPauseMenuDrawOptimization

// @f4 0x142bda320
// src: PC_PDB_2019 0x142aa0450: bPipboyCompanionEnabled. One definition, two functions: its dynamic initializer 0x142aa0450 and its atexit
// destructor 0x142bda320.
SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled("bPipboyCompanionEnabled:General", false);

// @f4 0x142bda360
namespace ns_atexit_bPreCullActors {
// src: PC_PDB_2019 0x142aa04b0: bPreCullActors. One definition, two functions: its dynamic initializer 0x142aa04b0 and its atexit
// destructor 0x142bda360.
SettingT<INISettingCollection> bPreCullActors("bPreCullActors:General", true);
}   // namespace ns_atexit_bPreCullActors

// @f4 0x142bda3a0
// src: PC_PDB_2019 0x142aa0510: bPreloadPlayerFlyMountPathCells. One definition, two functions: its dynamic initializer 0x142aa0510 and its atexit
// destructor 0x142bda3a0.
SettingT<INISettingCollection> bPreloadPlayerFlyMountPathCells("bPreloadPlayerFlyMountPathCells:General", true);

// @f4 0x142bda3e0
namespace ns_atexit_bRunVTuneTest {
// src: PC_PDB_2019 0x142aa0570: bRunVTuneTest. One definition, two functions: its dynamic initializer 0x142aa0570 and its atexit
// destructor 0x142bda3e0.
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);
}   // namespace ns_atexit_bRunVTuneTest

// @f4 0x142bda420
// src: PC_PDB_2019 0x142aa05d0: bShowMarkersGame. One definition, two functions: its dynamic initializer 0x142aa05d0 and its atexit
// destructor 0x142bda420.
SettingT<INISettingCollection> bShowMarkersGame("bShowMarkers:Display", false);

// @f4 0x142bda460
namespace ns_atexit_bSkipStreamInstall {
// src: PC_PDB_2019 0x142aa0630: bSkipStreamInstall. One definition, two functions: its dynamic initializer 0x142aa0630 and its atexit
// destructor 0x142bda460.
SettingT<INISettingCollection> bSkipStreamInstall("bSkipStreamInstall:StreamInstall", true);
}   // namespace ns_atexit_bSkipStreamInstall

// @f4 0x142bda4a0
// src: PC_PDB_2019 0x142aa0690: bUseArchives. One definition, two functions: its dynamic initializer 0x142aa0690 and its atexit
// destructor 0x142bda4a0.
SettingT<INISettingCollection> bUseArchives("bUseArchives:Archive", true);

// @f4 0x142bda4e0
namespace ns_atexit_bUseBackgroundFileLoader {
// src: PC_PDB_2019 0x142aa06f0: bUseBackgroundFileLoader. One definition, two functions: its dynamic initializer 0x142aa06f0 and its atexit
// destructor 0x142bda4e0.
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);
}   // namespace ns_atexit_bUseBackgroundFileLoader

// @f4 0x142bda520
// src: PC_PDB_2019 0x142aa0750: bUseHardDriveCache. One definition, two functions: its dynamic initializer 0x142aa0750 and its atexit
// destructor 0x142bda520.
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);

// @f4 0x142bda560
namespace ns_atexit_bUsePlayerFlyMountCellNextCellQueue {
// src: PC_PDB_2019 0x142aa07b0: bUsePlayerFlyMountCellNextCellQueue. One definition, two functions: its dynamic initializer 0x142aa07b0 and its atexit
// destructor 0x142bda560.
SettingT<INISettingCollection> bUsePlayerFlyMountCellNextCellQueue("bUsePlayerFlyMountCellNextCellQueue:General", true);
}   // namespace ns_atexit_bUsePlayerFlyMountCellNextCellQueue

// @f4 0x142bda5a0
// src: PC_PDB_2019 0x142aa0810: bUsePlayerFlyMountCellUpdateCustomGridCenter. One definition, two functions: its dynamic initializer 0x142aa0810 and its atexit
// destructor 0x142bda5a0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateCustomGridCenter("bUsePlayerFlyMountCellUpdateCustomGridCenter:General", true);

// @f4 0x142bda5e0
namespace ns_atexit_bUsePlayerFlyMountCellUpdateLogic {
// src: PC_PDB_2019 0x142aa0870: bUsePlayerFlyMountCellUpdateLogic. One definition, two functions: its dynamic initializer 0x142aa0870 and its atexit
// destructor 0x142bda5e0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateLogic("bUsePlayerFlyMountCellUpdateLogic:General", true);
}   // namespace ns_atexit_bUsePlayerFlyMountCellUpdateLogic

// @f4 0x142bda620
// src: PC_PDB_2019 0x142aa08d0: bUsePlayerFlyMountSpeedScale. One definition, two functions: its dynamic initializer 0x142aa08d0 and its atexit
// destructor 0x142bda620.
SettingT<INISettingCollection> bUsePlayerFlyMountSpeedScale("bUsePlayerFlyMountSpeedScale:General", true);

// @f4 0x142bda660
namespace ns_atexit_bUseSunbeams {
// src: PC_PDB_2019 0x142aa0930: bUseSunbeams. One definition, two functions: its dynamic initializer 0x142aa0930 and its atexit
// destructor 0x142bda660.
SettingT<INISettingCollection> bUseSunbeams("bUseSunbeams:Display", false);
}   // namespace ns_atexit_bUseSunbeams

// @f4 0x142bda6a0
// src: PC_PDB_2019 0x142aa0990: bUseThreadedMorpher. One definition, two functions: its dynamic initializer 0x142aa0990 and its atexit
// destructor 0x142bda6a0.
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);

// @f4 0x142bda6e0
namespace ns_atexit_bUseThreadedParticleSystem {
// src: PC_PDB_2019 0x142aa09f0: bUseThreadedParticleSystem. One definition, two functions: its dynamic initializer 0x142aa09f0 and its atexit
// destructor 0x142bda6e0.
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);
}   // namespace ns_atexit_bUseThreadedParticleSystem

// @f4 0x142bda720
// src: PC_PDB_2019 0x142aa0a50: bUseThreadedTempEffects. One definition, two functions: its dynamic initializer 0x142aa0a50 and its atexit
// destructor 0x142bda720.
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", true);

// @f4 0x142bda760
namespace ns_atexit_bUseWindowsMessageBox {
// src: PC_PDB_2019 0x142aa0ab0: bUseWindowsMessageBox. One definition, two functions: its dynamic initializer 0x142aa0ab0 and its atexit
// destructor 0x142bda760.
SettingT<INISettingCollection> bUseWindowsMessageBox("bUseWindowsMessageBox:MESSAGES", false);
}   // namespace ns_atexit_bUseWindowsMessageBox

// @f4 0x142bda830
// src: PC_PDB_2019 0x142aa0c50: fDefaultMasterVolume. One definition, two functions: its dynamic initializer 0x142aa0c50 and its atexit
// destructor 0x142bda830.
SettingT<INISettingCollection> fDefaultMasterVolume("fDefaultMasterVolume:Audio", 1.0f);

// @f4 0x142bda8b0
// src: PC_PDB_2019 0x142aa0d30: fLODFadeOutActorMultCity. One definition, two functions: its dynamic initializer 0x142aa0d30 and its atexit
// destructor 0x142bda8b0.
SettingT<INISettingCollection> fLODFadeOutActorMultCity("fLODFadeOutActorMultCity:LOD", 1.0f);

// @f4 0x142bda8f0
// src: PC_PDB_2019 0x142aa0da0: fLODFadeOutActorMultComplex. One definition, two functions: its dynamic initializer 0x142aa0da0 and its atexit
// destructor 0x142bda8f0.
SettingT<INISettingCollection> fLODFadeOutActorMultComplex("fLODFadeOutActorMultComplex:LOD", 1.0f);

// @f4 0x142bda930
// src: PC_PDB_2019 0x142aa0e10: fLODFadeOutActorMultInterior. One definition, two functions: its dynamic initializer 0x142aa0e10 and its atexit
// destructor 0x142bda930.
SettingT<INISettingCollection> fLODFadeOutActorMultInterior("fLODFadeOutActorMultInterior:LOD", 1.0f);

// @f4 0x142bda970
// src: PC_PDB_2019 0x142aa0e80: fLODFadeOutItemMultCity. One definition, two functions: its dynamic initializer 0x142aa0e80 and its atexit
// destructor 0x142bda970.
SettingT<INISettingCollection> fLODFadeOutItemMultCity("fLODFadeOutItemMultCity:LOD", 1.0f);

// @f4 0x142bda9b0
// src: PC_PDB_2019 0x142aa0ef0: fLODFadeOutItemMultComplex. One definition, two functions: its dynamic initializer 0x142aa0ef0 and its atexit
// destructor 0x142bda9b0.
SettingT<INISettingCollection> fLODFadeOutItemMultComplex("fLODFadeOutItemMultComplex:LOD", 1.0f);

// @f4 0x142bda9f0
// src: PC_PDB_2019 0x142aa0f60: fLODFadeOutItemMultInterior. One definition, two functions: its dynamic initializer 0x142aa0f60 and its atexit
// destructor 0x142bda9f0.
SettingT<INISettingCollection> fLODFadeOutItemMultInterior("fLODFadeOutItemMultInterior:LOD", 1.0f);

// @f4 0x142bdaa30
// src: PC_PDB_2019 0x142aa0fd0: fLODFadeOutObjectMultCity. One definition, two functions: its dynamic initializer 0x142aa0fd0 and its atexit
// destructor 0x142bdaa30.
SettingT<INISettingCollection> fLODFadeOutObjectMultCity("fLODFadeOutObjectMultCity:LOD", 1.0f);

// @f4 0x142bdaa70
// src: PC_PDB_2019 0x142aa1040: fLODFadeOutObjectMultComplex. One definition, two functions: its dynamic initializer 0x142aa1040 and its atexit
// destructor 0x142bdaa70.
SettingT<INISettingCollection> fLODFadeOutObjectMultComplex("fLODFadeOutObjectMultComplex:LOD", 1.0f);

// @f4 0x142bdaab0
// src: PC_PDB_2019 0x142aa10b0: fLODFadeOutObjectMultInterior. One definition, two functions: its dynamic initializer 0x142aa10b0 and its atexit
// destructor 0x142bdaab0.
SettingT<INISettingCollection> fLODFadeOutObjectMultInterior("fLODFadeOutObjectMultInterior:LOD", 1.0f);

// @f4 0x142bdaaf0
// src: PC_PDB_2019 0x142aa1120: fLODLandDropAmount. One definition, two functions: its dynamic initializer 0x142aa1120 and its atexit
// destructor 0x142bdaaf0.
SettingT<INISettingCollection> fLODLandDropAmount("fLODLandDropAmount:LOD", 230.0f);

// @f4 0x142bdab30
// src: PC_PDB_2019 0x142aa1190: fLODLandVerticalBias. One definition, two functions: its dynamic initializer 0x142aa1190 and its atexit
// destructor 0x142bdab30.
SettingT<INISettingCollection> fLODLandVerticalBias("fLODLandVerticalBias:LOD", 0.0f);

// @f4 0x142bdab70
// src: PC_PDB_2019 0x142aa1200: fLODTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1200 and its atexit
// destructor 0x142bdab70.
SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI("fLODTreeMipMapLODBias:SpeedTree", -0.75f);

// @f4 0x142bdabb0
// src: PC_PDB_2019 0x142aa1270: fLocalTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1270 and its atexit
// destructor 0x142bdabb0.
SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI("fLocalTreeMipMapLODBias:SpeedTree", -0.25f);

// @f4 0x142bdac30
// src: PC_PDB_2019 0x142aa1390: fMaxFocusShadowMapDistance. One definition, two functions: its dynamic initializer 0x142aa1390 and its atexit
// destructor 0x142bdac30.
SettingT<INIPrefSettingCollection> fMaxFocusShadowMapDistance("fMaxFocusShadowMapDistance:Display", 450.0f);

// @f4 0x142bdac70
// src: PC_PDB_2019 0x142aa1400: fPlayerFlyMountCellUpdateCustomGridCenterSpeed. One definition, two functions: its dynamic initializer 0x142aa1400 and its atexit
// destructor 0x142bdac70.
SettingT<INISettingCollection> fPlayerFlyMountCellUpdateCustomGridCenterSpeed("fPlayerFlyMountCellUpdateCustomGridCenterSpeed:General", 600.0f);

// @f4 0x142bdacb0
// src: PC_PDB_2019 0x142aa1470: fPlayerFlyMountMinSpeed. One definition, two functions: its dynamic initializer 0x142aa1470 and its atexit
// destructor 0x142bdacb0.
SettingT<INISettingCollection> fPlayerFlyMountMinSpeed("fPlayerFlyMountMinSpeed:General", 0.4f);

// @f4 0x142bdacf0
// src: PC_PDB_2019 0x142aa14e0: fScopeScissorAmount. One definition, two functions: its dynamic initializer 0x142aa14e0 and its atexit
// destructor 0x142bdacf0.
SettingT<INISettingCollection> fScopeScissorAmount("fScopeScissorAmount:Display", 0.3f);

// @f4 0x142bdad30
// src: PC_PDB_2019 0x142aa1590: fTaskQueueBudgetMS. One definition, two functions: its dynamic initializer 0x142aa1590 and its atexit
// destructor 0x142bdad30.
SettingT<INISettingCollection> fTaskQueueBudgetMS("fTaskQueueBudgetMS:General", 5.0f);

// @f4 0x142bdad70
// src: PC_PDB_2019 0x142aa1600: fVegetationCollisionActorBaseInfluence. One definition, two functions: its dynamic initializer 0x142aa1600 and its atexit
// destructor 0x142bdad70.
SettingT<INISettingCollection> fVegetationCollisionActorBaseInfluence("fVegetationCollisionActorBaseInfluence:General", 1.5f);

// @f4 0x142bdadb0
// src: PC_PDB_2019 0x142aa1670: fVegetationCollisionPAMultiplier. One definition, two functions: its dynamic initializer 0x142aa1670 and its atexit
// destructor 0x142bdadb0.
SettingT<INISettingCollection> fVegetationCollisionPAMultiplier("fVegetationCollisionPAMultiplier:General", 0.5f);

// @f4 0x142bdadf0
// src: PC_PDB_2019 0x142aa16e0: fVegetationCollisionRunningAttenuation. One definition, two functions: its dynamic initializer 0x142aa16e0 and its atexit
// destructor 0x142bdadf0.
SettingT<INISettingCollection> fVegetationCollisionRunningAttenuation("fVegetationCollisionRunningAttenuation:General", 0.2f);

// @f4 0x142bdae30
// src: PC_PDB_2019 0x142aa1750: hAsyncReadPriorityThreshold. One definition, two functions: its dynamic initializer 0x142aa1750 and its atexit
// destructor 0x142bdae30.
SettingT<INISettingCollection> hAsyncReadPriorityThreshold("hAsyncReadPriorityThreshold:Audio", (unsigned char)64);

// @f4 0x142bdae70
namespace ns_atexit_iCameraPathFPS {
// src: PC_PDB_2019 0x142aa17b0: iCameraPathFPS. One definition, two functions: its dynamic initializer 0x142aa17b0 and its atexit
// destructor 0x142bdae70.
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 30);
}   // namespace ns_atexit_iCameraPathFPS

// @f4 0x142bdaeb0
// src: PC_PDB_2019 0x142aa1810: iCameraPathTake. One definition, two functions: its dynamic initializer 0x142aa1810 and its atexit
// destructor 0x142bdaeb0.
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);

// @f4 0x142bdaef0
namespace ns_atexit_iDebugTextSubPage {
// src: PC_PDB_2019 0x142aa1870: iDebugTextSubPage. One definition, two functions: its dynamic initializer 0x142aa1870 and its atexit
// destructor 0x142bdaef0.
SettingT<INISettingCollection> iDebugTextSubPage("iDebugTextSubPage:Display", 0);
}   // namespace ns_atexit_iDebugTextSubPage

// @f4 0x142bdaf30
// src: PC_PDB_2019 0x142aa18d0: iFPSClamp. One definition, two functions: its dynamic initializer 0x142aa18d0 and its atexit
// destructor 0x142bdaf30.
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);

// @f4 0x142bdafb0
namespace ns_atexit_iMaxDesiredParticles {
// src: PC_PDB_2019 0x142aa1990: iMaxDesiredParticles. One definition, two functions: its dynamic initializer 0x142aa1990 and its atexit
// destructor 0x142bdafb0.
SettingT<INIPrefSettingCollection> iMaxDesiredParticles("iMaxDesired:Particles", 750);
}   // namespace ns_atexit_iMaxDesiredParticles

// @f4 0x142bdaff0
// src: PC_PDB_2019 0x142aa19f0: iMaxJobThreads. One definition, two functions: its dynamic initializer 0x142aa19f0 and its atexit
// destructor 0x142bdaff0.
SettingT<INISettingCollection> iMaxJobThreads("iMaxJobThreads:General", 32);

// @f4 0x142bdb030
namespace ns_atexit_iMultiplexDecompressionBufferSize {
// src: PC_PDB_2019 0x142aa1a50: iMultiplexDecompressionBufferSize. One definition, two functions: its dynamic initializer 0x142aa1a50 and its atexit
// destructor 0x142bdb030.
SettingT<INISettingCollection> iMultiplexDecompressionBufferSize("iMultiplexDecompressionBufferSize:Archive", 65536);
}   // namespace ns_atexit_iMultiplexDecompressionBufferSize

// @f4 0x142bdb070
// src: PC_PDB_2019 0x142aa1ab0: iPlayerFlyMountHighQueuedRefCount. One definition, two functions: its dynamic initializer 0x142aa1ab0 and its atexit
// destructor 0x142bdb070.
SettingT<INISettingCollection> iPlayerFlyMountHighQueuedRefCount("iPlayerFlyMountHighQueuedRefCount:General", 200);

// @f4 0x142bdb0b0
namespace ns_atexit_iPreloadPlayerFlyMountPathCellsGridSize {
// src: PC_PDB_2019 0x142aa1b10: iPreloadPlayerFlyMountPathCellsGridSize. One definition, two functions: its dynamic initializer 0x142aa1b10 and its atexit
// destructor 0x142bdb0b0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsGridSize("iPreloadPlayerFlyMountPathCellsGridSize:General", 3);
}   // namespace ns_atexit_iPreloadPlayerFlyMountPathCellsGridSize

// @f4 0x142bdb0f0
// src: PC_PDB_2019 0x142aa1b70: iPreloadPlayerFlyMountPathCellsMax. One definition, two functions: its dynamic initializer 0x142aa1b70 and its atexit
// destructor 0x142bdb0f0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsMax("iPreloadPlayerFlyMountPathCellsMax:General", 6);

// @f4 0x142bdb130
namespace ns_atexit_iRetainDirectoryStringTable {
// src: PC_PDB_2019 0x142aa1bd0: iRetainDirectoryStringTable. One definition, two functions: its dynamic initializer 0x142aa1bd0 and its atexit
// destructor 0x142bdb130.
SettingT<INISettingCollection> iRetainDirectoryStringTable("iRetainDirectoryStringTable:Archive", 1);
}   // namespace ns_atexit_iRetainDirectoryStringTable

// @f4 0x142bdb170
// src: PC_PDB_2019 0x142aa1c30: iRetainFilenameOffsetTable. One definition, two functions: its dynamic initializer 0x142aa1c30 and its atexit
// destructor 0x142bdb170.
SettingT<INISettingCollection> iRetainFilenameOffsetTable("iRetainFilenameOffsetTable:Archive", 1);

// @f4 0x142bdb1b0
namespace ns_atexit_iRetainFilenameStringTable {
// src: PC_PDB_2019 0x142aa1c90: iRetainFilenameStringTable. One definition, two functions: its dynamic initializer 0x142aa1c90 and its atexit
// destructor 0x142bdb1b0.
SettingT<INISettingCollection> iRetainFilenameStringTable("iRetainFilenameStringTable:Archive", 1);
}   // namespace ns_atexit_iRetainFilenameStringTable

// @f4 0x142bdb210
// src: PC_PDB_2019 0x142aa1d00: pAbortText. One definition, two functions: its dynamic initializer 0x142aa1d00 and its atexit
// destructor 0x142bdb210.
SettingT<GameSettingCollection> pAbortText("sAbortText", "Abort");

// @f4 0x142bdb250
namespace ns_atexit_pContinueText {
// src: PC_PDB_2019 0x142aa1d60: pContinueText. One definition, two functions: its dynamic initializer 0x142aa1d60 and its atexit
// destructor 0x142bdb250.
SettingT<GameSettingCollection> pContinueText("sContinueText", "Continue Running Executable?");
}   // namespace ns_atexit_pContinueText

// @f4 0x142bdb290
// src: PC_PDB_2019 0x142aa1dc0: pIgnoreText. One definition, two functions: its dynamic initializer 0x142aa1dc0 and its atexit
// destructor 0x142bdb290.
SettingT<GameSettingCollection> pIgnoreText("sIgnoreText", "Ignore");

// @f4 0x142bdb2d0
namespace ns_atexit_pNoText {
// src: PC_PDB_2019 0x142aa1e20: pNoText. One definition, two functions: its dynamic initializer 0x142aa1e20 and its atexit
// destructor 0x142bdb2d0.
SettingT<GameSettingCollection> pNoText("sNoText", "No");
}   // namespace ns_atexit_pNoText

// @f4 0x142bdb310
// src: PC_PDB_2019 0x142aa1e80: pOKText. One definition, two functions: its dynamic initializer 0x142aa1e80 and its atexit
// destructor 0x142bdb310.
SettingT<GameSettingCollection> pOKText("sOKText", "OK");

// @f4 0x142bdb380
namespace ns_atexit_pRetryText {
// src: PC_PDB_2019 0x142aa1ef0: pRetryText. One definition, two functions: its dynamic initializer 0x142aa1ef0 and its atexit
// destructor 0x142bdb380.
SettingT<GameSettingCollection> pRetryText("sRetryText", "Retry");
}   // namespace ns_atexit_pRetryText

// @f4 0x142bdb3c0
// src: PC_PDB_2019 0x142aa1f50: pYesText. One definition, two functions: its dynamic initializer 0x142aa1f50 and its atexit
// destructor 0x142bdb3c0.
SettingT<GameSettingCollection> pYesText("sYesText", "Yes");

// @f4 0x142bdb400
namespace ns_atexit_pYesToAllText {
// src: PC_PDB_2019 0x142aa1fb0: pYesToAllText. One definition, two functions: its dynamic initializer 0x142aa1fb0 and its atexit
// destructor 0x142bdb400.
SettingT<GameSettingCollection> pYesToAllText("sYesToAllText", "Yes to All");
}   // namespace ns_atexit_pYesToAllText

// @f4 0x142bdb490
// src: PC_PDB_2019 0x142aa2020: sArchiveInvalidationFile. One definition, two functions: its dynamic initializer 0x142aa2020 and its atexit
// destructor 0x142bdb490.
SettingT<INISettingCollection> sArchiveInvalidationFile("sInvalidationFile:Archive", "ArchiveInvalidation.txt");

// @f4 0x142bdb4d0
namespace ns_atexit_sAudioAPI {
// src: PC_PDB_2019 0x142aa2080: sAudioAPI. One definition, two functions: its dynamic initializer 0x142aa2080 and its atexit
// destructor 0x142bdb4d0.
SettingT<INISettingCollection> sAudioAPI("sAudioAPI:Audio", "XAudio2");
}   // namespace ns_atexit_sAudioAPI

// @f4 0x142bdb560
// src: PC_PDB_2019 0x142aa2170: sCameraOffsetID. One definition, two functions: its dynamic initializer 0x142aa2170 and its atexit
// destructor 0x142bdb560.
SettingT<INISettingCollection> sCameraOffsetID("sOffsetID:CameraPath", "");

// @f4 0x142bdb5a0
namespace ns_atexit_sCameraPathDir {
// src: PC_PDB_2019 0x142aa21d0: sCameraPathDir. One definition, two functions: its dynamic initializer 0x142aa21d0 and its atexit
// destructor 0x142bdb5a0.
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");
}   // namespace ns_atexit_sCameraPathDir

// @f4 0x142bdb5e0
// src: PC_PDB_2019 0x142aa2230: sCameraPathNif. One definition, two functions: its dynamic initializer 0x142aa2230 and its atexit
// destructor 0x142bdb5e0.
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Cameras\\CameraTest.nif");

// @f4 0x142bdb660
namespace ns_atexit_sCopyProtectionMessage2 {
// src: PC_PDB_2019 0x142aa22f0: sCopyProtectionMessage2. One definition, two functions: its dynamic initializer 0x142aa22f0 and its atexit
// destructor 0x142bdb660.
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Fallout4 Disc.");
}   // namespace ns_atexit_sCopyProtectionMessage2

// @f4 0x142bdb6a0
// src: PC_PDB_2019 0x142aa2350: sCopyProtectionMessage. One definition, two functions: its dynamic initializer 0x142aa2350 and its atexit
// destructor 0x142bdb6a0.
SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings", "Unable to find a CD-ROM/DVD drive on this computer.");

// @f4 0x142bdb6e0
namespace ns_atexit_sCopyProtectionTitle2 {
// src: PC_PDB_2019 0x142aa23b0: sCopyProtectionTitle2. One definition, two functions: its dynamic initializer 0x142aa23b0 and its atexit
// destructor 0x142bdb6e0.
SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Fallout4 Disc Not Found");
}   // namespace ns_atexit_sCopyProtectionTitle2

// @f4 0x142bdb720
// src: PC_PDB_2019 0x142aa2410: sCopyProtectionTitle. One definition, two functions: its dynamic initializer 0x142aa2410 and its atexit
// destructor 0x142bdb720.
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");

// @f4 0x142bdb760
namespace ns_atexit_sDebugText {
// src: PC_PDB_2019 0x142aa2470: sDebugText. One definition, two functions: its dynamic initializer 0x142aa2470 and its atexit
// destructor 0x142bdb760.
SettingT<INISettingCollection> sDebugText("sDebugText:Display", "VATS");
}   // namespace ns_atexit_sDebugText

// @f4 0x142bdb7b0
// src: PC_PDB_2019 0x142aa2500: sEssentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa2500 and its atexit
// destructor 0x142bdb7b0.
SettingT<INISettingCollection> sEssentialFileCacheList("sEssentialFileCacheList:General", "");

// @f4 0x142bdb7f0
namespace ns_atexit_sFaceEmotionalIdlesAsset {
// src: PC_PDB_2019 0x142aa2560: sFaceEmotionalIdlesAsset. One definition, two functions: its dynamic initializer 0x142aa2560 and its atexit
// destructor 0x142bdb7f0.
SettingT<INISettingCollection> sFaceEmotionalIdlesAsset("sFaceEmotionalIdlesAsset:FaceGen", "Misc\\FaceEmotions.bin");
}   // namespace ns_atexit_sFaceEmotionalIdlesAsset

// @f4 0x142bdb870
// src: PC_PDB_2019 0x142aa2620: sHideTexturePath. One definition, two functions: its dynamic initializer 0x142aa2620 and its atexit
// destructor 0x142bdb870.
SettingT<INISettingCollection> sHideTexturePath("sHideTexturePath:Display", "");

// @f4 0x142bdb8b0
namespace ns_atexit_sMasterArchiveList {
// src: PC_PDB_2019 0x142aa2680: sMasterArchiveList. One definition, two functions: its dynamic initializer 0x142aa2680 and its atexit
// destructor 0x142bdb8b0.
SettingT<INISettingCollection> sMasterArchiveList("sArchiveList:Archive", "");
}   // namespace ns_atexit_sMasterArchiveList

// @f4 0x142bdb8f0
// src: PC_PDB_2019 0x142aa26e0: sMissingAssetSoundFile. One definition, two functions: its dynamic initializer 0x142aa26e0 and its atexit
// destructor 0x142bdb8f0.
SettingT<INISettingCollection> sMissingAssetSoundFile("sMissingAssetSoundFile:Audio", "");

// @f4 0x142bdbb40
namespace ns_atexit_sStartingCell {
// src: PC_PDB_2019 0x142aa2a70: sStartingCell. One definition, two functions: its dynamic initializer 0x142aa2a70 and its atexit
// destructor 0x142bdbb40.
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");
}   // namespace ns_atexit_sStartingCell

// @f4 0x142bdbb80
// src: PC_PDB_2019 0x142aa2ad0: sStartingCellX. One definition, two functions: its dynamic initializer 0x142aa2ad0 and its atexit
// destructor 0x142bdbb80.
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");

// @f4 0x142bdbbc0
namespace ns_atexit_sStartingCellY {
// src: PC_PDB_2019 0x142aa2b30: sStartingCellY. One definition, two functions: its dynamic initializer 0x142aa2b30 and its atexit
// destructor 0x142bdbbc0.
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");
}   // namespace ns_atexit_sStartingCellY

// @f4 0x142bdbc00
// src: PC_PDB_2019 0x142aa2b90: sStartingConsoleCommand. One definition, two functions: its dynamic initializer 0x142aa2b90 and its atexit
// destructor 0x142bdbc00.
SettingT<INISettingCollection> sStartingConsoleCommand("sStartingConsoleCommand:General", "");

// @f4 0x142bdbc40
namespace ns_atexit_sStartingWorld {
// src: PC_PDB_2019 0x142aa2bf0: sStartingWorld. One definition, two functions: its dynamic initializer 0x142aa2bf0 and its atexit
// destructor 0x142bdbc40.
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");
}   // namespace ns_atexit_sStartingWorld

// @f4 0x142bdbc90
// src: PC_PDB_2019 0x142aa2c80: sTestFile10. One definition, two functions: its dynamic initializer 0x142aa2c80 and its atexit
// destructor 0x142bdbc90.
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");

// @f4 0x142bdbcd0
namespace ns_atexit_sTestFile1 {
// src: PC_PDB_2019 0x142aa2ce0: sTestFile1. One definition, two functions: its dynamic initializer 0x142aa2ce0 and its atexit
// destructor 0x142bdbcd0.
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");
}   // namespace ns_atexit_sTestFile1

// @f4 0x142bdbd10
// src: PC_PDB_2019 0x142aa2d40: sTestFile2. One definition, two functions: its dynamic initializer 0x142aa2d40 and its atexit
// destructor 0x142bdbd10.
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");

// @f4 0x142bdbd50
namespace ns_atexit_sTestFile3 {
// src: PC_PDB_2019 0x142aa2da0: sTestFile3. One definition, two functions: its dynamic initializer 0x142aa2da0 and its atexit
// destructor 0x142bdbd50.
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");
}   // namespace ns_atexit_sTestFile3

// @f4 0x142bdbd90
// src: PC_PDB_2019 0x142aa2e00: sTestFile4. One definition, two functions: its dynamic initializer 0x142aa2e00 and its atexit
// destructor 0x142bdbd90.
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");

// @f4 0x142bdbdd0
namespace ns_atexit_sTestFile5 {
// src: PC_PDB_2019 0x142aa2e60: sTestFile5. One definition, two functions: its dynamic initializer 0x142aa2e60 and its atexit
// destructor 0x142bdbdd0.
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");
}   // namespace ns_atexit_sTestFile5

// @f4 0x142bdbe10
// src: PC_PDB_2019 0x142aa2ec0: sTestFile6. One definition, two functions: its dynamic initializer 0x142aa2ec0 and its atexit
// destructor 0x142bdbe10.
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");

// @f4 0x142bdbe50
namespace ns_atexit_sTestFile7 {
// src: PC_PDB_2019 0x142aa2f20: sTestFile7. One definition, two functions: its dynamic initializer 0x142aa2f20 and its atexit
// destructor 0x142bdbe50.
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");
}   // namespace ns_atexit_sTestFile7

// @f4 0x142bdbe90
// src: PC_PDB_2019 0x142aa2f80: sTestFile8. One definition, two functions: its dynamic initializer 0x142aa2f80 and its atexit
// destructor 0x142bdbe90.
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");

// @f4 0x142bdbed0
namespace ns_atexit_sTestFile9 {
// src: PC_PDB_2019 0x142aa2fe0: sTestFile9. One definition, two functions: its dynamic initializer 0x142aa2fe0 and its atexit
// destructor 0x142bdbed0.
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");
}   // namespace ns_atexit_sTestFile9

// @f4 0x142bdbf10
// src: PC_PDB_2019 0x142aa3040: sUnessentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa3040 and its atexit
// destructor 0x142bdbf10.
SettingT<INISettingCollection> sUnessentialFileCacheList("sUnessentialFileCacheList:General", "");

// @f4 0x142bdc000
namespace ns_atexit_uESMPageCacheMaxPageCount {
// src: PC_PDB_2019 0x142aa30f0: uESMPageCacheMaxPageCount. One definition, two functions: its dynamic initializer 0x142aa30f0 and its atexit
// destructor 0x142bdc000.
SettingT<INISettingCollection> uESMPageCacheMaxPageCount("uESMPageCacheMaxPageCount:General", 5000u);
}   // namespace ns_atexit_uESMPageCacheMaxPageCount

// @f4 0x142bdc040
// src: PC_PDB_2019 0x142aa3150: uMaxSizeForCachedSound. One definition, two functions: its dynamic initializer 0x142aa3150 and its atexit
// destructor 0x142bdc040.
SettingT<INISettingCollection> uMaxSizeForCachedSound("uMaxSizeForCachedSound:Audio", 262144u);

// @f4 0x142bdc080
namespace ns_atexit_uStreamingThreshold {
// src: PC_PDB_2019 0x142aa31b0: uStreamingThreshold. One definition, two functions: its dynamic initializer 0x142aa31b0 and its atexit
// destructor 0x142bdc080.
SettingT<INISettingCollection> uStreamingThreshold("uStreamingThreshold:Audio", 4194304u);
}   // namespace ns_atexit_uStreamingThreshold

// @f4 0x142bdc0c0
// src: PC_PDB_2019 0x142aa3210: uiAudioHWThread. One definition, two functions: its dynamic initializer 0x142aa3210 and its atexit
// destructor 0x142bdc0c0.
SettingT<INISettingCollection> uiAudioHWThread("uiAudioHWThread:Audio", 2u);

// @f4 0x142bdc100
namespace ns_atexit_uiInitialCacheSize {
// src: PC_PDB_2019 0x142aa3270: uiInitialCacheSize. One definition, two functions: its dynamic initializer 0x142aa3270 and its atexit
// destructor 0x142bdc100.
SettingT<INISettingCollection> uiInitialCacheSize("uiInitialCacheSize:Audio", 1048576u);
}   // namespace ns_atexit_uiInitialCacheSize

// @f4 0x142bdc140
// src: PC_PDB_2019 0x142aa32d0: uiMaxAudioCacheSize. One definition, two functions: its dynamic initializer 0x142aa32d0 and its atexit
// destructor 0x142bdc140.
SettingT<INISettingCollection> uiMaxAudioCacheSize("uiMaxAudioCacheSize:Audio", 2097152u);
