// BSDiskConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShapeConstructor.h"

class BSDiskConstructor : public BSShapeConstructor
{
public:
    virtual ~BSDiskConstructor();

    float fRadius;   // 0x8
    float fStartAngle;   // 0xc
    float fEndAngle;   // 0x10
    unsigned int uiSlices;   // 0x14
};   // 0x18
