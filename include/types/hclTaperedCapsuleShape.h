// hclTaperedCapsuleShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclShape.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkVector4f;

class hclTaperedCapsuleShape : public hclShape
{
public:
    virtual ~hclTaperedCapsuleShape();
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;

    hkVector4f m_small;   // 0x20
    hkVector4f m_big;   // 0x30
    hkVector4f m_coneApex;   // 0x40
    hkVector4f m_coneAxis;   // 0x50
    hkVector4f m_lVec;   // 0x60
    hkVector4f m_dVec;   // 0x70
    hkVector4f m_tanThetaVecNeg;   // 0x80
    float m_smallRadius;   // 0x90
    float m_bigRadius;   // 0x94
    float m_l;   // 0x98
    float m_d;   // 0x9c
    float m_cosTheta;   // 0xa0
    float m_sinTheta;   // 0xa4
    float m_tanTheta;   // 0xa8
    float m_tanThetaSqr;   // 0xac
};   // 0xb0
