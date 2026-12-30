// hkDisplayPlane: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkVector4f.h"

class hkVector4f;

class hkDisplayPlane : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayPlane();
    virtual void buildGeometry();
    hkVector4f &getCenter();

    hkVector4f m_normal;   // 0x70
    hkVector4f m_center;   // 0x80
    hkVector4f m_perpToNormal;   // 0x90
    hkVector4f m_extent;   // 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkVector4f &getNormal();
    hkVector4f &getPerpToNormal();
    hkVector4f &getExtents();
};   // 0xb0
