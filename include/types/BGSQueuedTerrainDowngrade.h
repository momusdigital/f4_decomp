// BGSQueuedTerrainDowngrade: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSQueuedTerrainUpdate.h"

class BGSQueuedTerrainDowngrade : public BGSQueuedTerrainUpdate
{
public:
    virtual ~BGSQueuedTerrainDowngrade();
    virtual bool QReady();
    virtual int QUpdateType();

    __declspec(align(8)) uint8_t NewChunk[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSB, 0x18
};   // 0x20
