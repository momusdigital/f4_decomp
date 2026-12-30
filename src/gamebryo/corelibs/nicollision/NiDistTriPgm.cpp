// Functions of gamebryo/corelibs/nicollision/NiDistTriPgm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c02240  gamebryo/corelibs/nicollision/NiDistTriPgm.cpp:25
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& p) const {
        NiPoint3 result(*this);
        result += p;
        return result;
    }
    NiPoint3& operator+=(const NiPoint3& p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
};
struct NiSegment { NiPoint3 origin, direction; };
struct NiTrigon { NiPoint3 origin, edge0, edge1; };
struct NiParallelogram { NiPoint3 origin, edge0, edge1; };
float NiSqrDistance_Compute_NiParallelogram(const NiSegment&, const NiParallelogram&, float&, float&, float&);
float NiSqrDistance_Compute_NiSegment_NiTrigon(const NiSegment&, const NiTrigon&, float&, float&, float&);
namespace NiSqrDistance {
    float Compute(const NiTrigon&, const NiParallelogram&, float&, float&, float&, float&);
}

// src: NiSqrDistance geometry types and overload identified in the 1.10.155 PDB.
float NiSqrDistance::Compute(const NiTrigon& tri, const NiParallelogram& pgm,
                             float& fTriParam0, float& tri1, float& fPgmParam0, float& fPgmParam1)
{
    float fTmpPgmParam0, t1, t0, p1;
    NiSegment kSeg;
    kSeg.origin = tri.origin;
    kSeg.direction = tri.edge0;
    float best = NiSqrDistance_Compute_NiParallelogram(kSeg, pgm, fTriParam0, fPgmParam0, fPgmParam1);
    tri1 = 0.0f;

    kSeg.direction = tri.edge1;
    float distance = NiSqrDistance_Compute_NiParallelogram(kSeg, pgm, t1, fTmpPgmParam0, p1);
    t0 = 0.0f;
    if (distance < best) {
        best = distance;
        fTriParam0 = t0;
        tri1 = t1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = p1;
    }

    kSeg.origin += tri.edge0;
    kSeg.direction -= tri.edge0;
    distance = NiSqrDistance_Compute_NiParallelogram(kSeg, pgm, t1, fTmpPgmParam0, p1);
    t0 = 1.0f - t1;
    if (distance < best) {
        best = distance;
        fTriParam0 = t0;
        tri1 = t1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = p1;
    }

    kSeg.origin = pgm.origin;
    kSeg.direction = pgm.edge0;
    distance = NiSqrDistance_Compute_NiSegment_NiTrigon(kSeg, tri, fTmpPgmParam0, t0, t1);
    p1 = 0.0f;
    if (distance < best) {
        best = distance;
        fTriParam0 = t0;
        tri1 = t1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = p1;
    }

    kSeg.direction = pgm.edge1;
    distance = NiSqrDistance_Compute_NiSegment_NiTrigon(kSeg, tri, p1, t0, t1);
    fTmpPgmParam0 = 0.0f;
    if (distance < best) {
        best = distance;
        fTriParam0 = t0;
        tri1 = t1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = p1;
    }

    kSeg.origin = pgm.origin + pgm.edge1;
    kSeg.direction = pgm.edge0;
    distance = NiSqrDistance_Compute_NiSegment_NiTrigon(kSeg, tri, fTmpPgmParam0, t0, t1);
    p1 = 1.0f;
    if (distance < best) {
        best = distance;
        fTriParam0 = t0;
        tri1 = t1;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = p1;
    }

    kSeg.origin = pgm.origin + pgm.edge0;
    kSeg.direction = pgm.edge1;
    distance = NiSqrDistance_Compute_NiSegment_NiTrigon(kSeg, tri, p1, t0, t1);
    if (distance < best) {
        best = distance;
        fTriParam0 = t0;
        tri1 = t1;
        fPgmParam0 = 1.0f;
        fPgmParam1 = p1;
    }
    return best;
}
