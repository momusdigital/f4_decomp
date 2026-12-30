// hclPlaneShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclShape.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkVector4f;

class hclPlaneShape : public hclShape
{
public:
    virtual ~hclPlaneShape();
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;

    hkVector4f m_planeEquation;   // 0x20
};   // 0x30
