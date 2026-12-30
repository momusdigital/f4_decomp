// BSCylinderConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShapeConstructor.h"

class BSCylinderConstructor : public BSShapeConstructor
{
public:
    virtual ~BSCylinderConstructor();

    float fTopRadius;   // 0x8
    float fBottomRadius;   // 0xc
    float fHeight;   // 0x10
    unsigned int uiSlices;   // 0x14
    bool bTube;   // 0x18
};   // 0x20
