// CREATURE_SOUND: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSKeyword;
class BGSSoundDescriptorForm;

struct CREATURE_SOUND
{
public:
    BGSSoundDescriptorForm *pSound;   // 0x0
    BGSKeyword *pFilterKeyword;   // 0x8
};   // 0x10
