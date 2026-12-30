// bhkCharacterStateChangeEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class bhkCharacterStateChangeEvent
{
public:
    int eFromState;   // 0x0
    int eToState;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int QTo() const;
};   // 0x8
