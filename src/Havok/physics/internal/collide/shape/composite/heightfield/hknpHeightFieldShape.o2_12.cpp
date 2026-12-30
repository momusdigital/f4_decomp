// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include "hknpCollisionTypes.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpShapeSignals.h"
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[64];
}

// @f4 0x1414fce60  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:252
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_QuadTreeWalker_0_0_getNextLeafExtendedRay {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape


struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *,int,struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(class hknpCollisionQueryContext*, const class hknpRayCastQuery&, const class hknpQueryFilterData&, const class hknpShapeQueryInfo&, class hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const class hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo&);
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;
};

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
template<bool Descending>
static __forceinline hkVector4fComparison compareByX(hkVector4f a, hkVector4f b) {
  hkVector4f leftX, rightX;
  leftX.setBroadcast<0>(a);
  rightX.setBroadcast<0>(b);
  if (Descending) return rightX.less(leftX);
  return leftX.less(rightX);
}
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask = compareByX<true>(right, left);
  a.setSelect(mask, right, left);
  b.setSelect(mask, left, right);
}
static __forceinline void sortByX(hkVector4f *values) {
  hkVector4f left0 = values[0];
  hkVector4f right0 = values[2];
  hkVector4f x0, y0;
  x0.setBroadcast<0>(left0);
  y0.setBroadcast<0>(right0);
  hkVector4fComparison cmp0 = x0.less(y0);
  hkVector4f hi0;
  hi0.setSelect(cmp0, right0, left0);
  hkVector4f lo0;
  lo0.setSelect(cmp0, left0, right0);
  values[0] = hi0;
  values[2] = lo0;
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
static __forceinline void descendQuadTreeWithExtendedRay(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkcdRay &ray, const hkVector4f &rayHalfExtent,
    const hkSimdFloat32 &earlyOutHitFraction) {
  --stackSize;
  hkVector4f center;
  center.setAdd(aabb.m_min, aabb.m_max);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  hkVector4f fractions[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  for (int i = 0; i < 4; ++i) {
    subAabb[i].m_min.setSelect(mask[i], center, aabb.m_min);
    subAabb[i].m_max.setSelect(mask[i], aabb.m_max, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkVector4f nearPoint, farPoint, nearTime, farTime;
    hkAabb expanded;
    expanded.m_max.setAdd(rayHalfExtent, subAabb[i].m_max);
    expanded.m_min.setSub(subAabb[i].m_min, rayHalfExtent);
    expanded.m_min.sub(ray.m_origin);
    expanded.m_max.sub(ray.m_origin);
    nearPoint.setMul(ray.m_invDirection, expanded.m_min);
    farPoint.setMul(ray.m_invDirection, expanded.m_max);
    nearTime.setMin(nearPoint, farPoint);
    farTime.setMax(nearPoint, farPoint);
    hkSimdFloat32 entry, exit;
    entry.setMax(nearTime.horizontalMax<3>(),
                 hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    exit.setMin(farTime.horizontalMin<3>(), earlyOutHitFraction);
    fractions[i].setAll(entry);
    fractions[i].setInt24W(entry <= exit ? i : 8);
  }
  sortByX(fractions);
  for (int i = 0; i < 4; ++i) {
    int index = fractions[i].getInt16W();
    if (index >= 4)
      continue;
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
struct QuadTreeWalker {
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_flip;
    } m_quad;
    struct QuadCollector {
        const hknpHeightFieldShape* shape;
        QuadInfo quad;
        inline const QuadInfo& get(int x, int z) {
            shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
            return quad;
        }
    } m_collector;
};

QuadTreeWalkerStackElement* QuadTreeWalker_0_0_getNextLeafExtendedRay(QuadTreeWalker& walker, const hkcdRay& ray, const hkVector4f& rayHalfExtent, const hkSimdFloat32& earlyOutHitFraction) {
    while (walker.m_stackSize > 0) {
        const QuadTreeWalkerStackElement& node = (walker.m_stack + walker.m_stackSize)[-1];
        if (!node.m_level) {
            if (node.m_x < walker.m_shape->m_intSizeX && node.m_z < walker.m_shape->m_intSizeZ) {
                const QuadTreeWalkerStackElement& leaf = (walker.m_stack + walker.m_stackSize)[-1];
                const QuadTreeWalker::QuadInfo& quad = walker.m_collector.get(leaf.m_x, leaf.m_z);
                const hkUint16 shapeTag = quad.m_shapeTag;
                --walker.m_stackSize;
                walker.m_quad.m_heights = quad.m_heights;
                walker.m_quad.m_shapeTag = shapeTag;
                walker.m_quad.m_flip = quad.m_flip;
                return &walker.m_stack[walker.m_stackSize];
            }
            --walker.m_stackSize;
        } else {
            hkVector4f maxY, minY;
            minY.setBroadcast<1>(walker.m_stack[walker.m_stackSize - 1].m_aabb.m_min);
            maxY.setBroadcast<1>(walker.m_stack[walker.m_stackSize - 1].m_aabb.m_max);
            if (walker.m_stack[static_cast<ptrdiff_t>(walker.m_stackSize) - 1].m_level - 1 >= walker.m_shape->m_minMaxTreeCoarseness)
                walker.m_shape->getMinMax(walker.m_stack[static_cast<ptrdiff_t>(walker.m_stackSize) - 1].m_level - 1, node.m_x, node.m_z, &minY, &maxY);
            const QuadTreeWalkerStackElement& parent = (walker.m_stack + walker.m_stackSize)[-1];
            hknpHeightFieldShapeUtils::descendQuadTreeWithExtendedRay(
                walker.m_stack, walker.m_stackSize, walker.m_stack[walker.m_stackSize - 1].m_aabb, minY, maxY,
                parent.m_x, parent.m_z, parent.m_level - 1, ray, rayHalfExtent, earlyOutHitFraction);
        }
    }
    return 0;
}
}   // namespace ns_QuadTreeWalker_0_0_getNextLeafExtendedRay
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
