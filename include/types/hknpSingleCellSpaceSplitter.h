// hknpSingleCellSpaceSplitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpSpaceSplitter.h"

class hkVector4f;

class hknpSingleCellSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpSingleCellSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f &);
};   // 0x28
