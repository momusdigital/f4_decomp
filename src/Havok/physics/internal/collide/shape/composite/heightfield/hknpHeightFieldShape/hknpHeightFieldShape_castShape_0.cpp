#include <xmmintrin.h>
// hknpHeightFieldShape_castShape<false> (target shape not scaled): walks the height field's min/max quad tree with
// the ray extended by the query's half extents, and casts the query shape against the two triangles of every leaf cell
// the ray enters. The walker (QuadTreeWalker<false,false>) is the anonymous-namespace class of the height field unit;
// its constructor stays out of line in the game (QuadTreeWalker_0_0_ctor), everything else is written here as the game inlines it.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "types/hkGeometry.h"
#include "types/hkRefCountedProperties.h"

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionFilter;
class hknpCollisionResult;
class hknpShapeSignals;
class hknpShapeCollector;
class hknpCollisionQueryCollector;
struct hkcdVertex;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpCdBody;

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
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const = 0;
    virtual int getNumberOfFaces() const = 0;
    virtual void getFaceInfo(uint32_t, hkVector4f&, uint32_t&) const = 0;
    virtual int32_t getFaceVertices(int, const hkVector4f&, hkcdVertex*) const = 0;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, unsigned, hkVector4f&, int&) const = 0;
    virtual float calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const = 0;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, void*) const = 0;
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;
    virtual int getShapeKeys(unsigned*, int, unsigned, const GetShapeKeysConfig&) const = 0;
    virtual int getLeafShapes(const unsigned*, unsigned int, hknpShapeCollector&) const = 0;
    virtual void castRayImpl(hknpCollisionQueryCollector*, const hknpRayCastQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const = 0;
    virtual void queryPointImpl(hknpCollisionQueryCollector*, const hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const = 0;
    virtual void queryAabbImpl(hknpCollisionQueryCollector*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkAabb*) const = 0;
    virtual void queryAabbCollectorImpl(hknpCollisionQueryCollector*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const = 0;
    virtual uint32_t selectLevelOfDetail(const void*, const hknpCdBody&, const hknpCdBody&, bool) const = 0;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const = 0;
    virtual void buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry&) const = 0;
    virtual void checkConsistency() const = 0;

    unsigned short m_flags;              // 0x10
    unsigned char m_numShapeKeyBits;     // 0x12
    unsigned char m_dispatchType;        // 0x13
    float m_convexRadius;                // 0x14
    hkUlong m_userData;                  // 0x18
    hkRefCountedProperties* m_properties; // 0x20
};

static_assert(sizeof(hknpShape) == 0x30, "hknpShape is 16-byte aligned");

class hknpCompositeShape : public hknpShape
{
public:
    struct EdgeWeldingMap
    {
        unsigned m_secondaryKeyMask;
        unsigned m_secondaryKeyBits;
        hkArray<unsigned short> m_primaryKeyToIndex;
        hkArray<unsigned short> m_valueAndSecondaryKeys;
    };
    EdgeWeldingMap m_edgeWeldingMap;      // 0x28
    unsigned m_shapeTagCodecInfo;         // 0x50
};

struct hknpMinMaxQuadTree
{
    struct MinMaxLevel;
    hkArray<MinMaxLevel> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int, int, hkVector4f&, hkUint16&, hkBool32&) const = 0;
    virtual void getCoarseMinMax(int, int, int, hkVector4f&, hkVector4f&) const = 0;

    hkAabb m_aabb;                        // 0x60
    hkVector4f m_floatToIntScale;         // 0x80
    hkVector4f m_intToFloatScale;         // 0x90
    int m_intSizeX;                       // 0xa0
    int m_intSizeZ;                       // 0xa4
    int m_numBitsX;                       // 0xa8
    int m_numBitsZ;                       // 0xac
    hknpMinMaxQuadTree m_minMaxTree;      // 0xb0
    int m_minMaxTreeCoarseness;           // 0xe0
    hkBool m_includeShapeKeyInSdfContacts; // 0xe4
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT {};
template <int N> struct HeightCacheT { hkVector4f m_cache[N]; int m_numEntries; };

struct QuadTreeWalkerStackElement
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <typename TShape, typename TCache>
struct QuadCollector
{
    const TShape* m_shape;

    void collect4Heights(int x, int z, hkVector4f& heights, hkUint16& shapeTag, hkBool32& triangleFlip)
    {
        m_shape->getQuadInfoAt(x, z, heights, shapeTag, triangleFlip);
    }
};

template <typename TShape, typename TCache>
struct TriangleEvaluator : public QuadCollector<TShape, TCache>
{
    hkVector4f m_heights;
    unsigned short m_shapeTag;
    hkBool32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        this->collect4Heights(x, z, m_heights, m_shapeTag, m_triangleFlip);
    }
};
}

#define HK_NULL 0

struct hknpQueryFilterData
{
    unsigned short m_materialId;        // 0x00
    unsigned int m_collisionFilterInfo; // 0x04
    hkUlong m_userData;                 // 0x08
};

extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];   // shape key prefix masks, indexed by the number of bits already in the key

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

struct hknpCollisionQueryType
{
    enum Enum
    {
        SHAPE_CAST = 2,
    };
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;

    int m_hints;                       // 0x08
    hkSimdFloat32 m_earlyOutThreshold; // 0x10
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;   // 0x00
    hknpQueryFilterData m_filterData;      // 0x08
    uint8_t m_levelOfDetail;         // 0x18
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;    // 0x20
    hkcdRay m_ray;                         // 0x30
    hkPadSpu<float> m_accuracy;            // 0x60
    hkPadSpu<float> m_startTolerance;      // 0x64
    hkPadSpu<float> m_hitTolerance;        // 0x68
    hkPadSpu<const hknpBody*> m_body;      // 0x70
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;  // 0x00
        const hknpBody* m_body;            // 0x10
        const hknpShape* m_rootShape;      // 0x18
        const hknpShape* m_parentShape;    // 0x20
        unsigned int m_shapeKey;           // 0x28
        const hknpShape* m_shape;          // 0x30
    };

    virtual int filterBodyPairs(const void*, void*, int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData&) const = 0;
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* childShape,
        hknpQueryFilterData& filterDataInOut) const = 0;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher; // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;             // 0x08
    hknpTriangleShape* m_queryTriangle;                   // 0x10
    hknpTriangleShape* m_targetTriangle;                  // 0x18
    unsigned int m_externallyAllocatedTriangles;          // 0x20
};

template <class T>
struct RelativeShapeArray
{
    unsigned short m_size;
    unsigned short m_offset;

    __forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};

static __forceinline hkVector4f makePlane(hkVector4f ab, hkVector4f ac, const hkVector4f& a)
{
    hkVector4f plane;
    hkVector4f normal;
    normal.setCross(ab, ac);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    // Q14: Form the plane-distance products before summing the XYZ lanes.
    hkVector4f products;
    products.m_quad = _mm_mul_ps(normal.m_quad, a.m_quad);
    plane.setXYZ_W(normal, -products.horizontalAdd<3>());
    plane.mul(invLength);
    return plane;
}

class hknpTriangleShape : public hknpShape
{
public:
    __declspec(align(16)) RelativeShapeArray<hkVector4f> m_vertices;  // 0x30
    char m_convexShapeTail[12];                 // 0x34
    RelativeShapeArray<hkVector4f> m_planes;    // 0x40

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c);
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
        const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
        hknpCollisionQueryCollector*) const;
};

__forceinline void hknpTriangleShape::_setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
{
    hkVector4f ab, ac;
    ab.setSub(b, a);
    hkVector4f* verts = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();
    ac.setSub(c, a);
    const hkVector4f plane = makePlane(ab, ac, a);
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

// the walker's constructor stays out of line in the game
void QuadTreeWalker_0_0_ctor(void* walker, const hknpHeightFieldShape* shape, const hkVector4f& min, const hkVector4f& max);

namespace hknpHeightFieldShapeUtils
{
__forceinline unsigned int shapeKeyFromCoordinates(int x, int z, const hknpHeightFieldShape* shape, int index)
{
    return (z << (shape->m_numBitsX + 1)) + (x * 2) + index;
}
}

namespace
{
using namespace hknpHeightFieldShapeUtils;

template <bool TA, bool TB>
class QuadTreeWalker
{
public:
    enum ENodeEval
    {
        NODE_EVAL_INVALID = 0,
        NODE_EVAL_DESCEND,
        NODE_EVAL_LEAF,
    };

    QuadTreeWalkerStackElement m_stack[48];   // 0x000
    int m_count;                              // 0x900
    const hknpHeightFieldShape* m_shape;      // 0x908
    hkVector4f m_heights;                     // 0x910
    unsigned short m_shapeTag;                // 0x920
    hkBool32 m_triangleFlip;              // 0x924
    TriangleEvaluator<hknpHeightFieldShape, NoCacheT> m_evaluator; // 0x930

    __forceinline QuadTreeWalkerStackElement& top() { return m_stack[m_count - 1]; }

    __forceinline ENodeEval evalTop();
    __forceinline void calcNextMinMax(hkVector4f* minY, hkVector4f* maxY);
    __forceinline QuadTreeWalkerStackElement* getNextLeafExtendedRay(const hkcdRay& ray, const hkVector4f& halfExtents,
        const hkSimdFloat32& accuracy);
};

typedef QuadTreeWalker<false, false> Walker00;

template <bool TA, bool TB>
__forceinline typename QuadTreeWalker<TA, TB>::ENodeEval QuadTreeWalker<TA, TB>::evalTop()
{
    if (top().m_level == 0)
    {
        if (top().m_x < m_shape->m_intSizeX && top().m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top().m_x, top().m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return NODE_EVAL_LEAF;
        }
        return NODE_EVAL_INVALID;
    }
    return NODE_EVAL_DESCEND;
}

template <bool TA, bool TB>
__forceinline void QuadTreeWalker<TA, TB>::calcNextMinMax(hkVector4f* minY, hkVector4f* maxY)
{
    hkVector4f& minYOut = *minY;
    hkVector4f& maxYOut = *maxY;
    minYOut.setAll(top().m_aabb.m_min.getComponent<1>());
    maxYOut.setAll(top().m_aabb.m_max.getComponent<1>());
    if (top().m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
    {
        m_shape->getCoarseMinMax(top().m_level - 1, top().m_x, top().m_z, minYOut, maxYOut);
    }
}

__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4f rayInvDirection, hkAabb aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp; dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar; dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, hkAabb aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// Same lane broadcast as hkVector4f::getComponent(int), with a shared lane mask
// for the lower and upper Y bounds of each child.
__forceinline hkSimdFloat32 extractHeight(hkVector4f v, hkVector4fComparison cmp)
{
    __m128 selected = _mm_and_ps(v.m_quad, cmp.m_mask);
    selected = _mm_or_ps(selected, _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1, 0, 3, 2)));
    selected = _mm_or_ps(selected, _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2, 3, 0, 1)));
    return hkSimdFloat32::convert(selected);
}

__forceinline void sortByX(hkVector4f& a, hkVector4f& b)
{
    const hkVector4f left = a;
    const hkVector4f right = b;
    hkVector4fComparison less = left.getComponent<0>().less(right.getComponent<0>());
    a.setSelect(less, right, left);
    b.setSelect(less, left, right);
}

__forceinline void expandByExtents(const hkAabb& original, const hkVector4f& halfExtents, hkAabb& expAabb)
{
    expAabb.m_min.setSub(original.m_min, halfExtents);
    // Q14: Expand the upper corner in place.
    expAabb.m_max = original.m_max;
    expAabb.m_max.add(halfExtents);
}

// Q14: Select the upper X/Z corner of a child from the parent maximum and center.
static __forceinline __m128 selectLanes(__m128 mask, __m128 hi, const __m128& lo)
{
    return _mm_or_ps(_mm_and_ps(hi, mask), _mm_andnot_ps(mask, lo));
}

__forceinline void descendQuadTreeWithExtendedRay(QuadTreeWalkerStackElement* stack, int& count, const hkAabb& parentAabb,
    const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int level, const hkcdRay& ray,
    const hkVector4f& halfExtents, const hkSimdFloat32& accuracy)
{
    --count;

    hkVector4fComparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_XZ);
    mask[3].set(hkVector4ComparisonMask::MASK_Z);

    hkVector4f fractions[4];
    hkAabb subAabb[4];
    hkVector4f center;
    parentAabb.getCenter(center);

    for (int i = 0; i < 4; i++)
    {
        subAabb[i].m_min.setSelect(mask[i], center, parentAabb.m_min);
        subAabb[i].m_max.m_quad = selectLanes(mask[i].m_mask, parentAabb.m_max.m_quad, center.m_quad);
        hkVector4fComparison cmp;
        cmp.set(static_cast<hkVector4ComparisonMask::Mask>(hkVector4ComparisonMask::MASK_X << i));
        hkSimdFloat32 minYi = extractHeight(minY, cmp);
        subAabb[i].m_min.setComponent<1>(minYi);
        hkSimdFloat32 maxYi = extractHeight(maxY, cmp);
        subAabb[i].m_max.setComponent<1>(maxYi);

        hkAabb expAabb;
        expandByExtents(subAabb[i], halfExtents, expAabb);
        hkSimdFloat32 fraction = accuracy;
        hkBool32 hit = hkcdIntersectRayAabb(ray, expAabb, &fraction);
        fractions[i].setAll(fraction);
        fractions[i].setInt24W(hit ? i : 8);
    }

    // Visit the nearest child first by pushing the farthest hit first.
    sortByX(fractions[0], fractions[2]);
    sortByX(fractions[1], fractions[3]);
    sortByX(fractions[0], fractions[1]);
    sortByX(fractions[2], fractions[3]);
    sortByX(fractions[1], fractions[2]);

    for (unsigned int i = 0; i < 4; i++)
    {
        int index = fractions[i].getInt16W();
        if (index < 4)
        {
            QuadTreeWalkerStackElement& e = stack[count++];
            e.m_level = level;
            e.m_x = x * 2 + (((index + 1) >> 1) & 1);
            e.m_z = z * 2 + ((index >> 1) & 1);
            e.m_aabb = subAabb[index];
        }
    }
}

template <bool TA, bool TB>
__forceinline QuadTreeWalkerStackElement* QuadTreeWalker<TA, TB>::getNextLeafExtendedRay(const hkcdRay& ray, const hkVector4f& halfExtents,
    const hkSimdFloat32& accuracy)
{
    while (m_count > 0)
    {
        ENodeEval eval = evalTop();
        if (eval == NODE_EVAL_DESCEND)
        {
            hkVector4f minY, maxY;
            calcNextMinMax(&minY, &maxY);
            descendQuadTreeWithExtendedRay(m_stack, m_count, top().m_aabb, minY, maxY, top().m_x, top().m_z,
                top().m_level - 1, ray, halfExtents, accuracy);
        }
        else if (eval == NODE_EVAL_LEAF)
        {
            return &m_stack[--m_count];
        }
        else
        {
            --m_count;
        }
    }
    return HK_NULL;
}

}

// src: PC_PDB_2019 0x1414f7840
template <char TTargetIsScaled>
void hknpHeightFieldShape_castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo, const hkcdRay& rayInTargetSpace, const hkVector4f& rayHalfExtentsInTargetSpace,
    const hkcdRay& ray, const hkVector4f& rayHalfExtents, const hknpHeightFieldShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData, const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf& queryToTarget, const hkTransformf& targetToWorld, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    QuadTreeWalker<false, false> quadTreeWalker;
    {
        hkVector4f rayEndInTargetSpace;
        rayEndInTargetSpace.setAddMul(rayInTargetSpace.m_origin, rayInTargetSpace.m_direction, rayInTargetSpace.m_direction.getComponent<3>());
        hkVector4f rayMinInTargetSpace;
        rayMinInTargetSpace.setMin(rayInTargetSpace.m_origin, rayEndInTargetSpace);
        hkVector4f rayMaxInTargetSpace;
        rayMaxInTargetSpace.setMax(rayInTargetSpace.m_origin, rayEndInTargetSpace);
        rayMinInTargetSpace.sub(rayHalfExtentsInTargetSpace);
        rayMaxInTargetSpace.add(rayHalfExtentsInTargetSpace);
        QuadTreeWalker_0_0_ctor(&quadTreeWalker, targetShape, rayMinInTargetSpace, rayMaxInTargetSpace);
    }

    const bool stopAtFirstHit = (collector->m_hints & 1) != 0;
    hkVector4fComparison extractMask[4];
    extractMask[0].set(hkVector4ComparisonMask::MASK_NONE);
    extractMask[1].set(hkVector4ComparisonMask::MASK_X);
    extractMask[2].set(hkVector4ComparisonMask::MASK_Z);
    extractMask[3].set(hkVector4ComparisonMask::MASK_XZ);

    while (QuadTreeWalkerStackElement* leaf = quadTreeWalker.getNextLeafExtendedRay(ray, rayHalfExtents,
        collector->m_earlyOutThreshold))
    {
        {
            hkAabb expAabb;
            expandByExtents(leaf->m_aabb, rayHalfExtents, expAabb);
            hkSimdFloat32 fraction = collector->m_earlyOutThreshold;
            if (!hkcdIntersectRayAabb(ray, expAabb, &fraction))
            {
                continue;
            }
        }

        hkVector4f vertices[4];
        for (int v = 0; v < 4; ++v)
        {
            // Q14: Retain the unmasked minimum lanes, then insert the maximum lanes.
            hkVector4f& vertex = vertices[v];
            vertex = leaf->m_aabb.m_min;
            vertex.zeroIfTrue(extractMask[v]);
            vertex.m_quad = _mm_or_ps(_mm_and_ps(extractMask[v].m_mask, leaf->m_aabb.m_max.m_quad), vertex.m_quad);
            vertex.setComponent<1>(quadTreeWalker.m_heights.getComponent(v));
            vertex.mul(targetShape->m_intToFloatScale);
        }
        hknpQueryFilterData targetChildShapeFilterData = *targetShapeFilterData;
        const hkUint16 targetChildShapeTag = quadTreeWalker.m_shapeTag;
        hknpShapeQueryInfo targetChildShapeInfo(*targetShapeInfo);
        targetChildShapeInfo.m_parentShape = targetShape;
        for (int i = 0; i < 2; i++)
        {
            hknpTriangleShape* targetTriangleShape = queryContext->m_targetTriangle;
            targetTriangleShape->m_convexRadius = targetShape->m_convexRadius;
            if (i == 0)
            {
                targetTriangleShape->_setVertices(vertices[0], quadTreeWalker.m_triangleFlip ? vertices[3] : vertices[2], vertices[1]);
            }
            else
            {
                const hkVector4f& flipVert = quadTreeWalker.m_triangleFlip ? vertices[0] : vertices[1];
                targetTriangleShape->_setVertices(flipVert, vertices[2], vertices[3]);
            }

            // The siblings share a parent key. Start each triangle from that prefix.
            targetChildShapeInfo.m_shapeKeyPath = targetShapeInfo->m_shapeKeyPath;
            targetChildShapeInfo.m_shapeKeyPath.appendSubKey(
                hknpHeightFieldShapeUtils::shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, targetShape, i), targetShape->m_numShapeKeyBits);

            if (queryContext->m_shapeTagCodec)
            {
                const hknpShapeTagCodec* codec = queryContext->m_shapeTagCodec;
                codec->decode(targetChildShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                    targetShapeInfo->m_body, targetShapeInfo->m_rootShape, targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key,
                    targetTriangleShape, targetChildShapeFilterData);
                if (query->m_filter)
                {
                    hknpCollisionFilter::FilterInput shapeFilterInputA = {{query->m_filterData.m_materialId,
                        query->m_filterData.m_collisionFilterInfo, query->m_filterData.m_userData}, queryShapeInfo->m_body,
                        queryShapeInfo->m_rootShape, queryShapeInfo->m_parentShape, queryShapeInfo->m_shapeKeyPath.m_key, query->m_shape};
                    hknpCollisionFilter::FilterInput shapeFilterInputB = {{targetChildShapeFilterData.m_materialId,
                        targetChildShapeFilterData.m_collisionFilterInfo, targetChildShapeFilterData.m_userData}, targetShapeInfo->m_body,
                        targetShapeInfo->m_rootShape, targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key, targetTriangleShape};
                    if (!query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                    {
                        continue;
                    }
                }
            }
            queryContext->m_dispatcher->castShape(queryContext, *query, *queryShapeInfo, targetTriangleShape,
                targetChildShapeFilterData, targetChildShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
            if (stopAtFirstHit && collector->hasHit())
            {
                return;
            }
        }
    }
}

template void hknpHeightFieldShape_castShape<false>(hknpCollisionQueryContext*, const hknpShapeCastQuery*,
    const hknpShapeQueryInfo*, const hkcdRay&, const hkVector4f&, const hkcdRay&, const hkVector4f&, const hknpHeightFieldShape*,
    const hknpQueryFilterData*, const hknpShapeQueryInfo*, const hkTransformf&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

#include <stddef.h>
static_assert(sizeof(hknpHeightFieldShape) == 0xf0, "height field shape");
static_assert(offsetof(hknpHeightFieldShape, m_includeShapeKeyInSdfContacts) == 0xe4, "SDF options");
static_assert(sizeof(hknpShapeCastQuery) == 0x80, "cast query");
static_assert(sizeof(hknpShapeQueryInfo) == 0x60, "query info");
static_assert(offsetof(hknpCollisionQueryContext, m_dispatcher) == 0, "m_dispatcher");
static_assert(offsetof(hknpCollisionQueryContext, m_shapeTagCodec) == 8, "m_shapeTagCodec");
static_assert(offsetof(hknpCollisionQueryContext, m_queryTriangle) == 16, "m_queryTriangle");
static_assert(offsetof(hknpCollisionQueryContext, m_targetTriangle) == 24, "m_targetTriangle");
static_assert(offsetof(hknpShapeQueryInfo, m_body) == 0, "m_body");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeKeyPath) == 24, "m_shapeKeyPath");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeToWorld) == 32, "m_shapeToWorld");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeConvexRadius) == 48, "m_shapeConvexRadius");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeIsScaled) == 52, "m_shapeIsScaled");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeScaleMode) == 56, "m_shapeScaleMode");
static_assert(offsetof(hknpTriangleShape, m_vertices) == 48, "m_vertices");
static_assert(offsetof(hknpTriangleShape, m_planes) == 64, "m_planes");
static_assert(offsetof(Walker00, m_count) == 2304, "m_count");
static_assert(offsetof(Walker00, m_shape) == 2312, "m_shape");
static_assert(offsetof(Walker00, m_heights) == 2320, "m_heights");
static_assert(offsetof(Walker00, m_shapeTag) == 2336, "m_shapeTag");
static_assert(offsetof(Walker00, m_triangleFlip) == 2340, "m_triangleFlip");
static_assert(offsetof(Walker00, m_evaluator) == 2352, "m_evaluator");
static_assert(sizeof(QuadTreeWalkerStackElement)==48,"stack element");
static_assert(offsetof(RelativeShapeArray<hkVector4f>, m_offset) == 2, "relative offset");
