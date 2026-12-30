// TutorialEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BGSMessage;

class TutorialEvent
{
public:
    BSFixedString EventName;   // 0x0
    const BGSMessage *pAssocMsg;   // 0x8
};   // 0x10
