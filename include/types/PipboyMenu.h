// PipboyMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/GameMenuBase.h"
#include "types/MenuOpenCloseEvent.h"

class BSFixedString;
class ButtonEvent;
struct IdleInputEvent;
class InputEvent;
class MenuOpenCloseEvent;
class MouseMoveEvent;
class ThumbstickEvent;
class UIMessage;

class PipboyMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<IdleInputEvent>
{
public:
    virtual ~PipboyMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void PreDisplay();
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual bool CanAdvanceMovie(bool) const;
    virtual void MapCodeObjectFunctions();
    void RefreshMapMarkers(const unsigned int);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const MouseMoveEvent *);
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    virtual int ProcessEvent(const IdleInputEvent &, BSTEventSource<IdleInputEvent> *);
    static void UpdateStoredPipboyPage(const BSFixedString &);
    void RefreshCursor();
    bool ShouldProcessInput() const;
    void UpdatePipboyData();
    void OnLeavePage(unsigned int);
    void OnEnterPage(unsigned int);
    void DoInitAnimation();
    void SetMapTab(bool);
    void RemoveAllDataListeners();
    void UpdateSitWaitVisibility();
    void SetShowingModalMessage(bool);

    __declspec(align(8)) uint8_t DataObj[0x20];   // Scaleform::GFx::Value, 0xf0
    __declspec(align(8)) uint8_t StatsMenuObj[0x20];   // PipboyStatsMenu, 0x110
    __declspec(align(8)) uint8_t SpecialMenuObj[0x18];   // PipboySpecialMenu, 0x130
    __declspec(align(8)) uint8_t PerksMenuObj[0x18];   // PipboyPerksMenu, 0x148
    __declspec(align(8)) uint8_t InventoryMenuObj[0x18];   // PipboyInventoryMenu, 0x160
    __declspec(align(8)) uint8_t QuestMenuObj[0x18];   // PipboyQuestMenu, 0x178
    __declspec(align(8)) uint8_t WorkshopMenuObj[0x18];   // PipboyWorkshopMenu, 0x190
    __declspec(align(8)) uint8_t LogMenuObj[0x18];   // PipboyLogMenu, 0x1a8
    __declspec(align(8)) uint8_t MapMenuObj[0x60];   // PipboyMapMenu, 0x1c0
    __declspec(align(8)) uint8_t RadioMenuObj[0x20];   // PipboyRadioMenu, 0x220
    __declspec(align(8)) uint8_t PlayerInfoMenuObj[0x18];   // PipboyPlayerInfoMenu, 0x240
    unsigned char DisableInputCounter;   // 0x258
    bool PipboyCursorEnabled;   // 0x259
    bool ShowingModalMessage;   // 0x25a
    bool bPipboyHiddenByAnotherMenu;   // 0x25b
    bool PerformFastTravelCheck;   // 0x25c
};   // 0x260
