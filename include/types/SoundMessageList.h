// SoundMessageList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSoundMessage;

class SoundMessageList
{
public:
    BSSoundMessage *RemoveHead();
    void AddHead(BSSoundMessage *);
    BSSoundMessage *RemoveTail();
    void AddTail(BSSoundMessage *);
    void SwapContents(SoundMessageList &);
    bool IsEmpty() const;
    void Clear();

    BSSoundMessage *pHead;   // 0x0
    BSSoundMessage *pTail;   // 0x8
};   // 0x10
