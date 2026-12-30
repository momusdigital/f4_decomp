// BGSLOSUtilities: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSTPoint2.h"
#include "shared/BSTPointDefaultOps.h"

class BGSLOSData;
class BGSLOSQuadGrid;

class BGSLOSUtilities
{
public:
    static void SetBit(unsigned char *, unsigned int, bool);
    static bool TestBit(unsigned char *, unsigned int);
    static unsigned short CalculateCellIndex(const BSTPoint2<int,BSTPointDefaultOps<int> > &);
    static unsigned char *GetFullLOSData(unsigned short, BGSLOSQuadGrid *, BGSLOSData *);
};   // 0x1
