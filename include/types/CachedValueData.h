// CachedValueData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CachedValueData
{
public:
    float fValue;   // 0x0
    bool bDirty;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x8
