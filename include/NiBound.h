// NiBound.h: NiBound, the sphere that bounds an object (standards Q5: use it, do not redefine it).
// src: PC_PDB_2019 (class NiBound, 0x10 bytes) with the field names the tree's own copies agree on: m_kCenter in 194
// of them and m_fRadius in 184, against center/radius in about 105.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

// gamebryo/corelibs/nimain/nibound.h  (size 0x10)
class NiPlane;
class NiPoint3;
class NiPoint3A;
class NiStream;
class NiTransform;
class NiBound {
public:
    NiPoint3 m_kCenter;   // 0x0
    float m_fRadius;      // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetCenter(float, float, float);
    void SetCenter(const NiPoint3 &);
    const NiPoint3 &GetCenter() const;
    void SetRadius(float);
    float GetRadius() const;
    void SetCenterAndRadius(const NiPoint3 &, float);
    void ComputeFromData(int, const NiPoint3A *);
    void ComputeFromData(int, const NiPoint3 *);
    void Update(const NiTransform &);
    void Update(const NiBound &, const NiTransform &);
    void Merge(const NiBound *);
    int WhichSide(const NiPlane &) const;
    static bool TestIntersect(float, const NiBound &, const NiPoint3 &, const NiBound &, const NiPoint3 &);
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};

// Layout verification (3 PC_PDB_2019 sizeof/offsetof static_asserts; offsetof comes from f4_common.h)
static_assert(sizeof(NiBound) == 0x10, "sizeof(NiBound)");
static_assert(offsetof(NiBound, m_kCenter) == 0x0, "offsetof(NiBound, m_kCenter)");
static_assert(offsetof(NiBound, m_fRadius) == 0xc, "offsetof(NiBound, m_fRadius)");
