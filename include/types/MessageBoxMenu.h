// MessageBoxMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/GameMenuBase.h"

class MenuModeChangeEvent;
class MessageBoxData;
class UIMessage;

class MessageBoxMenu : public GameMenuBase, public BSTEventSink<MenuModeChangeEvent>
{
public:
    virtual ~MessageBoxMenu();
    virtual void MapCodeObjectFunctions();
    virtual int ProcessMessage(UIMessage &);
    virtual int ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
    void ShowMessage();
    void OnButtonPress(unsigned int);

    MessageBoxData *pCurrMessage;   // 0xe8
};   // 0xf0
