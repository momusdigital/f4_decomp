// Functions of Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclConvexPlanesShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclShape.h"

// @f4 0x141f84f80  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.cpp:93
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclConvexPlanesShape
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hclConvexPlanesShape : public hclShape {
  hkArray<hkVector4f> m_planeEquations;
  hkTransformf m_localFromWorld, m_worldFromLocal;
  hkAabb m_objAabb;
  hkVector4f m_geomCentroid;

public:
  void getClosestPoint(const hkVector4f &worldPos,
                       const hkSimdFloat32 &particleRadius,
                       unsigned short particleIndex, hkVector4f &pointOnSurface,
                       hkVector4f &normal, hkSimdFloat32 &signedDistance) const;
};
// src: PC_PDB_2019 0x141f84f80
void hclConvexPlanesShape::getClosestPoint(
    const hkVector4f &worldPos, const hkSimdFloat32 &particleRadius,
    unsigned short particleIndex, hkVector4f &pointOnSurface,
    hkVector4f &normal, hkSimdFloat32 &signedDistance) const {
  signedDistance = hkSimdFloat32::getConstant<HK_QUADREAL_256>();
  hkVector4f local;
  local._setTransformedPos(m_localFromWorld, worldPos);
  hkAabb bounds;
  bounds.m_min.setSub(m_objAabb.m_min, particleRadius);
  bounds.m_max.setAdd(m_objAabb.m_max, particleRadius);
  if (!bounds.containsPoint(local))
    return;
  hkVector4f r;
  r.setAll(particleRadius);
  local.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkVector4f best;
  best.setZero();
  best.setW(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
  const hkVector4f *plane = m_planeEquations.begin();
  int count = m_planeEquations.getSize();
  for (int i = count >> 2; --i >= 0; plane += 4) {
    hkVector4f distances;
    hkVector4UtilImpl<hkFloat32>::dot4_1vs4(local, plane[0], plane[1], plane[2],
                                            plane[3], distances);
    if (distances.greater(r).anyIsSet())
      return;
    int index = distances.getIndexOfMaxComponent<4>();
    hkSimdFloat32 d = distances.getComponent(index);
    hkVector4f candidate;
    candidate.setXYZ_W(plane[index], d);
    best.setSelect(d.greater(best.getComponent<3>()), candidate, best);
  }
  for (int i = count & 3; --i >= 0; ++plane) {
    hkSimdFloat32 d = local.dot<4>(*plane);
    if (d > particleRadius)
      return;
    hkVector4f candidate;
    candidate.setXYZ_W(*plane, d);
    best.setSelect(d.greater(best.getComponent<3>()), candidate, best);
  }
  hkVector4f ray;
  ray.setSub(local, m_geomCentroid);
  ray.normalize<3>();
  hkSimdFloat32 dot = ray.dot<3>(best);
  hkSimdFloat32 d = best.getComponent<3>();
  hkSimdFloat32 t = -d / dot;
  best.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkVector4f point;
  point.setAddMul(local, ray, t);
  normal = best;
  pointOnSurface = point;
  signedDistance = d;
  const hkTransformf &transform = m_worldFromLocal;
  const hkVector4f normalInput = normal;
  normal._setRotatedDir(transform.getRotation(), normalInput);
  const hkVector4f pointOnSurfaceInput = pointOnSurface;
  pointOnSurface._setTransformedPos(transform, pointOnSurfaceInput);
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")
