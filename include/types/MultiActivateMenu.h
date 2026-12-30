// MultiActivateMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class CursorMoveEvent;
class InputEvent;
class UIMessage;

class MultiActivateMenu : public GameMenuBase
{
public:
    virtual ~MultiActivateMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void MapCodeObjectFunctions();
    virtual void HandleEvent(const CursorMoveEvent *);
    virtual bool ShouldHandleEvent(const InputEvent *);
};   // 0xe0
