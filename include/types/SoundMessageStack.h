// SoundMessageStack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSoundMessage;

class SoundMessageStack
{
public:
    void Push(BSSoundMessage *&);
    BSSoundMessage *Pop();
    void Clear();

    BSSoundMessage *pTop;   // 0x0
    unsigned __int64 uiTimeLastAllocated;   // 0x8
    unsigned int uiCount;   // 0x10
    bool bBottomless;   // 0x14
};   // 0x18
