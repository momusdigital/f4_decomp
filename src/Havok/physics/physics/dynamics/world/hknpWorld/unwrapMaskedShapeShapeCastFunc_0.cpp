#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "hkPlanarPrelude.h"
#include "types/hkRefCountedProperties.h"

class hknpShape;
class hknpBody;
class hknpCollisionQueryCollector;
struct hknpShapeKeyMask;
struct hknpCollisionQueryContext;
struct hknpBodyIdPair;
struct hknpClosestPointsQuery;
class hknpWorld;
namespace hknpCollisionQueryType { enum Enum : int; }

// Failed material lookups return the 16-bit invalid handle.
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;                       // 00
    hkPadSpu<unsigned int> m_collisionFilterInfo;      // 04
    hkPadSpu<unsigned __int64> m_userData;             // 08
};

struct hknpShapeKeyPath
{
    unsigned int uiUnknown00;  // meaning unknown
    int uiUnknown04;  // meaning unknown
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;                     // 00
    hkPadSpu<const hknpShape*> m_rootShape;               // 08
    hkPadSpu<const hknpShape*> m_parentShape;             // 10
    hknpShapeKeyPath m_shapeKeyPath;                      // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;         // 20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;     // 28
    hkPadSpu<float> m_shapeConvexRadius;                  // 30
    hkPadSpu<unsigned int> m_shapeIsScaled;               // 34
    hkPadSpu<unsigned int> m_shapeScaleMode;              // 38
    hkVector4f m_shapeScale;                              // 40
    hkVector4f m_shapeScaleOffset;                        // 50
};

namespace hknpShapeType { enum Enum : int; }
namespace hknpCollisionDispatchType { enum Enum : int; }

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum : int;

    virtual hknpShapeType::Enum getType() const;

    hkFlags<FlagsEnum, unsigned short> m_flags;               // 10
    unsigned char m_numShapeKeyBits;      // 12
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;         // 13
    float m_convexRadius;                 // 14
    unsigned __int64 m_userData;          // 18
    hkRefCountedProperties* m_properties;                   // 20
};

// Layout follows the masked-shape and scaled-convex-shape layouts.
class __declspec(align(16)) hknpDecoratorShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* uiUnknown30;  // meaning unknown
    int uiUnknown38;  // meaning unknown
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    hknpShapeKeyMask* m_mask;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData uiUnknown00;  // meaning unknown
        hkPadSpu<const hknpBody*> uiUnknown10;  // meaning unknown
        hkPadSpu<const hknpShape*> uiUnknown18;  // meaning unknown
        hkPadSpu<const hknpShape*> uiUnknown20;  // meaning unknown
        hkPadSpu<unsigned int> uiUnknown28;  // meaning unknown
        hkPadSpu<const hknpShape*> uiUnknown30;  // meaning unknown
    };

    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct __declspec(align(16)) hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> uiUnknown00;  // meaning unknown
    hknpQueryFilterData m_filterData;             // 08
    hkPadSpu<unsigned char> m_levelOfDetail;      // 18
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;           // 20
    hkcdRay m_ray;                                // 30
    hkPadSpu<float> m_accuracy;                   // 60
    hkPadSpu<float> m_startTolerance;             // 64
    hkPadSpu<float> m_hitTolerance;               // 68
    hkPadSpu<const hknpBody*> m_body;             // 70
};

typedef void (*ShapeCastFunction)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                  const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                  const hknpQueryFilterData& targetShapeFilterData,
                                  const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                  bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                  hknpCollisionQueryCollector* startCollector);

// Dispatcher tables use shape-type rows and columns.
struct hknpCollisionQueryDispatcherBase
{
    int uiUnknown00[20];  // Maps shape types to dispatch indices.
    // Closest-points dispatch table preceding the shape-cast table.
    void (*uiUnknown50[11][11])(
        hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
        const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
        const hkTransformf&, bool, hknpCollisionQueryCollector*);
    ShapeCastFunction uiUnknown418[11][11];  // Shape-cast dispatch table.
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 00
};

namespace {

template <int N>
void unwrapMaskedShapeShapeCastFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                    const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                    hknpCollisionQueryCollector* startCollector);

// src: PC_PDB_2019 0x1414c9810
template <>
void unwrapMaskedShapeShapeCastFunc<0>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                       bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                       hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo;
    updatedQueryShapeInfo.m_body = queryShapeInfo.m_body;
    updatedQueryShapeInfo.m_rootShape = queryShapeInfo.m_rootShape;
    updatedQueryShapeInfo.m_parentShape = queryShapeInfo.m_parentShape;
    updatedQueryShapeInfo.m_shapeKeyPath = queryShapeInfo.m_shapeKeyPath;
    updatedQueryShapeInfo.m_shapeToWorld = queryShapeInfo.m_shapeToWorld;
    updatedQueryShapeInfo.m_shapeKeyMask = nullptr;
    updatedQueryShapeInfo.m_shapeIsScaled = queryShapeInfo.m_shapeIsScaled;
    updatedQueryShapeInfo.m_shapeScaleMode = queryShapeInfo.m_shapeScaleMode;
    updatedQueryShapeInfo.m_shapeConvexRadius = queryShapeInfo.m_shapeConvexRadius;
    updatedQueryShapeInfo.m_shapeScale = queryShapeInfo.m_shapeScale;
    updatedQueryShapeInfo.m_shapeScaleOffset = queryShapeInfo.m_shapeScaleOffset;
    hknpShapeQueryInfo updatedTargetShapeInfo;
    updatedTargetShapeInfo.m_body = targetShapeInfo.m_body;
    updatedTargetShapeInfo.m_rootShape = targetShapeInfo.m_rootShape;
    updatedTargetShapeInfo.m_parentShape = targetShapeInfo.m_parentShape;
    updatedTargetShapeInfo.m_shapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    updatedTargetShapeInfo.m_shapeToWorld = targetShapeInfo.m_shapeToWorld;
    updatedTargetShapeInfo.m_shapeKeyMask = nullptr;
    updatedTargetShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    updatedTargetShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    updatedTargetShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    updatedTargetShapeInfo.m_shapeScale = targetShapeInfo.m_shapeScale;
    updatedTargetShapeInfo.m_shapeScaleOffset = targetShapeInfo.m_shapeScaleOffset;

    // Unwrap the query shape: cast its core shape, filtered by its key mask.
    const hknpMaskedShape* maskedShape = static_cast<const hknpMaskedShape*>(updatedQuery.m_shape.val());
    updatedQueryShapeInfo.m_shapeKeyMask = maskedShape->m_mask;
    const hknpShape* coreShape = maskedShape->uiUnknown30;
    updatedQuery.m_shape = coreShape;

    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.uiUnknown00.val())
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.uiUnknown00 = updatedQuery.m_filterData;
        shapeInputA.uiUnknown10 = updatedQueryShapeInfo.m_body;
        shapeInputA.uiUnknown18 = updatedQueryShapeInfo.m_rootShape;
        shapeInputA.uiUnknown20 = updatedQueryShapeInfo.m_parentShape;
        shapeInputA.uiUnknown28 = updatedQueryShapeInfo.m_shapeKeyPath.uiUnknown00;
        shapeInputA.uiUnknown30 = coreShape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.uiUnknown00 = targetShapeFilterData;
        shapeInputB.uiUnknown10 = updatedTargetShapeInfo.m_body;
        shapeInputB.uiUnknown18 = updatedTargetShapeInfo.m_rootShape;
        shapeInputB.uiUnknown20 = updatedTargetShapeInfo.m_parentShape;
        shapeInputB.uiUnknown28 = updatedTargetShapeInfo.m_shapeKeyPath.uiUnknown00;
        shapeInputB.uiUnknown30 = targetShape;

        if (!updatedQuery.uiUnknown00->isCollisionEnabled(
                static_cast<hknpCollisionQueryType::Enum>(2), !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const hknpShapeType::Enum queryShapeType = updatedQuery.m_shape->getType();
    const int queryType = queryContext->m_dispatcher->uiUnknown00[queryShapeType];
    const hknpShapeType::Enum targetShapeType = targetShape->getType();
    const int targetType = queryContext->m_dispatcher->uiUnknown00[targetShapeType];
    dispatcher->uiUnknown418[queryType][targetType](
        queryContext, updatedQuery, updatedQueryShapeInfo, targetShape, targetShapeFilterData,
        updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

}
