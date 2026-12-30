// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x1414ca660  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:389
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpBody;
struct hknpShapeTagCodec;
struct hknpTriangleShape;
struct hknpShapeKeyMask;
struct hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
struct hknpShape;
struct hknpQueryFilterData;
struct hknpCollisionQueryCollector;

// src: reasoned (Havok handle type; layout from PDB 1.10.155)
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
};

// src: PDB 1.10.155
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

// src: PDB 1.10.155
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155
struct hknpCollisionQuery
{
    hkPadSpu<class hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

// src: PDB 1.10.155
struct __declspec(align(16)) hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155
struct __declspec(align(16)) hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155
struct __declspec(align(16)) hknpShape : hkReferencedObject
{
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;

    virtual int getType() const;
};

// src: PDB 1.10.155 (m_coreShape at 0x30, past hknpShape's 16-byte aligned size)
struct __declspec(align(16)) hknpDecoratorShape : hknpShape
{
    __declspec(align(16)) const hknpShape* m_coreShape;
    int m_coreShapeSize;
};

// src: PDB 1.10.155
struct hknpScaledConvexShapeBase : hknpDecoratorShape
{
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: reasoned (the query type the shape-cast dispatch passes to the filter)
struct hknpCollisionQueryType
{
    enum Enum { SHAPE_CAST = 2 };
};

// src: PDB 1.10.155
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(const hknpWorld*, hknpBodyIdPair*, int);
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

// src: PDB 1.10.155 (the table entries have the signature of the dispatch functions, as this one)
struct hknpCollisionQueryDispatcherBase
{
    enum { NUM_BASE_TYPES = 11 };

    typedef void (*ShapeCastFunc)(
        hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);

    int m_baseTypeMap[20];
    void* m_closestPointsDispatchTable[NUM_BASE_TYPES][NUM_BASE_TYPES];
    ShapeCastFunc m_shapeCastDispatchTable[NUM_BASE_TYPES][NUM_BASE_TYPES];
};

namespace
{
template <int>
void unwrapScaledConvexShapeShapeCastFunc(
    hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414ca660
template <>
void unwrapScaledConvexShapeShapeCastFunc<2>(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    const hknpScaledConvexShapeBase* scaledQueryShape =
        static_cast<const hknpScaledConvexShapeBase*>(updatedQuery.m_shape.val());
    const hknpScaledConvexShapeBase* scaledTargetShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);

    hknpShapeQueryInfo queryShapeInfoWithScale;
    queryShapeInfoWithScale.m_body = queryShapeInfo.m_body;
    queryShapeInfoWithScale.m_rootShape = queryShapeInfo.m_rootShape;
    queryShapeInfoWithScale.m_parentShape = queryShapeInfo.m_parentShape;
    queryShapeInfoWithScale.m_shapeKeyPath = queryShapeInfo.m_shapeKeyPath;
    queryShapeInfoWithScale.m_shapeToWorld = queryShapeInfo.m_shapeToWorld;
    queryShapeInfoWithScale.m_shapeIsScaled = queryShapeInfo.m_shapeIsScaled;
    queryShapeInfoWithScale.m_shapeScaleMode = queryShapeInfo.m_shapeScaleMode;
    queryShapeInfoWithScale.m_shapeConvexRadius = queryShapeInfo.m_shapeConvexRadius;
    queryShapeInfoWithScale.m_shapeScale = queryShapeInfo.m_shapeScale;
    queryShapeInfoWithScale.m_shapeScaleOffset = queryShapeInfo.m_shapeScaleOffset;
    queryShapeInfoWithScale.m_shapeKeyMask = nullptr;
    hknpShapeQueryInfo targetShapeInfoWithScale;
    targetShapeInfoWithScale.m_body = targetShapeInfo.m_body;
    targetShapeInfoWithScale.m_rootShape = targetShapeInfo.m_rootShape;
    targetShapeInfoWithScale.m_parentShape = targetShapeInfo.m_parentShape;
    targetShapeInfoWithScale.m_shapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    targetShapeInfoWithScale.m_shapeToWorld = targetShapeInfo.m_shapeToWorld;
    targetShapeInfoWithScale.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    targetShapeInfoWithScale.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    targetShapeInfoWithScale.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    targetShapeInfoWithScale.m_shapeScale = targetShapeInfo.m_shapeScale;
    targetShapeInfoWithScale.m_shapeScaleOffset = targetShapeInfo.m_shapeScaleOffset;
    targetShapeInfoWithScale.m_shapeKeyMask = nullptr;

    queryShapeInfoWithScale.m_shapeConvexRadius = scaledQueryShape->m_convexRadius;
    if (!scaledQueryShape->m_scale.allEqual<3>(
            hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        queryShapeInfoWithScale.m_shapeIsScaled = 1;
        queryShapeInfoWithScale.m_shapeScale = scaledQueryShape->m_scale;
        queryShapeInfoWithScale.m_shapeScaleOffset = scaledQueryShape->m_translation;
    }
    updatedQuery.m_shape = scaledQueryShape->m_coreShape;

    targetShapeInfoWithScale.m_shapeConvexRadius = scaledTargetShape->m_convexRadius;
    if (!scaledTargetShape->m_scale.allEqual<3>(
            hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledTargetShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledTargetShape->m_translation;
    }
    targetShape = scaledTargetShape->m_coreShape;

    const hknpCollisionQueryDispatcherBase::ShapeCastFunc (*shapeCastTable)[hknpCollisionQueryDispatcherBase::NUM_BASE_TYPES] =
        queryContext->m_dispatcher->m_shapeCastDispatchTable;

    if (updatedQuery.m_filter.val() != nullptr) {
        hknpCollisionFilter::FilterInput queryFilterInput;
        queryFilterInput.m_filterData = updatedQuery.m_filterData;
        queryFilterInput.m_body = queryShapeInfoWithScale.m_body;
        queryFilterInput.m_rootShape = queryShapeInfoWithScale.m_rootShape;
        queryFilterInput.m_parentShape = queryShapeInfoWithScale.m_parentShape;
        queryFilterInput.m_shapeKey = queryShapeInfoWithScale.m_shapeKeyPath.m_key;
        queryFilterInput.m_shape = updatedQuery.m_shape;

        hknpCollisionFilter::FilterInput shapeFilterInput;
        shapeFilterInput.m_filterData = targetShapeFilterData;
        shapeFilterInput.m_body = targetShapeInfoWithScale.m_body;
        shapeFilterInput.m_rootShape = targetShapeInfoWithScale.m_rootShape;
        shapeFilterInput.m_parentShape = targetShapeInfoWithScale.m_parentShape;
        shapeFilterInput.m_shapeKey = targetShapeInfoWithScale.m_shapeKeyPath.m_key;
        shapeFilterInput.m_shape = targetShape;

        if (!updatedQuery.m_filter.val()->isCollisionEnabled(
                hknpCollisionQueryType::SHAPE_CAST, !queryAndTargetSwapped, queryFilterInput, shapeFilterInput)) {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape.val()->getType()];
    shapeCastTable[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](
        queryContext, updatedQuery, queryShapeInfoWithScale, targetShape, targetShapeFilterData,
        targetShapeInfoWithScale, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
