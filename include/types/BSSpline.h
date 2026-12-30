// BSSpline: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

class BSSpline
{
public:
    BSTArray<NiPoint3,BSTArrayHeapAllocator> ControlPoints;   // 0x0
    int eSplineType;   // 0x18
    __declspec(align(4)) uint8_t fBasisMatrix[0x40];   // D3DXMATRIX, 0x1c
};   // 0x60
