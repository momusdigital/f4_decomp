#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

#include "hkcdRay.h"
#include "havok_base.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpShapeSignals.h"

struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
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
  virtual void castRayImpl(class hknpCollisionQueryContext*, const class hknpRayCastQuery&,
                           const class hknpQueryFilterData&, const class hknpShapeQueryInfo&,
                           class hknpCollisionQueryCollector*) const;
  virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&,
                              const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              hknpCollisionQueryCollector*) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext*, const class hknpAabbQuery&,
                             const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                             hkArray<unsigned>*, hkAabb*) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                             const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                             hknpCollisionQueryCollector*, hkAabb*) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
  virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
  virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape {
public:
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

template <int I>
static __forceinline void childBounds(const hkAabb& aabb, const hkVector4f& center,
                                      const hkVector4fComparison& mask, const hkVector4f& minY,
                                      const hkVector4f& maxY, hkAabb& child) {
  child.m_min.setSelect(mask, center, aabb.m_min);
  child.m_max.setSelect(mask, aabb.m_max, center);
  child.m_min.setComponent<1>(minY.getComponent<I>());
  child.m_max.setComponent<1>(maxY.getComponent<I>());
}

static __forceinline int hkcdIntersectRayBundleAabb(const hkcdRay& ray, const hkAabb& box0, const hkAabb& box1,
                                         const hkAabb& box2, const hkAabb& box3,
                                         const hkSimdFloat32& fraction) {
  hkVector4f nearTime0, nearTime1, nearTime2, nearTime3, farTime0, farTime1, farTime2, farTime3;
  hkVector4f lo0, lo1, lo2, lo3, hi0, hi1, hi2, hi3;
  lo0.setSub(box0.m_min, ray.m_origin);
  hi0.setSub(box0.m_max, ray.m_origin);
  lo0.mul(ray.m_invDirection);
  hi0.mul(ray.m_invDirection);
  lo1.setSub(box1.m_min, ray.m_origin);
  hi1.setSub(box1.m_max, ray.m_origin);
  lo1.mul(ray.m_invDirection);
  hi1.mul(ray.m_invDirection);
  lo2.setSub(box2.m_min, ray.m_origin);
  hi2.setSub(box2.m_max, ray.m_origin);
  lo2.mul(ray.m_invDirection);
  hi2.mul(ray.m_invDirection);
  lo3.setSub(box3.m_min, ray.m_origin);
  hi3.setSub(box3.m_max, ray.m_origin);
  lo3.mul(ray.m_invDirection);
  hi3.mul(ray.m_invDirection);

  nearTime0.setMin(lo0, hi0);
  farTime0.setMax(lo0, hi0);
  nearTime1.setMin(lo1, hi1);
  farTime1.setMax(lo1, hi1);
  nearTime2.setMin(lo2, hi2);
  farTime2.setMax(lo2, hi2);
  nearTime3.setMin(lo3, hi3);
  farTime3.setMax(lo3, hi3);

  // Transpose each group so one lane represents one child.
  {
    const __m128 xy01 = _mm_shuffle_ps(nearTime0.m_quad, nearTime1.m_quad, 0x44);
    const __m128 zw01 = _mm_shuffle_ps(nearTime0.m_quad, nearTime1.m_quad, 0xee);
    const __m128 xy23 = _mm_shuffle_ps(nearTime2.m_quad, nearTime3.m_quad, 0x44);
    const __m128 zw23 = _mm_shuffle_ps(nearTime2.m_quad, nearTime3.m_quad, 0xee);
    nearTime0.m_quad = _mm_shuffle_ps(xy01, xy23, 0x88);
    nearTime1.m_quad = _mm_shuffle_ps(xy01, xy23, 0xdd);
    nearTime2.m_quad = _mm_shuffle_ps(zw01, zw23, 0x88);
    nearTime3.m_quad = _mm_shuffle_ps(zw01, zw23, 0xdd);
  }
  {
    const __m128 xy01 = _mm_shuffle_ps(farTime0.m_quad, farTime1.m_quad, 0x44);
    const __m128 zw01 = _mm_shuffle_ps(farTime0.m_quad, farTime1.m_quad, 0xee);
    const __m128 xy23 = _mm_shuffle_ps(farTime2.m_quad, farTime3.m_quad, 0x44);
    const __m128 zw23 = _mm_shuffle_ps(farTime2.m_quad, farTime3.m_quad, 0xee);
    farTime0.m_quad = _mm_shuffle_ps(xy01, xy23, 0x88);
    farTime1.m_quad = _mm_shuffle_ps(xy01, xy23, 0xdd);
    farTime2.m_quad = _mm_shuffle_ps(zw01, zw23, 0x88);
    farTime3.m_quad = _mm_shuffle_ps(zw01, zw23, 0xdd);
  }
  hkVector4f limit;
  limit.setAll(fraction);
  hkVector4f entry, exit, nearZ, farZ;
  entry.setMax(nearTime0, nearTime1);
  nearZ.setMax(nearTime2, hkVector4f::getConstant<HK_QUADREAL_0>());
  exit.setMin(farTime0, farTime1);
  farZ.setMin(farTime2, limit);
  entry.setMax(entry, nearZ);
  exit.setMin(exit, farZ);
  return entry.lessEqual(exit).getMask();
}

static __forceinline void pushChild(QuadTreeWalkerStackElement* stack, int& count, const hkAabb& bounds,
                                    int level, int x, int z, int xOffset, int zOffset) {
  QuadTreeWalkerStackElement& child = stack[count++];
  child.m_level = level;
  child.m_x = 2 * x + ((xOffset >> 1) & 1);
  child.m_z = 2 * z + ((zOffset >> 1) & 1);
  child.m_aabb = bounds;
}

static __forceinline void
descendQuadTreeWithRay(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb,
                       const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int level,
                       const hkcdRay& ray, int rotOffset, const hkSimdFloat32& earlyOutHitFraction,
                       const hkVector4fComparison& mask0, const hkVector4fComparison& mask1,
                       const hkVector4fComparison& mask2, const hkVector4fComparison& mask3) {
  --*stackSize;
  hkVector4f center;
  center.setAdd(aabb.m_min, aabb.m_max);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  hkAabb box0, box1, box2, box3;
  childBounds<0>(aabb, center, mask0, minY, maxY, box0);
  childBounds<1>(aabb, center, mask1, minY, maxY, box1);
  childBounds<2>(aabb, center, mask2, minY, maxY, box2);
  childBounds<3>(aabb, center, mask3, minY, maxY, box3);

  // Push the far child first and at most one of the two side children.
  const int hits = hkcdIntersectRayBundleAabb(ray, box0, box1, box2, box3, earlyOutHitFraction);
  if (hits & 4)
    pushChild(stack, *stackSize, box2, level, x, z, rotOffset - 1, rotOffset - 2);
  if (hits & 2)
    pushChild(stack, *stackSize, box1, level, x, z, rotOffset - 2, rotOffset + 1);
  else if (hits & 8)
    pushChild(stack, *stackSize, box3, level, x, z, rotOffset, rotOffset - 1);
  if (hits & 1)
    pushChild(stack, *stackSize, box0, level, x, z, rotOffset + 1, rotOffset);
}
} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
namespace {
template <int WorldSpace, int Cache> struct QuadTreeWalker {
  QuadTreeWalkerStackElement*
  getNextLeafRay(const hkcdRay& ray, int rotOffset, const hkSimdFloat32& earlyOutHitFraction,
                 const hkVector4fComparison& mask0, const hkVector4fComparison& mask1,
                 const hkVector4fComparison& mask2, const hkVector4fComparison& mask3);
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

} // namespace

// src: PC_PDB_2019 0x1414fd3e0
template <>
QuadTreeWalkerStackElement*
QuadTreeWalker<0, 0>::getNextLeafRay(const hkcdRay& ray, int rotOffset,
                                     const hkSimdFloat32& earlyOutHitFraction,
                                     const hkVector4fComparison& mask0, const hkVector4fComparison& mask1,
                                     const hkVector4fComparison& mask2, const hkVector4fComparison& mask3) {
  while (m_stackSize > 0) {
    const QuadTreeWalkerStackElement& node = (m_stack + m_stackSize)[-1];
    if (!node.m_level) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        const QuadTreeWalkerStackElement& leaf = (m_stack + m_stackSize)[-1];
        const QuadInfo& quad = m_collector.get(leaf.m_x, leaf.m_z);
        const hkUint16 shapeTag = quad.m_shapeTag;
        --m_stackSize;
        m_quad.m_heights = quad.m_heights;
        m_quad.m_shapeTag = shapeTag;
        m_quad.m_flip = quad.m_flip;
        return &m_stack[m_stackSize];
      }
      --m_stackSize;
    } else {
      hkVector4f maxY, minY;
      minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
      maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
      if (m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1 >= m_shape->m_minMaxTreeCoarseness) {
        m_shape->getMinMax(m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1, node.m_x, node.m_z,
                           &minY, &maxY);
        switch (rotOffset) {
        case 1:
          minY.setPermutation<hkVectorPermutation::YZWX>(minY);
          maxY.setPermutation<hkVectorPermutation::YZWX>(maxY);
          break;
        case 2:
          minY.setPermutation<hkVectorPermutation::ZWXY>(minY);
          maxY.setPermutation<hkVectorPermutation::ZWXY>(maxY);
          break;
        case 3:
          minY.setPermutation<hkVectorPermutation::WXYZ>(minY);
          maxY.setPermutation<hkVectorPermutation::WXYZ>(maxY);
          break;
        }
      }
      const QuadTreeWalkerStackElement& parent = (m_stack + m_stackSize)[-1];
      hknpHeightFieldShapeUtils::descendQuadTreeWithRay(
          m_stack, &m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
          parent.m_level - 1, ray, rotOffset, earlyOutHitFraction, mask0, mask1, mask2, mask3);
    }
  }
  return 0;
}
