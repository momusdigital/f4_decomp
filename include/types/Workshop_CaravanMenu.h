// Workshop_CaravanMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class UIMessage;

class Workshop_CaravanMenu : public GameMenuBase
{
public:
    virtual ~Workshop_CaravanMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void MapCodeObjectFunctions();

    __declspec(align(8)) uint8_t CurrData[0x68];   // nsWS_Caravan::MessageData, 0xe0
};   // 0x148
