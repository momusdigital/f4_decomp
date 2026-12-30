// Main: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/BSPackedTaskQueue.h"
#include "types/BSSaveDataSystemUtilityImage.h"
#include "types/ScrapHeap.h"

class BSMultiBoundRoom;
class BSPortalGraphEntry;
struct HINSTANCE__;
struct HWND__;
class NiAVObject;
class NiNode;
struct PositionPlayerEvent;
class ProcessObjectsCheck;
class TESPageCache;

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiCamera;
class SceneGraph;
class TESObjectREFR;
class Main : public BSTEventSink<PositionPlayerEvent>
{
public:
    virtual ~Main();
    static void Run();
    static void Shutdown();
    void Main_AudioInit();
    void InitTES(NiNode *);
    void Swap();
    void Run_WindowsMessageLoop();
    static void ProcessWindowsMessages();
    void OnIdle();
    void OnIdle_TreeUpdate();
    void OnIdle_UpdatePathingAndNavMesh(void *);
    void OnIdle_MultiBoundCulling();
    void OnIdle_PollControls();
    void OnIdle_UpdatePlayer();
    void OnIdle_UpdateSky() const;
    void OnIdle_UpdateImageSpace(bool);
    void OnIdle_UpdateVegetationCollisions();
    void OnIdle_UpdateHighActorsArraySorted(float);
    static void InitTextureUpdate();
    static void ResetTextureUpdate();
    static void UpdateTextures(float);
    static void ForceUpdateTextures();
    static void ForceDegradeAllTextures();
    static void ForceUpgradeTextures(NiAVObject *, bool, bool);
    static bool UpgradeTexturesAndCheck(ProcessObjectsCheck &);
    void RunCameraPath();
    void RequestQuitGame();
    void ChangeSignedInPlayer();
    static void OnGameSettingsLoaded();
    static bool CheckForExit();
    void PerformGameReset();
    void HandlePlayerWaitSleep(float);
    void StartOfFrameUpdate();
    void LaunchVisibilityQueries();
    static void DoBeforeNewOrLoad();
    static bool GetCanLoad();
    static void InitSky();
    void SetActive(bool);
    static NiNode *WorldRootNode();
    BSMultiBoundRoom *GetCameraRootMultiBound();
    BSPortalGraphEntry *GetCameraPortalGraphEntry();
    bool IsRoomVisible(NiNode *);
    virtual int ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    void RequestDeferredLocalMapRender(unsigned int);
    void DrawWorld_And_UI(bool);
    void DrawWorld_PreRender(int);
    void SetupShadowFocus();
    void CleanUpWorld();
    bool DrawGamePause();

    __declspec(align(8)) uint8_t sortedVisibleHighActorsA[0x18];   // BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHea, 0x8
    unsigned int uiLocalMapRenderDelay;   // 0x20
    bool bQuitGame;   // 0x24
    bool bResetGame;   // 0x25
    bool bFullReset;   // 0x26
    bool bGameActive;   // 0x27
    bool bOnIdle;   // 0x28
    bool bReloadContent;   // 0x29
    bool bFreezeTime;   // 0x2a
    bool bFreezeNextFrame;   // 0x2b
    HWND__ *hWnd;   // 0x30
    HINSTANCE__ *hInstance;   // 0x38
    unsigned int iThreadID;   // 0x40
    ScrapHeap PackedTaskHeap;   // 0x48
    BSPackedTaskQueue TaskQueue;   // 0xd8
    ScrapHeap SecondaryPackedTaskHeap;   // 0x108
    BSPackedTaskQueue SecondaryTaskQueue;   // 0x198
    TESPageCache *pPageCache;   // 0x1c8
    bool bInMenuMode;   // 0x1d0
    bool bInDialog;   // 0x1d1
    bool bRenderingMenuBG;   // 0x1d2
    bool bSignOutPending;   // 0x1d3
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];   // 0x1d8
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];   // 0x220

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool StartUp();
    void InitSceneGraph();
    void PostSwapProcess();
    void OnIdle_UpdateIOManager();
    void OnIdle_GeneralUpdate();
    void OnIdle_AI();
    void OnIdle_ScaleLOD();
    void OnIdle_UpdateMessageBox();
    void OnIdle_UpdateTimer();
    void OnIdle_UpdateAudio();
    void OnIdle_UpdateProcessLists();
    void OnIdle_UpdateCurrentGridCell();
    void OnIdle_UpdateAnimationsAndEffects();
    void OnIdle_PostThreadsProcess();
    static void EnableTextureUpdate();
    static void ShutdownTextureUpdate();
    void UpdateNonRenderSafeAITasks();
    void QuitGame();
    static void OnSettingsLoaded();
    static void OnInitAllFormsStart();
    static void ForceFileCacheCallback(bool);
    static void StartLoadGameData();
    static SceneGraph *GetWorldSceneGraph();
    static NiCamera *WorldRootCamera();
    static NiCamera *MenuRootCamera();
    static NiCamera *MenuRootCamera3D();
    static void FreeMenuRootNode();
    static void FreeMenuRootNode3D();
    static void CreateMenuRootNode();
    static void CreateMenuRootNode3D();
    static bool GetSceneIsComplex();
    static void AddLoadedComplexSceneObject(TESObjectREFR *);
    static void UpdateComplexCount();
    static unsigned int QFrameCount();
    bool GetFreezeNextFrame();
    static float QFrameAnimTime();
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    static void SendUptimeEvent(const char *);
    static void Init_StreamingInstall();
    void SetCameraFOV(float);
    void BeginScaleformRender();
    void EndScaleformRender();
    static void RenderUIFunc();
};   // 0x268
