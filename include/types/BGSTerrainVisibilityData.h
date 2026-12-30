// BGSTerrainVisibilityData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSTerrainNode;
class TESFile;

class BGSTerrainVisibilityData
{
public:
    bool QVisible(BGSTerrainNode *) const;
    void Load(TESFile *);

    void *pVisData;   // BSBitField<BSBitFieldHeapAllocator> *, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetVisible(BGSTerrainNode *, const bool);
};   // 0x8
