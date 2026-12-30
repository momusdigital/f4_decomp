// hclCapsuleShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclShape.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkVector4f;

class hclCapsuleShape : public hclShape
{
public:
    virtual ~hclCapsuleShape();
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void init(const hkVector4f &, const hkVector4f &, float);

    hkVector4f m_start;   // 0x20
    hkVector4f m_end;   // 0x30
    hkVector4f m_dir;   // 0x40
    float m_radius;   // 0x50
    float m_capLenSqrdInv;   // 0x54
};   // 0x60
