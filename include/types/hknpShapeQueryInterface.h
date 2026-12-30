// hknpShapeQueryInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkRotationf;
class hkTransformf;
struct hknpAabbQuery;
struct hknpClosestPointsQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;

class hknpShapeQueryInterface
{
public:
    static void castRay(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void castRay(const hknpRayCastQuery &, const hknpShape &, const hkTransformf &, hknpCollisionQueryCollector *);
    static void castShape(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
    static void castShape(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hkRotationf &, const hknpShape &, const hkTransformf &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
    static void queryPoint(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void queryPoint(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpShape &, const hkTransformf &, hknpCollisionQueryCollector *);
    static void getClosestPoints(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void getClosestPoints(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hkTransformf &, const hknpShape &, const hkTransformf &, hknpCollisionQueryCollector *);
    static void queryAabb(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void queryAabb(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, void *);
    static void queryAabb(const hknpAabbQuery &, const hknpShape &, hknpCollisionQueryCollector *);
};   // 0x1
