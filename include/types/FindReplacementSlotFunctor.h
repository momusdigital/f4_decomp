// FindReplacementSlotFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class FindReplacementSlotFunctor
{
public:
    unsigned int uiReplacementIndex;   // 0x0
    float fMaxAge;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QReplacementIndex() const;
};   // 0x8
