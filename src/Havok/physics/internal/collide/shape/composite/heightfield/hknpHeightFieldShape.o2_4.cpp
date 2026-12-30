// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "types/hknpCollisionQuery.h"
#include "types/hknpShapeKeyMask.h"

// @f4 0x1414e7230  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:807
class hknpCollisionFilter;
class hknpCollisionQueryCollector;




struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<hkReal> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void setTransformWithScale(const hkTransformf& transform, hkTransformf& scaledTransform) const
    {
        scaledTransform.getRotation().getColumn<0>().setMul(m_shapeScale.getComponent<0>(), transform.getColumn<0>());
        scaledTransform.getRotation().getColumn<1>().setMul(m_shapeScale.getComponent<1>(), transform.getColumn<1>());
        scaledTransform.getRotation().getColumn<2>().setMul(m_shapeScale.getComponent<2>(), transform.getColumn<2>());
        scaledTransform.getTranslation().setAdd(transform.getTranslation(), m_shapeScaleOffset);
    }
};

class hknpHeightFieldShape
{
public:
    static void getClosestPointsToHeightfieldImpl(hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

// hknpHeightFieldShape_getClosestPointsToHeightfield<0>
void hknpHeightFieldShape_getClosestPointsToHeightfield_0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// hknpHeightFieldShape_getClosestPointsToHeightfield<1>
void hknpHeightFieldShape_getClosestPointsToHeightfield_1(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414e7230
void hknpHeightFieldShape::getClosestPointsToHeightfieldImpl(hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    if (!targetShapeInfo.m_shapeIsScaled)
    {
        hkVector4f centerTmp;
        hkVector4f halfExtentsTmp;
        { // Q14: sibling scopes allow the AABB stack slot to be reused by the center/half-extents arguments
            hkTransformf queryToTargetWithScale;
            queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
            hkAabb localQueryAabb;
            query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
            localQueryAabb.getCenter(centerTmp);
            localQueryAabb.getHalfExtents(halfExtentsTmp);
        }
        { // Q14: sibling scope so localQueryAabbCenter shares the dead localQueryAabb stack slot
            hkVector4f localQueryAabbCenter = centerTmp;
            hkVector4f localQueryAabbHalfExtents = halfExtentsTmp;
            hknpHeightFieldShape_getClosestPointsToHeightfield_0(queryContext, query, queryShapeInfo, localQueryAabbCenter, localQueryAabbHalfExtents,
                targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
        }
    }
    else
    {
        hkVector4f centerTmp;
        hkVector4f halfExtentsTmp;
        { // Q14: sibling scopes allow the AABB stack slot to be reused by the center/half-extents arguments
            hkTransformf queryToWorldWithScale;
            queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
            hkAabb queryAabbWs;
            query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
            queryAabbWs.getCenter(centerTmp);
            queryAabbWs.getHalfExtents(halfExtentsTmp);
        }
        { // Q14: sibling scope so queryAabbHalfExtentsWs shares the dead queryAabbWs stack slot
            hkVector4f queryAabbCenterWs = centerTmp;
            hkVector4f queryAabbHalfExtentsWs = halfExtentsTmp;
            hknpHeightFieldShape_getClosestPointsToHeightfield_1(queryContext, query, queryShapeInfo, queryAabbCenterWs, queryAabbHalfExtentsWs,
                targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
        }
    }
}
