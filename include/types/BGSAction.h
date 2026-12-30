// BGSAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSKeyword.h"

class BGSAction : public BGSKeyword
{
public:
    virtual ~BGSAction();

    unsigned int uiIndex;   // 0x28
};   // 0x30
