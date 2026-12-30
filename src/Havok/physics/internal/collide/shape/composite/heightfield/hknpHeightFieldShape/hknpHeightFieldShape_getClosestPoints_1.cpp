#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpSparseCompactMap.h"
#include "types/hknpBodyIdPair.h"

// Local and helper names are ours where the debug symbols and Havok SDK give no name.
// Q14: Force the walker, triangle, projection and query helpers inline to keep the original call sites.
struct hknpShapeKeyMask;
struct hknpQueryFilterData {
    // Q14: Initialize all three filter fields in the initializer list.
    __forceinline hknpQueryFilterData()
        : m_materialId(hknpMaterialId::InvalidValue), m_collisionFilterInfo(0), m_userData(0) {}
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
namespace hknpCollisionQueryType {
enum Enum { CLOSEST_POINTS = 4 };
}
struct hknpCollisionResult {
    struct BodyInfo {
        // Q14: Initialize the material first and reset the body ID through its value field.
        __forceinline BodyInfo() : m_shapeMaterialId(hknpMaterialId::InvalidValue) {
            m_bodyId.m_value = hknpBodyId::InvalidValue;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    // Q14: Initialize the scalar fields in the list and clear the two vectors in the body.
    __forceinline explicit hknpCollisionResult(hknpCollisionQueryType::Enum type)
        : m_fraction(3.40282e38f), m_queryType(type), m_hitResult(0) {
        m_position.setZero();
        m_normal.setZero();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
    __forceinline const hkSimdFloat32 &getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
struct hknpShapeKeyPath {
    unsigned getKey() const { return m_key; }
    __forceinline void appendSubKey(unsigned subKey, hkUint8 numBits) {
        // Q14: Save the old length for the byte shift count. Index the mask with m_size before updating it.
        const int oldSize = m_size;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - hkUint8(oldSize + numBits))) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo &other) {
        // Q14: Copy the body and parent wrappers. Read the root and scale mode by value and copy the transform via ref().
        m_body = other.m_body;
        m_rootShape = other.m_rootShape.val();
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld.ref() = other.m_shapeToWorld.val();
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode.val();
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled;
    hkPadSpu<unsigned> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject {
  public:
    enum Type : int;
    hkEnum<Type, hkUint8> m_type;
    struct FilterInput {
        __forceinline FilterInput() {}
        hknpQueryFilterData m_filterData;
        const hknpBody *m_body;
        const hknpShape *m_rootShape;
        const hknpShape *m_parentShape;
        unsigned m_shapeKey;
        const hknpShape *m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type, bool swapped, const FilterInput &a,
                                    const FilterInput &b) const;
};
class hknpShapeTagCodec : public hkReferencedObject {
  public:
    enum Type : int;
    hkEnum<Type, hkUint8> m_type;
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                           hknpQueryFilterData *) const;
    virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type, const hknpBody *body,
                        const hknpShape *root, const hknpShape *parent, unsigned key, const hknpShape *child,
                        hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
    const class hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpAabbQuery;
struct hknpShapeCollector;
namespace hkcdGsk {
GetClosestPointStatus getClosestPoint(const hkcdVertex *, int, const hkcdVertex *, int, const GetClosestPointInput &,
                                      Cache *__restrict, GetClosestPointOutput &);
} // namespace hkcdGsk

template <class T>
class hkBlockStream {
  public:
    class Writer;
};
struct hknpMinMaxQuadTree {
    struct MinMaxLevel;
    hkArray<MinMaxLevel> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier, m_invMultiplier;
};
class hknpCompositeShape : public hknpShape {
    // Continue the base shape's virtual interface after getSupportingFace.
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(hknpCollisionQueryContext *, const class hknpRayCastQuery &, const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, class hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &, const hknpQueryFilterData &,
                                const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned> *,
                               hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *,
                               hkAabb *) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
    virtual void checkConsistency() const;
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape {
  public:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

static __forceinline void setTriangleVertices(hknpTriangleShape *triangle, const hkVector4f &a, const hkVector4f &b,
                                              const hkVector4f &c) {
    // Q14: Get the triangle storage through the vertex and plane accessors.
    hkcdVertex *vertices = const_cast<hkcdVertex *>(triangle->getVertices().begin());
    hkVector4f *planes = const_cast<hkVector4f *>(triangle->getPlanes());

    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);

    // Q14: Compute the inverse normal length before the plane offset.
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0].m_quad = a.m_quad;
    vertices[1].m_quad = b.m_quad;
    vertices[2].m_quad = c.m_quad;
    vertices[3].m_quad = a.m_quad;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
}

struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};
__forceinline void rayCastFindStartCell(QuadTreeWalkerStackElement &startOut,
                                        const hkVector4f &from,
                                        const hkVector4f &to, int sizeX,
                                        int sizeZ, float minHeight,
                                        float maxHeight) {
  int x1 = hkMath::clamp(int(from(0)), 0, sizeX - 1);
  int z1 = hkMath::clamp(int(from(2)), 0, sizeZ - 1);
  int x2 = hkMath::clamp(int(to(0)), 0, sizeX - 1);
  int z2 = hkMath::clamp(int(to(2)), 0, sizeZ - 1);
  unsigned leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
  unsigned leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
  int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
  x1 >>= level;
  z1 >>= level;
  int gridSize = 1 << level;
  startOut.m_level = level;
  startOut.m_x = x1;
  startOut.m_z = z1;
  startOut.m_aabb.m_min.set(float(x1 * gridSize), minHeight, float(z1 * gridSize),
                     0.f);
  startOut.m_aabb.m_max.set(float((x1 + 1) * gridSize), maxHeight,
                     float((z1 + 1) * gridSize), 0.f);
}
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
    // Q14: Copy both inputs, broadcast right X first and select directly into the two destinations.
    hkVector4f left = a;
    hkVector4f right = b;
    hkVector4f ax, bx;
    bx.setBroadcast<0>(right);
    ax.setBroadcast<0>(left);
    hkVector4fComparison mask = ax.less(bx);
    a.setSelect(mask, right, left);
    b.setSelect(mask, left, right);
}
static __forceinline void sortByX(hkVector4f *values) {
    orderByX(values[0], values[2]);
    orderByX(values[1], values[3]);
    orderByX(values[0], values[1]);
    orderByX(values[2], values[3]);
    orderByX(values[1], values[2]);
}
template <int Mode>
static __forceinline void
descendQuadTreeWithClosestPoint(QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
                                const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
                                const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
                                const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
                                const hkTransformf &heightfieldToWorld) {
    --stackSize;
    hkVector4f distSquared[4];
    hkAabb subAabb[4];
    hkVector4f center;
    // Q14: Get the center before setting the masks.
    aabb.getCenter(center);
    hkVector4fComparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_XZ);
    mask[3].set(hkVector4ComparisonMask::MASK_Z);
    for (int i = 0; i < 4; ++i) {
        // Q14: Read the mask at each select and scale the stored bounds into a separate box.
        subAabb[i].m_min.setSelect(mask[i], center, aabb.m_min);
        subAabb[i].m_max.setSelect(mask[i], aabb.m_max, center);
        subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
        subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
        hkAabb scaledAabb;
        scaledAabb.m_min.setMul(intToFloatScale, subAabb[i].m_min);
        scaledAabb.m_max.setMul(intToFloatScale, subAabb[i].m_max);
        hkAabb worldAabb;
        // Q14: Only the Mode 1 arm runs here. The other arm is inferred and the compiler removes it. Dropping it breaks the match.
        if (Mode)
            hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, worldAabb);
        else
            worldAabb = scaledAabb;
        // Q14: Use a separate expanded box and clamp the upper bound first.
        hkAabb expanded;
        expanded.m_min.setSub(worldAabb.m_min, cvxHalfExtent);
        expanded.m_max.setAdd(worldAabb.m_max, cvxHalfExtent);
        hkVector4f nearest;
        nearest.setMin(expanded.m_max, cvxCenter);
        nearest.setMax(expanded.m_min, nearest);
        nearest.sub(cvxCenter);
        distSquared[i].setAll(nearest.lengthSquared<3>());
        distSquared[i].setInt24W(i);
    }
    // Push the nearest child last so the next pop visits it first.
    sortByX(distSquared);
    for (int i = 0; i < 4; ++i) {
        hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
        if (distSq > maxSquaredDist)
            continue;
        int index = distSquared[i].getInt16W();
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        distSq.store<1>(&newElement.m_minSquaredDist);
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
        newElement.m_z = 2 * z + ((index >> 1) & 1);
        newElement.m_aabb = subAabb[index];
    }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
namespace {
template <int Mode, int Cache>
struct QuadTreeWalker {
    __forceinline QuadTreeWalkerStackElement *getNextLeafClosestPoint(const hknpCollisionQueryCollector &,
                                                                      const hkVector4f &, const hkVector4f &,
                                                                      const hkVector4f &, const hkTransformf &);
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape *m_shape;
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_flip;
    } m_quad;
    struct QuadCollector {
        const hknpHeightFieldShape *shape;
        QuadInfo quad;
        inline const QuadInfo &get(int x, int z) {
            shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
            return quad;
        }
    } m_collector;
};

template <>
__forceinline QuadTreeWalkerStackElement *QuadTreeWalker<1, 0>::getNextLeafClosestPoint(
    const hknpCollisionQueryCollector &collector, const hkVector4f &halfExtent, const hkVector4f &center,
    const hkVector4f &intToFloatScale, const hkTransformf &heightfieldToWorld) {
    while (m_stackSize) {
        const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
        // Q14: Save the level here and read the parent again after getMinMax.
        const int currentLevel = node.m_level;
        if (!currentLevel) {
            if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
                const QuadTreeWalkerStackElement &leaf = (m_stack + m_stackSize)[-1];
                const QuadInfo &quad = m_collector.get(leaf.m_x, leaf.m_z);
                const hkUint16 shapeTag = quad.m_shapeTag;
                --m_stackSize;
                m_quad.m_heights = quad.m_heights;
                m_quad.m_shapeTag = shapeTag;
                m_quad.m_flip = quad.m_flip;
                return &m_stack[m_stackSize];
            }
            --m_stackSize;
        } else {
            hkSimdFloat32 maxDistance;
            maxDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), collector.getEarlyOutThreshold());
            maxDistance.mul(maxDistance);
            hkSimdFloat32 distance;
            distance.load<1>(&m_stack[m_stackSize - 1].m_minSquaredDist);
            if (distance > maxDistance) {
                --m_stackSize;
                continue;
            }
            hkVector4f maxY, minY;
            minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
            maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
            const int level = currentLevel - 1;
            if (level >= m_shape->m_minMaxTreeCoarseness)
                m_shape->getMinMax(level, node.m_x, node.m_z, &minY, &maxY);
            const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
            const int nextLevel = parent.m_level - 1;
            hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
                m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z, nextLevel,
                maxDistance, halfExtent, center, intToFloatScale, heightfieldToWorld);
        }
    }
    return 0;
}
} // namespace

// Q14: Keep the walker constructor visible to the traversal.
// src: PC_PDB_2019 0x1414f8660 (walker constructor)
// @f4-second-body 0x1414f8660
QuadTreeWalker<1, 0> *QuadTreeWalker_1_0_ctor(QuadTreeWalker<1, 0> *walker, const hknpHeightFieldShape *__restrict shape,
                                   const hkVector4f &posA, const hkVector4f &posB) {
    walker->m_collector.shape = shape;
    hkVector4f lo, hi;
    walker->m_shape = shape;
    lo.setMul(walker->m_shape->m_aabb.m_min, shape->m_floatToIntScale);
    hi.setMul(walker->m_shape->m_aabb.m_max, shape->m_floatToIntScale);
    hknpHeightFieldShapeUtils::rayCastFindStartCell(
        walker->m_stack[0], posA, posB, walker->m_shape->m_intSizeX, walker->m_shape->m_intSizeZ,
        lo.getComponent<1>().getReal(), hi.getComponent<1>().getReal());
    walker->m_stack[0].m_minSquaredDist = 0.0f;
    walker->m_stackSize = 1;
    return walker;
}

// Q14: Group the three edge projections, comparisons and final subtraction in this helper.
static __forceinline void projectOntoEdges(hkVector4fParameter x, hkVector4fParameter ax, hkVector4fParameter bx,
                                         hkVector4fParameter cx, hkVector4fParameter ab, hkVector4fParameter bc,
                                         hkVector4fParameter ca, hkVector4fParameter sols, hkVector4f &point) {
    hkVector4f minProj;
    hkVector4f prj0, prj1, prj2;
    prj0.setSubMul(ax, ab, sols.getComponent<0>());
    prj1.setSubMul(bx, bc, sols.getComponent<1>());
    prj2.setSubMul(cx, ca, sols.getComponent<2>());
    hkVector4f delta;
    // Q14: Measure B before A and save their winner before comparing with C.
    const hkSimdFloat32 distB = prj1.lengthSquared<3>();
    const hkSimdFloat32 distA = prj0.lengthSquared<3>();
    const hkVector4fComparison maskAB = distA.less(distB);
    delta.setSelect(maskAB, prj0, prj1);
    const hkVector4fComparison maskC = delta.lengthSquared<3>().less(prj2.lengthSquared<3>());
    minProj.setSelect(maskC, delta, prj2);
    point.setSub(x, minProj);
}

// Point against triangle, from hknpConvexShapeUtil::getClosestPointsToTriangleWithScale (0x1414facd0).

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistancePointTriangle.inl
static __forceinline hkBool32 hkcdPointTriangleProject(hkVector4fParameter x, hkVector4fParameter a,
                                                       hkVector4fParameter b, hkVector4fParameter c,
                                                       hkVector4f *__restrict projectionOut,
                                                       hkVector4f *__restrict triangleNormalOut = 0) {
    hkVector4f loBounds;
    loBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f hiBounds;
    hiBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    hkVector4f ab;
    ab.setSub(b, a);
    hkVector4f bc;
    bc.setSub(c, b);
    hkVector4f ca;
    ca.setSub(a, c);

    hkVector4f ax;
    ax.setSub(x, a);
    hkVector4f bx;
    bx.setSub(x, b);
    hkVector4f cx;
    cx.setSub(x, c);

    hkVector4f n;
    n.setCross(ab, bc);

    hkVector4f cab;
    cab.setCross(ab, ax);
    hkVector4f cbc;
    cbc.setCross(bc, bx);
    hkVector4f cca;
    cca.setCross(ca, cx);

    hkVector4f signs;
    hkVector4fUtil::dot3_3vs3(n, cab, n, cbc, n, cca, signs);

    hkBool32 isInside;
    if (signs.greater(loBounds).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 sol;
        // Q14: Pass the squared normal length directly to the division.
        sol.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(n.dot<3>(ax), n.lengthSquared<3>());
        projectionOut->setSubMul(x, n, sol);
        isInside = true;
    } else {
        isInside = false;
        hkVector4f dens;
        // Q14: Put the squared edges in matrix rows and sum the columns.
        hkVector4f aa, bb, cc;
        aa.setMul(ab, ab);
        bb.setMul(bc, bc);
        cc.setMul(ca, ca);
        hkMatrix3f squared;
        squared.setRows(aa, bb, cc);
        dens.setAdd(squared.getColumn<0>(), squared.getColumn<1>());
        dens.add(squared.getColumn<2>());
        hkVector4f nums;
        hkVector4fUtil::dot3_3vs3(ab, ax, bc, bx, ca, cx, nums);
        hkVector4f sols;
        sols.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nums, dens);
        sols.setClamped(sols, loBounds, hiBounds);

        projectOntoEdges(x, ax, bx, cx, ab, bc, ca, sols, *projectionOut);
    }

    if (triangleNormalOut)
        *triangleNormalOut = n;
    return isInside;
}

// Q14: Group the sphere center transform and projection in a helper.
static __forceinline void projectSphereCenter(const hkcdVertex &queryVertex, const hkcdVertex *targetVertices,
                                             const hkTransformf &queryToTarget, hkVector4f &center, hkVector4f &closest) {
    center._setTransformedPos(queryToTarget, queryVertex);
    hkcdPointTriangleProject(center, targetVertices[0], targetVertices[1], targetVertices[2], &closest);
}

// Q14: Normalize the direction and subtract the radii in a separate helper.
static __forceinline hkSimdFloat32 sphereSeparation(hkVector4f &center, hkVector4fParameter closest,
                                                     hkSimdFloat32Parameter sumRadii) {
    center.sub(closest);
    return center.normalizeWithLength<3>() - sumRadii;
}

// src: PC_PDB_2019 0x140067f60 (parameters and locals)
static __forceinline bool getClosestPoints(const hkcdVertex *queryVertices, int numQueryVertices, hkReal queryRadius,
                                           const hkcdVertex *targetVertices, int numTargetVertices, hkReal targetRadius,
                                           const hkTransformf &queryToTarget, hkSimdFloat32 *distance,
                                           hkVector4f *__restrict normal, hkVector4f *__restrict pointOnTarget) {
    // Q14: Convert the target radius first and accumulate the sum in the query radius vector.
    const hkSimdFloat32 radiusB = hkSimdFloat32::fromFloat(targetRadius);
    hkSimdFloat32 sumRadii = hkSimdFloat32::fromFloat(queryRadius);
    sumRadii.add(radiusB);
    if (numQueryVertices == 1 && numTargetVertices == 3) {
        hkVector4f center, closest;
        projectSphereCenter(queryVertices[0], targetVertices, queryToTarget, center, closest);
        // Q14: Reuse the center for the direction. Write the point and normal before the distance.
        const hkSimdFloat32 separation = sphereSeparation(center, closest, sumRadii);
        if (separation.isLess(*distance)) {
            pointOnTarget->setAddMul(closest, center, radiusB);
            *normal = center;
            *distance = separation;
            return true;
        }
        return false;
    }
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = queryToTarget;
    hkcdGsk::Cache cache;
    // src: Havok 2014.1 SDK, hkcdGskData.h, Cache::init
    union VertexIds {
        hkUint8 bytes[4];
        hkUint32 word;
    };
    reinterpret_cast<VertexIds *>(&cache.m_vertexIds)->word = 0;
    cache.m_dimAb = (1 << 6) | 1;
    hkcdGsk::GetClosestPointOutput output;
    hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(targetVertices, numTargetVertices, queryVertices,
                                                                     numQueryVertices, input, &cache, output);
    const hkSimdFloat32 separation = output.m_distance - sumRadii;
    if (status <= hkcdGsk::STATUS_OK_FLAG && separation.isLess(*distance)) {
        pointOnTarget->setSubMul(output.m_pointAinA, output.m_normalInA, radiusB);
        *distance = separation;
        normal->setNeg<4>(output.m_normalInA);
        return true;
    }
    return false;
}

// Local name for the common result fields.
static __forceinline void setBodyInfo(hknpCollisionResult::BodyInfo &out, const hknpShapeQueryInfo &shape,
                                      const hknpQueryFilterData &filter) {
    // Q14: Save the body ID, write the key through ref() and copy the material handle as a unit.
    const hknpBodyId id = shape.m_body.val() ? shape.m_body->m_id : hknpBodyId(0x7fffffff);
    out.m_bodyId = id;
    out.m_shapeKey.ref() = shape.m_shapeKeyPath.getKey();
    out.m_shapeMaterialId = filter.m_materialId;
    out.m_shapeCollisionFilterInfo = filter.m_collisionFilterInfo;
    out.m_shapeUserData = filter.m_userData;
}

// src: Havok SDK hkMath::quadReciprocalSquareRoot, as in 0x14164f9a0.
template <bool Inverse>
static __forceinline hkSimdFloat32 refineLength(hkSimdFloat32Parameter distanceSq, const hkSingleFloat32 &e) {
    const hkSingleFloat32 he = _mm_mul_ps(*reinterpret_cast<const hkSingleFloat32 *>(hkMath::hkSse_floatHalf), e);
    const hkSingleFloat32 ree = _mm_mul_ps(_mm_mul_ps(distanceSq.m_real, e), e);
    const hkSingleFloat32 inv = _mm_mul_ps(he, _mm_sub_ps(*reinterpret_cast<const hkSingleFloat32 *>(hkMath::hkSse_floatThree), ree));
    hkSimdFloat32 value = hkSimdFloat32::convert(inv);
    if (!Inverse)
        value.mul(distanceSq);
    value.zeroIfTrue(distanceSq.lessEqualZero());
    return value;
}

// Q14: Return the scaled point from a helper that reads the scale and offset from the shape.
static __forceinline hkVector4f scaleVertex(hkVector4fParameter vertex, const hknpShapeQueryInfo &info) {
    hkVector4f scaled;
    scaled.setMul(info.m_shapeScale, vertex);
    scaled.add(info.m_shapeScaleOffset);
    return scaled;
}

// src: PC_PDB_2019 0x1414facd0 (parameters, locals and inline list)
static __forceinline bool
getClosestPointsToTriangleWithScale(const hkcdVertex &queryShapeVertex, const hknpQueryFilterData &queryShapeFilterData,
                                    const hknpShapeQueryInfo &queryShapeInfo, const hkcdVertex *targetShapeVertices,
                                    const hknpQueryFilterData &targetShapeFilterData,
                                    const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                                    hknpCollisionQueryCollector *__restrict collector) {
    // Q14: Scale the query point in place.
    hkVector4f scaledQueryVertex = queryShapeVertex;
    if (queryShapeInfo.m_shapeIsScaled) {
        scaledQueryVertex.mul(queryShapeInfo.m_shapeScale);
        scaledQueryVertex.add(queryShapeInfo.m_shapeScaleOffset);
        scaledQueryVertex.setXYZ_W(scaledQueryVertex, queryShapeVertex);
    }

    // Q14: Default-construct the three vertices explicitly and bind each source inside the loop.
    hkcdVertex scaledTargetVertices[3] = {hkcdVertex(), hkcdVertex(), hkcdVertex()};
    if (targetShapeInfo.m_shapeIsScaled) {
        for (int i = 0; i < 3; ++i) {
            const hkcdVertex &source = targetShapeVertices[i];
            const hkVector4f scaledTargetVertex = scaleVertex(source, targetShapeInfo);
            scaledTargetVertices[i].setXYZ_W(scaledTargetVertex, source);
        }
        targetShapeVertices = scaledTargetVertices;
    }

    hkVector4f positionInShape;
    positionInShape._setTransformedPos(queryToTarget, scaledQueryVertex);
    hkVector4f pointOnTarget;
    hkcdPointTriangleProject(positionInShape, targetShapeVertices[0], targetShapeVertices[1], targetShapeVertices[2],
                             &pointOnTarget);
    hkVector4f dir;
    dir.setSub(positionInShape, pointOnTarget);
    const hkSimdFloat32 distanceSq = dir.lengthSquared<3>();
    // Q14: Copy the threshold and compare against its square with isLess.
    const hkSimdFloat32 threshold = collector->getEarlyOutThreshold();
    if (distanceSq.isLess(threshold * threshold)) {
        hknpCollisionResult hit(hknpCollisionQueryType::CLOSEST_POINTS);
        // Q14: Keep separate inverse square root estimates for the direction and distance refinements.
        hkSimdFloat32 selfNonZero = distanceSq;
        const hkSingleFloat32 e = selfNonZero.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>().m_real;
        dir.mul(refineLength<true>(selfNonZero, e));
        const hkSingleFloat32 lengthSeed = distanceSq.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>().m_real;
        // Q14: Store one lane of the refined distance.
        refineLength<false>(distanceSq, lengthSeed).store<1>(&hit.m_fraction.ref());
        // Q14: Bind the transform once for the point and normal.
        const hkTransformf &toWorld = *targetShapeInfo.m_shapeToWorld;
        hit.m_position._setTransformedPos(toWorld, pointOnTarget);
        hit.m_normal._setRotatedDir(toWorld.getRotation(), dir);

        setBodyInfo(hit.m_queryBodyInfo, queryShapeInfo, queryShapeFilterData);
        setBodyInfo(hit.m_hitBodyInfo, targetShapeInfo, targetShapeFilterData);
        collector->addHit(hit);
    }
    // The standalone point helper also returns false after reporting a hit.
    return false;
}

// Q14: Give the query loop its own helper and keep the target loop in the caller.
static __forceinline void scaleVertices(hkcdVertex *scaled, const hkcdVertex *vertices, int count,
                                        const hknpShapeQueryInfo &info) {
    const hkVector4f &scale = info.m_shapeScale;
    for (int i = 0; i < count; ++i) {
        hkVector4f vertex;
        const hkcdVertex &source = vertices[i];
        vertex.setMul(scale, source);
        vertex.add(info.m_shapeScaleOffset);
        scaled[i].setXYZ_W(vertex, source);
    }
}

// src: PC_PDB_2019 0x140068530 (parameters and locals)
static __forceinline bool
getClosestPointsWithScale(const hkcdVertex *queryShapeVertices, int numQueryShapeVertices,
                          const hknpQueryFilterData &queryShapeFilterData, const hknpShapeQueryInfo &queryShapeInfo,
                          const hkcdVertex *targetShapeVertices, int numTargetShapeVertices,
                          const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                          const hkTransformf &queryToTarget, hknpCollisionQueryCollector *__restrict collector) {
    // Q14: Bind only the query scale outside the loop. Bind each source inside its loop and add the offset in place.
    if (queryShapeInfo.m_shapeIsScaled) {
        hkcdVertex *scaled = hkAllocateStack<hkcdVertex>(numQueryShapeVertices);
        scaleVertices(scaled, queryShapeVertices, numQueryShapeVertices, queryShapeInfo);
        queryShapeVertices = scaled;
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        hkcdVertex *scaled = hkAllocateStack<hkcdVertex>(numTargetShapeVertices);
        for (int i = 0; i < numTargetShapeVertices; ++i) {
            hkVector4f vertex;
            const hkcdVertex &source = targetShapeVertices[i];
            vertex.setMul(targetShapeInfo.m_shapeScale, source);
            vertex.add(targetShapeInfo.m_shapeScaleOffset);
            scaled[i].setXYZ_W(vertex, source);
        }
        targetShapeVertices = scaled;
    }

    hkSimdFloat32 distance = collector->getEarlyOutThreshold();
    // Q14: Clear both outputs before choosing the projection or GSK path.
    hkVector4f normal, position;
    normal.setZero();
    position.setZero();
    const bool hit = getClosestPoints(queryShapeVertices, numQueryShapeVertices, queryShapeInfo.m_shapeConvexRadius,
                                      targetShapeVertices, numTargetShapeVertices, targetShapeInfo.m_shapeConvexRadius,
                                      queryToTarget, &distance, &normal, &position);

    if (targetShapeInfo.m_shapeIsScaled)
        hkDeallocateStack(const_cast<hkcdVertex *>(targetShapeVertices), numTargetShapeVertices);
    if (queryShapeInfo.m_shapeIsScaled)
        hkDeallocateStack(const_cast<hkcdVertex *>(queryShapeVertices), numQueryShapeVertices);

    if (hit) {
        hknpCollisionResult collisionResult(hknpCollisionQueryType::CLOSEST_POINTS);
        collisionResult.m_fraction = distance.getReal();
        // Q14: Rotate into a local and read the transform directly for translation and the normal.
        hkVector4f rotated;
        rotated._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), position);
        collisionResult.m_position.setAdd(rotated, targetShapeInfo.m_shapeToWorld->getTranslation());
        collisionResult.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);

        setBodyInfo(collisionResult.m_queryBodyInfo, queryShapeInfo, queryShapeFilterData);
        setBodyInfo(collisionResult.m_hitBodyInfo, targetShapeInfo, targetShapeFilterData);
        collector->addHit(collisionResult);
        return true;
    }
    return false;
}

template <int Mode>
void hknpHeightFieldShape_getClosestPoints(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                           const hknpShapeQueryInfo &queryShapeInfo, const hkVector4f &queryCenter,
                                           const hkVector4f &queryHalfExtents, const hknpHeightFieldShape *targetShape,
                                           const hknpQueryFilterData &targetShapeFilterData,
                                           const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);

// src: PC_PDB_2019 0x1414ee1f0
template <>
void hknpHeightFieldShape_getClosestPoints<1>(
    hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hkVector4f &queryCenter, const hkVector4f &queryHalfExtents,
    const hknpHeightFieldShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
    // Q14: Use the convex flag accessor and build the walker extent in lane order.
    const hknpShape *shape = query.m_shape;
    const hknpConvexShape *queryShape =
        shape->getFlags().anyIsSet(hknpShape::IS_CONVEX_SHAPE) ? static_cast<const hknpConvexShape *>(shape) : 0;
    QuadTreeWalker<1, 0> quadTreeWalker;
    {
        hkVector4f m;
        m.m_quad = _mm_setr_ps(float(targetShape->m_intSizeX), 0.f, float(targetShape->m_intSizeZ), 0.f);
        QuadTreeWalker_1_0_ctor(&quadTreeWalker, targetShape, hkVector4f::getZero(), m);
    }
    hkVector4f intToFloatScale = targetShape->m_intToFloatScale;
    if (targetShapeInfo.m_shapeIsScaled)
        intToFloatScale.mul(targetShapeInfo.m_shapeScale);
    const bool queryIsPoint = queryHalfExtents.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    hkVector4fComparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_Z);
    mask[3].set(hkVector4ComparisonMask::MASK_XZ);

    // Q14: Reuse one corner vector across leaves.
    hkVector4f vertex;
    while (const QuadTreeWalkerStackElement *leaf = quadTreeWalker.getNextLeafClosestPoint(
               *collector, queryHalfExtents, queryCenter, intToFloatScale, *targetShapeInfo.m_shapeToWorld)) {
        // Q14: Name the corner mask and set the height locally before storing the scaled vertex.
        hkcdVertex vertices[4];
        for (int v = 0; v < 4; ++v) {
            const hkVector4fComparison cornerMask = mask[v];
            vertex.setSelect(cornerMask, leaf->m_aabb.m_max, leaf->m_aabb.m_min);
            vertex.setComponent<1>(quadTreeWalker.m_quad.m_heights.getComponent(v));
            vertices[v].setMul(vertex, targetShape->m_intToFloatScale);
        }
        const hkUint16 targetShapeTag = quadTreeWalker.m_quad.m_shapeTag;
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        hknpCollisionFilter::FilterInput shapeFilterInputB;
        hknpShapeQueryInfo targetChildShapeInfo(targetShapeInfo);
        targetChildShapeInfo.m_parentShape = targetShape;

        // Q14: Copy each filter record as a whole and read vertex zero through begin() on both paths.
        // Q14: Copy the diagonal vertex by value and give each triangle its own filter flag.
        {
            unsigned key = (leaf->m_z << (targetShape->m_numBitsX + 1)) + 2 * leaf->m_x;
            targetChildShapeInfo.m_shapeKeyPath.appendSubKey(key, targetShape->m_numShapeKeyBits);
            hknpTriangleShape *targetTriangle = queryContext->m_targetTriangle;
            const hkVector4f flipVert = quadTreeWalker.m_quad.m_flip ? vertices[3] : vertices[2];
            setTriangleVertices(targetTriangle, vertices[0], flipVert, vertices[1]);
            targetTriangle->m_convexRadius = targetShape->m_convexRadius;
            hknpQueryFilterData targetChildShapeFilterData = targetShapeFilterData;
            bool enabled = true;
            if (queryContext->m_shapeTagCodec) {
                queryContext->m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::CLOSEST_POINTS,
                                                      targetShapeInfo.m_body, targetShapeInfo.m_rootShape, targetShape,
                                                      targetChildShapeInfo.m_shapeKeyPath.getKey(), targetTriangle,
                                                      &targetChildShapeFilterData);
                if (query.m_filter.val()) {
                    shapeFilterInputA.m_filterData = query.m_filterData;
                    shapeFilterInputA.m_body = queryShapeInfo.m_body;
                    shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
                    shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
                    shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.getKey();
                    shapeFilterInputA.m_shape = queryShape;
                    shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                    shapeFilterInputB.m_body = targetShapeInfo.m_body;
                    shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                    shapeFilterInputB.m_parentShape = targetShape;
                    shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
                    shapeFilterInputB.m_shape = targetTriangle;
                    enabled = query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CLOSEST_POINTS,
                                                                 !queryAndTargetSwapped, shapeFilterInputA,
                                                                 shapeFilterInputB);
                }
            }
            if (enabled) {
                if (queryIsPoint)
                    getClosestPointsToTriangleWithScale(queryShape->getVertices().begin()[0], query.m_filterData,
                                                        queryShapeInfo, targetTriangle->getVertices().begin(),
                                                        targetChildShapeFilterData, targetChildShapeInfo, queryToTarget,
                                                        collector);
                else
                    getClosestPointsWithScale(queryShape->getVertices().begin(), queryShape->getVertices().m_size,
                                              query.m_filterData, queryShapeInfo, targetTriangle->getVertices().begin(),
                                              targetTriangle->getVertices().m_size, targetChildShapeFilterData,
                                              targetChildShapeInfo, queryToTarget, collector);
            }
        }

        // Q14: Restore the parent key before appending the second triangle.
        {
            targetChildShapeInfo.m_shapeKeyPath = targetShapeInfo.m_shapeKeyPath;
            unsigned key = (leaf->m_z << (targetShape->m_numBitsX + 1)) + 2 * leaf->m_x + 1;
            targetChildShapeInfo.m_shapeKeyPath.appendSubKey(key, targetShape->m_numShapeKeyBits);
            hknpTriangleShape *targetTriangle = queryContext->m_targetTriangle;
            const hkVector4f flipVert = quadTreeWalker.m_quad.m_flip ? vertices[0] : vertices[1];
            setTriangleVertices(targetTriangle, flipVert, vertices[2], vertices[3]);
            targetTriangle->m_convexRadius = targetShape->m_convexRadius;
            hknpQueryFilterData targetChildShapeFilterData = targetShapeFilterData;
            bool enabled = true;
            if (queryContext->m_shapeTagCodec) {
                queryContext->m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::CLOSEST_POINTS,
                                                      targetShapeInfo.m_body, targetShapeInfo.m_rootShape, targetShape,
                                                      targetChildShapeInfo.m_shapeKeyPath.getKey(), targetTriangle,
                                                      &targetChildShapeFilterData);
                if (query.m_filter.val()) {
                    shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                    shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
                    enabled = query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CLOSEST_POINTS,
                                                                 !queryAndTargetSwapped, shapeFilterInputA,
                                                                 shapeFilterInputB);
                }
            }
            if (enabled) {
                if (queryIsPoint)
                    getClosestPointsToTriangleWithScale(queryShape->getVertices().begin()[0], query.m_filterData,
                                                        queryShapeInfo, targetTriangle->getVertices().begin(),
                                                        targetChildShapeFilterData, targetChildShapeInfo, queryToTarget,
                                                        collector);
                else
                    getClosestPointsWithScale(queryShape->getVertices().begin(), queryShape->getVertices().m_size,
                                              query.m_filterData, queryShapeInfo, targetTriangle->getVertices().begin(),
                                              targetTriangle->getVertices().m_size, targetChildShapeFilterData,
                                              targetChildShapeInfo, queryToTarget, collector);
            }
        }
    }
}
