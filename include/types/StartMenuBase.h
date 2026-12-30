// StartMenuBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/GameMenuBase.h"

class BSGFxShaderFXTarget;
class InputEvent;
class ThumbstickEvent;
class UIMessage;

class StartMenuBase : public GameMenuBase
{
public:
    virtual ~StartMenuBase();
    virtual void DoLoadGame(int);
    virtual void InitMainList();
    virtual bool GetIsMenuReady() const;
    virtual void SaveSettings_Derived();
    virtual void SetMenuColor();
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void MapCodeObjectFunctions();
    virtual int ProcessMessage(UIMessage &);
    virtual void PreDisplay();
    static void InitialGetBlacklistCallback(int, unsigned __int64, const BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator> &);
    bool GetHasSavedGames() const;
    static void PopulateSaveLoadList();
    static void PopulateSaveLoadListForContinueCharacter();
    void OnSettingsValueChange(unsigned int, double);
    void StopRemapMode();
    void UpdateRemapMode();
    void SaveControls();
    void ResetControlsToDefaults();
    static bool QIsInRemapMode();
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual bool ShouldHandleEvent(const InputEvent *);
    void OnRightStickInput(float, float);
    void ModManager_MapCodeObjectFunctions();
    void UpdateModManager();
    void UpdateModManager_RenderLock();
    bool ShouldUpdateModManager();
    void AttemptCloseModManager();
    bool HasModPluginOrderChanged();
    void QuitToDesktop();
    void SaveSettings();
    int GetMenuDifficultyLevel();
    void InitializeMovie();
    void SetUpPanelBackground(BSGFxShaderFXTarget &);

    __declspec(align(8)) uint8_t pMainPanel[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe0
    __declspec(align(8)) uint8_t pVersionText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xe8
    __declspec(align(8)) uint8_t pMainPanelBackground[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xf0
    __declspec(align(8)) uint8_t pLoadPanelBackground[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0xf8
    __declspec(align(8)) uint8_t pLoadPanelBrackets[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x100
    __declspec(align(8)) uint8_t pLoadPanelList[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x108
    __declspec(align(8)) uint8_t pLoadPanelPlayerInfo[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x110
    __declspec(align(8)) uint8_t pConfirmText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x118
    __declspec(align(8)) uint8_t pLevelText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x120
    __declspec(align(8)) uint8_t pPlaytimeText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x128
    __declspec(align(8)) uint8_t pLocationText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x130
    __declspec(align(8)) uint8_t pLevelMeter[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x138
    __declspec(align(8)) uint8_t pModsLoadedText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x140
    __declspec(align(8)) uint8_t pSettingsCategoryList[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x148
    __declspec(align(8)) uint8_t pSettingsList[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x150
    __declspec(align(8)) uint8_t pDLCList[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x158
    __declspec(align(8)) uint8_t pLoadingIcon[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x160
    __declspec(align(8)) uint8_t pColorReference[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x168
    __declspec(align(8)) uint8_t pSplashScreenText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x170
    __declspec(align(8)) uint8_t pControlsPanel[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x178
    __declspec(align(8)) uint8_t pHelpPanelBackground[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x180
    __declspec(align(8)) uint8_t pHelpListBackground[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x188
    __declspec(align(8)) uint8_t pGamerTagPanel[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x190
    __declspec(align(8)) uint8_t pGamerTagText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x198
    __declspec(align(8)) uint8_t pGamerTagIcon[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1a0
    __declspec(align(8)) uint8_t pBethesdaLogo[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1a8
    __declspec(align(8)) uint8_t pCharacterSelectList[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1b0
    __declspec(align(8)) uint8_t pRemapPrompt[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1b8
    __declspec(align(8)) uint8_t pSettingGuideText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1c0
    __declspec(align(8)) uint8_t pBlackBackground[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1c8
    __declspec(align(8)) uint8_t pModManager[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1d0
    __declspec(align(8)) uint8_t pDLCImageSizer[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1d8
    __declspec(align(8)) uint8_t pDLCPanelBrackets[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1e0
    __declspec(align(8)) uint8_t pLoginObj[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1e8
    __declspec(align(8)) uint8_t pMotD[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x1f0
    __declspec(align(8)) uint8_t CurrentDisplayDifficultyLevel[0x8];   // BSTOptional<enum DifficultyLevel>, 0x1f8
    __declspec(align(8)) uint8_t SaveLoadPanelObj[0x20];   // Scaleform::GFx::Value, 0x200
    bool GameDataReady;   // 0x220
    bool bControlsChanged;   // 0x221
};   // 0x228
