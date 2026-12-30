#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

namespace CombatMathUtilities {
// src: PC_PDB_2019 (class, members)
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Vector(arEnd - arStart), fSquaredLength(Vector.Dot(Vector)) {}
  NiPoint3 Start;
  NiPoint3 Vector;
  float fSquaredLength;
};
// src: PC_PDB_2019 (class, members)
class Parallelogram {
public:
  LineSegment Segment;
  NiPoint3 Vector;
};

inline float Clamp(float x, float lo, float hi) {
  if (x > hi)
    return hi;
  if (x < lo)
    return lo;
  return x;
}
// src: PC_PDB_2019 0x1408c5f50
// @f4-second-body 0x1408c5f50
float CalculateDistanceSquared(const LineSegment &arSegment1, const LineSegment &arSegment2) {
  float fDirectionsDot = arSegment1.Vector.Dot(arSegment2.Vector);
  NiPoint3 kOffset = arSegment1.Start - arSegment2.Start;
  float fDenominator =
      arSegment1.fSquaredLength * arSegment2.fSquaredLength - fDirectionsDot * fDirectionsDot;
  float fOffset1 = arSegment1.Vector.Dot(kOffset);
  float fOffset2 = arSegment2.Vector.Dot(kOffset);
  float fS = 0.0f;
  if (fDenominator > 0.0001f) {
    fS = Clamp((fDirectionsDot * fOffset2 - fOffset1 * arSegment2.fSquaredLength) / fDenominator, 0.0f, 1.0f);
  }
  float fT = fDirectionsDot * fS + fOffset2;
  if (fT < 0.0f) {
    fT = 0.0f;
    fS = Clamp(-(fOffset1 / arSegment1.fSquaredLength), 0.0f, 1.0f);
  } else if (fT > arSegment2.fSquaredLength) {
    fT = 1.0f;
    fS = Clamp((fDirectionsDot - fOffset1) / arSegment1.fSquaredLength, 0.0f, 1.0f);
  } else
    fT = fT / arSegment2.fSquaredLength;
  NiPoint3 kFirst = (arSegment1.Start + arSegment1.Vector * fS);
  NiPoint3 kSecond = (arSegment2.Start + arSegment2.Vector * fT);
  NiPoint3 kDifference = kFirst - kSecond;
  return kDifference.Dot(kDifference);
}

// src: PC_PDB_2019 0x1408c61b0
float CalculateDistanceSquared(const Parallelogram &arParallelogram, const LineSegment &arSegment) {
  float fMinimumDistanceSquared = FLT_MAX;
  if (arParallelogram.Vector.Dot(arParallelogram.Vector) < 0.0001f)
    fMinimumDistanceSquared = CalculateDistanceSquared(arParallelogram.Segment, arSegment);
  else {
    NiPoint3 kStart = arSegment.Start - arParallelogram.Segment.Start;
    NiPoint3 sweptNormal = arParallelogram.Segment.Vector.UnitCross(arParallelogram.Vector);
    NiPoint3 kDirection = sweptNormal; // Q14: copy the plane normal for the first edge projection.
    NiPoint3 kEdgeNormal1 = kDirection.UnitCross(arParallelogram.Segment.Vector);
    NiPoint3 kEdgeNormal2 = arParallelogram.Vector.UnitCross(sweptNormal);
    float fExtent1 = arParallelogram.Vector.Dot(kEdgeNormal1);
    float fExtent2 = arParallelogram.Segment.Vector.Dot(kEdgeNormal2);
    float fSegmentNormal = arSegment.Vector.Dot(sweptNormal);
    float fStartNormal = kStart.Dot(sweptNormal);

    if (fabsf(fSegmentNormal) > 0.0001f) {
      float fT = -(fStartNormal / fSegmentNormal);
      if (fT >= 0.0f && fT <= 1.0f) {
        NiPoint3 kHit = kStart + arSegment.Vector * fT;
        float fU = kHit.Dot(kEdgeNormal1);
        if (fU >= 0.0f && fU <= fExtent1) {
          float fV = kHit.Dot(kEdgeNormal2);
          if (fV >= 0.0f && fV <= fExtent2)
            return 0.0f;
        }
      }
    }

    NiPoint3 kEnd = kStart + arSegment.Vector;
    float fU0 = kStart.Dot(kEdgeNormal1);
    float fU1 = kEnd.Dot(kEdgeNormal1);
    float fV0 = kStart.Dot(kEdgeNormal2);
    float fV1 = kEnd.Dot(kEdgeNormal2);
    // Q14: the upper bounds are spelled extent >= value, to keep the upper bound as the left operand
    bool bInsideStart = fU0 >= 0.0f && fV0 >= 0.0f && fExtent1 >= fU0 && fExtent2 >= fV0;
    bool bInsideEnd = fU1 >= 0.0f && fV1 >= 0.0f && fExtent1 >= fU1 && fExtent2 >= fV1;
    float fEndNormal = kEnd.Dot(sweptNormal);

    if (bInsideStart && bInsideEnd)
      fMinimumDistanceSquared =
          fabsf(fStartNormal) < fabsf(fEndNormal) ? fStartNormal * fStartNormal : fEndNormal * fEndNormal;
    else {
      if (bInsideStart)
        fMinimumDistanceSquared = fStartNormal * fStartNormal;
      else if (bInsideEnd)
        fMinimumDistanceSquared = fEndNormal * fEndNormal;

      if (fU0 < 0.0001f || fU1 < 0.0001f) {
        float fDistance = CalculateDistanceSquared(arParallelogram.Segment, arSegment);
        if (fDistance < fMinimumDistanceSquared)
          fMinimumDistanceSquared = fDistance;
      }
      if (fV0 < 0.0001f || fV1 < 0.0001f) {
        LineSegment tempSegment(arParallelogram.Segment.Start,
                                arParallelogram.Segment.Start + arParallelogram.Vector);
        float fDistance = CalculateDistanceSquared(tempSegment, arSegment);
        if (fDistance < fMinimumDistanceSquared)
          fMinimumDistanceSquared = fDistance;
      }
      if (fExtent1 - fU0 < 0.0001f || fExtent1 - fU1 < 0.0001f) {
        LineSegment tempSegment(arParallelogram.Segment.Start + arParallelogram.Vector,
                                arParallelogram.Segment.Start + arParallelogram.Segment.Vector +
                                    arParallelogram.Vector);
        float fDistance = CalculateDistanceSquared(tempSegment, arSegment);
        if (fDistance < fMinimumDistanceSquared)
          fMinimumDistanceSquared = fDistance;
      }
      if (fExtent2 - fV0 < 0.0001f || fExtent2 - fV1 < 0.0001f) {
        LineSegment tempSegment(arParallelogram.Segment.Start + arParallelogram.Segment.Vector,
                                arParallelogram.Segment.Start + arParallelogram.Segment.Vector +
                                    arParallelogram.Vector);
        float fDistance = CalculateDistanceSquared(tempSegment, arSegment);
        if (fDistance < fMinimumDistanceSquared)
          fMinimumDistanceSquared = fDistance;
      }
    }
  }
  return fMinimumDistanceSquared;
}
} // namespace CombatMathUtilities
