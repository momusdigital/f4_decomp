// CollideShapeTriangle: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSimdFloat32.h"

struct CollideShapeTriangle
{
public:
    hkSimdFloat32 m_minDist;   // 0x0
    void *m_ioverlap;   // const hkgpMesh::IConvexOverlap *, 0x10
    void *m_shape;   // hkgpMesh::IConvexOverlap::IConvexShape *, 0x18
    void *m_triangles;   // hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator> *, 0x20
    bool m_overlapping;   // 0x28
    bool m_allowPenetration;   // 0x29
};   // 0x30
