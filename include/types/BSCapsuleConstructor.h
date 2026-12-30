// BSCapsuleConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShapeConstructor.h"

class BSCapsuleConstructor : public BSShapeConstructor
{
public:
    virtual ~BSCapsuleConstructor();

    float fRadius;   // 0x8
    float fHeight;   // 0xc
    unsigned int uiSlices;   // 0x10
};   // 0x18
