// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141818f80  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1977
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

class hkgpConvexHullImpl {
  char topology[176];

public:
  hkAabb m_boundingBoxes[2];
};
class hkgpConvexHull : public hkReferencedObject {
  hkgpConvexHullImpl *m_data;

public:
  enum Inputs { SOURCE, INTERNAL };
  struct Vertex;
  int getNumVertices() const;
  Vertex *getFirstVertex() const;
  Vertex *getNext(const Vertex *) const;
  const hkVector4f &getSourcePosition(const Vertex *) const;
  hkVector4f getPosition(const Vertex *) const;
  hkAabb getBoundingBox(Inputs, float, float) const;
};

// src: PC_PDB_2019 0x141818f80
hkAabb hkgpConvexHull::getBoundingBox(Inputs inputs, float scale,
                                      float radialScale) const {
  hkAabb &bounds = m_data->m_boundingBoxes[inputs];
  if (bounds.isEmpty() && getNumVertices() > 0) {
    if (inputs == SOURCE) {
      Vertex *v = getFirstVertex();
      const hkVector4f &point = getSourcePosition(v);
      bounds.m_min = point;
      bounds.m_max = point;
      v = getNext(v);
      if (v) {
        hkVector4f high = bounds.m_max;
        for (; v; v = getNext(v)) {
          const hkVector4f &p = getSourcePosition(v);
          bounds.m_min.setMin(bounds.m_min, p);
          high.setMax(high, p);
          bounds.m_max = high;
        }
      }
    } else {
      Vertex *v = getFirstVertex();
      bounds.m_min = getPosition(v);
      bounds.m_max = getPosition(v);
      for (v = getNext(v); v; v = getNext(v))
        bounds.includePoint(getPosition(v));
    }
  }
  if (scale == 1.0f && radialScale <= 0) {
    hkVector4f min = bounds.m_min, max = bounds.m_max;
    return hkAabb(min, max);
  }
  hkVector4f min = bounds.m_min, max = bounds.m_max;
  hkAabb result(min, max);
  if (radialScale > 0) {
    hkVector4 e;
    result.getExtents(e);
    hkSimdReal radius = hkSimdReal::fromFloat(radialScale) *
                        hkSimdReal::getConstant<HK_QUADREAL_INV_2>() *
                        e.length<3>();
    result.m_min.setSub(result.m_min, radius);
    result.m_max.setAdd(result.m_max, radius);
  }
  if (scale != 1.0f) {
    hkSimdReal factor = hkSimdReal::fromFloat(scale) *
                        hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
    hkVector4 extent;
    hkVector4 &center = result.m_max;
    extent.setSub(result.m_max, result.m_min);
    center.setAdd(result.m_max, result.m_min);
    center.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

    hkVector4 half;
    half.setMul(factor, extent);
    result.m_min.setSub(center, half);
    result.m_max.setAdd(center, half);
  }
  return result;
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
