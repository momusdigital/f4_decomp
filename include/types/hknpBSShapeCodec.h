// hknpBSShapeCodec: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/hknpShapeTagCodec.h"

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~hknpBSShapeCodec();
};   // 0x20
