// HolotapeMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/GameMenuBase.h"
#include "types/MenuOpenCloseEvent.h"

class BSFixedString;
class ButtonEvent;
class InputEvent;
class MenuOpenCloseEvent;
class TESForm;
class ThumbstickEvent;

class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~HolotapeMenu();
    virtual void ProcessCancel();
    virtual void ProcessChatterImpl();
    virtual bool OnButtonEventRelease(const BSFixedString &);
    virtual void MapCodeObjectFunctions();
    static void ShowHolotapeInPipboy(const BSFixedString &);
    static void ShowHolotapeInTerminal(const BSFixedString &);
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual bool CanHandleWhenDisabled(const ButtonEvent *);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void ClearSounds();
    const TESForm *GetTextReplaceForm(const char *);
    void GetTextReplaceFormID(const char *, void *);
    void GetTextReplaceValue(const char *, void *);

    BSTArray<BSSoundHandle,BSTArrayHeapAllocator> RegisteredSoundsA;   // 0xe8
    bool bUseOwnCursor;   // 0x100
    bool bIsMinigame;   // 0x101
};   // 0x108
