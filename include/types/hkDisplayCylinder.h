// hkDisplayCylinder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkVector4f.h"

class hkDisplayCylinder : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayCylinder();
    virtual void buildGeometry();

    hkVector4f m_top;   // 0x70
    hkVector4f m_bottom;   // 0x80
    float m_radius;   // 0x90
    int m_numSides;   // 0x94
    int m_numHeightSegments;   // 0x98
};   // 0xa0
