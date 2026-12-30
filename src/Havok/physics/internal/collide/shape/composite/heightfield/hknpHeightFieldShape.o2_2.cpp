// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpShapeSignals.h"
#include "types/hkRefCountedProperties.h"
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[64];
}

// @f4 0x1414e46a0  Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape.cpp:493
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpHeightFieldShape_getSignedDistances {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape


struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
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
  virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                unsigned int, hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *__restrict) const;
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
  virtual int selectLevelOfDetail(const struct hknpSolverInfo &, const hknpCdBody &, int) const;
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
  // Contact writes leave the grid constants live until the next shape query.
  virtual void getSignedDistances(const SdfQuery &, SdfContactPoint *__restrict) const;
  hkAabb m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
  int m_numBitsX, m_numBitsZ;
  char m_minMaxTree[48];
  int m_minMaxTreeCoarseness;
  hkBool m_includeShapeKeyInSdfContacts;
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
public:
  struct Command {
    const char *m_command;
  };
  struct TimerCommand : Command {
    unsigned m_time0, m_time1;
  };
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
  hkBool m_isBufferAllocatedOnTheHeap;
  static hkMonitorStream &getInstance() {
    return *hkMonitorStream_m_instance.getData();
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hknpShape::SdfQuery {
  const hkVector4f *m_sphereCenters;
  int m_numSpheres;
  float m_spheresRadius;
};
struct hknpShape::SdfContactPoint {
  hkVector4f m_position, m_normal;
  float m_distance;
  hkUint16 m_vertexId;
  unsigned m_queryShapeKey, m_shapeKey;
  hkUint16 m_shapeTag;
};
extern const __m128 hknpHeightFieldShapeUtils_HeightCacheT_3_clear_clearBits;
struct HeightFieldQuadCache {
  const hknpHeightFieldShape *m_shape;
  struct Data {
    struct Cell {
      int x, z;
    };
    __declspec(align(16)) Cell m_cells[8][8];
    hkVector4f m_heights[8][8];
    hkUint16 m_tags[8][8];
    hkBool m_flips[8][8];
  } m_data;
  struct QuadInfo {
    hkVector4f heights;
    hkUint16 tag;
    hkBool32 flip;
  } m_quad;
  explicit HeightFieldQuadCache(const hknpHeightFieldShape *shape) : m_shape(shape) {
    __m128 *cells = reinterpret_cast<__m128 *>(m_data.m_cells);
    for (int i = 0; i < 32; ++i)
      cells[i] = hknpHeightFieldShapeUtils_HeightCacheT_3_clear_clearBits;
  }

  __forceinline void get(int x, int z) {
    int ix = x & 7, iz = z & 7;
    Data &cache = m_data;
    if (cache.m_cells[ix][iz].x == x && cache.m_cells[ix][iz].z == z) {
      m_quad.heights = cache.m_heights[ix][iz];
      m_quad.tag = cache.m_tags[ix][iz];
      m_quad.flip = cache.m_flips[ix][iz];
    } else {
      m_shape->getQuadInfoAt(x, z, &m_quad.heights, &m_quad.tag, &m_quad.flip);
      store(cache, x, z);
    }
  }

  __forceinline void store(Data &cache, int x, int z) {
    const hkBool32 flip = m_quad.flip;
    const hkUint16 tag = m_quad.tag;
    int ix = x & 7, iz = z & 7;
    cache.m_cells[ix][iz].x = x;
    cache.m_cells[ix][iz].z = z;
    cache.m_heights[ix][iz] = m_quad.heights;
    cache.m_tags[ix][iz] = tag;
    cache.m_flips[ix][iz] = flip != 0;
  }
};
static inline hkVector4f samplePlane(hkVector4f fraction, hkVector4f heights, hkBool32 flipped) {
  hkVector4fComparison flip;
  flip.set(flipped ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);
  hkVector4f reversed;
  reversed.m_quad = _mm_shuffle_ps(heights.m_quad, heights.m_quad, 0x4e);
  heights.setSelect(flip, heights, reversed);
  const hkSimdFloat32 x = fraction.getComponent<0>();
  hkVector4f complement, uv;
  complement.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fraction);
  uv.setSelect(flip, fraction, complement);
  hkSimdFloat32 z = uv.getComponent<2>();
  const hkSimdFloat32 h01 = heights.getComponent<2>();
  hkVector4fComparison upperTri = z.less(x);
  const hkSimdFloat32 h11 = heights.getComponent<3>();
  const hkSimdFloat32 h00 = heights.getComponent<0>();
  const hkSimdFloat32 h10 = heights.getComponent<1>();
  hkVector4f upper, lower, slope;
  hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  upper.set(h10 - h00, h11 - h10, zero, zero);
  lower.set(h11 - h01, h01 - h00, zero, zero);
  slope.setSelect(upperTri, upper, lower);
  hkSimdFloat32 dx = slope.getComponent<0>(), dz = slope.getComponent<1>();
  hkSimdFloat32 y;
  y.m_real =
      _mm_add_ps(_mm_add_ps(_mm_mul_ps(dx.m_real, x.m_real), h00.m_real), _mm_mul_ps(z.m_real, dz.m_real));
  hkSimdFloat32 signedDz;
  signedDz.setSelect(flip, dz, -dz);
  hkVector4f plane;
  plane.set(dx, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), signedDz, y);
  plane.setNeg<4>(plane);
  return plane;
}
// src: PC_PDB_2019 0x1414e46a0
void hknpHeightFieldShape::getSignedDistances(const SdfQuery &query,
                                              SdfContactPoint *__restrict contactsOut) const {
  hkMonitorStream &_timerStreamPtr494 = hkMonitorStream::getInstance();
  _timerStreamPtr494.timer("TtGetHfDistances");
  HeightFieldQuadCache evaluator(this);
  bool includeKey = m_includeShapeKeyInSdfContacts;
  for (int i = 0; i < query.m_numSpheres; ++i) {
    SdfContactPoint &cp = contactsOut[i];
    hkVector4f p = query.m_sphereCenters[i];
    cp.m_position = p;
    hkVector4fComparison maxcomp = m_aabb.m_max.greaterEqual(p);
    hkVector4fComparison mincomp = p.greaterEqual(m_aabb.m_min);
    hkVector4fComparison both;
    both.setAnd(mincomp, maxcomp);
    cp.m_vertexId = hkUint16(i);
    if (!both.allAreSet<hkVector4ComparisonMask::MASK_XZ>()) {
      cp.m_shapeKey = ~0u;
      cp.m_shapeTag = 0xffff;
      cp.m_normal = hkVector4f::getConstant<HK_QUADREAL_0100>();
      cp.m_distance = 3.40282e38f;
      continue;
    }
    hkVector4f fracPos;
    fracPos.setMul(m_floatToIntScale, p);
    hkIntVector intPos;
    intPos.setConvertF32toU32(fracPos);
    int x = intPos.getComponent<0>(), z = intPos.getComponent<2>();
    hkVector4f base;
    intPos.convertU32ToF32(base);
    hkVector4f normal;
    normal.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0100>(), fracPos.getComponent<1>());
    fracPos.sub(base);
    evaluator.get(x, z);
    const hkUint16 tag = evaluator.m_quad.tag;
    normal.add(samplePlane(fracPos, evaluator.m_quad.heights, evaluator.m_quad.flip));
    const hkSimdFloat32 gridDistance = normal.getComponent<3>();
    hkSimdFloat32 distance = gridDistance;
    distance.mul(m_intToFloatScale.getComponent<1>());
    normal.mul(m_floatToIntScale);
    normal.normalize<3>();
    hkSimdFloat32 sphereRadius = hkSimdFloat32::fromFloat(query.m_spheresRadius);
    distance.subMul(normal.getComponent<1>(), sphereRadius);
    if (includeKey)
      cp.m_shapeKey = (unsigned(z) << (m_numBitsX + 1)) + unsigned(x) * 2;
    else
      cp.m_shapeKey = ~0u;
    cp.m_shapeTag = tag;
    cp.m_normal = normal;
    hkVector4f pos;
    pos.setSubMul(p, normal, distance + sphereRadius);
    cp.m_position = pos;
    distance.store<1>(&cp.m_distance);
  }
  _timerStreamPtr494.timer(str_Et);
}
}   // namespace ns_hknpHeightFieldShape_getSignedDistances
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
