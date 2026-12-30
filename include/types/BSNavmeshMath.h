// BSNavmeshMath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct AngleSinCos;
struct AngleSinCosArc;
class NiPoint2;
class NiPoint3;
class NiPoint3A;
struct Sphere;

class BSNavmeshMath
{
public:
    // src: PC_PDB_2019
    enum CIRCLE_CIRCLE_TANGENT
    {
        CCT_NONE,
        CCT_ONEPOINT,
        CCT_TWOPOINTS,
        CCT_COUNT,
    };

    static float DistanceFromLine(const NiPoint3A &, const NiPoint3A &, const NiPoint3A &);
    static float SqrDistanceFromLine(const NiPoint3A &, const NiPoint3A &, const NiPoint3A &);
    static float DistanceFromSegment(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, bool *, NiPoint3 *);
    static float DistanceFromSegment2D(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static float GetTriangleSmallestAngle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static float GetInnerAngle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static float GetFullXYAngle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, bool);
    static bool IsPointLeft(const NiPoint2 &, const NiPoint2 &, const NiPoint2 &);
    static bool IsPointLeft(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool Get2DBaryCentricCoord(const NiPoint2 &, const NiPoint2 &, const NiPoint2 &, const NiPoint2 &, NiPoint3 &);
    static bool Get2DBaryCentricCoord(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    static void ProjectPointOntoSegment(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &);
    static void ProjectPointOntoSegment(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    static float ProjectPointOntoSegment(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static void ProjectPointOntoLine(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &, bool *);
    static bool GetIntersectionOfPlaneAndSegment(const NiPoint3A &, const float, const NiPoint3A &, const NiPoint3A &, NiPoint3A &);
    static bool TriTriIntersectionLine(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &, NiPoint3 &);
    static bool ComputeIntervalIntersectionLine(const float *, const float *, const float *, float, float, float, float, float, float, float, float, float *, float *, float *, float *);
    static void Intersect2(const float *, const float *, const float *, float, float, float, float, float, float, float *, float *, float *, float *);
    static bool IsPointInsideTriangle(const NiPoint3A &, const NiPoint3A &, const NiPoint3A &, const NiPoint3A &, float &, const float, const float);
    static bool IsPointInsideTriangle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, float, float);
    static int SegmentPlaneIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 *);
    static bool Find2DIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool Find2DIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 *);
    static bool Find2DIntersection(const NiPoint3A &, const NiPoint3A &, const NiPoint3A &, const NiPoint3A &, NiPoint3A &);
    static bool Find2DIntersection(const NiPoint2 &, const NiPoint2 &, const NiPoint2 &, const NiPoint2 &);
    static bool Find2DIntersection(const NiPoint2 &, const NiPoint2 &, const NiPoint2 &, const NiPoint2 &, NiPoint2 *);
    static void ClosestPointOnSegmentToLine(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    static void ClosestPointOnSegmentToLine(const NiPoint2 &, const NiPoint2 &, const NiPoint2 &, const NiPoint2 &, NiPoint2 &);
    static bool LineToLineSegment2DIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 *);
    static bool LineSegmentToLine2DIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &);
    static bool LineSegmentToLine2DIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 *);
    static bool Find2DIntersectionStable(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 *);
    static void ClosestPointBetweenSegments(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &, float &, NiPoint3 &);
    static bool CheckSegmentsOverlap(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, float &);
    static bool CheckSegmentsOverlap(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool ComputeTangentPointsToCircleFromPoint(const NiPoint3 &, float, const NiPoint3 &, NiPoint3 &, NiPoint3 &);
    static bool ComputeNormalAngleToTangentsFromPoint(const Sphere &, const NiPoint3 &, AngleSinCos &, AngleSinCos &);
    static bool SegmentCircleIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float);
    static void ComputeTriangleNormalAndXYArea(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 *, float *);
    static bool IsSphereContained(const NiPoint3 &, const float, const NiPoint3 &, const float);
    static bool DoCircleAndSegmentIntersect(const NiPoint3 &, float, const NiPoint3 &, const NiPoint3 &);
    static bool CheckArcAgainstCircle(const Sphere &, const AngleSinCosArc &, const Sphere &);
    static void RandomPointOnTriangle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    static unsigned int RaySphereIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float, float &, float &);
    static bool FindPointOnCircleAtGivenOffsetFromLine(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float, NiPoint3 &);
    static bool SnapPointToPlane(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &);
    static float SqrLengthFromVerticalSegment(const NiPoint3 &, const NiPoint3 &, float);
    static bool DoNavmeshTrianglesIntersect(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const float, const float);
    static float CalculateTriangleNormalAndArea(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool LineSegment2DIntersection(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool LineSegment2DIntersection(const NiPoint2 &, const NiPoint2 &, const NiPoint2 &, const NiPoint2 &);
    static float ComputeTriangleXYArea(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool AngleWithinRange(float, float, float, bool);
    static bool DoTrianglesOverlap2D(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
};   // 0x1
