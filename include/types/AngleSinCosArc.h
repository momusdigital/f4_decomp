// AngleSinCosArc: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/AngleSinCos.h"

struct AngleSinCos;

struct AngleSinCosArc
{
public:
    bool WithinRange(const AngleSinCos &) const;
    float GetAngleLength() const;
    float GetLength(float) const;
    void GetMidAngle(AngleSinCos &) const;

    AngleSinCos Start;   // 0x0
    AngleSinCos End;   // 0x8
    int Dir;   // 0x10
};   // 0x14
