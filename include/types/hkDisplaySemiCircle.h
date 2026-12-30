// hkDisplaySemiCircle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkVector4f.h"

class hkVector4f;

class hkDisplaySemiCircle : public hkDisplayGeometry
{
public:
    virtual ~hkDisplaySemiCircle();
    virtual void buildGeometry();
    hkVector4f getNormal();
    hkVector4f getCenter();
    float getThetaMax();
    int getNumSegments();

    hkVector4f m_normal;   // 0x70
    hkVector4f m_perp;   // 0x80
    hkVector4f m_center;   // 0x90
    float m_thetaMin;   // 0xa0
    float m_thetaMax;   // 0xa4
    float m_radius;   // 0xa8
    int m_numSegments;   // 0xac

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkVector4f getPerp();
    float getThetaMin();
    float getRadius();
};   // 0xb0
