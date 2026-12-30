// PlayerActiveEffectIcons: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PlayerActiveEffectIcons
{
public:
    bool HasIcons() const;

    unsigned __int64 pEffectIconA[4];   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned __int64 GetMergedField() const;
};   // 0x20
