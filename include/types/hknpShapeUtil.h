// hknpShapeUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkGeometry;
struct hkResult;
class hkVector4f;
class hkcdVertex;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpConvexShape;
struct hknpPointQuery;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeQueryInfo;

class hknpShapeUtil
{
public:
    static hkResult createConvexHullGeometry(const hkVector4f *, int, float, int, hkGeometry *, int);
    static hkResult createConvexHullGeometry(const hknpShape &, int, hkGeometry *, int);
    static void calcScalingParameters(int, const hkcdVertex *, int, int, hkVector4f *, float *, hkVector4f *);
    static void calcScalingParameters(const hknpConvexShape &, int, hkVector4f *, float *, hkVector4f *);
    static void queryPointUsingSphereShape(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
};   // 0x1
