// UI: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTAtomicValue.h"
#include "types/BSInputEventReceiver.h"
#include "types/BSTimer.h"

class BSFixedString;
class IMenu;
class InputEvent;
class MenuModeChangeEvent;
class MenuModeCounterChangedEvent;
class MenuOpenCloseEvent;
class TutorialEvent;
struct UIMenuEntry;

class UI : public BSTSingletonSDM<UI,BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver, public BSTEventSource<MenuOpenCloseEvent>, public BSTEventSource<MenuModeChangeEvent>, public BSTEventSource<MenuModeCounterChangedEvent>, public BSTEventSource<TutorialEvent>
{
public:
    virtual ~UI();
    void PreShutdown_ForceCloseAllMenus();
    bool QMenuMode() const;
    bool QItemMenuOpen() const;
    void OnEnterExitItemMenu(bool);
    unsigned int QMenuModeCount() const;
    bool IsMenuVisible(const BSFixedString &);
    bool GetMenuOpen(IMenu *);
    bool GetMenuOpen(const BSTArray<BSFixedString,BSTArrayHeapAllocator> &);
    bool GetMenuOpen(const BSFixedString &);
    bool QPauseMenuDisabled() const;
    void ProcessMessages();
    void AdvanceMenus();
    void BeginRender();
    void ScreenSpace_SetRenderTarget();
    void ScreenSpace_RenderMenus();
    void EndRender();
    void BeginMenuStateChange();
    void EndMenuStateChange();
    void RegisterMenu(const char *, void *, void *);
    bool IsMenuRegistered(const BSFixedString &);
    void UpdateControllerType();
    void CloseAllMenus();
    void UpdateMenuMode(const BSFixedString &, bool);
    static void DisplayLoadingText(const char *, ...);
    void RefreshCursor();
    void AddToMenuStack(UIMenuEntry &);
    void OnMenuStackChanged();
    virtual void PerformInputProcessing(const InputEvent *);
    void RemoveMenuEntry(const BSFixedString &);
    void RemoveMoviesQueuedForRemoval();

    BSTArray<BSFixedString,BSTArrayHeapAllocator> ReleasedMoviesA;   // 0x178
    __declspec(align(8)) uint8_t MenuStack[0x18];   // BSTArray<Scaleform::Ptr<IMenu>,BSTArrayHeapAllocator>, 0x190
    __declspec(align(8)) uint8_t MenuMap[0x30];   // BSTHashMap<BSFixedString,UIMenuEntry,BSTDefaultScatterTable>, 0x1a8
    BSSpinLock ProcessMessagesLock;   // 0x1d8
    unsigned int uiMenuMode;   // 0x1e0
    BSTAtomicValue<unsigned int> uiItemMenuMode;   // 0x1e4
    BSTAtomicValue<unsigned int> _PauseMenuDisableCt;   // 0x1e8
    unsigned int uiFreezeFrameMenuBG;   // 0x1ec
    unsigned int uiFreezeFramePause;   // 0x1f0
    unsigned int uiSavingDisabled;   // 0x1f4
    unsigned int uiDisablesCompanion;   // 0x1f8
    unsigned int uiLargeCacheRenderModeCount;   // 0x1fc
    unsigned int MovementToDirectionalCount;   // 0x200
    BSTimer UITimer;   // 0x208
    bool bMenuSystemVisible;   // 0x248
    bool bClosingAllMenus;   // 0x249
    bool bFreezeFrameScreenshotReady;   // 0x24a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool UseFreezeFrameDuringGamePause() const;
    bool GetSavingAllowed() const;
    bool CustomRendererHasQuads(const BSFixedString &);
    bool CustomRenderHasMenus(const BSFixedString &);
    bool CopyQuadsToCustomRenderer(const BSFixedString &);
    bool ImageSpace_RenderMenus(const BSFixedString &, bool);
    void ToggleMenuSystemVisible();
    bool QMenuSystemVisible();
};   // 0x250
