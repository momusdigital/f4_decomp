#include "types/hkRefCountedProperties.h"
#define g_vectorfConstants g_vectorfConstants_2
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[64];
}
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "hkPlanarPrelude.h"

#include "havok_base.h"

struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  enum ScaleMode { Surface, Vertices };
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
  virtual void convertVertexIdsToVertices(unsigned char const *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &,
                                hkcdGsk::Cache const *, bool, unsigned int,
                                hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int,
                           GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int,
                            struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *,
                           const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &,
                           const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *,
                              const class hknpPointQuery &,
                              const hknpQueryFilterData &,
                              const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *,
                             const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &,
                                  const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &,
                                   class hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &,
                                        class hkGeometry *) const;
  virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
public:
  hknpHeightFieldShape(const hknpHeightFieldShapeCinfo &);
  hkAabb m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
  int m_numBitsX, m_numBitsZ;
  char m_minMaxTree[48];
  int m_minMaxTreeCoarseness;
  hkBool m_includeShapeKeyInSdfContacts;
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights,
                             hkUint16 *shapeTag, hkBool32 *flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f *minY,
                         hkVector4f *maxY) const;
};

struct hknpQueryAabbNmpUtil {
  static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child,
                                      hkAabb *nmp);
  template <int Mode>
  static __forceinline unsigned overlaps(const hkAabb &query,
                                         const hkAabb &child, hkAabb *nmp) {
    if (Mode)
      return checkOverlapWithNmp(query, child, nmp);
    hkVector4fComparison upper = child.m_min.lessEqual(query.m_max);
    hkVector4fComparison lower = query.m_min.lessEqual(child.m_max);
    hkVector4fComparison mask;
    mask.setAnd(lower, upper);
    return mask.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
  }
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};

template <int Mode>
__forceinline void
descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                        const hkAabb &aabb, const hkVector4f &minY,
                        const hkVector4f &maxY, int x, int z, int nextlevel,
                        const hkAabb &intAabb, hkAabb *nmpInOut) {
  --stackSize;
  hkVector4f center;
  aabb.getCenter(center);
  hkVector4fComparison mask0, mask1, mask2, mask3;
  hkAabb aabb0, aabb1, aabb2, aabb3;
  mask0.set(hkVector4ComparisonMask::MASK_NONE);
  mask1.set(hkVector4ComparisonMask::MASK_X);
  mask2.set(hkVector4ComparisonMask::MASK_XZ);
  mask3.set(hkVector4ComparisonMask::MASK_Z);
  aabb0.m_min.setSelect(mask0, center, aabb.m_min);
  aabb0.m_max.setSelect(mask0, aabb.m_max, center);
  aabb0.m_min.setComponent<1>(minY.getComponent<0>());
  aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
  aabb1.m_min.setSelect(mask1, center, aabb.m_min);
  aabb1.m_max.setSelect(mask1, aabb.m_max, center);
  aabb1.m_min.setComponent<1>(minY.getComponent<1>());
  aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
  aabb2.m_min.setSelect(mask2, center, aabb.m_min);
  aabb2.m_max.setSelect(mask2, aabb.m_max, center);
  aabb2.m_min.setComponent<1>(minY.getComponent<2>());
  aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
  aabb3.m_min.setSelect(mask3, center, aabb.m_min);
  aabb3.m_max.setSelect(mask3, aabb.m_max, center);
  aabb3.m_min.setComponent<1>(minY.getComponent<3>());
  aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
  if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut)) {
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x;
    newElement.m_z = 2 * z;
    newElement.m_aabb = aabb0;
  }
  if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut)) {
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + 1;
    newElement.m_z = 2 * z;
    newElement.m_aabb = aabb1;
  }
  if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut)) {
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + 1;
    newElement.m_z = 2 * z + 1;
    newElement.m_aabb = aabb2;
  }
  if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut)) {
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x;
    newElement.m_z = 2 * z + 1;
    newElement.m_aabb = aabb3;
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
// The traversal is called from outside this definition and has a distinct
// compiled entry.
template <int Mode, int Cache> struct QuadTreeWalker {
  QuadTreeWalkerStackElement *getNextLeafAabb(const hkAabb &queryAabb,
                                              hkAabb *__restrict nmp);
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
      shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag,
                           &quad.m_flip);
      return quad;
    }
  } m_collector;
};

// src: PC_PDB_2019 0x1414fb8e0
template <>
QuadTreeWalkerStackElement *
QuadTreeWalker<0, 0>::getNextLeafAabb(const hkAabb &queryAabb,
                                      hkAabb *__restrict nmp) {
  while (m_stackSize) {
    const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
    if (!node.m_level) {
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
      hkVector4f maxY, minY;
      minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
      maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
      if (m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1 >=
          m_shape->m_minMaxTreeCoarseness)
        m_shape->getMinMax(
            m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1,
            node.m_x, node.m_z, &minY, &maxY);
      const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
      hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(
          m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY,
          parent.m_x, parent.m_z, parent.m_level - 1, queryAabb, nmp);
    }
  }
  return 0;
}
