// hkDisplayConvex: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"

class hkDisplayConvex : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayConvex();
    virtual void buildGeometry();
};   // 0x70
