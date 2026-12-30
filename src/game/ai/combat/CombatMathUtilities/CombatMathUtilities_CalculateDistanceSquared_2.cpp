// src: PC_PDB_2019 0x1408c6a40
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"

namespace CombatMathUtilities {
inline float SqrLength(const NiPoint3& v) { return v * v; }
class Shape { public: uint32_t uiType; };
class LineSegment {
public:
    LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd) : kStart(arStart), kDiff(arEnd - arStart), fLengthSq(kDiff * kDiff) {}
    NiPoint3 GetEnd() const { return kDiff + kStart; }
    NiPoint3 kStart;
    NiPoint3 kDiff;
    float fLengthSq;
};
class Cone : public Shape {
public:
    LineSegment kAxis;
    float fStartRadius;
    float fEndRadius;
};

// @f4-second-body 0x1408c5e00
float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint) {
    NiPoint3 kDelta = arPoint - arSegment.kStart;
    float fDot = arSegment.kDiff * kDelta;
    if (fDot <= 0.0f) return SqrLength(arSegment.kStart - arPoint);
    if (fDot >= arSegment.fLengthSq) return SqrLength(arSegment.GetEnd() - arPoint);
    float fDistSq = SqrLength(kDelta) - (fDot * fDot) / arSegment.fLengthSq;
    if (fDistSq > 0.0f) return fDistSq;
    return 0.0f;
}

float CalculateDistanceSquared(const Cone& arCone, const NiPoint3& arPoint) {
    NiPoint3 kDelta;
    kDelta = arPoint - arCone.kAxis.kStart;
    float fDot = arCone.kAxis.kDiff * kDelta;
    float fT = fDot / arCone.kAxis.fLengthSq;
    if (fT >= 0.0f && fT <= 1.0f) {
        float fDistFromAxisSq = (kDelta * kDelta) - (fDot * fDot) / arCone.kAxis.fLengthSq;
        float fRadius = arCone.fStartRadius + (arCone.fEndRadius - arCone.fStartRadius) * fT;
        if (fDistFromAxisSq <= fRadius * fRadius) return 0.0f;
    }
    NiPoint3 kRadial = arPoint - (arCone.kAxis.kStart + arCone.kAxis.kDiff * fT);
    kRadial.Unitize();
    NiPoint3 kStartEdge = arCone.kAxis.kStart + kRadial * arCone.fStartRadius;
    NiPoint3 kEndEdge;
    kEndEdge = kRadial * arCone.fEndRadius;
    NiPoint3 kEndCenter = (arCone.kAxis.kDiff + arCone.kAxis.kStart);
    kEndEdge += kEndCenter;
    float fMinDistSq = CalculateDistanceSquared(LineSegment(kStartEdge, kEndEdge), arPoint);
    if (fT < 0.0f && arCone.fStartRadius > 0.0f) {
        float fCap = CalculateDistanceSquared(LineSegment(arCone.kAxis.kStart, kStartEdge), arPoint);
        return (fMinDistSq >= fCap) ? fCap : fMinDistSq;
    }
    if (fT <= 1.0f) return fMinDistSq;
    if (arCone.fEndRadius <= 0.0f) return fMinDistSq;
    float fCap = CalculateDistanceSquared(LineSegment(kEndCenter, kEndEdge), arPoint);
    return (fMinDistSq >= fCap) ? fCap : fMinDistSq;
}
}
