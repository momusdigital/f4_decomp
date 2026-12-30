// TerminalMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSScaleformExternalTexture.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/GameMenuBase.h"

class BGSTerminal;
class BSFixedString;
class ButtonEvent;
class IUIMessageData;
class InputEvent;
class UIMessage;

class TerminalMenu : public GameMenuBase
{
public:
    // src: PC_PDB_2019
    enum Element
    {
        TME_HEADER_TEXT,
        TME_WELCOME_TEXT,
        TME_DISPLAY_TEXT,
        TME_RESPONSE_TEXT,
        TME_MENUITEM_LIST,
        TME_DISPLAY_IMAGE,
        TME_NUM_ELEMENTS,
    };

    // src: PC_PDB_2019
    enum Mode
    {
        TMM_INIT,
        TMM_HACK,
        TMM_LOGIN,
        TMM_LIST,
        TMM_TEXT,
        TMM_IMAGE,
        TMM_HOLOTAPE,
        TMM_WAITING_FOR_PAPYRUS,
        TMM_NUM_MODES,
    };

    virtual ~TerminalMenu();
    virtual void MapCodeObjectFunctions();
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual int ProcessMessage(UIMessage &);
    void SetMode(int);
    bool CurrentModeIs(int) const;
    void InitMenu(IUIMessageData *);
    void SetElementVisibility(int, bool);
    void SetHeaderText();
    void SetWelcomeText();
    void SetBodyText();
    void UpdateBackButtonText();
    void PopulateList();
    void ActivateList(bool);
    void SetDisplayMode(int);
    void SetDisplayText(const char *);
    void SetDisplayImage(const BSFixedString &);
    void SetResponseText(const char *, unsigned int);
    void PushResponseLog(const char *, bool);
    bool IsTextAnimating();
    bool HackingIsActive() const;
    unsigned int GetSelectedIndex() const;
    void OnMenuItemPress();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    virtual bool CanHandleWhenDisabled(const ButtonEvent *);
    bool OnHolotapeActivate();
    void RemoveHolotape();

    __declspec(align(8)) uint8_t gfxMenuElements[0xc0];   // Scaleform::GFx::Value[192], 0xe0
    __declspec(align(8)) uint8_t MenuItemList[0x18];   // BSTArray<TerminalMenu::ListItem,BSTArrayHeapAllocator>, 0x1a0
    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> CulledObjectsA;   // 0x1b8
    BSTArray<BGSTerminal *,BSTArrayHeapAllocator> HistoryA;   // 0x1d0
    __declspec(align(8)) uint8_t LastSelectionMap[0x30];   // BSTHashMap<void *,unsigned int,BSTDefaultScatterTable>, 0x1e8
    __declspec(align(8)) uint8_t spTerminalRunResultsCallback[0x8];   // BSTSmartPointer<REFREventCallbacks::IEventCallback,BSTSmartPointerIntrusiveRefCount>, 0x218
    BSScaleformExternalTexture DisplayImage;   // 0x220
    BSSoundHandle hCharScrollLoop;   // 0x238
    int eMode;   // 0x240
    unsigned __int64 uiSoundMark;   // 0x248
    unsigned __int64 uiResponseTextTimeout;   // 0x250
    unsigned __int64 uiLoginTextTimeout;   // 0x258
    bool bAutoEjectHolotapeOnExit;   // 0x260
    bool CancelPressRegistered;   // 0x261
    bool AutoLoadHolotape;   // 0x262
};   // 0x268
