// CastPowerItem: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSSaveFormBuffer;
class SpellItem;

struct CastPowerItem
{
public:
    void SaveGame(BGSSaveFormBuffer *) const;

    SpellItem *pPower;   // 0x0
    float fTimeRemaining;   // 0x8
    CastPowerItem *pNext;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetCount() const;
};   // 0x18
