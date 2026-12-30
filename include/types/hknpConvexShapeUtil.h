// hknpConvexShapeUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpConvexShape;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeQueryInfo;

class hknpConvexShapeUtil
{
public:
    static int getNumberOfUniqueVertices(const hknpConvexShape *);
    static bool getClosestPoints(const hknpConvexShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hknpConvexShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, hknpCollisionQueryCollector *);
    static bool getClosestPoints(const hkcdVertex *, int, float, const hkcdVertex *, int, float, const hkTransformf &, hkSimdFloat32 *, hkVector4f *, hkVector4f *);
    static bool getClosestPoints(const hknpConvexShape *, const hknpConvexShape *, const hkTransformf &, hkSimdFloat32 *, hkVector4f *, hkVector4f *);
    static bool getClosestPointsWithScale(const hkcdVertex *, int, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkcdVertex *, int, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, hknpCollisionQueryCollector *);
    static bool getClosestPointsToTriangleWithScale(const hkcdVertex &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkcdVertex *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, hknpCollisionQueryCollector *);
    static bool getClosestPointsUsingConvexHull(const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, hknpCollisionQueryCollector *);
    static void castRay(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpConvexShape *, const hkSimdFloat32 &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void getSupportingFace(const hkVector4f *, int, const hkVector4f &, int &);
    static void getSupportingVertices2(const hkVector4f *, int, const hkVector4f *, int, const hkVector4f &, const hkVector4f &, hkVector4f *, hkVector4f *);
};   // 0x1
