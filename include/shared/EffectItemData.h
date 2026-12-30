#pragma once
#include "f4_common.h"

class BGSSaveGameBuffer;
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveGameBuffer *);
};
