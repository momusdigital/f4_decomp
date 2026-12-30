#pragma once
#include "f4_common.h"

class TESFile;
struct BGSLocalizedStringDL
{
    uint32_t uiID;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadChunk(TESFile &);
};
