// hknpCompoundShapeAabbOverlapsProcessInstanceData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkAabb.h"

struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
public:
    hkAabb m_transformedAabb;   // 0x0
    hknpCollisionQueryContext *m_queryContext;   // 0x20
    const hknpAabbQuery *m_query;   // 0x28
    const hknpShapeQueryInfo *m_queryShapeInfo;   // 0x30
    const hknpQueryFilterData *m_targetShapeFilterData;   // 0x38
    const hknpShapeQueryInfo *m_targetShapeInfo;   // 0x40
    const hknpShapeTagCodec *m_shapeTagCodec;   // 0x48
};   // 0x50
