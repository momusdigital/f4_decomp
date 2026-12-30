// hkDisplayAABB: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkVector4f.h"

class hkVector4f;

class hkDisplayAABB : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayAABB();
    virtual void buildGeometry();
    const hkVector4f &getMinExtent();
    const hkVector4f &getMaxExtent();

    hkVector4f m_minExtent;   // 0x70
    hkVector4f m_maxExtent;   // 0x80
};   // 0x90
