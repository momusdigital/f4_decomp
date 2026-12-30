// hknpStaticCompoundShapeKeyMask: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCompoundShapeInternalsKeyMask.h"

struct hknpStaticCompoundShapeKeyMask : public hknpCompoundShapeInternalsKeyMask
{
public:
    virtual ~hknpStaticCompoundShapeKeyMask();
    virtual bool commitChanges();
};   // 0x30
