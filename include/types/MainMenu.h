// MainMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSScaleformExternalTexture.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/StartMenuBase.h"

class ButtonEvent;
class MenuOpenCloseEvent;
class UIMessage;

class MainMenu : public StartMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~MainMenu();
    virtual void MapCodeObjectFunctions();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void HandleEvent(const ButtonEvent *);
    static void UpdateProfileSpecificData();
    static void OpenMainMenu(bool);
    static void OpenMainMenuAfterInstallScreen();
    virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void UpdateDLCList(bool);
    void ShowLoading(bool);
    static void SetNewGameSelected(bool);
    void NotifyMenuOfNewGame();
    virtual void InitMainList();
    virtual void DoLoadGame(int);
    virtual bool GetIsMenuReady() const;
    static void CreateContinueConfirmation();
    void ContinueLastSavedGame();
    void StartNewGame();
    void ShowGamerTagAndIcon(bool);
    static void UserValidatedCB(bool);
    static void LoadSavesCB(bool);
    virtual void SaveSettings_Derived();
    void EnableModManagerMusic(bool);
    static bool CheckSaveDevice();
    void RefreshUser();
    void ShowEngagementPrompt();
    void ShowMenu();
    void InvokeSetAllowSkip(bool, bool);

    int eMainMenuExitCondition;   // 0x230
    __declspec(align(8)) uint8_t OwnedDLC[0x30];   // BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy>, 0x238
    unsigned __int64 CreationTime;   // 0x268
    int iQueuedLoadIndex;   // 0x270
    bool bChoseContinue;   // 0x274
    bool bQueueStartNewGame;   // 0x275
    bool bQueueContinueGame;   // 0x276
    bool bCreditScreen;   // 0x277
    bool UserEngaged;   // 0x278
    bool bMainBinkShown;   // 0x279
    bool bAllowSkip;   // 0x27a
    bool DebounceMainListPress;   // 0x27b
    bool NativeConsolePanelIsOpen;   // 0x27c
    bool ShouldDebounceMainListPress;   // 0x27d
    BSScaleformExternalTexture GamerIconTexture;   // 0x280
    BSScaleformExternalTexture DLCImageTextures[14];   // 0x298
};   // 0x3e8
