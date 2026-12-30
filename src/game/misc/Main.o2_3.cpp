// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "types/HighActorCuller.h"
#include "types/NiCamera.h"
#include "types/GridCellArray.h"
#include "types/DoorTeleportData.h"
#include "types/BSIdleInputWatcher.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSGraphics.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/JobListManager.h"
#include "enums/PluginsFile.h"

// @f4 0x140d360a0  game/misc/Main.cpp:9316
namespace ns_Main_StartUp {
// Game start-up: sets up COM, the ini files, the managers and the main window.

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void* reserved);
extern "C" __declspec(dllimport) void* __stdcall FindWindowA(const char* cls, const char* name);
extern "C" __declspec(dllimport) int __stdcall SetForegroundWindow(void* wnd);
extern "C" __declspec(dllimport) void* __stdcall SetUnhandledExceptionFilter(void* filter);

extern __declspec(thread) int etMemContextS;
void* BSTSingletonImplicit_StageEventSource_QInstance();
void BSTEventSource_MainStatus_StageEvent_Notify(void* p, int* a);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);

static inline void* HeapAlloc_FUN(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct ContextSave {
    int old;
    ContextSave(int value)
    {
        old = etMemContextS;
        etMemContextS = value;
    }
    void Restore()
    {
        etMemContextS = old;
    }
};

struct IniSettingFile {
    virtual void v00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual void ReadSetting();
    virtual bool Open(int mode);
    virtual void Close();
    virtual void ReadSettingsFromProfile();
    virtual void WriteSettings();
    virtual void Load();
    void LoadFrom(const char* path)
    {
        ContextSave ctx(0x63);
        if (path != fileName) {
            strcpy_s(fileName, 0x104, path);
        }
        if (Open(0)) {
            Load();
            Close();
        }
        ctx.Restore();
    }
    char fileName[0x104];
};

static inline void SendState(int value)
{
    int state = value;
    BSTEventSource_MainStatus_StageEvent_Notify(BSTSingletonImplicit_StageEventSource_QInstance(), &state);
}

static inline bool HasText(const char* s)
{
    return s && *s;
}

extern int iNumHWThreads_uValue_str;
extern const char* pAppClassName;
extern const char* pAppININame;
extern const char* pAppCustomININame;
extern const char* pAppPrefININame;
extern IniSettingFile* SettingT_INISettingCollection_pCollection;
extern IniSettingFile* SettingT_INIPrefSettingCollection_pCollection;
extern char BSUtilities_pPersonalPath[];

extern void* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern char BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern char BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
extern char cBuffer_8_Main;
extern char cBuffer_24_Main;
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern void* SettingT_RegSettingCollection_pCollection;

extern bool bAutoloadDLC_uValue_str;
extern bool bInvalidateOlderFiles_uValue_str;
extern int iMaxJobThreads_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern char BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer;
extern void* BSFadeNode_pApplicationDefinedFrustrumTest;
extern void* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;
extern char BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern char BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern char BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer;

struct Callback_FUN {
    void* unk00;
    void* unk08;
    void* callback;
};
extern Callback_FUN* BSTSingletonSDMBase_pinstanceS_ActorMediator;
extern char BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer;
extern char Actor_MediatorCallback;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern char BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern char BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern char BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern char BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern char BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_Projectile;
extern char BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
extern void* BSTSingletonSDMBase_pinstanceS_Hazard;
extern char BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
extern char cBuffer_8_Main_3;
extern char cBuffer_24_Main_2;
extern void* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_NonActorMagicCaster;
extern void* BSSoundHandle_pfnAddMovingSoundCallback;
extern void* NiSearchPath_spSearchPathCreateCallback;
extern char SystemUtilityDialogIdleCallback;
extern bool bEnableFileStreamer_uValue_str;
extern int iFileLogging_uValue_str;
extern void* sBasePathS_uValue_str;
extern void* FileFinder_pFinder;
extern bool bEnableFileCaching_uValue_str;
extern void* sEssentialFileCacheList_uValue_str;
extern void* sUnessentialFileCacheList_uValue_str;
extern bool bGamePadRumble_G_uValue_str;
extern bool bGamepadEnable_G_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern bool bEnableLayerDebugging_uValue_str;
extern char BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern char BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer;

class TESPageCache;
struct Main {
    char unk00[0x28];
    bool bOnIdle;
    char unk29[0x40 - 0x29];
    int iThreadID;
    char unk44[0x1c8 - 0x44];
    void* pPageCache;
};
extern Main* appMain;
extern void* hInst;
extern int uESMPageCacheMaxPageCount_uValue_str;
extern char BSGraphics_gRenderer;
extern float fActorAlphaFadeSeconds_uValue_str;
extern float BSFadeNode_fActorAlphaFadeSeconds;
extern void* BSShaderManager_pTimerFunction;
extern void* BSShaderManager_pShaderErrorCallback;
extern bool BSShaderManager_bUseHardDriveCache;
extern bool BSShaderManager_bDisplayLODLand;
extern bool bUseHardDriveCache_uValue_str;
extern bool bDisplayLODLandINI_uValue_str;
extern void* BSShaderManager_pGarbageCollectorCallback;
extern char NoWin32FaultHandler;
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager;
extern char BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer;
extern bool bDynamicObjectQueryManager_uValue_str;
extern bool bMultiThreadedAccumulation_uValue_str;
extern void* tes_2;
extern const char* sStartingCell_uValue_str;
extern const char* sStartingWorld_uValue_str;
extern const char* sStartingCellX_uValue_str;
extern const char* sStartingCellY_uValue_str;
extern void* pIOManager_2;

struct Flags940_FUN {
    char unk000[0x940];
    bool unk940;
};
extern Flags940_FUN* pPlayer_2;
extern bool bPipboyCompanionEnabled_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
extern bool bSkipStreamInstall_uValue_str;

struct MoviePlayer {
    char unk00[0x51];
    bool StreamingInstallComplete;
};
extern MoviePlayer* pMoviePlayer;
extern bool Main_bGameDataLoaded;
extern float real_bf800000;
extern const char* sStartingConsoleCommand_uValue_str;
extern char Main_lambda_ae04aed5_helper_func_cdecl;

struct BSGameStreamUtility {
    virtual void v00();
    virtual void IsChunkInstalled();
    virtual void Setup(bool flag, void* a, void* b, int c, int d, bool e, bool f);
    virtual void doDestroy();
    virtual void doGetInstallProgress();
    virtual bool IsReady();
};

struct BSGameDataSystemUtility {
    virtual void v00();
    virtual void DoMessage();
    virtual void Enable(bool flag);
};

struct BSSystemUtility {
    char unk00[0x98];
    void* pEventNotificationCallback;
    char unkA0[0xb0 - 0xa0];
    int MainThreadID;
};

struct Hook8_FUN {
    void* unk00;
    void* unk08;
};

struct Hook10_FUN {
    void* unk00;
    void* unk08;
    void* unk10;
};

void Main_PickIniFile(char* path);
void FillUserNameGlobal(const char* name);
void BSCore_InitSDM();
void BSStringPool_InitSDM();
void DeferredDeleter_Initialize();
void BSResource_InitSDM(int a);
void BSResource_RegisterGlobalPath(const char* s);
void BGSAudio_InitSDM();
void BShkbHkxDB_InitSDM();
void BSTextureDB_InitSDM();
void BGSAttachTechniques_InitSDM();
void* BGSAIOperationsMeter_ctor(void* p);
void BGSLocalizedStrings_InitSDM();
void BSTArrayHeapAllocator_ctor(void* p);
void BSTArrayBase_ctor(void* p);
void* BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();
void GameMovementAgentSaveLoadCompatibility_InitSDM();
void BSRandom_Init(__int64 t);
void NiStaticDataManager_Init(int a);
void HavokSystem_Init();
BSSystemUtility* BSSystemUtility_QInstance();
void BSSystemUtility_Initialize(BSSystemUtility* s, void* a, void* b, void* c, bool d, bool e, void* f, void* g);
void SettingT_RegSettingCollection_InitCollection();
void SettingCollection_Setting_ReadSettingsFromFile(void* p, const char* key);
void SettingT_INISettingCollection_InitCollection();
void SettingT_INIPrefSettingCollection_InitCollection();
bool PluginsFile_SupportsBackup();
void PluginsFile_Backup(int a);
void PluginsFile_Restore(int a);
void LoadINIsFromPluginFile();
BSGameDataSystemUtility* BSGameDataSystemUtility_QInstance();
void BSResource_SetAllowRuntimeStreamCreation(bool a);
void TESModelDB_InitSDM();
void BSStaticTriShapeDB_InitSDM();
void BSFaceGenDB_InitSDM();
void* BSFaceGenManager_ctor(void* p);
void ScenegraphUtils_IsRigidBodyActive();
void BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM();
void* FOCollisionListener_ctor(void* p);
void* ActorEquipManager_ctor(void* p);
void TES_InitSDM();
void TESTopic_InitSDM();
void LipSynchAnimDB_InitSDM();
void BGSTerrainVisibilityDataDB_InitSDM();
void* ProcessLists_ctor(void* p);
Callback_FUN* ActorMediator_ctor(void* p);
void* AnimationObjects_ctor(void* p);
void AppResourceCaching_InitSDM();
void* BGSCreatedObjectManager_ctor(void* p);
void BGSPackageProcedureSDM_InitSDM();
void BGSPerk_Init();
void* MenuTopicManager_ctor(void* p);
void* VATS_ctor(void* p);
void VatsEffectControl_InitSDM();
void* BGSInventoryInterface_ctor(void* p);
void* Projectile_Manager_ctor(void* p);
void* BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();
void* NonActorMagicCaster_Manager_ctor(void* p);
void LoadedAreaBound_InitSDM();
void BSFadeNode_AddMovingSoundCallback();
void RegisterBethesdaSceneObjectFactories();
void BSSearchPath_GetBSSearchPath();
void SystemUtilityEventNotificationCallback();
Hook8_FUN* BSSaveDataSystemUtility_QInstance();
void SystemUtilitySaveDataEventCallback();
Hook10_FUN* BSMsgDialogSystemUtility_QInstance();
void BSSystemFileStreamer_Enable(bool a);
void FileFinder_ctor(void* p, void* a, int b, int c);
void FileFinder_AddPath(void* p, const char* s);
void Main_InitRenderer(void** out);
void BSTextureStreamer_InitSDM();
void Main_InitTextureUpdate();
void Main_EnableTextureUpdate();
void AppResourceCaching_Enable(bool a);
void AppResourceCaching_RegisterFileList(void* a);
void BSResource_RegisterPrefixList(const char* a, const char* b, int c);
void Main_InitStartUpArchive();
void HavokSystem_ApplyINISettings();
void Rumble_InitSDM();
void Rumble_SetRumble(bool a);
void* BSInputEnableManager_ctor(void* p, bool a);
void* ControlMap_ctor(void* p);
Main* Main_ctor(void* p, void* a, void* b);
void HavokSystem_HavokStackFunc();
void BSJobs_SetCallback(void (*f)());
void ThreadEntryFunc();
void BSJobs_SetThreadEntryCallback(void (*f)());
void BSJobs_InitSystem(int a, int b, int c);
void BSTextureArray_InitSDM();
void BSShaderSDM_InitSDM();
void BSCullingGroup_InitSDM();
void Main_lambda_499c699e_helper_func_cdecl();
void BSProceduralLightningController_InitSDM(void* a, void (*f)());
void* TESPageCache_ctor(void* p, int a);
void BSGraphics_Renderer_Lock(void* p);
void ShaderTimer();
void ShaderGarbageCollectorAdd();
void Main_InitSceneGraph(Main* m);
void Main_Init_UI_Systems();
void* BSThreadStagesManager_ctor(void* p, int a);
void JobListManager_Init();
void BSDynamicObjectQueryManager_InitSDM();
void BSDynamicObjectQueryManager_SetEnabled(bool a);
void BSMTAManager_InitSDM();
void BSMTAManager_SetEnabled(bool a);
void Main_SetActive(Main* m, bool a);
void TES_ShowLoadingMenu(void* p, void* a, void* b, bool c);
void nsButtonBarMenu_ShowMenu();
void BSGraphics_Renderer_Unlock(void* p);
void BGSMoviePlayer_Create();
void BGSSaveLoadManager_Create();
void Main_InitGameData();
void IOManager_LoadQueuedPriority(void* p, int a);
bool Main_InitStartCell(void** out);
void Main_InitPlayerStart(void* p);
void BSPlatform_BSBethesdaPlatform_InitSDM();
void BSSocket_InitSDM();
void BSCompanionAutodiscover_InitSDM();
void PipboyCompanionService_InitSDM();
BSGameStreamUtility* BSGameStreamUtility_QInstance();
void InitGameDataThread_Start();
void MainMenu_OpenMainMenu(bool a);
void StreamingInstallMenu_OpenStreamingInstallMenu();
void TES_HideLoadingMenu(void* p, void* a, void* b, float c, bool d);
void MoviePlayer_WaitForSequenceToEnd(MoviePlayer* r);
void NVFlex_Initialize();
void Console_ExecuteCommand();

bool Main_StartUp()
{
    etMemContextS = 2;
    CoInitialize(0);
    char piniPath[0x104];
    Main_PickIniFile(piniPath);
    int threads = iNumHWThreads_uValue_str;
    if (threads < 4) {
        threads = 4;
    }
    iNumHWThreads_uValue_str = threads;
    void* wnd = FindWindowA(pAppClassName, 0);
    if (wnd) {
        SetForegroundWindow(wnd);
        return false;
    }
    FillUserNameGlobal(pAppClassName);
    BSCore_InitSDM();
    BSStringPool_InitSDM();
    DeferredDeleter_Initialize();
    BSResource_InitSDM(0);
    BSResource_RegisterGlobalPath("DATA");
    BGSAudio_InitSDM();
    BShkbHkxDB_InitSDM();
    BSTextureDB_InitSDM();
    BGSAttachTechniques_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter) {
        BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter = BGSAIOperationsMeter_ctor(&BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer);
    }
    BGSLocalizedStrings_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = &BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(&cBuffer_8_Main);
        BSTArrayBase_ctor(&cBuffer_24_Main);
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = &BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
    }
    if (!BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();
    }
    GameMovementAgentSaveLoadCompatibility_InitSDM();
    __time64_t thing;
    BSRandom_Init(_time64(&thing));
    NiStaticDataManager_Init(0);
    HavokSystem_Init();

    int saved = etMemContextS;
    etMemContextS = 0x3b;
    BSSystemUtility_Initialize(BSSystemUtility_QInstance(), 0, 0, 0, false, false, 0, 0);
    etMemContextS = saved;

    SettingT_RegSettingCollection_InitCollection();
    SettingCollection_Setting_ReadSettingsFromFile(SettingT_RegSettingCollection_pCollection, "Software\\Bethesda Softworks\\Fallout4");

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->LoadFrom(piniPath);
    strcpy_s(piniPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(piniPath, 0x104, pAppCustomININame);
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->LoadFrom(piniPath);
    strcpy_s(piniPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(piniPath, 0x104, pAppININame);
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->LoadFrom(piniPath);
    strcpy_s(piniPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(piniPath, 0x104, pAppPrefININame);
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->LoadFrom(piniPath);

    if (PluginsFile_SupportsBackup()) {
        PluginsFile_Backup(PluginsFile::OnlyIfDestinationMissing);
        PluginsFile_Restore(PluginsFile::OnlyIfDestinationMissing);
    }
    LoadINIsFromPluginFile();
    BSSystemUtility_QInstance();
    BSGameDataSystemUtility_QInstance()->Enable(bAutoloadDLC_uValue_str);
    BSResource_SetAllowRuntimeStreamCreation(bInvalidateOlderFiles_uValue_str);
    int jobs = iMaxJobThreads_uValue_str;
    TESModelDB_InitSDM();
    BSStaticTriShapeDB_InitSDM();
    BSFaceGenDB_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BSFaceGenManager) {
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = BSFaceGenManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer);
    }
    BSFadeNode_pApplicationDefinedFrustrumTest = ScenegraphUtils_IsRigidBodyActive;
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM();

    saved = etMemContextS;
    etMemContextS = 0x32;
    if (!BSTSingletonSDMBase_pinstanceS_FOCollisionListener) {
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener = FOCollisionListener_ctor(&BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer);
    }
    etMemContextS = saved;
    if (!BSTSingletonSDMBase_pinstanceS_ActorEquipManager) {
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager = ActorEquipManager_ctor(&BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer);
    }
    TES_InitSDM();
    TESTopic_InitSDM();
    LipSynchAnimDB_InitSDM();
    BGSTerrainVisibilityDataDB_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_ProcessLists) {
        BSTSingletonSDMBase_pinstanceS_ProcessLists = ProcessLists_ctor(&BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer);
    }
    Callback_FUN* cb = BSTSingletonSDMBase_pinstanceS_ActorMediator;
    if (!cb) {
        cb = ActorMediator_ctor(&BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_ActorMediator = cb;
    }
    cb->callback = &Actor_MediatorCallback;
    if (!BSTSingletonSDMBase_pinstanceS_AnimationObjects) {
        BSTSingletonSDMBase_pinstanceS_AnimationObjects = AnimationObjects_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer);
    }
    AppResourceCaching_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager) {
        BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager = BGSCreatedObjectManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer);
    }
    BGSPackageProcedureSDM_InitSDM();
    BGSPerk_Init();
    if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager) {
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager = MenuTopicManager_ctor(&BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer);
    }
    if (!BSTSingletonSDMBase_pinstanceS_VATS) {
        BSTSingletonSDMBase_pinstanceS_VATS = VATS_ctor(&BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer);
    }
    VatsEffectControl_InitSDM();

    saved = etMemContextS;
    etMemContextS = 0x5f;
    if (!BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface) {
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface = BGSInventoryInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer);
    }
    etMemContextS = 0x6a;
    if (!BSTSingletonSDMBase_pinstanceS_Projectile) {
        BSTSingletonSDMBase_pinstanceS_Projectile = Projectile_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer);
    }
    etMemContextS = saved;
    if (!BSTSingletonSDMBase_pinstanceS_Explosion) {
        BSTSingletonSDMBase_pinstanceS_Explosion = BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();
    }
    if (!BSTSingletonSDMBase_pinstanceS_Hazard) {
        BSTSingletonSDMBase_pinstanceS_Hazard = &BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(&cBuffer_8_Main_3);
        BSTArrayBase_ctor(&cBuffer_24_Main_2);
        BSTSingletonSDMBase_pinstanceS_Hazard = &BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
    }
    if (!BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster) {
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = NonActorMagicCaster_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_NonActorMagicCaster);
    }
    LoadedAreaBound_InitSDM();
    BSSoundHandle_pfnAddMovingSoundCallback = BSFadeNode_AddMovingSoundCallback;
    RegisterBethesdaSceneObjectFactories();
    NiSearchPath_spSearchPathCreateCallback = BSSearchPath_GetBSSearchPath;
    BSSystemUtility_QInstance()->pEventNotificationCallback = SystemUtilityEventNotificationCallback;
    BSSystemUtility_QInstance();
    BSSaveDataSystemUtility_QInstance()->unk08 = SystemUtilitySaveDataEventCallback;
    BSSystemUtility_QInstance();
    BSMsgDialogSystemUtility_QInstance()->unk10 = &SystemUtilityDialogIdleCallback;

    saved = etMemContextS;
    etMemContextS = 9;
    BSSystemFileStreamer_Enable(bEnableFileStreamer_uValue_str);
    void* mem = HeapAlloc_FUN(0x18);
    if (mem) {
        FileFinder_ctor(mem, sBasePathS_uValue_str, iFileLogging_uValue_str, 0);
    }
    etMemContextS = saved;
    if (FileFinder_pFinder) {
        FileFinder_AddPath(FileFinder_pFinder, "DATA");
    }
    void* rendererInitRet;
    Main_InitRenderer(&rendererInitRet);
    BSTextureStreamer_InitSDM();

    saved = etMemContextS;
    etMemContextS = 9;
    Main_InitTextureUpdate();
    if (!bEnableFileCaching_uValue_str) {
        Main_EnableTextureUpdate();
    }
    AppResourceCaching_Enable(bEnableFileCaching_uValue_str);
    AppResourceCaching_RegisterFileList(sEssentialFileCacheList_uValue_str);
    AppResourceCaching_RegisterFileList(sUnessentialFileCacheList_uValue_str);
    etMemContextS = saved;
    BSResource_RegisterPrefixList("MESHES\\DEBRIS\\", "data\\", 0);

    saved = etMemContextS;
    etMemContextS = 9;
    Main_InitStartUpArchive();
    etMemContextS = saved;
    HavokSystem_ApplyINISettings();
    Rumble_InitSDM();
    Rumble_SetRumble(bGamePadRumble_G_uValue_str && bGamepadEnable_G_uValue_str);

    saved = etMemContextS;
    etMemContextS = 0x56;
    if (!BSTSingletonSDMBase_pinstanceS_BSInputEnableManager) {
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager = BSInputEnableManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer, bEnableLayerDebugging_uValue_str);
    }
    if (!BSTSingletonSDMBase_pinstanceS_ControlMap) {
        BSTSingletonSDMBase_pinstanceS_ControlMap = ControlMap_ctor(&BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer);
    }
    etMemContextS = 0x55;
    mem = HeapAlloc_FUN(0x268);
    if (mem) {
        appMain = Main_ctor(mem, rendererInitRet, hInst);
    } else {
        appMain = 0;
    }
    etMemContextS = saved;
    BSJobs_SetCallback(HavokSystem_HavokStackFunc);
    BSJobs_SetThreadEntryCallback(ThreadEntryFunc);
    BSJobs_InitSystem(0, 0, jobs);
    BSTextureArray_InitSDM();
    BSShaderSDM_InitSDM();
    BSCullingGroup_InitSDM();
    BSProceduralLightningController_InitSDM(&Main_lambda_ae04aed5_helper_func_cdecl, Main_lambda_499c699e_helper_func_cdecl);
    SendState(0);

    int value = appMain->iThreadID;
    BSSystemUtility_QInstance()->MainThreadID = value;
    BSSystemUtility_QInstance();
    if (uESMPageCacheMaxPageCount_uValue_str) {
        mem = HeapAlloc_FUN(8);
        void* obj;
        if (mem) {
            obj = TESPageCache_ctor(mem, uESMPageCacheMaxPageCount_uValue_str);
        } else {
            obj = 0;
        }
        appMain->pPageCache = obj;
    }
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSFadeNode_fActorAlphaFadeSeconds = fActorAlphaFadeSeconds_uValue_str;
    BSShaderManager_pTimerFunction = ShaderTimer;
    BSShaderManager_pShaderErrorCallback = 0;
    BSShaderManager_bUseHardDriveCache = bUseHardDriveCache_uValue_str;
    BSShaderManager_bDisplayLODLand = bDisplayLODLandINI_uValue_str;
    BSShaderManager_pGarbageCollectorCallback = ShaderGarbageCollectorAdd;
    SetUnhandledExceptionFilter(&NoWin32FaultHandler);
    Main_InitSceneGraph(appMain);
    Main_Init_UI_Systems();

    saved = etMemContextS;
    etMemContextS = 0x56;
    if (!BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager) {
        BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager = BSThreadStagesManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer, 2);
    }
    etMemContextS = saved;
    JobListManager_Init();
    BSDynamicObjectQueryManager_InitSDM();
    BSDynamicObjectQueryManager_SetEnabled(bDynamicObjectQueryManager_uValue_str);
    BSMTAManager_InitSDM();
    BSMTAManager_SetEnabled(bMultiThreadedAccumulation_uValue_str);
    Main_SetActive(appMain, true);
    TES_ShowLoadingMenu(tes_2, 0, 0, true);
    nsButtonBarMenu_ShowMenu();
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);

    saved = etMemContextS;
    etMemContextS = 0x46;
    BGSMoviePlayer_Create();
    etMemContextS = saved;
    BGSSaveLoadManager_Create();

    bool startGame = true;
    if (HasText(sStartingCell_uValue_str) || (HasText(sStartingWorld_uValue_str) && HasText(sStartingCellX_uValue_str) && HasText(sStartingCellY_uValue_str))) {
        Main_InitGameData();
        IOManager_LoadQueuedPriority(pIOManager_2, IO_TASK_PRIORITY_VERY_LOW);
        SendState(2);

        if (HasText(sStartingCell_uValue_str) || (HasText(sStartingWorld_uValue_str) && HasText(sStartingCellX_uValue_str) && HasText(sStartingCellY_uValue_str))) {
            if (!pPlayer_2->unk940) {
                void* pstartcell = 0;
                startGame = Main_InitStartCell(&pstartcell);
                if (!startGame) {
                    Main_InitPlayerStart(pstartcell);
                }
            }
        }
    }
    BSPlatform_BSBethesdaPlatform_InitSDM();
    if (bPipboyCompanionEnabled_uValue_str) {
        BSSocket_InitSDM();
        if (bPipboyCompanionEnabled_uValue_str) {
            if (!BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover) {
                BSCompanionAutodiscover_InitSDM();
            }
            if (!BSTSingletonSDMBase_pinstanceS_PipboyCompanionService) {
                PipboyCompanionService_InitSDM();
            }
        }
    }
    appMain->bOnIdle = true;
    bool windowed = bSkipStreamInstall_uValue_str;
    BSGameStreamUtility_QInstance()->Setup(windowed, 0, 0, 0, 0, false, false);
    bool ready = BSGameStreamUtility_QInstance()->IsReady();
    pMoviePlayer->StreamingInstallComplete = ready;
    if (!Main_bGameDataLoaded && ready) {
        InitGameDataThread_Start();
    }
    if (startGame) {
        if (ready) {
            MainMenu_OpenMainMenu(true);
        } else {
            StreamingInstallMenu_OpenStreamingInstallMenu();
        }
        TES_HideLoadingMenu(tes_2, 0, 0, real_bf800000, false);
    }
    MoviePlayer_WaitForSequenceToEnd(pMoviePlayer);
    NVFlex_Initialize();
    if (strlen(sStartingConsoleCommand_uValue_str)) {
        Console_ExecuteCommand();
    }
    return true;
}
}   // namespace ns_Main_StartUp

// @f4 0x140d36d50  game/misc/Main.cpp:10627
namespace ns_Main_Run {
class BSSystemMonitor { public: enum TIMER { T0 = 0 }; static void StartTimer(TIMER t); static void StopTimer(TIMER t); };
class BSShaderAccumulator { public: void ClearSunQueries(); };
class BSGeometryListCullingProcess : public BSShaderAccumulator { };
namespace DrawWorld { BSGeometryListCullingProcess* QGeometryListCullingProcess(); }
namespace TESAudio { void PauseUnpauseAllAudio(bool b, unsigned int n); }
class TES { public: char unk00[0xc5]; bool bFlagA; bool bFlagB; };
class Main
{
public:
    char unk00[0x24];
    bool bQuit;
    bool bGameReset;
    char unk26[0x30 - 0x26];
    HWND hwnd;
    void Run_WindowsMessageLoop();
    void OnIdle();
    void PerformGameReset();
    static void Run();
};
extern Main* appMain;
extern TES* tes_2;
extern void* spcameraPath;
extern bool bAlwaysActive_uValue_str;
extern bool Main_bGameDataLoaded;
extern BSIdleInputWatcher* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
// src: PC_PDB_2019 0x140d36d50
void Main::Run()
{
    bool paused = false;
    do
    {
        BSSystemMonitor::StartTimer(BSSystemMonitor::T0);
        appMain->Run_WindowsMessageLoop();
        HWND hActive = appMain->hwnd;
        if (GetActiveWindow() != hActive
            && !(tes_2 && (tes_2->bFlagA || tes_2->bFlagB))
            && !spcameraPath && !bAlwaysActive_uValue_str)
        {
            if (!paused)
            {
                paused = true;
                TESAudio::PauseUnpauseAllAudio(paused, 0);
                DrawWorld::QGeometryListCullingProcess()->ClearSunQueries();
            }
            Sleep(50);
        }
        else
        {
            if (paused)
            {
                paused = false;
                TESAudio::PauseUnpauseAllAudio(false, 0);
                BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher->ResetInputTime();
            }
            appMain->OnIdle();
        }
        if (appMain->bQuit)
            break;
        if (appMain->bGameReset && Main_bGameDataLoaded)
            appMain->PerformGameReset();
        BSSystemMonitor::StopTimer(BSSystemMonitor::T0);
    } while (true);
}
}   // namespace ns_Main_Run

// @f4 0x140d38700  game/misc/Main.cpp:5726
namespace ns_Main_Swap {

struct FloatTriple {
    float x;
    float y;
    float z;
};

struct BSScaleformRenderer {
    uint8_t unknown00[0x390];
    uint8_t initialized;
    void Initialize();
};

struct EngineGlobals {
    uint8_t unknown00[0x18];
    BSScaleformRenderer* root;
};


struct BSSceneGraph {
    uint8_t unknown00[0x140];
    NiPointer<NiCamera> unk140;
};

struct ProviderVtable {
    uint8_t unknown00[0x460];
    void* (*unk460)(void* provider);
};

struct Provider {
    ProviderVtable* vtable;
    uint8_t unknown08[0xc8];
    FloatTriple color;
};

extern EngineGlobals* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern uint8_t BSGraphics_gRenderer;
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern uint8_t BSGraphics_gRenderTargetManager;
extern void* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern Provider* pPlayer_2;
extern NiPointer<BSSceneGraph> Main_spWorldRoot;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern FloatTriple NiPoint3_ZERO;
extern float NiTransform_PlayerAdjust;
extern float NiTransform_PlayerAdjust_y;
extern float NiTransform_PlayerAdjust_z;
extern bool bPreCullActors_uValue_str;
extern uint32_t S48_Main;
extern HighActorCuller cullHA;
extern uint8_t atexit_Main_Swap_cullHA;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* pMoviePlayer;
extern bool Main_bGameSystemsShouldUpdate;
extern bool bTakeScreenShots;
extern uint32_t iFrameNumber;
extern uint32_t iCameraPathTake_uValue_str;
extern uint8_t iCameraPathTake;
extern const char* sCameraPathDir_uValue_str;
extern uint32_t iCameraPathFPS_uValue_str;
extern float appTimer_fClamp;
extern float real_447a0000;
extern float real_3f800000;
extern uint8_t bEnableBoundingVolumeOcclusion_uValue_str;
extern uint8_t bDisplayBoundingVolumes_uValue_str;
extern uint8_t BSShaderAccumulator_bRunBoundingSphereOcclusion;
extern uint8_t BSShaderAccumulator_bResetBoundingSphereOcclusion;
extern uint8_t BSShaderAccumulator_bShowBoundingSpheres;

void BSGraphics_Renderer_Lock(void* renderer);
void BSGraphics_Renderer_Begin(void* renderer, uint32_t mode);
void BSGraphics_Renderer_Unlock(void* renderer);
void BSFaceGenManager_UpdatePendingCustomizationTextures(void* manager);
void BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
void BSGraphics_Renderer_ResetState(void* renderer);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* targets, int target, int index, int mode);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* targets, int target, int index, int depth, bool flag);
bool MenuControls_IsScreenshotQueued(void* manager);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);

void ScrapHeap_SetKeepPages(void* scrapHeap);
void HUDMenuUtils_CacheWorldToScreenMatrix(NiCamera* context);
bool PlayerCamera_QCameraEquals(void* manager, int mode);
void HighActorCuller_ctor(void* target);
void atexit_atonexit(void* target);
class Main {
public:
    void Swap();
    void DrawWorld_And_UI(bool abBackground);
protected:
    void DrawWorld_PreRender(int aiMode);
};
void BSGraphics_Renderer_SetClearColor(void* renderer, float first, float second, float third, float fourth);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(void* targets);
void BSGraphics_Renderer_Flush(void* renderer);
void UI_BeginRender(void* object);
void MoviePlayer_Update(void* object);
void Interface3D_Renderer_RenderPostAA(uint32_t mode);
void UI_ScreenSpace_RenderMenus(void* object);
void UI_EndRender(void* object);
void ImageSpaceManager_Copy(uint32_t mode, uint32_t value);
void ScreenShot_TakeScreenShot(uint32_t mode, uint32_t index, uint32_t value);
bool MenuControls_IsMultiScreenshotQueued(void* manager);
void SettingHandlerMap_SettingUpdated(void* path);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSThreadStagesManager_SetThreadStage(uint32_t stage);
void BSSceneGraph_SetCameraScene(BSSceneGraph* manager);
void BSGraphics_Renderer_End(void* renderer);

// src: PC_PDB_2019 0x140d38700
void Main::Swap()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSScaleformManager->root->initialized)
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->root->Initialize();

    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Begin(&BSGraphics_gRenderer, 0);
    if (BSTSingletonSDMBase_pinstanceS_BSFaceGenManager)
    {
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        BSFaceGenManager_UpdatePendingCustomizationTextures(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    }
    BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
    BSGraphics_Renderer_ResetState(&BSGraphics_gRenderer);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, BSGraphics::SRTM_NO_CLEAR);
    uint32_t surface = 0;
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, surface + 3, surface, false);

    bool queued = MenuControls_IsScreenshotQueued(BSTSingletonSDMBase_pinstanceS_MenuControls);
    if (Main_bGameSystemsShouldUpdate && pPlayer_2 && pPlayer_2->vtable->unk460(pPlayer_2) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_SetKeepPages(reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->GetThreadScrapHeap());
        HUDMenuUtils_CacheWorldToScreenMatrix(Main_spWorldRoot->unk140);
        FloatTriple* tint = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0) ? &pPlayer_2->color : &NiPoint3_ZERO;
        NiTransform_PlayerAdjust = tint->x;
        NiTransform_PlayerAdjust_y = tint->y;
        NiTransform_PlayerAdjust_z = tint->z;
        if (bPreCullActors_uValue_str)
        {
            if (!(S48_Main & 1))
            {
                S48_Main |= 1;
                HighActorCuller_ctor(&cullHA);
                atexit_atonexit(&atexit_Main_Swap_cullHA);
            }
            NiCamera* camera = Main_spWorldRoot->unk140;
            // Q14: the null-or-camera select gives the camera load a second use, which keeps the
            // scene graph pointer in its own register.
            cullHA.Run(camera ? camera : 0);
        }
        BSShaderAccumulator_bRunBoundingSphereOcclusion = bEnableBoundingVolumeOcclusion_uValue_str;
        BSShaderAccumulator_bResetBoundingSphereOcclusion = 1;
        BSShaderAccumulator_bShowBoundingSpheres = bDisplayBoundingVolumes_uValue_str;
        DrawWorld_PreRender(0);
        DrawWorld_And_UI(false);
    }
    else
    {
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        BSThreadStagesManager_SetThreadStage(3);
        BSThreadStagesManager_SetThreadStage(4);
        BSThreadStagesManager_SetThreadStage(5);
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, real_3f800000);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0, BSGraphics::SRTM_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
        BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
        UI_BeginRender(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
        MoviePlayer_Update(pMoviePlayer);
        Interface3D_Renderer_RenderPostAA(0);
        UI_ScreenSpace_RenderMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
        UI_EndRender(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    }

    if (queued)
    {
        ImageSpaceManager_Copy(0, 0x3f);
        uint32_t mode = 3;
        ScreenShot_TakeScreenShot(0, mode, mode + 0x3c);
    }
    else if (MenuControls_IsMultiScreenshotQueued(BSTSingletonSDMBase_pinstanceS_MenuControls))
    {
        char message[0x104];
        bTakeScreenShots = !bTakeScreenShots;
        if (bTakeScreenShots)
        {
            ++iCameraPathTake_uValue_str;
            iFrameNumber = 0;
            SettingHandlerMap_SettingUpdated(&iCameraPathTake);
            FormatTextBuffer(message, sizeof(message), "%s%03d", sCameraPathDir_uValue_str, iCameraPathTake_uValue_str);
            CreateDirectoryA(message, 0);
            uint32_t interval = iCameraPathFPS_uValue_str;
            if (interval != 0)
                appTimer_fClamp = real_447a0000 / static_cast<float>(interval);
            else
                appTimer_fClamp = 0.0f;
        }
        else
        {
            appTimer_fClamp = 0.0f;
        }
    }

    BSThreadStagesManager_SetThreadStage(6);
    BSSceneGraph_SetCameraScene(Main_spWorldRoot);
    BSGraphics_Renderer_End(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    BSThreadStagesManager_SetThreadStage(7);
}
}   // namespace ns_Main_Swap

// @f4 0x140d38af0  game/misc/Main.cpp:6029
namespace ns_Main_PostSwapProcess {
struct Main;

struct Main
{
	char pad00[0x2a];
	unsigned char bFreezeTime;
	char pad2b[0x1a5];
	unsigned char bInMenuMode;
    void PostSwapProcess();
};

extern float appTimer_fDelta;
void EyeTrackingService_UpdateEyeTracking(float);
unsigned __int64 PendingHeadTrackQueue_Update(float);
void NonMorphFaceManagement_Update(float);

void Main::PostSwapProcess()
{
	if (!bInMenuMode)
	{
	if (!bFreezeTime)
	{
	float v0 = appTimer_fDelta;
	EyeTrackingService_UpdateEyeTracking(v0);
	unsigned __int64 update = PendingHeadTrackQueue_Update(v0);
	unsigned __int64 v1 = update;
	NonMorphFaceManagement_Update(v0);
	}
	}
}
}   // namespace ns_Main_PostSwapProcess

// @f4 0x140d38de0  game/misc/Main.cpp:10861
// Pumps the thread's window messages.
void Main_ProcessWindowsMessages() {
    MSG message;
    memset(&message, 0, sizeof(message));
    while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}

// @f4 0x140d38e60  game/misc/Main.cpp:3786
namespace ns_Main_OnIdle {
// Main per-frame update: pauses or runs the world depending on open menus,
// then ticks input, the player, sky, audio, UI, jobs and the renderer.

extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);

extern __declspec(thread) uint32_t etMemContextS;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = old; }
    uint32_t old;
};

class ScrapHeap;
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
void ScrapHeap_SetKeepPages(ScrapHeap* heap);
void ScrapHeap_ClearKeepPages(ScrapHeap* heap);

static inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct UI
{
    bool GetMenuOpen(void* menuName);
    uint8_t  unk000[0x1e0];
    uint32_t menuMode;           // +0x1e0
};
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

struct Main
{
    void OnIdle();
    uint8_t unk00[0x2a];
    bool    bFreezeTime;              // +0x2a
    bool    bFreezeNextFrame;        // +0x2b
    uint8_t unk2c[0x1a4];
    bool    bInMenuMode;          // +0x1d0
    bool    bInDialog;              // +0x1d1
};
extern Main* appMain;

struct TESObjectCELL
{
    uint8_t  unk00[0x14];
    uint32_t iFormID;             // +0x14
    uint8_t  unk18[0x28];
    uint8_t  cellFlags;          // +0x40
};

struct Player
{
    void**  vtbl;
    uint8_t unk08[0xb0];
    TESObjectCELL*   parentCell;          // +0xb8
    uint8_t unkC0[0x10];
    float   position[3];         // +0xd0
};
extern Player* pPlayer_2;
extern TESObjectCELL* plastchecked;

struct RenderCamera
{
    uint8_t  unk00[0x184];
    uint32_t viewport[4];        // +0x184
};
struct WorldRoot
{
    void**        vtbl;
    uint8_t       unk08[0x138];
    RenderCamera* camera;        // +0x140
};
extern WorldRoot* Main_spWorldRoot;

struct IOManager
{

    uint8_t unk00[0x1430];
    volatile long queuedTaskCount;             // +0x1430
};
extern IOManager* pIOManager_2;

class TESObjectCELL;
struct TES
{
    uint8_t unk00[0x58];
    TESObjectCELL*   pInteriorCell;               // +0x58
};
extern TES* tes_2;

struct VATS
{
    uint8_t unk00[0x40];
    int     mode;               // +0x40
};
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;

struct PipboyCompanionService
{
    uint8_t  unk00[0x1ac];
    uint32_t UpdateSentThisFrame;             // +0x1ac
};
extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;

extern float appTimer_fDelta;
extern float appTimer_fRealTimeDelta;
extern void* appTimer_uiLastTime;
extern void* Main_pObjectLOD;
extern void* BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern bool  Main_bGameDataLoaded;
extern bool  Main_bGameSystemsShouldUpdate;
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern bool  bwaitingonfreezeframe;
extern bool  bFreezeFrameTargetCopied;
extern bool  LoadingMenu_bSetToSpinnerOnly_S;
extern bool  bFreezeFrameForced;
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern void* pSaveLoadManager;
extern bool  bEnableFileCaching_uValue_str;
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern void* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern float AITimer_fTimer;
extern float AITimer_fLastTime;
extern uint32_t Main_iFrameCounter;
extern uint32_t iHeadTrackingActorUpdateCount;
extern uint32_t BSFadeNode_iFadeCounter;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern void* BSTSingletonSDMBase_pinstanceS_GameUIModel;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern void* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern bool  BSGraphics_gState_bCompiledShaderThisFrame;
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern uint32_t BSShaderManager_kFramebufferViewport;
extern uint32_t BSShaderManager_kFramebufferViewport_m_right;
extern uint32_t BSShaderManager_kFramebufferViewport_m_top;
extern uint32_t BSShaderManager_kFramebufferViewport_m_bottom;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern float fMaxFocusShadowMapDistance_uValue_str;
extern float fMaxActorVegetationCollisionDistance_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern float fAudioRumblePowerAttackAdj_uValue_str;
extern float fTaskQueueBudgetMS_uValue_str;
extern void* TaskQueueInterface_pInstance;
extern void* BSLightingShader_pInstance;

void Main_OnIdle_UpdateTimer(Main* main);
void NVFlex_BeginFrame(float delta);
void BSResourceReloadManager_Update(void* a, void* b);
void BSThreadStagesManager_Reset(void* a);
void Main_StartOfFrameUpdate(Main* main);
bool PlayerCamera_QCameraEquals(void* a, int b);
void Main_OnIdle_UpdatePlayer(Main* main);
bool PositionPlayerJob_Run();
void JobListManager_Reset();
void BSPrecomputedVisibility_MultiCellVisibilityData_Update(void* a, bool b);
void BSPrecomputedVisibility_MultiCellVisibilityData_TrySwapTomes(void* a);
bool Actor_IsOnFlyingMount(Player* player);
void TES_ShowLoadingMenu(TES* tes, int a, bool b, bool c);
void IOManager_LoadQueuedPriority(IOManager* a, int b);
void TES_HideLoadingMenu(TES* tes, int a, int b, float c, bool d);
bool TESObjectCELL_HasLoadedCombinedObjects(TESObjectCELL* cell);
bool BSPreCulledObjects_QTempDisabled();
bool BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(void* a, uint32_t id);
void BGSDynamicPersistenceManager_DemoteQueuedActors(void* a);
void BGSSaveLoadManager_UpdateQueuedTasks(void* a);
void Main_UpdateComplexCount();
void PlayerCharacter_UpdateMainThread(Player* player);
void* InterfaceStrings_QMapMenu();
void* InterfaceStrings_QLockpickingMenu();
void* InterfaceStrings_QRaceSexMenu();
void* InterfaceStrings_QStatsMenu();
void* InterfaceStrings_QMainMenu();
void* InterfaceStrings_QLoadingMenu();
void* InterfaceStrings_QDialogueMenu();
void AppResourceCaching_Resume();
void AppResourceCaching_Pause();
void Calendar_Update(void* a, float delta);
void BGSImpactManager_CleanCollisionSoundHistory(void* a, void* b);
void JobListManager_StartThreads();
bool BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched(void* a);
void Main_LaunchVisibilityQueries(Main* main);
void Main_OnIdle_UpdateImageSpace(Main* main, bool running);
void BSShaderManager_UpdateTimers(bool menuMode);
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSStoryEventManager_ProcessEvents(void* a);
void BGSStoryTeller_FindQuestsForEventsAndUpdate(void* a, int b);
void GameVM_Update(void* a, float b);
void GameVM_UpdateTasklets(void* a, float b);
void CombatManager_UpdateMainThread(void* a, bool b);
void Actor_UpdateMagic(Player* player, float b);
void Main_OnIdle_UpdateIOManager(Main* main);
void BSInputDeviceManager_PollInputDevices(void* a, float b);
void Console_ProcessHotkeyManagerInput();
void GameUIModel_OnIdle_PollControls(void* a);
void BSInputEventQueue_StartInputProcessing(void* a, void* b);
void GameUIModel_UpdateDataModels(void* a);
void Main_OnIdle_ScaleLOD(Main* main);
void ScreenSplatter_Update();
void ProcessLists_UpdateInterfaceTempEffects(void* a, float delta);
void DeferredDeleter_Update();
void NiObjectGarbage_Update();
void SendHUDMessage_ShowHUDMessage(const char* text, int a, bool b, bool c);
bool UpdateCurrentGridCell_PlayerOnFlyingMount();
void TES_UpdateCurrentGridCell(TES* tes, float* pos, bool a, int b);
void BSThreadStagesManager_SetThreadStage(int a);
void BGSDecalManager_UpdateDecals(void* a);
float PlayerCamera_GetAdjustedWorldFOV(void* a);
void BSShaderUtil_SetCameraFOV_BSSceneGraph(WorldRoot* root, float a, int b, int c, bool d);
void BSShaderManager_SetFOV(float a);
bool JobListManager_CheckState(int a);
bool Workshop_QEnabled();
void BSThreadStagesManager_WaitOnThreadStage(int a, int b);
void Main_OnIdle_MultiBoundCulling(Main* main);
void BSPlatform_BSBethesdaPlatform_Update(void* a);
void Main_OnIdle_UpdateHighActorsArraySorted(Main* main, float a);
void Main_Swap(Main* main);
void JobListManager_WaitForThreads();
void PipboyManager_Update(void* a);
void PipboyCompanionService_Update();
void UI_ProcessMessages(UI* ui);
void UI_AdvanceMenus(UI* ui);
void PipboyCompanionService_SendDataUpdate(PipboyCompanionService* a);
void Console_ExecuteQueuedCommand();
void Main_OnIdle_UpdateVegetationCollisions(Main* main);
void NVFlex_EndFrame();
void EyeTrackingService_UpdateEyeTracking(float delta);
void PendingHeadTrackQueue_Update(float delta);
void NonMorphFaceManagement_Update(float delta);
void BSMusicManager_Update();
void TESAudio_DoUpdates();
bool Actor_IsPowerAttacking(Player* player);
void BGSAudioMonitors_Update(float a);
void Main_OnIdle_UpdatePathingAndNavMesh(Main* main, int a);
void GameVM_DispatchPostRenderCalls(void* a, float b);
void Script_RunDelayedScriptActionsOnReferences();
void TaskQueueInterface_ProcessQueues(void* a, float b, int c);
void BSFaceGenNiNode_UpdateAllChildrenMorphData(void* a, bool b);
void Script_ClearOptimizations();
void ScriptLocals_ClearOptimizations();
void bhkVisualDebugger_Step() throw();
void BSLightingShader_IncrementFrameID(void* a);

// src: PC_PDB_2019 0x140d38e60
void Main::OnIdle()
{
    UI* ui;

    bInMenuMode = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuMode > 0;
    bool running = !bInMenuMode && !bFreezeTime;
    if (bInMenuMode)
        Main_OnIdle_UpdateTimer(this);

    if ((!bInMenuMode || bInDialog) && !bFreezeTime)
        NVFlex_BeginFrame(appTimer_fDelta);

    BSResourceReloadManager_Update(BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager, Main_pObjectLOD);
    BSThreadStagesManager_Reset(BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager);

    if ((GetAsyncKeyState(9) & 0x8000) && (GetAsyncKeyState(0x12) & 0x8000))
        return;

    if (bInMenuMode)
        Main_StartOfFrameUpdate(this);
    if (!bInMenuMode && bFreezeTime && PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3))
        Main_OnIdle_UpdatePlayer(this);

    if (Main_bGameDataLoaded)
    {
        if (PositionPlayerJob_Run())
        {
            JobListManager_Reset();
            BSPrecomputedVisibility_MultiCellVisibilityData_Update(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, true);
            BSPrecomputedVisibility_MultiCellVisibilityData_TrySwapTomes(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData);
        }
        else if (!Actor_IsOnFlyingMount(pPlayer_2))
        {
            if (bwaitingonfreezeframe)
            {
                if (bFreezeFrameTargetCopied)
                {
                    LoadingMenu_bSetToSpinnerOnly_S = true;
                    TES_ShowLoadingMenu(tes_2, 0, true, true);
                    IOManager_LoadQueuedPriority(pIOManager_2, IO_TASK_PRIORITY_LOW);
                    TES_HideLoadingMenu(tes_2, 0, 0, -1.0f, true);
                    bwaitingonfreezeframe = false;
                    bFreezeFrameForced = false;
                }
            }
            else
            {
                TESObjectCELL* cell = pPlayer_2->parentCell;
                if (cell && cell != plastchecked && !(cell->cellFlags & 1))
                {
                    if (!TESObjectCELL_HasLoadedCombinedObjects(cell) || (!BSPreCulledObjects_QTempDisabled() && !BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, cell->iFormID)))
                    {
                        bwaitingonfreezeframe = true;
                        bFreezeFrameForced = true;
                    }
                    plastchecked = cell;
                }
            }
        }
        BGSDynamicPersistenceManager_DemoteQueuedActors(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
        BGSSaveLoadManager_UpdateQueuedTasks(pSaveLoadManager);
        Main_UpdateComplexCount();
        PlayerCharacter_UpdateMainThread(pPlayer_2);
    }

    if (bEnableFileCaching_uValue_str)
    {
        if (!bInMenuMode
            || (!(ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, ui->GetMenuOpen(InterfaceStrings_QMapMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, ui->GetMenuOpen(InterfaceStrings_QLockpickingMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, ui->GetMenuOpen(InterfaceStrings_QRaceSexMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, ui->GetMenuOpen(InterfaceStrings_QStatsMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, ui->GetMenuOpen(InterfaceStrings_QMainMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, ui->GetMenuOpen(InterfaceStrings_QLoadingMenu()))))
        {
            long queuedTasks = pIOManager_2->queuedTaskCount;
            if (queuedTasks == 0)
            {
                if (bInMenuMode)
                    AppResourceCaching_Resume();
                else if (tes_2->pInteriorCell
                         && !(ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, ui->GetMenuOpen(InterfaceStrings_QDialogueMenu())))
                    AppResourceCaching_Resume();
                else
                    AppResourceCaching_Pause();
            }
            else
                AppResourceCaching_Pause();
        }
    }

    if (running)
        BSShaderManager_St_uiTextureTransformCurrentBuffer ^= 1;

    if (!bInMenuMode && !bFreezeTime)
    {
        ((void (*)(WorldRoot*, float))Main_spWorldRoot->vtbl[69])(Main_spWorldRoot, appTimer_fDelta);
        Calendar_Update(BSTSingletonSDMBase_pinstanceS_Calendar, appTimer_fDelta);
        BGSImpactManager_CleanCollisionSoundHistory(BSTSingletonSDMBase_pinstanceS_BGSImpactManager, appTimer_uiLastTime);
    }

    if (running)
    {
        AITimer_fLastTime = AITimer_fTimer;
        AITimer_fTimer = AITimer_fTimer + appTimer_fDelta;
        JobListManager_StartThreads();
    }

    if (Main_bGameSystemsShouldUpdate)
    {
        if (!BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData))
            Main_LaunchVisibilityQueries(this);
        ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (!ui->GetMenuOpen(InterfaceStrings_QMapMenu()))
            Main_OnIdle_UpdateImageSpace(this, !bInMenuMode && !bFreezeTime);
    }

    ++Main_iFrameCounter;
    iHeadTrackingActorUpdateCount = 0;
    if (!bInMenuMode)
        ++BSFadeNode_iFadeCounter;
    BSShaderManager_UpdateTimers(bInMenuMode);

    if (!running)
    {
        if (Main_bGameSystemsShouldUpdate)
        {
            BGSStoryEventManager_ProcessEvents(BSTSingletonImplicit_BGSStoryEventManager_QInstance());
            BGSStoryTeller_FindQuestsForEventsAndUpdate(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, 0);
            GameVM_Update(BSTSingletonSDMBase_pinstanceS_GameVM, 0.0f);
            GameVM_UpdateTasklets(BSTSingletonSDMBase_pinstanceS_GameVM, 0.0f);
            CombatManager_UpdateMainThread(BSTSingletonSDMBase_pinstanceS_CombatManager, true);
            Actor_UpdateMagic(pPlayer_2, 0.0f);
            Main_OnIdle_UpdateIOManager(this);
        }
        BSInputDeviceManager_PollInputDevices(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager, appTimer_fRealTimeDelta);
        Console_ProcessHotkeyManagerInput();
        GameUIModel_OnIdle_PollControls(BSTSingletonSDMBase_pinstanceS_GameUIModel);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_PlayerControls);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher);
        GameUIModel_UpdateDataModels(BSTSingletonSDMBase_pinstanceS_GameUIModel);
    }

    if (Main_bGameSystemsShouldUpdate)
        Main_OnIdle_ScaleLOD(this);
    if (!bInMenuMode && !bFreezeTime)
        ScreenSplatter_Update();
    ProcessLists_UpdateInterfaceTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, appTimer_fDelta);
    if (bInMenuMode)
    {
        DeferredDeleter_Update();
        NiObjectGarbage_Update();
    }
    if (BSGraphics_gState_bCompiledShaderThisFrame)
    {
        BSGraphics_gState_bCompiledShaderThisFrame = false;
        SendHUDMessage_ShowHUDMessage("Hitched from shader compile", 0, true, true);
    }
    if (!bInMenuMode && !bFreezeTime && !UpdateCurrentGridCell_PlayerOnFlyingMount())
        TES_UpdateCurrentGridCell(tes_2, pPlayer_2->position, true, 0);

    BSThreadStagesManager_SetThreadStage(0);
    BSThreadStagesManager_SetThreadStage(1);
    if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager)
        BGSDecalManager_UpdateDecals(BSTSingletonSDMBase_pinstanceS_BGSDecalManager);
    BSThreadStagesManager_SetThreadStage(2);

    RenderCamera* camera = Main_spWorldRoot->camera;
    camera->viewport[0] = BSShaderManager_kFramebufferViewport;
    camera->viewport[1] = BSShaderManager_kFramebufferViewport_m_right;
    camera->viewport[2] = BSShaderManager_kFramebufferViewport_m_top;
    camera->viewport[3] = BSShaderManager_kFramebufferViewport_m_bottom;

    if (Main_bGameSystemsShouldUpdate)
    {
        float scale = PlayerCamera_GetAdjustedWorldFOV(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
        if (BSTSingletonSDMBase_pinstanceS_VATS->mode != 1)
        {
            BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, scale, 0, 0, true);
            BSShaderManager_SetFOV(scale);
        }
    }

    if (JobListManager_CheckState(JobListManager::RS_JOBS))
    {
        if (Workshop_QEnabled())
            BSThreadStagesManager_WaitOnThreadStage(0, 3);
        BSThreadStagesManager_WaitOnThreadStage(0, 0);
    }

    Main_OnIdle_MultiBoundCulling(this);
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        BSPlatform_BSBethesdaPlatform_Update(BSTSingletonSDMBase_pinstanceS_BSPlatform);

    Main_OnIdle_UpdateHighActorsArraySorted(this, fMaxFocusShadowMapDistance_uValue_str > fMaxActorVegetationCollisionDistance_uValue_str ? fMaxFocusShadowMapDistance_uValue_str : fMaxActorVegetationCollisionDistance_uValue_str);
    Main_Swap(this);

    bool busy = JobListManager_CheckState(JobListManager::RS_NONE);
    JobListManager_WaitForThreads();
    ScrapHeap_SetKeepPages(GetMemoryManager()->GetThreadScrapHeap());

    if (!busy)
    {
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_MenuControls);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_MenuCursor);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
        PipboyManager_Update(BSTSingletonSDMBase_pinstanceS_PipboyManager);
        PipboyCompanionService_Update();
        UI_ProcessMessages(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
        UI_AdvanceMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    }

    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService)
    {
        PipboyCompanionService_SendDataUpdate(BSTSingletonSDMBase_pinstanceS_PipboyCompanionService);
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService->UpdateSentThisFrame = 0;
    }

    if (appMain->bFreezeNextFrame)
    {
        appMain->bFreezeNextFrame = false;
        appMain->bFreezeTime = true;
    }

    Console_ExecuteQueuedCommand();
    Main_OnIdle_UpdateVegetationCollisions(this);

    if ((!bInMenuMode || bInDialog) && !bFreezeTime)
        NVFlex_EndFrame();

    if (!running)
    {
        if (!bInMenuMode && !bFreezeTime)
        {
            float delta = appTimer_fDelta;
            EyeTrackingService_UpdateEyeTracking(delta);
            PendingHeadTrackQueue_Update(delta);
            NonMorphFaceManagement_Update(delta);
        }
        BSMusicManager_Update();
        TESAudio_DoUpdates();
        BGSAudioMonitors_Update((pPlayer_2 && Actor_IsPowerAttacking(pPlayer_2)) ? fAudioRumblePowerAttackAdj_uValue_str : 0.0f);
        if (Main_bGameSystemsShouldUpdate)
        {
            Main_OnIdle_UpdatePathingAndNavMesh(this, 0);
            GameVM_DispatchPostRenderCalls(BSTSingletonSDMBase_pinstanceS_GameVM, 0.0f);
        }
        Script_RunDelayedScriptActionsOnReferences();
        TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, fTaskQueueBudgetMS_uValue_str * 0.5f, 8);
        ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (ui->GetMenuOpen(InterfaceStrings_QRaceSexMenu()))
            BSFaceGenNiNode_UpdateAllChildrenMorphData(((void* (*)(Player*))pPlayer_2->vtbl[129])(pPlayer_2), true);
    }

    ScrapHeap_ClearKeepPages(GetMemoryManager()->GetThreadScrapHeap());
    Script_ClearOptimizations();
    ScriptLocals_ClearOptimizations();

    if (!bFreezeTime)
    {
        ContextScope scope(7);
        bhkVisualDebugger_Step();
    }

    BSLightingShader_IncrementFrameID(BSLightingShader_pInstance);
}
}   // namespace ns_Main_OnIdle

// @f4 0x140d3c120  game/misc/Main.cpp:4428
// Main_LaunchVisibilityQueries: 201 bytes.
// src: reasoned name (unknown; placeholder accepted, flagged Q9)

extern "C" {
float PlayerCamera_GetAdjustedWorldFOV(void* self);
unsigned char UI_UseFreezeFrameMenuBackground(void* self);
unsigned char UI_UseFreezeFrameDuringGamePause(void* self);
void BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQuery(void* self, void* arg);
void BSShaderManager_SetFOV(float value);
unsigned char BSPreCulledObjects_QEnabled();
void BSShaderUtil_SetCameraFOV_BSSceneGraph(void* self, float value, unsigned char flag, void* ptr, unsigned char stackFlag);

extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* Main_spWorldRoot;
extern void* pPlayer_2;
extern unsigned char bPauseMenuDrawOptimization_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char bFreezeFrameForced;
extern unsigned char bFreezeFrameTargetCopied;
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
}

extern "C" void Main_LaunchVisibilityQueries() {
    float value = PlayerCamera_GetAdjustedWorldFOV(BSTSingletonSDMBase_pinstanceS_PlayerCamera);

    if (*(int*)((char*)BSTSingletonSDMBase_pinstanceS_VATS + 0x40) != 1) {
        BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, value, 0, (void*)0, 1);
        BSShaderManager_SetFOV(value);
    }

    if (!BSPreCulledObjects_QEnabled()) return;
    {
        void* obj = pPlayer_2;
        if (!obj) return;
        void** vtable = *(void***)obj;
        void* result = ((void* (*)(void*))vtable[0x460 / 8])(obj);
        if (!result) return;

        if (bPauseMenuDrawOptimization_uValue_str == 0) goto L83;
        if (UI_UseFreezeFrameMenuBackground(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)) goto L8c;
    L83:
        if (bFreezeFrameForced == 0) goto L95;
    L8c:
        if (bFreezeFrameTargetCopied != 0) return;
    L95:
        if (UI_UseFreezeFrameDuringGamePause(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)) return;
        BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQuery(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, *(void**)((char*)Main_spWorldRoot + 0x140));
    }

    return;
}

// @f4 0x140d3c1f0  game/misc/Main.cpp:8441
namespace ns_Main_ForceFileCacheCallback {
void* BSAudioManager_QInstance();
void BSAudioManager_KillAll(void*, int, int);

void Main_ForceFileCacheCallback(bool bPre)
{
    if (bPre != 0) {
        BSAudioManager_KillAll(BSAudioManager_QInstance(), 0, 1000);
    }
}
}   // namespace ns_Main_ForceFileCacheCallback

// @f4 0x140d3c220  game/misc/Main.cpp:9215
namespace ns_Main_DoBeforeNewOrLoad {
struct DoBeforeNewOrLoadCompletedEvent
{
	uint8_t unk00;
};

template <class E>
class BSTEventSource
{
public:
	void Notify(const E& arEvent);
};

namespace BSTGlobalEvent
{
	template <class E>
	class EventSource
	{
	public:
		EventSource* BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor(void* apGlobalEventSink);  // constructor
		uint64_t unk00;
		uint64_t unk08;
		BSTEventSource<E> source;  // 10
	};
}

extern bool Main_bDoneNewOrLoad;  // started flag
struct SkyHolder { uint64_t unk00; void* pRoot; };
extern SkyHolder* Main_pSky;

class TES
{
public:
	void PreloadAddonNodes();
	void PreloadDefaultModels();
	void PreloadForms();
};
extern TES* tes_2;

class ProcessLists
{
public:
	void ChangeProcessLevelTempList();
	void ProcessInitPackageLocationsQueue();
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class GameVM
{
public:
	void FinalizeScriptLoad();
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

class Actor
{
public:
	virtual void Unk000();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk005();
	virtual void Unk006();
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
	virtual void Unk032();
	virtual void Unk033();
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
	virtual void Unk04C();
	virtual void Unk04D();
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
	virtual void Unk070();
	virtual void Unk071();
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
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual void GetHeading();
	virtual void SetAvoidanceDisabled();
	virtual void DrawWeaponMagicHands();
	virtual void SetPosition();
	virtual void KillDying();
	virtual void Resurrect();
	virtual void PutActorInChairBedQuick();
	virtual void PutActorOnMountQuick();
	virtual void Update();
	virtual void UpdateNoAI();
	virtual void UpdateMotionDrivenState();
	virtual void UpdateCharacterControllerSimulationSettings();
	virtual void PotentiallyFixRagdollState();
	virtual void UpdateNonRenderSafe();
	virtual void ShouldHandleEquipNow();
	virtual void SetCrimeGoldValue();
	virtual void ModCrimeGoldValue();
	virtual void RemoveCrimeGoldValue();
	virtual void GetCrimeGoldValue();
	virtual void GoToPrison();
	virtual void ServePrisonTime();
	virtual void PayFine();
	virtual void GetCurrentEyeLevel();
	virtual void SetInDialoguewithPlayer();
	virtual void GetCannibal();
	virtual void SetCannibal();
	virtual void GetVampireFeed();
	virtual void SetVampireFeed();
	virtual void InitiateVampireFeedPackage();
	virtual void InitiateCannibalPackage();
	virtual void GetEyeHeading();
	virtual void GetEyeAngles();
	virtual void GetEyeVector();
	virtual void SetRefraction();
	virtual void GetAcrobatics();
	virtual void Get3DUpdateFlag();
	virtual void DropObject();
	virtual void PickUpObject();
	virtual void AttachArrow();
	virtual void DetachArrow();
	virtual void ReloadWeapon();
	virtual void UseAmmo();
	virtual void CalculateCachedOwnerIsInCombatantFaction();
	virtual void GetCombatGroup();
	virtual void SetCombatGroup();
	virtual void CheckValidTarget();
	virtual void InitiateDialogue();
	virtual void EndDialogue();
	virtual void SetUpTalkingActivatorActor();
	virtual void InitiateFlee();
	virtual void InitiateGetUpPackage();
	virtual void PutCreatedPackage();
	virtual void UpdateAlpha();
	virtual void SetAlpha();
	virtual void GetAlpha();
	virtual void IsInCombat();
	virtual void UpdateCombat();
	virtual void StopCombat();
	virtual void GetUsesAttackPercents();
	virtual void GetPowerAttackPercent();
	virtual void WeaponSwingCallBack();
	virtual void SetActorStartingPosition();
	virtual void SetLifeState();
	virtual void HasBeenAttacked();
	virtual void SetBeenAttacked();
	virtual void UseSkill();
	virtual void IsAtPoint();
	virtual void IsInFaction();
	virtual void HasPerkEntries();
	virtual void ForEachPerkEntry();
	virtual void FUN_869();  // 868
	void CastPermanentMagic(bool abForce, bool abRemoveOld);
};

class PlayerCharacter : public Actor
{
public:

	void ApplyDifficultyForNewGame();
};
extern PlayerCharacter* pPlayer_2;

extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_DoBeforeNewOrLoadCompletedEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void InitGameDataThread_WaitFinished();

class Main
{
public:
	static void InitSky();
	static void DoBeforeNewOrLoad();
};

// src: PC_PDB_2019 0x140d3c220
void Main::DoBeforeNewOrLoad()
{
	if (Main_bDoneNewOrLoad)
		return;
	Main_bDoneNewOrLoad = true;
	InitGameDataThread_WaitFinished();
	if (!Main_pSky || !Main_pSky->pRoot)
		InitSky();
	tes_2->PreloadAddonNodes();
	tes_2->PreloadDefaultModels();
	tes_2->PreloadForms();
	BSTSingletonSDMBase_pinstanceS_ProcessLists->ChangeProcessLevelTempList();
	BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitPackageLocationsQueue();
	BSTSingletonSDMBase_pinstanceS_GameVM->FinalizeScriptLoad();
	pPlayer_2->CastPermanentMagic(true, true);
	pPlayer_2->FUN_869();
	pPlayer_2->ApplyDifficultyForNewGame();
	DoBeforeNewOrLoadCompletedEvent kEvent = {};
	if (!BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent)
		BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent = reinterpret_cast<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>*>(BSTSingletonSDMOpStaticBuffer_cBuffer_DoBeforeNewOrLoadCompletedEvent)->BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
	BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent->source.Notify(kEvent);
}
}   // namespace ns_Main_DoBeforeNewOrLoad

// @f4 0x140d3c320  game/misc/Main.cpp:9252
void InitGameDataThread_Start();

void Main_StartLoadGameData(void)
{
    InitGameDataThread_Start();
    return;
}

// @f4 0x140d3c330  game/misc/Main.cpp:9257
extern "C" void* InitGameDataThread_pInstance;
extern "C" void* imp_WaitForSingleObject;
extern "C" void BSThread_Close(void* self);

extern "C" bool Main_GetCanLoad()
{
    bool result = false;
    void* obj = InitGameDataThread_pInstance;
    if (obj != nullptr) {
        typedef uint32_t(__stdcall* WaitFn)(void*, uint32_t);
        uint32_t r = reinterpret_cast<WaitFn>(imp_WaitForSingleObject)(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x50), 0);
        if (r == 0) {
            BSThread_Close(InitGameDataThread_pInstance);
        } else {
            result = true;
        }
    }
    return !result;
}

// @f4 0x140d3c5a0  game/misc/Main.cpp:6842
namespace ns_Main_SetActive {
struct Main {
    uint64_t unk00;
    uint64_t sortedVisibleHighActorsA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiLocalMapRenderDelay;
    uint8_t bQuitGame;
    uint8_t bResetGame;
    uint8_t bFullReset;
    uint8_t bGameActive;
    void SetActive(bool value);
};

struct BSInputDeviceManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t bValueQueued;
    uint8_t bPollingEnabled;
};

extern uint8_t bAlwaysActive_uValue_str;
extern uint8_t bPauseOnAltTab_uValue_str;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern void* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern uint64_t appTimer;
extern uint64_t BSTimer_uiFrequency;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

void BSInputDeviceManager_ClearInputState(BSInputDeviceManager* holder);
void Rumble_PauseRumble();
void MenuControls_ForceResumeGame(void* context);
void MenuControls_ForcePauseGame(void* context);
void BSTimer_Enable(uint64_t* counter);
uint64_t BSTimer_GetHighPrecisionTime(uint64_t* counter);
void BSTimer_Update_uint(uint64_t* counter, uint64_t value);
void BSTimer_Disable(uint64_t* counter);
void PlayerControls_ForceReleaseHeldStateHandlers(void* target);
void PlayerControls_SetupHeldStatesForForceRelease(void* target);

void Main::SetActive(bool abValue)
{
    uint8_t enable = bAlwaysActive_uValue_str != 0 ? 1 : abValue;

    if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager != 0) {
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->bPollingEnabled = enable;
        BSInputDeviceManager_ClearInputState(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
    }
    Rumble_PauseRumble();

    if (bPauseOnAltTab_uValue_str != 0 && IsDebuggerPresent() != 1) {
        if (enable)
            MenuControls_ForceResumeGame(BSTSingletonSDMBase_pinstanceS_MenuControls);
        else
            MenuControls_ForcePauseGame(BSTSingletonSDMBase_pinstanceS_MenuControls);
    }

    if (enable) {
        BSTimer_Enable(&appTimer);
        uint64_t now = BSTimer_GetHighPrecisionTime(&appTimer);
        uint64_t elapsed = now - appTimer;
        BSTimer_Update_uint(&appTimer, elapsed * 1000 / BSTimer_uiFrequency);
        if (BSTSingletonSDMBase_pinstanceS_PlayerControls != 0)
            PlayerControls_ForceReleaseHeldStateHandlers(BSTSingletonSDMBase_pinstanceS_PlayerControls);
    } else {
        if (BSTSingletonSDMBase_pinstanceS_PlayerControls != 0)
            PlayerControls_SetupHeldStatesForForceRelease(BSTSingletonSDMBase_pinstanceS_PlayerControls);
        BSTimer_Disable(&appTimer);
    }

    bGameActive = enable;
}
}   // namespace ns_Main_SetActive

// @f4 0x140d3c6b0  game/misc/Main.cpp:6801
namespace ns_Main_WorldRootCamera {
class NiCamera;
extern "C" void* Main_spWorldRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_WorldRootCamera() { return ((Obj*)Main_spWorldRoot)->m_v; }
}   // namespace ns_Main_WorldRootCamera

// @f4 0x140d3c6d0  game/misc/Main.cpp:6811
namespace ns_Main_MenuRootCamera {
class NiCamera;
extern "C" void* Main_spMenuRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_MenuRootCamera() { return ((Obj*)Main_spMenuRoot)->m_v; }
}   // namespace ns_Main_MenuRootCamera

// @f4 0x140d3c6f0  game/misc/Main.cpp:6806
namespace ns_Main_MenuRootCamera3D {
class NiCamera;
extern "C" void* Main_sp3DMenuRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_MenuRootCamera3D() { return ((Obj*)Main_sp3DMenuRoot)->m_v; }
}   // namespace ns_Main_MenuRootCamera3D

// @f4 0x140d3c710  game/misc/Main.cpp:6833
namespace ns_Main_FreeMenuRootNode {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

extern NiRefObject* Main_spMenuRoot;

void Main_FreeMenuRootNode()
{
	NiRefObject* pObject = Main_spMenuRoot;
	if (pObject)
	{
		Main_spMenuRoot = 0;
		if (_InterlockedDecrement(&pObject->m_uiRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_Main_FreeMenuRootNode

// @f4 0x140d3c740  game/misc/Main.cpp:6828
namespace ns_Main_FreeMenuRootNode3D {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

extern NiRefObject* Main_sp3DMenuRoot;

void Main_FreeMenuRootNode3D()
{
	NiRefObject* pObject = Main_sp3DMenuRoot;
	if (pObject)
	{
		Main_sp3DMenuRoot = 0;
		if (_InterlockedDecrement(&pObject->m_uiRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_Main_FreeMenuRootNode3D

// @f4 0x140d3c770  game/misc/Main.cpp:6822
namespace ns_Main_CreateMenuRootNode {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* SceneGraph_ctor(void* self, const char* name, bool a, uint32_t b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* Main_spMenuRoot;
extern "C" const char str_Menu[];

struct RefCounted {
    void** vtbl;
    volatile long refCount;
};

extern "C" void Main_CreateMenuRootNode()
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* obj = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x170, 0x10, true);
    if (obj != nullptr) {
        obj = SceneGraph_ctor(obj, str_Menu, true, 0);
    }
    void* old = Main_spMenuRoot;
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted*>(obj)->refCount);
        }
        Main_spMenuRoot = obj;
        if (old != nullptr) {
            RefCounted* rc = static_cast<RefCounted*>(old);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = rc->vtbl;
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_Main_CreateMenuRootNode

// @f4 0x140d3c810  game/misc/Main.cpp:6816
#pragma push_macro("LocalMemoryManager")
#pragma push_macro("LocalSceneGraph")
namespace ns_Main_CreateMenuRootNode3D {
// addr: 0x140d3c810
// src: reasoned from PC_PDB_2019 0x140d3c810

#define LocalMemoryManager MemoryManager
#define LocalSceneGraph SceneGraph

class NiCamera;

class LocalMemoryManager
{
public:
    static LocalMemoryManager& GetSingleton();
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

inline LocalMemoryManager& LocalMemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        long l = _InterlockedDecrement(&refCount);
        if (l == 0)
            DeleteThis();
    }
    long refCount;
};

class LocalSceneGraph : public NiRefObject
{
public:
    static void* operator new(size_t auiSize)
    {
        return LocalMemoryManager::GetSingleton().Allocate(auiSize, 0x10, true);
    }
    LocalSceneGraph(const char* apName, bool abCreate, NiCamera* apCamera) throw();
    uint8_t unk[0x170 - 0x10];
};

class SceneGraphPtr
{
public:
    SceneGraphPtr& operator=(LocalSceneGraph* apObject)
    {
        LocalSceneGraph* old = pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (old)
                old->DecRef();
        }
        return *this;
    }
    LocalSceneGraph* pObject;
};

extern SceneGraphPtr Main_sp3DMenuRoot;

void Main_CreateMenuRootNode3D()
{
    Main_sp3DMenuRoot = new LocalSceneGraph("3DMenu", false, 0);
}
}   // namespace ns_Main_CreateMenuRootNode3D
#pragma pop_macro("LocalMemoryManager")
#pragma pop_macro("LocalSceneGraph")

// @f4 0x140d3c8b0  game/misc/Main.cpp:3663
namespace ns_Main_AddLoadedComplexSceneObject {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* ComplexWatchRefsA;
extern uint32_t ComplexWatchRefsA_iAllocSize;
extern uint8_t ComplexWatchRefsA_iSize;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* m_o0;
    void* m_o8;
};

struct TESObjectREFR {
    uint8_t m_o0[0x28];
    long m_uiRefCount;
};

void __fastcall Main_AddLoadedComplexSceneObject(TESObjectREFR* apRef) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = &ComplexWatchRefsA;
    uint32_t idx = BSTArrayBase_AddUninitialized(&ComplexWatchRefsA_iSize, &functor, ComplexWatchRefsA_iAllocSize, 8);
    if (idx != 0xFFFFFFFF) {
        TESObjectREFR** pDst = (TESObjectREFR**)ComplexWatchRefsA + idx;
        if (pDst) {
            *pDst = apRef;
            if (apRef) {
                _InterlockedIncrement(&apRef->m_uiRefCount);
            }
        }
    }
}
}   // namespace ns_Main_AddLoadedComplexSceneObject

// @f4 0x140d3c920  game/misc/Main.cpp:3669
namespace ns_Main_UpdateComplexCount {
// addr: 0x140d3c920
// src: public symbol name, PC_PDB_2019 0x140d3c920
// Main::UpdateComplexCount

struct TESObjectCELL
{
    uint8_t pad[0x44];
    uint8_t cCellState;     // 44
};

class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk050();
    virtual void Unk051();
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
    virtual void Unk076();
    virtual void Unk077();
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
    virtual void Unk112();
    virtual void Unk113();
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
    virtual void Unk139();
    virtual void* Unk140();     // 140

    uint8_t pad08[0xb8 - 0x08];
    TESObjectCELL* pData;     // b8
    uint8_t padC0[0x10a - 0xc0];
    uint8_t ucFlag;                 // 10a
};

class NiPointer
{
public:
    TESObjectREFR* m_pObject;
};

class RefArray
{
public:
    class iterator
    {
    public:
        iterator(RefArray& arArray, uint32_t auiIndex) : pItem(arArray.uiSize == 0 ? 0 : arArray.pData + auiIndex) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        NiPointer* operator->() const { return pItem; }

        NiPointer* pItem;
    };

    // BSTArray::Remove
    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(uint32_t auiIndex, uint32_t auiCount);

    NiPointer* pData;     // 00
    uint32_t uiCapacity;            // 08
    uint32_t uiPad0C;               // 0c
    uint32_t uiSize;                // 10
};

extern "C" RefArray ComplexWatchRefsA;
extern "C" uint32_t Main_iSceneIsComplex;

class LocalMain
{
public:
    static void Main_UpdateComplexCount();
};

void LocalMain::Main_UpdateComplexCount()
{
    Main_iSceneIsComplex = 0;
    RefArray::iterator iter(ComplexWatchRefsA, 0);
    while (true && iter != RefArray::iterator(ComplexWatchRefsA, ComplexWatchRefsA.uiSize))
    {
        TESObjectREFR* pRef = iter->m_pObject;
        if (pRef && (pRef->Unk140() || iter->m_pObject->ucFlag == 1) && iter->m_pObject->pData)
        {
            if (iter->m_pObject->pData->cCellState == 8)
                ++Main_iSceneIsComplex;
            ++iter;
        }
        else
        {
            uint32_t uiIndex = (uint32_t)(iter.pItem - ComplexWatchRefsA.pData);
            ComplexWatchRefsA.BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(uiIndex, 1);
            iter = RefArray::iterator(ComplexWatchRefsA, uiIndex);
        }
    }
}
}   // namespace ns_Main_UpdateComplexCount

// @f4 0x140d3ca30  game/misc/Main.cpp:8777
namespace ns_Main_GetCameraRootMultiBound {
class Main;
char* DrawWorld_QGeometryListCullingProcess(void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* Main_GetCameraRootMultiBound(Main* self)
{
    char* result1 = DrawWorld_QGeometryListCullingProcess(self);
    char* value2 = *reinterpret_cast<char**>((result1 + 0x150));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x30));
    return value3;
}
}   // namespace ns_Main_GetCameraRootMultiBound

// @f4 0x140d3ca50  game/misc/Main.cpp:8782
namespace ns_Main_GetCameraPortalGraphEntry {
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk150;
};

extern "C" UnkStruct* DrawWorld_QGeometryListCullingProcess();

extern "C" uint64_t Main_GetCameraPortalGraphEntry()
{
    UnkStruct* ptr = DrawWorld_QGeometryListCullingProcess();
    return ptr->unk150;
}
}   // namespace ns_Main_GetCameraPortalGraphEntry

// @f4 0x140d3ca70  game/misc/Main.cpp:8918
namespace ns_Main_IsRoomVisible {
class NiRTTI;

extern NiRTTI BSMultiBoundRoom_ms_RTTI;
extern NiRTTI BSPortalSharedNode_ms_RTTI;

struct PortalSide {
    uint8_t pad000[0x130];
    const void* frontRoom;
    const void* backRoom;

    const void* GetFrontRoom() const { return frontRoom; }
    const void* GetBackRoom() const { return backRoom; }
};

class NiNode {
public:
    virtual ~NiNode();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    uint8_t pad008[0x150];
    PortalSide* portal;
};

class BSCompoundFrustum;

class BSPortalGraphEntry {
    friend class Main;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apKey) const;
};

struct ShadowSceneNode {
    uint8_t pad000[0x150];
    BSPortalGraphEntry* portalGraphEntry;
};

ShadowSceneNode* DrawWorld_QGeometryListCullingProcess();

class Main {
public:
    bool IsRoomVisible(NiNode* apRoom);
};

// src: PC_PDB_2019 0x140d3ca70
bool Main::IsRoomVisible(NiNode* apRoom) {
    bool visible = true;
    if (apRoom && (apRoom->GetRTTI() == &BSMultiBoundRoom_ms_RTTI || apRoom->GetRTTI() == &BSPortalSharedNode_ms_RTTI)) {
        BSPortalGraphEntry* entry = DrawWorld_QGeometryListCullingProcess()->portalGraphEntry;
        if (entry) {
            visible = entry->GetVisibilityFromMap(apRoom) != 0;
            if (!visible && apRoom->GetRTTI() == &BSPortalSharedNode_ms_RTTI) {
                visible = entry->GetVisibilityFromMap(apRoom->portal->GetFrontRoom()) != 0 ||
                          entry->GetVisibilityFromMap(apRoom->portal->GetBackRoom()) != 0;
            }
        }
    }
    return visible;
}
}   // namespace ns_Main_IsRoomVisible

// @f4 0x140d3cb80  game/misc/Main.cpp:8951
// Does nothing (an empty override or callback).
void Main_SaveGame()
{
}

// @f4 0x140d3cb90  game/misc/Main.cpp:8957
// Does nothing (an empty override or callback).
void Main_LoadGame()
{
}

// @f4 0x140d3cba0  game/misc/Main.cpp:8963
// Does nothing (an empty override or callback).
void Main_Revert()
{
}

// @f4 0x140d3cbb0  game/misc/Main.cpp:8884
namespace ns_Main_ProcessEvent {
class Main;

int Main_ProcessEvent(const Main*)
{
    return Continue;
}
}   // namespace ns_Main_ProcessEvent

// @f4 0x140d3cbc0  game/misc/Main.cpp:5719
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
void Main_RequestDeferredLocalMapRender(UnknownRecord* record, int value)
{
    record->unk20 = value;
}

// @f4 0x140d3cbd0  game/misc/Main.cpp:9173
// Does nothing (an empty override or callback).
void Main_SendUptimeEvent()
{
}

// @f4 0x140d3ce10  game/misc/Main.cpp:10917
namespace ns_Main_Init_UI_Systems {
struct ServiceStorage;
struct Service;

extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t BSGraphics_gState_uiScreenHeight;
extern uint32_t BSGraphics_gState_uiScreenWidth;
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
Service* BSScaleformManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
Service* BSGFxEventBuffer_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
Service* HelpMessageManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
Service* BSInputDeviceManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_MenuControls;
Service* MenuControls_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
Service* BSIdleInputWatcher_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
Service* UI3DSceneManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_UIBlurManager;
Service* UIBlurManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
Service* BackgroundScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_FlatScreenModel;
Service* FlatScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;
Service* HUDScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
Service* FavoritesManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;
Service* HolotapeDataManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
Service* PipboyDataManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_MenuCursor;
Service* MenuCursor_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
Service* MessageMenuManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_GameUIModel;
Service* GameUIModel_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
Service* LooksMenuEventHelper_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_PlayerControls;
Service* PlayerControls_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_PipboyManager;
Service* PipboyManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
Service* BSResourceReloadManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
Service* UISaveLoadManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
Service* MultiActivateManager_ctor(ServiceStorage* storage);

struct CompositeService {
    uintptr_t unknown;
    uint8_t first[16];
    uint8_t second[8];
    uint32_t setting;
    uint32_t reserved;
    uint8_t last[8];
};
extern CompositeService BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
extern CompositeService* BSTSingletonSDMBase_pinstanceS_SubtitleManager;

struct EmptyService {
    uintptr_t unknown;
    void* entry;
    uint32_t size;
    uint32_t reserved;
    bool active;
};
extern EmptyService BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer;
extern EmptyService* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(void*);
void BSScaleformFileOpener_InitSDM();
void Interface3D_Renderer_InitSDM();
void UI3DSceneManager_CreateUICamera(Service*);
void Console_InitSDM();
void MenuCursor_SetCursorBounds(Service*, unsigned, unsigned, unsigned, unsigned);

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    void Restore() const { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: initializes singleton services backed by static storage under a temporary thread context.
void InitializeStaticServices() {
    SavedThreadContext context(0x42);
    BSScaleformFileOpener_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BSScaleformManager)
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager = BSScaleformManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer);
    Interface3D_Renderer_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer)
        BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer = BSGFxEventBuffer_ctor(&BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_HelpMessageManager)
        BSTSingletonSDMBase_pinstanceS_HelpMessageManager = HelpMessageManager_ctor(&BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = BSInputDeviceManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_MenuControls)
        BSTSingletonSDMBase_pinstanceS_MenuControls = MenuControls_ctor(&BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher)
        BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = BSIdleInputWatcher_ctor(&BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_UI3DSceneManager)
        BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = UI3DSceneManager_ctor(&BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer);
    UI3DSceneManager_CreateUICamera(BSTSingletonSDMBase_pinstanceS_UI3DSceneManager);
    if (!BSTSingletonSDMBase_pinstanceS_UIBlurManager)
        BSTSingletonSDMBase_pinstanceS_UIBlurManager = UIBlurManager_ctor(&BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel)
        BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel = BackgroundScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_FlatScreenModel)
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel = FlatScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_HUDScreenModel)
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel = HUDScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_FavoritesManager)
        BSTSingletonSDMBase_pinstanceS_FavoritesManager = FavoritesManager_ctor(&BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_HolotapeDataManager)
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = HolotapeDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_PipboyDataManager)
        BSTSingletonSDMBase_pinstanceS_PipboyDataManager = PipboyDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_MenuCursor)
        BSTSingletonSDMBase_pinstanceS_MenuCursor = MenuCursor_ctor(&BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_MessageMenuManager)
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager = MessageMenuManager_ctor(&BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer);
    Console_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_GameUIModel)
        BSTSingletonSDMBase_pinstanceS_GameUIModel = GameUIModel_ctor(&BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper)
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = LooksMenuEventHelper_ctor(&BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_PlayerControls)
        BSTSingletonSDMBase_pinstanceS_PlayerControls = PlayerControls_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_PipboyManager)
        BSTSingletonSDMBase_pinstanceS_PipboyManager = PipboyManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager)
        BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager = BSResourceReloadManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_UISaveLoadManager)
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = UISaveLoadManager_ctor(&BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_SubtitleManager) {
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = &BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer.first);
        BSTArrayBase_ctor(BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer.second);
        BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer.setting = BSUntypedPointerHandle_21_5_hNull;
        BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer.last);
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = &BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
    }
    if (!BSTSingletonSDMBase_pinstanceS_ConsoleLog) {
        BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer.entry = 0;
        BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer.size = 0;
        BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer.active = false;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog = &BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer;
    }
    if (!BSTSingletonSDMBase_pinstanceS_MultiActivateManager)
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager = MultiActivateManager_ctor(&BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer);
    MenuCursor_SetCursorBounds(BSTSingletonSDMBase_pinstanceS_MenuCursor, 0, 0, BSGraphics_gState_uiScreenWidth, BSGraphics_gState_uiScreenHeight);

    context.Restore();
}
}   // namespace ns_Main_Init_UI_Systems

// @f4 0x140d3f900  game/misc/Main.cpp:8160
namespace ns_Main_InitPlayerStart {

class TESObjectCELL
{
public:
    uint8_t pad00[0x40];
    unsigned char cCellState;
    uint8_t pad41[0x87];
    void* unkc8;
};

struct GridCell
{
    TESObjectCELL* cell;
};


struct TES
{
    uint8_t pad00[0x18];
    GridCellArray* gridCells;
    uint8_t pad20[0x38];
    TESObjectCELL* cell;
};

struct BGSDefaultObjectManager
{
    uint8_t pad00[0x6e0];
    TESObjectCELL* defaultCell;
};

class TESWorldSpace;
struct PLAYER_TARGET_LOC
{
    void* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 pos18;
    NiPoint3 pos24;
    uint64_t pWalkThroughDoor;
    uint64_t pfnArrivalFunc;
    uint64_t iArrivalFuncData;
    uint32_t hFurnitureRef_iBits;
    uint32_t hFastTravelMarker_iBits;
    float fFastTravelDist;
    uint32_t unk54;
    uint8_t bIsValid;
};

struct PlayerCharacter
{
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& loc);
};

struct ScopedInventoryChangeMessageContext
{
    uint8_t data[8];
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t uGridsToLoad_uValue_str;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern TES* tes_2;
extern PlayerCharacter* pPlayer_2;
extern void* pIOManager_2;

BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void TES_LoadInterior(TES* tes, TESObjectCELL* cell, const NiPoint3* pos);
GridCell* GridCellArray_Get(GridCellArray* array, uint32_t a, uint32_t b);
void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL* cell, NiPoint3* pos, NiPoint3* rot, bool update);
void TESObjectCELL_AddReference_TESObjectCELL_Reference(TESObjectCELL* cell, PlayerCharacter* player, bool a);
void TESObjectREFR_InitScripts(PlayerCharacter* player);
bool PositionPlayerJob_Run();
void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ScopedInventoryChangeMessageContext* ctx, bool a, bool b);
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ScopedInventoryChangeMessageContext* ctx);
void IOManager_LoadQueuedPriority(void* io, int priority);

namespace
{

// src: PC_PDB_2019 0x140d3f900
void Main_InitPlayerStart(TESObjectCELL* apStartCell)
{
    ScopedInventoryChangeMessageContext scopedMessageContext;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);

    NiPoint3 pos;
    pos.x = NiPoint3_ZERO;
    pos.y = NiPoint3_ZERO_y;
    pos.z = NiPoint3_ZERO_z;

    NiPoint3 rot;
    rot.x = NiPoint3_ZERO;
    rot.y = NiPoint3_ZERO_y;
    rot.z = NiPoint3_ZERO_z;

    TESObjectCELL* startloc = apStartCell;
    if (!startloc)
    {
        TES* tes = tes_2;
        startloc = tes->cell;
        if (!startloc)
        {
            uint32_t index = uGridsToLoad_uValue_str >> 1;
            startloc = GridCellArray_Get(tes->gridCells, index, index)->cell;
            if (!startloc)
                goto interior;
        }
    }

    TESObjectCELL_GetCOCPlacementInfo(startloc, &pos, &rot, true);
    if (!startloc)
        goto interior;

    if (startloc != BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().defaultCell)
    {
        PLAYER_TARGET_LOC loc;
        loc.fFastTravelDist = 0.0f;
        loc.unk54 = 0x100;
        loc.bIsValid = 1;
        loc.pTransitionTel = nullptr;
        loc.pWorld = nullptr;
        loc.pInterior = nullptr;
        loc.pWalkThroughDoor = 0;
        loc.pfnArrivalFunc = 0;
        loc.iArrivalFuncData = 0;
        loc.hFurnitureRef_iBits = BSUntypedPointerHandle_21_5_hNull;
        loc.hFastTravelMarker_iBits = BSUntypedPointerHandle_21_5_hNull;
        loc.pos24.x = rot.x;
        loc.pos24.y = rot.y;
        loc.pos24.z = rot.z;
        loc.pos18.x = pos.x;
        loc.pos18.y = pos.y;
        loc.pos18.z = pos.z;

        unsigned char flags = startloc->cCellState;
        if (flags & 1)
            loc.pWorld = nullptr;
        else
            loc.pWorld = startloc->unkc8;
        if (flags & 1)
            loc.pInterior = startloc;
        else
            loc.pInterior = nullptr;

        pPlayer_2->RequestPositionPlayer(loc);
        PositionPlayerJob_Run();
        goto finish;
    }

interior:
    if (!startloc)
    {
        startloc = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().defaultCell;
        if (!startloc)
            goto finish;
    }
    if ((startloc->cCellState & 1) == 0)
        goto finish;

    TES_LoadInterior(tes_2, startloc, &pos);
    TESObjectCELL_AddReference_TESObjectCELL_Reference(startloc, pPlayer_2, false);
    IOManager_LoadQueuedPriority(pIOManager_2, IO_TASK_PRIORITY_VERY_LOW);

finish:
    TESObjectREFR_InitScripts(pPlayer_2);
    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
}

}
}   // namespace ns_Main_InitPlayerStart

// @f4 0x140d3faf0  game/misc/Main.cpp:8241
namespace ns_Main_InitCompanion {
extern uint8_t bPipboyCompanionEnabled_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
extern void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();
void BSSocket_InitSDM();

void Main_InitCompanion()
{
    if (bPipboyCompanionEnabled_uValue_str != 0) {
        BSSocket_InitSDM();
        if (bPipboyCompanionEnabled_uValue_str != 0) {
            if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover == 0) {
                BSCompanionAutodiscover_InitSDM();
            }
            if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService == 0) {
                PipboyCompanionService_InitSDM();
                return;
            }
        }
    }
}
}   // namespace ns_Main_InitCompanion

// @f4 0x140d3fb40  game/misc/Main.cpp:8265
extern void* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
extern void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();

void Main_InitCompanionServices()
{
    if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover == 0) {
        BSCompanionAutodiscover_InitSDM();
    }
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService == 0) {
        PipboyCompanionService_InitSDM();
    }
}

// @f4 0x140d3fb80  game/misc/Main.cpp:8286
namespace ns_Main_ShutdownCompanionServices {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
extern void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;

void PipboyCompanionService_KillSDM();
void BSCompanionAutodiscover_KillSDM();
void BSSocket_KillSDM();

void Main_ShutdownCompanionServices()
{
    if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover != 0) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService != 0) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}
}   // namespace ns_Main_ShutdownCompanionServices

// @f4 0x140d3fbc0  game/misc/Main.cpp:8312
extern "C" void BSCompanionAutodiscover_KillSDM();
extern "C" void BSSocket_KillSDM();
extern "C" void PipboyCompanionService_KillSDM();
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
extern "C" void* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;

extern "C" void Main_OnCompanionEnabledSettingChanged(void* self)
{
    if (*(reinterpret_cast<uint8_t*>(self) + 8) != 0) {
        return;
    }
    if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover != nullptr) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService != nullptr) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}

// @f4 0x140d3fc00  game/misc/Main.cpp:8829
namespace ns_InitTESThread_ThreadProc {
void Main_InitTES(char*, char*);
void BSThread_Exit(char*, uint32_t);
void BSGraphics_Renderer_SetContext(char*, uint32_t);
extern char BSGraphics_gRenderer[];
extern char* appMain;
extern char* Main_spWorldRoot;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t InitTESThread_ThreadProc(char* self)
{
    BSGraphics_Renderer_SetContext(BSGraphics_gRenderer, 0);
    char* value2 = Main_spWorldRoot;
    char* value3 = appMain;
    Main_InitTES(value3, value2);
    *((self + 0x48)) = 0x0;
    BSThread_Exit(self, 0);
    return 0;
}
}   // namespace ns_InitTESThread_ThreadProc

// @f4 0x140d3fc50  game/misc/Main.cpp:8844
extern bool RecordRawInputFlag;

struct MessagePump {
    void InitTESThread_WaitFinished();

    uint8_t unk00[0x48];
    volatile bool running;
};

// Pumps window messages while the pump is running.
void MessagePump::InitTESThread_WaitFinished() {
    while (running) {
        Sleep(0);
        MSG message;
        memset(&message, 0, sizeof(message));
        RecordRawInputFlag = false;
        while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
        RecordRawInputFlag = true;
    }
}

// @f4 0x140d3fd10  game/misc/Main.cpp:2150
// ShutdownModelLoaderAndIOManager  // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ModelLoader; // ModelLoader singleton instance  // src: PDB 1.10.155
extern unsigned __int64 pIOManager_2; // IOManager instance  // src: PDB 1.10.155

void ModelLoader_Shutdown(unsigned __int64); // ModelLoader::Shutdown
void IOManager_Shutdown(unsigned __int64); // IOManager::Shutdown
void IOManager_Pause(unsigned __int64); // IOManager::Pause

void ShutdownModelLoaderAndIOManager()
{
    unsigned __int64 ioManager = pIOManager_2;
    if (ioManager != 0)
    {
        IOManager_Pause(ioManager);
        ioManager = pIOManager_2;
    }

    unsigned __int64 modelLoader = BSTSingletonSDMBase_pinstanceS_ModelLoader;
    if (modelLoader != 0)
    {
        ModelLoader_Shutdown(modelLoader);
        ioManager = pIOManager_2;
    }

    if (ioManager != 0)
        IOManager_Shutdown(ioManager);
}

// @f4 0x140d3fd60  game/misc/Main.cpp:2169
namespace ns_SystemUtilityEventNotificationCallback {
class Main {
public:
    char mainState[0x1d3];
    bool bSignOutPending;
};
class BSSystemUtility {
public:
    enum EVENT_NOTIFICATION { SignOut, FocusChanged, UserChanged, NativeUIOpen = 5, NativeUIClosed, Shutdown, Constrained, Unconstrained };
    char platformState[0xbc];
    bool bLostFocus;
    char userState[0xe4-0xbd];
    bool UserEngaged;
    static BSSystemUtility &QInstance();
    bool GetUserSignedIn() const;
    bool IsEngagedUserSignedOut() const { return UserEngaged && !GetUserSignedIn(); }
};
namespace InterfaceStrings {
    const BSFixedString &QMainMenu();
    const BSFixedString &QPauseMenu();
    const BSFixedString &QConsoleNativeUIMenu();
    const BSFixedString &QLoadingMenu();
}
class UI {public: bool GetMenuOpen(const BSFixedString &);};
enum UI_MESSAGE_TYPE { Open=1, Close=3, UpdateMenu=6 };
class UIMessageQueue { public: void AddMessage(const BSFixedString &,UI_MESSAGE_TYPE); };
class BSUIMessageData {
public:
    static void SendUIStringBoolMessage(const BSFixedString &,UI_MESSAGE_TYPE,const BSFixedString &,bool);
    static void SendUIBoolMessage(const BSFixedString &,UI_MESSAGE_TYPE,bool);
    static void SendUIStringMessage(const BSFixedString &,UI_MESSAGE_TYPE,const BSFixedString &);
};
class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { SaveOnSignOut=1 };
    void QueueSaveLoadTask(QUEUED_TASK);
};
class MenuControls {public: void ForcePauseGame(); void ForceResumeGame();};
class IOManager { public: char ioState[0x1438]; bool bTasksPaused; void Resume(); };
class BSAudioManager { public: void Shutdown(); };
class BSAudio : public BSAudioManager {};
class BSAwardsSystemUtility {
public:
    virtual ~BSAwardsSystemUtility();
    virtual void Initialize();
    virtual void Update();
    virtual void Shutdown();
};
class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility &QInstance();
    bool ValidateUser();
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void Shutdown();
};
class BSThreadStagesManager { public: ~BSThreadStagesManager(); };
class BSTaskletManager {
public:
    static BSTaskletManager &QInstance();
    virtual ~BSTaskletManager();
    virtual void Initialize();
    virtual void Shutdown();
};
class BSBatchRenderer { public: static void KillSDM(); };
class BGSMoviePlayer { public: static void Destroy(); };
namespace JobListManager { void Kill(); }
namespace HavokSystem { void Kill(); }
namespace BSResource { void UnmountGlobalLocations(); }
namespace BSPlatform { class BSBethesdaPlatform {public: void HandleAppConstrained(bool);}; }
extern void AppResourceCaching_Exit();
extern BSAudio &BSAudioManager_QInstance();
extern BSAwardsSystemUtility &BSAwardsSystemUtility_QInstance();
extern void ShutdownModelLoaderAndIOManager();
extern Main *appMain;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BGSSaveLoadManager *pSaveLoadManager;
extern MenuControls *BSTSingletonSDMBase_pinstanceS_MenuControls;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern bool Main_bSaveDataMenuPauseActive, bPauseOnAltTab_uValue_str;
extern IOManager *pIOManager_2;
extern BSThreadStagesManager *BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager;
extern const BSFixedString MainMenu_UserSignEventFS,MainMenu_RefreshUserNameAndIconFS;
extern BSPlatform::BSBethesdaPlatform *BSTSingletonSDMBase_pinstanceS_BSPlatform;

// src: PC_PDB_2019 0x140d3fd60
void SystemUtilityEventNotificationCallback(BSSystemUtility::EVENT_NOTIFICATION aeEventNotification) {
    switch (aeEventNotification) {
    case BSSystemUtility::SignOut: {
        appMain->bSignOutPending = true;
        UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (!ui->GetMenuOpen(InterfaceStrings::QMainMenu())) {
            pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::SaveOnSignOut);
            ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (!ui->GetMenuOpen(InterfaceStrings::QPauseMenu()))
                BSTSingletonSDMBase_pinstanceS_MenuControls->ForcePauseGame();
        }
        break;
    }
    case BSSystemUtility::FocusChanged:
        if (BSSystemUtility::QInstance().bLostFocus) break;
    case BSSystemUtility::UserChanged: {
        UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (ui->GetMenuOpen(InterfaceStrings::QMainMenu())) {
            BSUIMessageData::SendUIStringBoolMessage(InterfaceStrings::QMainMenu(),UpdateMenu,MainMenu_UserSignEventFS,
                                                     BSSystemUtility::QInstance().GetUserSignedIn());
        } else if (BSSystemUtility::QInstance().IsEngagedUserSignedOut()) {
            BSUIMessageData::SendUIBoolMessage(InterfaceStrings::QPauseMenu(),UpdateMenu,false);
        }
        break;
    }
    case BSSystemUtility::NativeUIOpen:
        if (UIMessageQueue *queue=BSTSingletonSDMBase_pinstanceS_UIMessageQueue) queue->AddMessage(InterfaceStrings::QConsoleNativeUIMenu(),Open);
        break;
    case BSSystemUtility::NativeUIClosed:
        if (!Main_bSaveDataMenuPauseActive) {
            if (UIMessageQueue *queue=BSTSingletonSDMBase_pinstanceS_UIMessageQueue) queue->AddMessage(InterfaceStrings::QConsoleNativeUIMenu(),Close);
        }
        break;
    case BSSystemUtility::Shutdown:
        AppResourceCaching_Exit();
        BGSMoviePlayer::Destroy();
        while (pIOManager_2 && pIOManager_2->bTasksPaused) pIOManager_2->Resume();
        BSAudioManager_QInstance().Shutdown();
        BSAwardsSystemUtility_QInstance().Shutdown();
        BSSaveDataSystemUtility::QInstance().Shutdown();
        JobListManager::Kill();
        if (BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager) {
            BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager->~BSThreadStagesManager();
            BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager = 0;
        }
        ShutdownModelLoaderAndIOManager();
        HavokSystem::Kill();
        BSTaskletManager::QInstance().Shutdown();
        BSBatchRenderer::KillSDM();
        BSResource::UnmountGlobalLocations();
        break;
    case BSSystemUtility::Unconstrained:
        if (BSSystemUtility::QInstance().IsEngagedUserSignedOut()) {
            UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (!ui->GetMenuOpen(InterfaceStrings::QLoadingMenu()))
                BSSaveDataSystemUtility::QInstance().ValidateUser();
        }
        if (BSSystemUtility::QInstance().GetUserSignedIn()) {
            UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (ui->GetMenuOpen(InterfaceStrings::QMainMenu()))
                BSUIMessageData::SendUIStringMessage(InterfaceStrings::QMainMenu(),UpdateMenu,MainMenu_RefreshUserNameAndIconFS);
            if (bPauseOnAltTab_uValue_str) BSTSingletonSDMBase_pinstanceS_MenuControls->ForceResumeGame();
            BSTSingletonSDMBase_pinstanceS_BSPlatform->HandleAppConstrained(false);
        }
        break;
    case BSSystemUtility::Constrained:
        if (bPauseOnAltTab_uValue_str) BSTSingletonSDMBase_pinstanceS_MenuControls->ForcePauseGame();
        BSTSingletonSDMBase_pinstanceS_BSPlatform->HandleAppConstrained(true);
        break;
    }
}
}   // namespace ns_SystemUtilityEventNotificationCallback
