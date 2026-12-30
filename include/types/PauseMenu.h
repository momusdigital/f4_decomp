// PauseMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/StartMenuBase.h"

class UIMessage;

class PauseMenu : public StartMenuBase
{
public:
    virtual ~PauseMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void MapCodeObjectFunctions();
    static void TogglePauseMenu();
    virtual void InitMainList();
    void CheckIfSaveLoadPossible();
    virtual void DoLoadGame(int);
    void DoSaveGame(int);
    void OnBackOutFromLoadGame(bool);
    virtual void SaveSettings_Derived();
    void GetHelpTitle(unsigned int, void *);
    void GetHelpText(unsigned int, void *);

    __declspec(align(8)) uint8_t pHelpTopicList[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x228
    __declspec(align(8)) uint8_t pHelpPanelBrackets[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x230
    __declspec(align(8)) uint8_t pHelpListBrackets[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x238
    __declspec(align(8)) uint8_t pHelpText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x240
    __declspec(align(8)) uint8_t pHelpTitleText[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x248
    __declspec(align(8)) uint8_t pHelpScrollUp[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x250
    __declspec(align(8)) uint8_t pHelpScrollDown[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x258
    uint8_t RumbleLock[0x1];   // Rumble::AutoRumblePause, 0x260
    bool HideScreen3D;   // 0x261
    bool ModMenuShaderWasEnabled;   // 0x262
    bool VATSWasEnabled;   // 0x263
    bool VATSDepthTestMask;   // 0x264
    bool QuitToMainMenuQueued;   // 0x265
    bool QuitToDesktopQueued;   // 0x266
    bool NoProfileSelected;   // 0x267
};   // 0x268
