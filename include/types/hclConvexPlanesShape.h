// hclConvexPlanesShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclShape.h"
#include "types/hkAabb.h"
#include "types/hkTransformf.h"
#include "types/hkVector4f.h"

struct hkGeometry;
class hkSimdFloat32;
class hkVector4f;

class hkClass;
class hclConvexPlanesShape : public hclShape
{
public:
    virtual ~hclConvexPlanesShape();
    void getDisplayGeometry(hkGeometry &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;

    __declspec(align(8)) uint8_t m_planeEquations[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x18
    hkTransformf m_localFromWorld;   // 0x30
    hkTransformf m_worldFromLocal;   // 0x70
    hkAabb m_objAabb;   // 0xb0
    hkVector4f m_geomCentroid;   // 0xd0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0xe0
