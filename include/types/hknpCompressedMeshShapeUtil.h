// hknpCompressedMeshShapeUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkTransformf;
struct hknpClosestPointsQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCompressedMeshShape;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;

class hknpCompressedMeshShapeUtil
{
public:
    static void getClosestPointsToCompressedMesh(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpCompressedMeshShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
    static void getClosestPointsToConvex(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpCompressedMeshShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
    static void getClosestPointsToHeightfield(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpCompressedMeshShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
};   // 0x1
