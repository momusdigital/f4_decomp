// IntSeenData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/SeenData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class IntSeenData : public SeenData
{
public:
    virtual ~IntSeenData();
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);

    char cSectionX;   // 0x28
    char cSectionY;   // 0x29
    IntSeenData *pNextSection;   // 0x30
};   // 0x38
