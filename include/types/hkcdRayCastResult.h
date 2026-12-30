// hkcdRayCastResult: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkcdRayCastResult
{
public:
    unsigned int isHit() const;
    unsigned int isInsideHit() const;
    unsigned int isOutsideHit() const;
    unsigned int isFrontSideHit() const;
    unsigned int isBackSideHit() const;

    unsigned int m_value;   // 0x0
};   // 0x4
