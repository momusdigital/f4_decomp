// hkcdRay.h: hkcdRay (havok/geometry/internal/types/hkcdray.h, struct, 0x30)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
// Havok type: it uses the shared hkPlanarPrelude.h (the Havok 2014.1 SDK text). Include this header (or the prelude) before
// havok_base.h, never after it (havok_base.h then adds only what the prelude lacks; the other order is a C2011).
#pragma once
#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkSimdFloat32;
class hkVector4f;
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setEndPoints(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    void setOriginDirection(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    void getEndPoint(hkVector4f &) const;
    const hkVector4f &getDirection() const;
    const hkVector4f &getInverseDirection() const;
    hkSimdFloat32 getFraction() const;
    void setFraction(const hkSimdFloat32 &);
};
