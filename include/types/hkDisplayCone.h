// hkDisplayCone: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkVector4f.h"

class hkVector4f;

class hkDisplayCone : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayCone();
    virtual void buildGeometry();
    hkVector4f getPosition();
    hkVector4f getAxis();
    int getNumSegments();

    hkVector4f m_startPos;   // 0x70
    hkVector4f m_coneAxis;   // 0x80
    int m_numSegments;   // 0x90
    float m_coneAngle;   // 0x94
    float m_coneHeight;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setParameters(const float, const float, const int, const hkVector4f &, const hkVector4f &);
    float getHeight();
    float getAngle();
};   // 0xa0
