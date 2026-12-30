// ExtraCreatureAwakeSound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/BGSAwakeSoundData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ExtraCreatureAwakeSound : public BSExtraData
{
public:
    virtual ~ExtraCreatureAwakeSound();
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    BGSAwakeSoundData Data;   // 0x18
};   // 0x30
