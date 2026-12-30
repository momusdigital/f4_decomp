#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkcdRay.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "types/hkGeometry.h"
#include "types/hkRefCountedProperties.h"

// src: PC_PDB_2019 0x1414f6b50. The related unscaled traversal is at 0x1414f7840.
// Shared ray and SIMD types come from hkcdRay.h. These partial query and
// shape declarations cover the fields and virtual slots used by the cast.
struct hknpCollisionQueryContext;
struct hknpBody;
class hknpShapeKeyMask;
class hknpHeightFieldShape;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpCollisionFilter;

struct hkcdVertex;
struct hknpCdBody;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
struct hknpAabbQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
class hknpShapeSignals;
class hknpShapeCollector;
class hknpCollisionQueryCollector;
class hknpCollisionResult;

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual int getType() const = 0;
    virtual int calcSize() const = 0;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;
    virtual hknpShapeSignals* getMutationSignals() const = 0;
    virtual int getNumberOfSupportVertices() const = 0;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const = 0;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex&) const = 0;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const = 0;
    virtual int getNumberOfFaces() const = 0;
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;
    virtual int getFaceVertices(int, const hkVector4f&, hkcdVertex*) const = 0;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, unsigned, hkVector4f&, int&) const = 0;
    virtual float calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const = 0;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, void*) const = 0;
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;
    virtual int getShapeKeys(unsigned*, int, unsigned, const GetShapeKeysConfig&) const = 0;
    virtual uint32_t getLeafShapes(const unsigned*, int, hknpShapeCollector&) const = 0;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const = 0;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const = 0;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkAabb*) const = 0;
    virtual void queryAabbCollectorImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const = 0;
    virtual int selectLevelOfDetail(const void*, const hknpCdBody&, const hknpCdBody&, bool) const = 0;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const = 0;
    virtual void buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry&) const = 0;
    virtual void checkConsistency() const = 0;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpCompositeShape : public hknpShape
{
public:
    struct EdgeWeldingMap
    {
        int m_secondaryKeyMask, m_secondaryKeyBits;
        hkArray<hkUint16> m_primaryKeyToIndex;
        hkArray<hkUint16> m_valueAndSecondaryKeys;
    };
    EdgeWeldingMap m_edgeWeldingMap;
    unsigned m_shapeTagCodecInfo;
};

struct hknpMinMaxQuadTree
{
    struct MinMaxLevel;
    hkArray<MinMaxLevel> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier, m_invMultiplier;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int, int, hkVector4f&, hkUint16&, hkBool32&) const = 0;
    virtual void getCoarseMinMax(int, int, int, hkVector4f&, hkVector4f&) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

// Havok relative arrays store the byte displacement from the array header to the data.
struct RelativeVectors
{
    hkUint16 m_size, m_offset;
    hkVector4f* begin() { return reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(this) + m_offset); }
};

static __forceinline hkVector4f makePlane(hkVector4f ab, hkVector4f ac, const hkVector4f& a)
{
    hkVector4f plane;
    hkVector4f normal;
    normal.setCross(ab, ac);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    // Q14: Keep both edges by value and broadcast each product before reducing
    // the plane constant. This preserves the two inlined triangle calculations.
    const __m128 products = _mm_mul_ps(normal.m_quad, a.m_quad);
    const __m128 x = _mm_shuffle_ps(products, products, 0);
    const __m128 y = _mm_shuffle_ps(products, products, 0x55);
    const __m128 z = _mm_shuffle_ps(products, products, 0xaa);
    const hkSimdFloat32 distance = hkSimdFloat32::convert(_mm_add_ps(_mm_add_ps(x, y), z));
    plane.setXYZ_W(normal, -distance);
    plane.mul(invLength);
    return plane;
}

class hknpTriangleShape : public hknpShape
{
public:
    __declspec(align(16)) RelativeVectors m_vertices;
    __declspec(align(16)) RelativeVectors m_planes;

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
    {
        hkVector4f ab, ac;
        ab.setSub(b, a);
        // Q14: Resolve the relative arrays between the two edge calculations.
        hkVector4f* verts = m_vertices.begin();
        hkVector4f* planes = m_planes.begin();
        ac.setSub(c, a);
        const hkVector4f plane = makePlane(ab, ac, a);
        // Duplicate the first vertex in the fourth lane and encode the vertex IDs in W.
        verts[0] = a;
        verts[1] = b;
        verts[2] = c;
        verts[3] = a;
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(0);
        planes[0] = plane;
        planes[2] = plane;
        planes[3] = plane;
        planes[1].setNeg<4>(plane);
    }
};

// src: PC_PDB_2019 0x1415392d0 also uses these shape-key prefix masks.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;

    __forceinline unsigned int makeKey(unsigned int subKey, hkUint8 numBits) const
    {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1) << (sizeof(hkUint32) * 8 - size)) - 1;
        unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
        return maskedOldKey | shiftedSubkey;
    }

    __forceinline void appendSubKey(unsigned int subKey, hkUint8 numBits)
    {
        const int size = m_size + numBits;
        m_key = makeKey(subKey, numBits);
        m_size = size;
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

    hknpShapeQueryInfo(const hknpShapeQueryInfo& parent)
        : m_body(parent.m_body), m_rootShape(parent.m_rootShape), m_parentShape(parent.m_parentShape),
          m_shapeKeyPath(parent.m_shapeKeyPath), m_shapeToWorld(parent.m_shapeToWorld), m_shapeKeyMask(0)
    {
        m_shapeIsScaled = parent.m_shapeIsScaled;
        m_shapeScaleMode = parent.m_shapeScaleMode;
        m_shapeScale = parent.m_shapeScale;
        m_shapeScaleOffset = parent.m_shapeScaleOffset;
        m_shapeConvexRadius = parent.m_shapeConvexRadius;
    }
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    hkUint8 m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(int, const hknpBody*, const hknpShape*, hknpQueryFilterData&) const = 0;
    virtual void decode(hkUint16, int, const hknpBody*, const hknpShape*, const hknpShape*,
        hkUint32, const hknpShape*, hknpQueryFilterData&) const = 0;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const void*, void*, int) const = 0;
    virtual bool isCollisionEnabled(int, bool, const FilterInput&, const FilterInput&) const = 0;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
        const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
        hknpCollisionQueryCollector*, hknpCollisionQueryCollector*) const;
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf&, const hkAabb&, hkAabb&);
}

// src: PC_PDB_2019 0x1414f6b50 and the QuadTreeWalker<1,0> constructor at 0x1414f8660.
struct QuadTreeNode
{
    hkAabb m_aabb;
    int m_level, m_x, m_z;
};

struct QuadInfo
{
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
};

struct QuadTreeWalker
{
    QuadTreeNode m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    QuadInfo m_quad;
    const hknpHeightFieldShape* m_storage;
    QuadInfo m_cachedQuad;

    __forceinline QuadTreeNode* getNextLeafExtendedRay(const hkcdRay&, const hkVector4f&, const hkTransformf&,
        const hkVector4f&, const hkSimdFloat32&);
};

extern "C" void QuadTreeWalker_1_0_ctor(QuadTreeWalker*, const hknpHeightFieldShape*, const hkVector4f&, const hkVector4f&);

// Intersect three slabs with [0, fraction]. On return, fraction holds the entry time.
static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& expanded, hkSimdFloat32& fraction)
{
    hkAabb relative;
    relative.m_min.setSub(expanded.m_min, ray.m_origin);
    relative.m_max.setSub(expanded.m_max, ray.m_origin);
    hkVector4f nearPoint, farPoint, lower, upper;
    nearPoint.setMul(relative.m_min, ray.m_invDirection);
    farPoint.setMul(relative.m_max, ray.m_invDirection);
    lower.setMin(nearPoint, farPoint);
    upper.setMax(nearPoint, farPoint);
    hkSimdFloat32 entry = lower.horizontalMax<3>();
    hkSimdFloat32 exit = upper.horizontalMin<3>();
    entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    exit.setMin(exit, fraction);
    fraction = entry;
    return entry.isLessEqual(exit);
}

// Q14: Use the same mask for both height vectors. The two shuffles broadcast
// the selected component as in the Havok SIMD getComponent implementation.
static __forceinline hkSimdFloat32 extractHeight(hkVector4fComparison mask, hkVector4f values)
{
    hkVector4f component = values;
    component.zeroIfFalse(mask);
    __m128 lane = component.m_quad;
    lane = _mm_or_ps(lane, _mm_shuffle_ps(lane, lane, _MM_SHUFFLE(1, 0, 3, 2)));
    lane = _mm_or_ps(lane, _mm_shuffle_ps(lane, lane, _MM_SHUFFLE(2, 3, 0, 1)));
    return hkSimdFloat32::convert(lane);
}

static __forceinline void sortByX(hkVector4f& a, hkVector4f& b)
{
    const hkVector4f left = a, right = b;
    const hkVector4fComparison swap = left.getComponent<0>().less(right.getComponent<0>());
    a.setSelect(swap, right, left);
    b.setSelect(swap, left, right);
}

static __forceinline void descend(QuadTreeNode* stack, int& count, const hkAabb& boundsIn,
    const hkVector4f& minHeights, const hkVector4f& maxHeights, int x, int z, int level,
    const hkcdRay& ray, const hkVector4f& halfExtents, const hkSimdFloat32& earlyOut,
    const hkVector4f& scale, const hkTransformf& toWorld)
{
    --count;
    hkVector4fComparison masks[4];
    masks[0].set(hkVector4ComparisonMask::MASK_NONE);
    masks[1].set(hkVector4ComparisonMask::MASK_X);
    masks[2].set(hkVector4ComparisonMask::MASK_XZ);
    masks[3].set(hkVector4ComparisonMask::MASK_Z);
    hkVector4f entries[4];
    hkAabb childBounds[4];
    hkVector4f center;
    boundsIn.getCenter(center);
    for (int i = 0; i < 4; ++i)
    {
        // Select the child quadrant in XZ and replace Y with the two height samples.
        const hkVector4fComparison selectMask = masks[i];
        childBounds[i].m_min.setSelect(selectMask, center, boundsIn.m_min);
        // Q14: Separate the masked upper bound and midpoint before merging them.
        const __m128 centerHighBits = _mm_and_ps(boundsIn.m_max.m_quad, selectMask.m_mask);
        const __m128 centerLowBits = _mm_andnot_ps(selectMask.m_mask, center.m_quad);
        childBounds[i].m_max.m_quad = _mm_or_ps(centerHighBits, centerLowBits);

        hkVector4fComparison mask;
        mask.set(static_cast<hkVector4ComparisonMask::Mask>(hkVector4ComparisonMask::MASK_X << i));
        childBounds[i].m_min.setComponent<1>(extractHeight(mask, minHeights));
        childBounds[i].m_max.setComponent<1>(extractHeight(mask, maxHeights));

        hkAabb local, aabbWs;
        local.m_min.setMul(childBounds[i].m_min, scale);
        local.m_max.setMul(childBounds[i].m_max, scale);
        hkAabbUtil::calcAabb(toWorld, local, aabbWs);
        aabbWs.m_max.add(halfExtents);
        aabbWs.m_min.sub(halfExtents);

        hkSimdFloat32 fraction = earlyOut;
        hkBool32 hit = hkcdIntersectRayAabb(ray, aabbWs, fraction);
        entries[i].setAll(fraction);
        entries[i].setInt24W(hit ? i : 8);
    }

    // Push farther children first so that the LIFO walk visits nearer cells first.
    sortByX(entries[0], entries[2]);
    sortByX(entries[1], entries[3]);
    sortByX(entries[0], entries[1]);
    sortByX(entries[2], entries[3]);
    sortByX(entries[1], entries[2]);
    for (int j = 0; j < 4; ++j)
    {
        const int idx = entries[j].getInt16W();
        if (idx < 4)
        {
            QuadTreeNode& child = stack[count++];
            child.m_level = level;
            child.m_x = 2 * x + (((idx + 1) >> 1) & 1);
            child.m_z = 2 * z + ((idx >> 1) & 1);
            child.m_aabb = childBounds[idx];
        }
    }
}

__forceinline QuadTreeNode* QuadTreeWalker::getNextLeafExtendedRay(const hkcdRay& ray, const hkVector4f& halfExtents,
    const hkTransformf& toWorld, const hkVector4f& scale, const hkSimdFloat32& earlyOut)
{
    while (m_stackSize > 0)
    {
        const QuadTreeNode& node = *(m_stack + m_stackSize - 1);
        const int nodeLevel = node.m_level;
        if (nodeLevel == 0)
        {
            if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ)
            {
                const QuadTreeNode& leaf = m_stack[static_cast<size_t>(m_stackSize) - 1];
                m_storage->getQuadInfoAt(leaf.m_x, leaf.m_z,
                    m_cachedQuad.m_heights, m_cachedQuad.m_shapeTag, m_cachedQuad.m_flip);
                m_quad.m_heights = m_cachedQuad.m_heights;
                m_quad.m_shapeTag = m_cachedQuad.m_shapeTag;
                m_quad.m_flip = m_cachedQuad.m_flip;
                return &m_stack[--m_stackSize];
            }
            --m_stackSize;
            continue;
        }

        // Q14: Keep the packed minima and maxima together for the four child tests.
        hkVector4f heights[2];
        const hkAabb& bounds = m_stack[m_stackSize - 1].m_aabb;
        heights[0].setAll(bounds.m_min.getComponent<1>());
        heights[1].setAll(bounds.m_max.getComponent<1>());
        if (nodeLevel - 1 >= m_shape->m_minMaxTreeCoarseness)
            m_shape->getCoarseMinMax(nodeLevel - 1, node.m_x, node.m_z, heights[0], heights[1]);

        const QuadTreeNode& top = *(m_stack + m_stackSize - 1);
        const QuadTreeNode& parent = m_stack[m_stackSize - 1];
        descend(m_stack, m_stackSize, parent.m_aabb, heights[0], heights[1], top.m_x, top.m_z,
            top.m_level - 1, ray, halfExtents, earlyOut, scale, toWorld);
    }
    return 0;
}

template<int ShapeType>
void hknpHeightFieldShape_castShape(hknpCollisionQueryContext*, const hknpShapeCastQuery*, const hknpShapeQueryInfo*,
    const hkcdRay&, const hkVector4f&, const hkcdRay&, const hkVector4f&, const hknpHeightFieldShape*,
    const hknpQueryFilterData*, const hknpShapeQueryInfo*, const hkTransformf&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414f6b50
// Walk the swept volume through the scaled height field. Recheck each leaf
// against the collector's current limit before dispatching its two triangles.
template<> void hknpHeightFieldShape_castShape<1>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo, const hkcdRay& rayInTargetSpace, const hkVector4f& rayHalfExtentsInTargetSpace,
    const hkcdRay& ray, const hkVector4f& rayHalfExtents, const hknpHeightFieldShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData, const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf& queryToTarget, const hkTransformf& targetToWorld, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    QuadTreeWalker quadTreeWalker;
    {
        hkVector4f rayEndInTargetSpace;
        hkAabb targetBounds;
        rayEndInTargetSpace.setAddMul(rayInTargetSpace.m_origin, rayInTargetSpace.m_direction,
            rayInTargetSpace.m_direction.getComponent<3>());
        targetBounds.m_min.setMin(rayInTargetSpace.m_origin, rayEndInTargetSpace);
        targetBounds.m_min.sub(rayHalfExtentsInTargetSpace);
        targetBounds.m_max.setMax(rayInTargetSpace.m_origin, rayEndInTargetSpace);
        targetBounds.m_max.add(rayHalfExtentsInTargetSpace);
        QuadTreeWalker_1_0_ctor(&quadTreeWalker, targetShape, targetBounds.m_min, targetBounds.m_max);
    }

    const bool stopAtFirstHit = (collector->m_hints & 1) != 0;
    hkVector4fComparison extractMask[4];
    extractMask[0].set(hkVector4ComparisonMask::MASK_NONE);
    extractMask[1].set(hkVector4ComparisonMask::MASK_X);
    extractMask[2].set(hkVector4ComparisonMask::MASK_Z);
    extractMask[3].set(hkVector4ComparisonMask::MASK_XZ);

    while (const QuadTreeNode* leaf = quadTreeWalker.getNextLeafExtendedRay(ray, rayHalfExtents, targetToWorld,
        targetShape->m_intToFloatScale, collector->m_earlyOutHitFraction))
    {
        {
            hkSimdFloat32 earlyOut = collector->m_earlyOutHitFraction;
            hkAabb expAabb, aabbWs;
            const hkAabb& bounds = leaf->m_aabb;
            const hkVector4f scale = targetShape->m_intToFloatScale;
            expAabb.m_min.setMul(bounds.m_min, scale);
            expAabb.m_max.setMul(bounds.m_max, scale);
            hkAabbUtil::calcAabb(targetToWorld, expAabb, aabbWs);
            aabbWs.m_max.add(rayHalfExtents);
            aabbWs.m_min.sub(rayHalfExtents);
            if (!hkcdIntersectRayAabb(ray, aabbWs, earlyOut))
                continue;
        }

        hkVector4f vertices[4];
        for (int v = 0; v < 4; ++v)
        {
            // Q14: Select the corner first, then insert the height and apply the scale.
            const hkVector4fComparison& mask = extractMask[v];
            const hkVector4f upper = leaf->m_aabb.m_max;
            const __m128 selected = _mm_and_ps(mask.m_mask, upper.m_quad);
            const __m128 rest = _mm_andnot_ps(mask.m_mask, leaf->m_aabb.m_min.m_quad);
            vertices[v].m_quad = _mm_or_ps(selected, rest);
            vertices[v].setComponent<1>(quadTreeWalker.m_quad.m_heights.getComponent(v));
            vertices[v].mul(targetShape->m_intToFloatScale);
        }

        hknpQueryFilterData targetChildShapeFilterData = *targetShapeFilterData;
        const hkUint16 targetChildShapeTag = quadTreeWalker.m_quad.m_shapeTag;
        hknpShapeQueryInfo targetChildShapeInfo(*targetShapeInfo);
        targetChildShapeInfo.m_parentShape = targetShape;

        for (int i = 0; i < 2; ++i)
        {
            hknpTriangleShape* targetTriangleShape = queryContext->m_targetTriangle;
            targetTriangleShape->m_convexRadius = targetShape->m_convexRadius;
            if (i == 0)
            {
                const hkVector4f& flipVert = quadTreeWalker.m_quad.m_flip ? vertices[3] : vertices[2];
                targetTriangleShape->_setVertices(vertices[0], flipVert, vertices[1]);
            }
            else
            {
                // Q14: Keep the shared second corner by value as the other endpoint changes.
                const hkVector4f corner2 = vertices[2];
                targetTriangleShape->_setVertices(quadTreeWalker.m_quad.m_flip ? vertices[0] : vertices[1],
                    corner2, vertices[3]);
            }

            targetChildShapeInfo.m_shapeKeyPath = targetShapeInfo->m_shapeKeyPath;
            unsigned key = (leaf->m_z << (targetShape->m_numBitsX + 1)) + leaf->m_x * 2 + i;
            targetChildShapeInfo.m_shapeKeyPath.appendSubKey(key, targetShape->m_numShapeKeyBits);
            if (queryContext->m_shapeTagCodec)
            {
                const hknpShapeTagCodec* codec = queryContext->m_shapeTagCodec;
                codec->decode(targetChildShapeTag, 2, targetShapeInfo->m_body, targetShapeInfo->m_rootShape,
                    targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key, targetTriangleShape, targetChildShapeFilterData);
                if (query->m_filter)
                {
                    hknpCollisionFilter::FilterInput shapeFilterInputA = {{query->m_filterData.m_materialId,
                        query->m_filterData.m_collisionFilterInfo, query->m_filterData.m_userData}, queryShapeInfo->m_body,
                        queryShapeInfo->m_rootShape, queryShapeInfo->m_parentShape, queryShapeInfo->m_shapeKeyPath.m_key, query->m_shape};
                    hknpCollisionFilter::FilterInput shapeFilterInputB = {{targetChildShapeFilterData.m_materialId,
                        targetChildShapeFilterData.m_collisionFilterInfo, targetChildShapeFilterData.m_userData}, targetShapeInfo->m_body,
                        targetShapeInfo->m_rootShape, targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key, targetTriangleShape};
                    if (!query->m_filter->isCollisionEnabled(2, !queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                        continue;
                }
            }

            queryContext->m_dispatcher->castShape(queryContext, *query, *queryShapeInfo,
                targetTriangleShape, targetChildShapeFilterData, targetChildShapeInfo, queryToTarget,
                queryAndTargetSwapped, collector, startCollector);
            if (stopAtFirstHit && collector->hasHit())
                return;
        }
    }
}

static_assert(sizeof(hknpCollisionQueryContext) == 0x28, "query context");
static_assert(sizeof(hknpShapeCastQuery) == 0x80, "shape cast query");
static_assert(sizeof(hknpShapeQueryInfo) == 0x60, "query info");
static_assert(sizeof(hknpHeightFieldShape) == 0xf0, "height field");
static_assert(sizeof(QuadTreeNode) == 0x30, "walker stack element");
static_assert(offsetof(hknpTriangleShape, m_vertices) == 0x30, "triangle vertices");
static_assert(offsetof(hknpTriangleShape, m_planes) == 0x40, "triangle planes");
