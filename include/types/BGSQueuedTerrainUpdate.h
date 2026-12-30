// BGSQueuedTerrainUpdate: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSTerrainNode;

class BGSQueuedTerrainUpdate
{
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual bool QReady();
    virtual void Perform();
    virtual bool CheckValid();
    virtual void Cancel();
    virtual int QUpdateType();

    BGSTerrainNode *pNode;   // 0x8
    int eContentType;   // 0x10
    bool bCancelled;   // 0x14
};   // 0x18
