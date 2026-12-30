// HUDLocationText: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/FlashLocationText.h"

class HUDLocationText : public FlashLocationText
{
public:
    virtual ~HUDLocationText();

    __declspec(align(8)) uint8_t ThrottleA[0x38];   // BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>, 0x110
};   // 0x148
