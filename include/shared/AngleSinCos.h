#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (layout)
class NiPoint3;
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetAngle() const;
    void DivideBy2();
    NiPoint3 ComputePoint3(float) const;
    int QQuadrant() const;
};
