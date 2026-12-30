// hclPointContactPlanesShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclShape.h"

class hkSimdFloat32;
class hkVector4f;

class hclPointContactPlanesShape : public hclShape
{
public:
    virtual ~hclPointContactPlanesShape();
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;

    hkVector4f *m_contactPlanes;   // 0x18
};   // 0x20
