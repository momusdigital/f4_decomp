// BuildOverlayFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiNode;
class NiPoint3;

class BuildOverlayFunctor
{
public:
    void SetExtents(const NiPoint3 &, const NiPoint3 &);

    NiNode *pparent;   // 0x0
    unsigned short ussampleDensity;   // 0x8
    NiPoint3 minExtent;   // 0xc
    NiPoint3 maxExtent;   // 0x18
};   // 0x28
