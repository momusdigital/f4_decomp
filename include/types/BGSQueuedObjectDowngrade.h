// BGSQueuedObjectDowngrade: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSQueuedTerrainUpdate.h"

class BGSQueuedObjectDowngrade : public BGSQueuedTerrainUpdate
{
public:
    virtual ~BGSQueuedObjectDowngrade();
    virtual void Perform();
    virtual int QUpdateType();

    __declspec(align(8)) uint8_t NewBlock[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTrait, 0x18
};   // 0x20
