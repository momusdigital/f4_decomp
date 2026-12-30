// hclSphereShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclShape.h"
#include "types/hkSphere.h"

class hkSimdFloat32;
class hkVector4f;

class hclSphereShape : public hclShape
{
public:
    virtual ~hclSphereShape();
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    static void _getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkVector4f &, hkVector4f &, hkVector4f &, hkSimdFloat32 &);
    static void _getClosestPoint4(const hkVector4f *, const hkVector4f &, const hkSimdFloat32 &, const hkVector4f &, hkVector4f *, hkVector4f *, hkVector4f &);

    hkSphere m_sphere;   // 0x20
};   // 0x30
