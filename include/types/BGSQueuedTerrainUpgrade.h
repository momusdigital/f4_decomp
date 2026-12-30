// BGSQueuedTerrainUpgrade: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSQueuedTerrainUpdate.h"

class BGSQueuedTerrainUpgrade : public BGSQueuedTerrainUpdate
{
public:
    virtual ~BGSQueuedTerrainUpgrade();
    virtual void Perform();

    __declspec(align(8)) uint8_t NewChunks[0x20];   // BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSB, 0x18
};   // 0x38
