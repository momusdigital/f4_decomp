// hknpCompoundShapeKeyMask: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpShapeKeyMask.h"

struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask
{
public:
    virtual ~hknpCompoundShapeKeyMask();
    virtual void isInstanceEnabled();
};   // 0x8
