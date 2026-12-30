// RANK_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESTexture.h"

struct RANK_DATA
{
public:
    BGSLocalizedString MaleRankTitle;   // 0x0
    BGSLocalizedString FemaleRankTitle;   // 0x8
    TESTexture TextureInsignia;   // 0x10
};   // 0x20
