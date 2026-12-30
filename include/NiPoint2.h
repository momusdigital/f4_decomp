// NiPoint2.h: the engine's 2D vector (10 Dec 2026, kit 2026-12-10.2; RedWatchWanderer's request). Layout from PC_PDB_2019:
// class NiPoint2, 8 bytes, float x, y. Members, each the body of its kept copy:
//   always: SqrLength() const 0x1403aa970 (named in the shared map) and operator-=(const NiPoint2&) 0x1424ca730;
//   opt-in (#define NIPOINT2_SPECIAL_MEMBERS before the first #include; the verifier files the function in a staging unit of
//   its own that defines it too): the empty default constructor 0x14001f630 and NiPoint2(float, float) 0x140105dc0. Opt-in
//   because a user constructor makes NiPoint2 a non-aggregate (no brace initialisers).
#pragma once
#include "f4_common.h"

class NiStream;
class NiPoint2 {
public:
#if defined(NIPOINT2_SPECIAL_MEMBERS)
    NiPoint2() {}                                                                   // kept copy 0x14001f630
    NiPoint2(float fX, float fY) { x = fX; y = fY; }                                // kept copy 0x140105dc0
#endif
    float SqrLength() const { return x * x + y * y; }                               // kept copy 0x1403aa970
    NiPoint2& operator-=(const NiPoint2& pt) { x -= pt.x; y -= pt.y; return *this; }   // kept copy 0x1424ca730

    float x;   // 0x0
    float y;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float Length() const;
    float Dot(const NiPoint2 &) const;
    float Unitize();
    static void LoadBinary(NiStream &, NiPoint2 *, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveBinary(NiStream &, NiPoint2 *, unsigned int);
    void SaveBinary(NiStream &);
};
