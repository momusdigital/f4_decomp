#include "f4_common.h"
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <limits.h>
#include "hkcdRay.h"
#include "types/hkRefCountedProperties.h"

struct hknpBody;
struct hknpBodyIdPair;
struct hknpWorld;
class hknpCollisionQueryCollector;
struct hknpShapeKeyMask;

struct hknpShapeType { enum Enum : int; };
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const = 0;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template<class T>
struct hknpSparseCompactMap
{
    unsigned m_secondaryKeyMask, m_sencondaryKeyBits;
    hkArray<unsigned short> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

struct hknpCompositeShape : hknpShape
{
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned m_shapeTagCodecInfo;
};

struct hknpShapeQueryInfo;
struct hknpLodShape : hknpCompositeShape
{
    struct LevelOfDetailInfo { float m_maxDistance, m_maxShrink; };
    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];
    const hknpShape* m_shapes[8];
    const hknpShape* resolveLod(int levelOfDetail, hknpShapeQueryInfo* queryInfo) const;
};

struct hknpMaterialId : hkHandle<unsigned short,65535,struct hknpMaterialIdBaseDiscriminant> {};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionFilter : hkReferencedObject
{
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool,
        const FilterInput&, const FilterInput&) const = 0;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
struct hknpShapeKeyPath
{
    unsigned m_key;
    int m_size;

    unsigned makeKey(unsigned subkey, int sizeInBits) const
    {
        const size_t freeBits = sizeof(m_key) * CHAR_BIT - (m_size + sizeInBits);
        const unsigned suffix = ((subkey + 1) << freeBits) - 1;
        return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | suffix;
    }

    void appendSubKey(unsigned subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;

    explicit hknpShapeQueryInfo(const hknpShapeQueryInfo* source)
    {
        setFromInfo(*source);
    }

    void setFromInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
    }
};

inline const hknpShape* hknpLodShape::resolveLod(int levelOfDetail, hknpShapeQueryInfo* queryInfo) const
{
    const int last = m_numLevelsOfDetail - 1;
    const int level = levelOfDetail < last ? levelOfDetail : last;
    queryInfo->m_shapeKeyPath.appendSubKey(level, m_numShapeKeyBits);
    return m_shapes[level];
}

struct hknpCollisionQueryContext;
typedef void ShapeCast(hknpCollisionQueryContext*, const hknpShapeCastQuery&,
    const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

struct hknpClosestPointsQuery;
typedef void ClosestPoints(hknpCollisionQueryContext*, const hknpClosestPointsQuery&,
    const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

struct hknpCollisionQueryDispatcherBase
{
    enum BaseType : int;
    BaseType m_baseTypeMap[20];
    BaseType getBaseShapeType(hknpShapeType::Enum type) const { return m_baseTypeMap[type]; }

    template<class Function> struct DispatchTable
    {
        Function m_dispatchTable[11][11];
        Function getFunction(BaseType queryType, BaseType targetType) const
        {
            return m_dispatchTable[queryType][targetType];
        }
    };
    DispatchTable<ClosestPoints*> m_closestPointsDispatchTable;
    DispatchTable<ShapeCast*> m_shapeCastDispatchTable;
};
struct hknpCollisionQueryContext { const hknpCollisionQueryDispatcherBase* m_dispatcher; };


template<int unwrapTarget> ShapeCast unwrapLodShapeShapeCastFunc;

// src: PC_PDB_2019 0x1402316e0
template<> void unwrapLodShapeShapeCastFunc<0>(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery(query);
    hknpShapeQueryInfo updatedQueryShapeInfo(&queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(&targetShapeInfo);

    const hknpLodShape* lod = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    updatedQuery.m_shape = lod->resolveLod(updatedQuery.m_levelOfDetail, &updatedQueryShapeInfo);

    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;
    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput a, b;
        a.m_filterData = updatedQuery.m_filterData;
        a.m_body = updatedQueryShapeInfo.m_body;
        a.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        a.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        a.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        a.m_shape = updatedQuery.m_shape;
        b.m_filterData = targetShapeFilterData;
        b.m_body = updatedTargetShapeInfo.m_body;
        b.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        b.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        b.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        b.m_shape = targetShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,
                !queryAndTargetSwapped, a, b))
            return;
    }
    const hknpCollisionQueryDispatcherBase::BaseType queryType = queryContext->m_dispatcher->getBaseShapeType(updatedQuery.m_shape->getType());
    const hknpCollisionQueryDispatcherBase::BaseType targetType = queryContext->m_dispatcher->getBaseShapeType(targetShape->getType());
    dispatcher->m_shapeCastDispatchTable.getFunction(queryType, targetType)(queryContext, updatedQuery,
        updatedQueryShapeInfo, targetShape, targetShapeFilterData, updatedTargetShapeInfo,
        queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

