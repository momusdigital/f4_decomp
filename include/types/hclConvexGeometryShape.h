// hclConvexGeometryShape: class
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

struct hkStridedVertices;
class hclConvexGeometryShape : public hclShape
{
public:
    virtual ~hclConvexGeometryShape();
    void getGeometry(hkGeometry &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;

    __declspec(align(8)) uint8_t m_tetrahedraGrid[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_gridCells[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_tetrahedraEquations[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0x38
    hkTransformf m_localFromWorld;   // 0x50
    hkTransformf m_worldFromLocal;   // 0x90
    hkAabb m_objAabb;   // 0xd0
    hkVector4f m_geomCentroid;   // 0xf0
    hkVector4f m_invCellSize;   // 0x100
    unsigned short m_gridRes;   // 0x110

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &, bool);
};   // 0x120
