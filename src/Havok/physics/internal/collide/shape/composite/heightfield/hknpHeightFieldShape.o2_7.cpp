// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpShapeKeyMask.h"
#include "types/hknpShapeSignals.h"

// @f4 0x1414f2b80  Havok/physics/internal/collide/shape/composite/heightfield/hknpheightfieldshapequeries.cxx:862
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpHeightFieldShape_queryAabb_1 {
#define g_vectorfConstants g_vectorfConstants_2
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape

struct hknpQueryAabbNmpUtil
{
    static unsigned checkOverlapWithNmp(const hkAabb& query, const hkAabb& child, hkAabb* nmp);
    template <int Mode>
    static __forceinline unsigned overlaps(const hkAabb& query, const hkAabb& child, hkAabb* nmp)
    {
        if (Mode)
            return checkOverlapWithNmp(query, child, nmp);
        return child.overlaps(query);
    }
};
namespace hknpHeightFieldShapeUtils
{
struct QuadTreeWalkerStackElement
{
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};

template <int Mode>
static __forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement* stack, int& stackSize,
                                                  const hkAabb& aabb, const hkVector4f& minY,
                                                  const hkVector4f& maxY, int x, int z, int nextlevel,
                                                  const hkAabb& intAabb, hkAabb* nmpInOut)
{
    --stackSize;
    hkVector4fComparison mask0, mask1, mask2, mask3;
    hkAabb aabb0, aabb1, aabb2, aabb3;
    mask0.set(hkVector4ComparisonMask::MASK_NONE);
    hkVector4f center;
    aabb.getCenter(center);
    mask3.set(hkVector4ComparisonMask::MASK_Z);
    mask2.set(hkVector4ComparisonMask::MASK_XZ);
    mask1.set(hkVector4ComparisonMask::MASK_X);
    const hkVector4f upper = aabb.m_max;
    aabb0.m_min.setSelect(mask0, center, aabb.m_min);
    aabb0.m_max.setSelect(mask0, upper, center);
    aabb0.m_min.setComponent<1>(minY.getComponent<0>());
    aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
    aabb1.m_min.setSelect(mask1, center, aabb.m_min);
    aabb1.m_max.setSelect(mask1, upper, center);
    aabb1.m_min.setComponent<1>(minY.getComponent<1>());
    aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
    aabb2.m_min.setSelect(mask2, center, aabb.m_min);
    aabb2.m_max.setSelect(mask2, upper, center);
    aabb2.m_min.setComponent<1>(minY.getComponent<2>());
    aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
    aabb3.m_min.setSelect<hkVector4ComparisonMask::MASK_Z>(center, aabb.m_min);
    aabb3.m_max.setSelect(mask3, upper, center);
    aabb3.m_min.setComponent<1>(minY.getComponent<3>());
    aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut))
    {
        QuadTreeWalkerStackElement& newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb0;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut))
    {
        QuadTreeWalkerStackElement& newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb1;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut))
    {
        QuadTreeWalkerStackElement& newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb2;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut))
    {
        QuadTreeWalkerStackElement& newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb3;
    }
}

}
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType
{
enum Enum
{
    AABB = 5
};
}
struct hknpShape;
class hknpWorld;
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    struct ShapeKeyPath
    {
        unsigned m_key;
        int m_size;
        unsigned makeKey(unsigned subKey, int bits) const
        {
            const int size = m_size + bits;
            return (((subKey + 1) << (sizeof(unsigned) * 8 - size)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        }
    } m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
};
struct hknpCollisionFilter : hkReferencedObject
{
    struct FilterInput
    {
        FilterInput()
        {
            m_filterData.m_materialId = hknpMaterialId(0xffff);
            m_filterData.m_collisionFilterInfo = 0;
            m_filterData.m_userData = 0;
        }
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type, bool swapped, const FilterInput& a,
                                    const FilterInput& b) const;
};
struct hknpShapeTagCodec : hkReferencedObject
{
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*,
                                           hknpQueryFilterData*) const;
    virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type, const hknpBody* body,
                        const hknpShape* root, const hknpShape* parent, unsigned key, const hknpShape* child,
                        hknpQueryFilterData* data) const;
};
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};
struct hknpAabbQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
};
struct hknpShapeCollector;
namespace hknpShapeType
{
enum Enum : int;
}
struct hkcdGsk
{
    struct Cache;
};
template <class T> class hkBlockStream
{
  public:
    class Writer;
};
struct hknpShape : hkReferencedObject
{
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(hkVector4f const&, hkVector4f const&, hkcdGsk::Cache const*, bool,
                                  unsigned int, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const&, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual struct hknpShapeKeyMask* createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, struct hknpShapeCollector*) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(hknpCollisionQueryContext*, const class hknpRayCastQuery&,
                             const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                             class hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&,
                                const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned>*,
                               hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                               hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape
{
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape
{
  public:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
    virtual void getMinMax4(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;
};

using namespace hknpHeightFieldShapeUtils;
struct QuadInfo
{
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
};
struct QuadTreeWalker
{
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    QuadInfo m_quad;
    const hknpHeightFieldShape* m_heightField;
    QuadInfo m_scratch;
    const QuadTreeWalkerStackElement& top() const { return m_stack[m_stackSize - 1]; }
    __forceinline const QuadTreeWalkerStackElement* next(const hkAabb& query, hkAabb* nmp)
    {
        while (m_stackSize)
        {
            if (top().m_level == 0)
            {
                if (top().m_x >= m_shape->m_intSizeX || top().m_z >= m_shape->m_intSizeZ)
                {
                    --m_stackSize;
                    continue;
                }
                m_heightField->getQuadInfoAt(top().m_x, top().m_z, &m_scratch.m_heights,
                                             &m_scratch.m_shapeTag, &m_scratch.m_flip);
                m_quad = m_scratch;
                return &m_stack[--m_stackSize];
            }
            else
            {
                hkVector4f maxY, minY;
                minY.setBroadcast<1>(top().m_aabb.m_min);
                maxY.setBroadcast<1>(top().m_aabb.m_max);
                int level = top().m_level - 1;
                if (level >= m_shape->m_minMaxTreeCoarseness)
                    m_shape->getMinMax4(level, top().m_x, top().m_z, &minY, &maxY);
                descendQuadTreeWithAabb<1>(m_stack, m_stackSize, top().m_aabb, minY, maxY, top().m_x,
                                           top().m_z, top().m_level - 1, query, nmp);
            }
        }
        return 0;
    }
};
extern void QuadTreeWalker_0_1_ctor(QuadTreeWalker*, const hknpHeightFieldShape*, const hkVector4f&, const hkVector4f&);

// Append both triangle keys only when the filter accepts the entire quad.
void hknpHeightFieldShape_queryAabb_1(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                   const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb,
                   const hknpHeightFieldShape* targetShape, const hknpShapeQueryInfo& targetShapeInfo,
                   const hknpQueryFilterData& targetShapeFilterData, hkArray<unsigned>* collector, hkAabb* nmp)
{
    QuadTreeWalker quadTreeWalker;
    QuadTreeWalker_0_1_ctor(&quadTreeWalker, targetShape, intAabb.m_min, intAabb.m_max);
    const hkAabb& root = quadTreeWalker.m_stack[hkLong(quadTreeWalker.m_stackSize) - 1].m_aabb;
    nmp->m_max.setMin(nmp->m_max, root.m_max);
    nmp->m_min.setMax(nmp->m_min, root.m_min);
    while (const QuadTreeWalkerStackElement* leaf = quadTreeWalker.next(intAabb, nmp))
    {
        unsigned primitiveKey0 = (leaf->m_z << (targetShape->m_numBitsX + 1)) + 2 * leaf->m_x;
        unsigned targetShapeKey0 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0, targetShape->m_numShapeKeyBits);
        unsigned targetShapeKey1 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0 + 1, targetShape->m_numShapeKeyBits);
        if (queryContext->m_shapeTagCodec)
        {
            const hknpShapeTagCodec* shapeTagCodec = queryContext->m_shapeTagCodec;
            hknpQueryFilterData targetChildShapeFilterData0 = targetShapeFilterData;
            hknpQueryFilterData targetChildShapeFilterData1 = targetShapeFilterData;
            shapeTagCodec->decode(quadTreeWalker.m_quad.m_shapeTag, hknpCollisionQueryType::AABB, targetShapeInfo.m_body,
                          targetShapeInfo.m_rootShape, targetShape, targetShapeKey0, 0, &targetChildShapeFilterData0);
            shapeTagCodec->decode(quadTreeWalker.m_quad.m_shapeTag, hknpCollisionQueryType::AABB, targetShapeInfo.m_body,
                          targetShapeInfo.m_rootShape, targetShape, targetShapeKey1, 0, &targetChildShapeFilterData1);
            if (query.m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData.m_materialId = query.m_filterData.m_materialId;
                shapeFilterInputA.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
                shapeFilterInputA.m_filterData.m_userData = query.m_filterData.m_userData;
                shapeFilterInputA.m_body = queryShapeInfo.m_body;
                shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
                shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
                shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
                shapeFilterInputA.m_shape = 0;
                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_body = targetShapeInfo.m_body;
                shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                shapeFilterInputB.m_parentShape = targetShape;
                shapeFilterInputB.m_shape = 0;
                shapeFilterInputB.m_filterData.m_materialId = targetChildShapeFilterData0.m_materialId;
                shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetChildShapeFilterData0.m_collisionFilterInfo;
                shapeFilterInputB.m_filterData.m_userData = targetChildShapeFilterData0.m_userData;
                shapeFilterInputB.m_shapeKey = targetShapeKey0;
                if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB, true, shapeFilterInputA, shapeFilterInputB))
                    continue;
                shapeFilterInputB.m_filterData.m_materialId = targetChildShapeFilterData1.m_materialId;
                shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetChildShapeFilterData1.m_collisionFilterInfo;
                shapeFilterInputB.m_filterData.m_userData = targetChildShapeFilterData1.m_userData;
                shapeFilterInputB.m_shapeKey = targetShapeKey1;
                if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB, true, shapeFilterInputA, shapeFilterInputB))
                    continue;
            }
        }
        collector->pushBack(targetShapeKey0);
        collector->pushBack(targetShapeKey1);
    }
}
}   // namespace ns_hknpHeightFieldShape_queryAabb_1
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
