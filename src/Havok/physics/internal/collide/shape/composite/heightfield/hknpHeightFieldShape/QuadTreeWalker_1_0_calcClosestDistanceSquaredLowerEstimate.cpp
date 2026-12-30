#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "hkPlanarPrelude.h"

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
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                unsigned int, hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                              const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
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
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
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
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4f bx, ax;
  bx.setBroadcast<0>(right);
  ax.setBroadcast<0>(left);
  hkVector4fComparison mask = ax.less(bx);
  hkVector4f hi;
  hi.setSelect(mask, right, left);
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a = hi;
  b = lo;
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
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  center.setAdd(aabb.m_max, aabb.m_min);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  for (int i = 0; i < 4; ++i) {
    const hkVector4fComparison quadrant = mask[i];
    subAabb[i].m_min.setSelect(quadrant, center, aabb.m_min);
    subAabb[i].m_max.setSelect(quadrant, aabb.m_max, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);
    hkAabb worldAabb;
    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, worldAabb);
    worldAabb.m_min.sub(cvxHalfExtent);
    hkVector4f upper;
    upper.m_quad = _mm_add_ps(worldAabb.m_max.m_quad, cvxHalfExtent.m_quad);
    hkVector4f nearest;
    nearest.setMin(upper, cvxCenter);
    nearest.setMax(worldAabb.m_min, nearest);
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
template <int WorldSpace, int Cache> struct QuadTreeWalker {
  __forceinline void calcNextMinMax(hkVector4f &minY, hkVector4f &maxY) const {
    const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
    minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
    maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
    if (node.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
      m_shape->getMinMax(node.m_level - 1, node.m_x, node.m_z, &minY, &maxY);
  }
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
    inline void gatherHeightsAndInfo(int x, int z) {
      shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
    }
  } m_collector;
  bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f &intToFloatScale,
                                               const hkTransformf &heightfieldToWorld, int lowLevel,
                                               const hkVector4f &queryCenter, const hkVector4f &queryHalfExtent,
                                               const hkSimdFloat32 &maxSquaredDist,
                                               hkSimdFloat32 *__restrict distSquaredOut);
};

} // namespace

// src: PC_PDB_2019 0x1414f93f0
template <>
bool QuadTreeWalker<1, 0>::calcClosestDistanceSquaredLowerEstimate(const hkVector4f &intToFloatScale,
                                                                   const hkTransformf &heightfieldToWorld,
                                                                   int lowLevel, const hkVector4f &queryCenter,
                                                                   const hkVector4f &queryHalfExtent,
                                                                   const hkSimdFloat32 &maxSquaredDist,
                                                                   hkSimdFloat32 *__restrict distSquaredOut) {
  hkSimdFloat32 maxCurrentSquaredDist = maxSquaredDist;
  bool res = false;
  while (m_stackSize) {
    const int count = m_stackSize;
    const QuadTreeWalkerStackElement &node = (m_stack + count)[-1];
    enum NodeType { Outside, Internal, Leaf };
    NodeType nodeEval;
    if (node.m_level == 0) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        m_collector.gatherHeightsAndInfo(node.m_x, node.m_z);
        m_quad.m_heights = m_collector.quad.m_heights;
        m_quad.m_shapeTag = m_collector.quad.m_shapeTag;
        m_quad.m_flip = m_collector.quad.m_flip;
        nodeEval = Leaf;
      } else {
        nodeEval = Outside;
      }
    } else {
      nodeEval = Internal;
    }
    if (nodeEval == Leaf || node.m_level <= lowLevel) {
      hkAabb scaledAabb = m_stack[m_stackSize - 1].m_aabb;
      if (nodeEval == Leaf) {
        scaledAabb.m_min.setComponent<1>(m_quad.m_heights.horizontalMin<4>());
        scaledAabb.m_max.setComponent<1>(m_quad.m_heights.horizontalMax<4>());
      }
      scaledAabb.m_min.mul(intToFloatScale);
      scaledAabb.m_max.mul(intToFloatScale);
      hkAabb scaledAabbWs;
      hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWs);
      scaledAabbWs.m_min.sub(queryHalfExtent);
      hkVector4f upper;
      upper.setAdd(queryHalfExtent, scaledAabbWs.m_max);
      hkVector4f nearest;
      nearest.setMin(upper, queryCenter);
      nearest.setMax(scaledAabbWs.m_min, nearest);
      nearest.sub(queryCenter);
      hkSimdFloat32 dist = nearest.lengthSquared<3>();
      if (dist < maxCurrentSquaredDist) {
        maxCurrentSquaredDist = dist;
        res = true;
        if (dist.isLessEqualZero())
          break;
      }
      --m_stackSize;
    } else if (nodeEval == Outside) {
      --m_stackSize;
    } else {
      hkVector4f maxY, minY;
      calcNextMinMax(minY, maxY);
      const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
      const int nextLevel = parent.m_level - 1;
      hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
          m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z, nextLevel,
          maxCurrentSquaredDist, queryHalfExtent, queryCenter, intToFloatScale, heightfieldToWorld);
    }
  }
  *distSquaredOut = maxCurrentSquaredDist;
  return res;
}
