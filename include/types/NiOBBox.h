// NiOBBox: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiOBBRoot;
class NiPoint3;
class NiTransform;

class NiOBBox
{
public:
    NiPoint3 &GetCenter();
    NiPoint3 *GetBasis();
    float *GetExtent();
    const NiPoint3 &GetWorldCenter() const;
    const NiPoint3 *GetWorldBasis() const;
    const float *GetWorldExtent() const;
    void SetRoot(NiOBBRoot *);
    void Transform(const NiTransform &);
    int TestIntersection(const NiPoint3 &, const NiPoint3 &);
    int TestIntersection(const NiOBBox &);
    int FindIntersection(const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &);
    int FindIntersection(const NiOBBox &, float &, NiPoint3 &);
    void ComputeNormal(const NiPoint3 &, NiPoint3 &) const;

    NiPoint3 m_center;   // 0x0
    NiPoint3 m_basis[3];   // 0xc
    float m_extent[3];   // 0x30
    NiPoint3 m_wCenter;   // 0x3c
    NiPoint3 m_wBasis[3];   // 0x48
    float m_wExtent[3];   // 0x6c
    NiOBBRoot *m_pRoot;   // 0x78
};   // 0x80
