// hknpCollisionQueryDispatcherBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkTransformf;
struct hknpClosestPointsQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;

class hknpCollisionQueryDispatcherBase
{
public:
    int getBaseShapeType(int) const;
    void castShape(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *) const;
    void getClosestPoints(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *) const;

    int m_baseTypeMap[20];   // 0x0
    __declspec(align(8)) uint8_t m_closestPointsDispatchTable[0x3c8];   // hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext , 0x50
    __declspec(align(8)) uint8_t m_shapeCastDispatchTable[0x3c8];   // hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext , 0x418
};   // 0x7e0
