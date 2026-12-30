// ConsoleNativeUIMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class UIMessage;

class ConsoleNativeUIMenu : public GameMenuBase
{
public:
    virtual ~ConsoleNativeUIMenu();
    virtual int ProcessMessage(UIMessage &);

    bool bShiftKeyUpDetected;   // 0xe0
};   // 0xe8
