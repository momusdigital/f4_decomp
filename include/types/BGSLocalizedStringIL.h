// BGSLocalizedStringIL: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"

class TESFile;

class BGSLocalizedStringIL
{
public:
    void LoadChunk(TESFile &);
    void ResolveID(const TESFile &, unsigned int);

    BSFixedStringCS StringData;   // 0x0
};   // 0x8
