// NearestFeaturePolicy: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkVector4f;

struct NearestFeaturePolicy
{
public:
    unsigned int processLeaf(void *, const hkVector4f &, hkSimdFloat32 &);

    hkVector4f m_normal;   // 0x0
    hkVector4f m_coordinates;   // 0x10
    void *m_nearestTriangle;   // hkgpMeshBase::Triangle *, 0x20
};   // 0x30
