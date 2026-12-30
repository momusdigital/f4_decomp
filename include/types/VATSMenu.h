// VATSMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/GameMenuBase.h"
#include "types/MenuOpenCloseEvent.h"

class ButtonEvent;
class CursorMoveEvent;
class InputEvent;
class MenuOpenCloseEvent;
class ThumbstickEvent;
class UIMessage;

class VATSMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~VATSMenu();
    static void HandleMenuButton(const ButtonEvent &);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual void HandleEvent(const CursorMoveEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    static void OpenMenu();

    __declspec(align(8)) uint8_t pVatsMenuObj[0x8];   // std::unique_ptr<VATSMenuPrivate::VatsMenuObj,std::default_delete<VATSMenuPrivate::VatsMenu, 0xe8
};   // 0xf0
