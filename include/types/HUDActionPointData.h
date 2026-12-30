// HUDActionPointData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HUDDataBase.h"

class HUDActionPointData : public HUDDataBase
{
public:
    virtual ~HUDActionPointData();
    void AddSegment(float);

    __declspec(align(8)) uint8_t SegmentWidths[0x50];   // BSTSmallArray<float,16>, 0x28
};   // 0x78
