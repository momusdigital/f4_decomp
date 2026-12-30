// hkDisplayTaperedCapsule: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkVector4f.h"

class hkDisplayTaperedCapsule : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayTaperedCapsule();
    virtual void buildGeometry();

    hkVector4f m_top;   // 0x70
    hkVector4f m_bottom;   // 0x80
    float m_topRadius;   // 0x90
    float m_bottomRadius;   // 0x94
    int m_numSides;   // 0x98
    int m_numHeightSegments;   // 0x9c
};   // 0xa0
