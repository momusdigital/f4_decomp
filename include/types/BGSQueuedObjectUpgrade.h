// BGSQueuedObjectUpgrade: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSQueuedTerrainUpdate.h"

class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate
{
public:
    virtual ~BGSQueuedObjectUpgrade();
    virtual void Perform();
    virtual bool CheckValid();
    virtual void Cancel();
    virtual int QUpdateType();

    __declspec(align(8)) uint8_t NewBlocks[0x20];   // BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTrait, 0x18
    bool bBlockExists[4];   // 0x38
};   // 0x40
