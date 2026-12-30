// Functions of Havok/geometry/internal/algorithms/intersect/hkcdIntersectAabbTriangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1420107e0  Havok/geometry/internal/algorithms/intersect/hkcdIntersectAabbTriangle.cpp:14
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

// src: PC_PDB_2019 0x1420107e0
unsigned hkcdIntersectAabbTriangle(const hkAabb &aabb, const hkVector4f &triA,
                                   const hkVector4f &triB,
                                   const hkVector4f &triC) {
  hkAabb triangleBounds;
  triangleBounds.m_max = triA;
  triangleBounds.m_min = triA;
  triangleBounds.includePoint(triB);
  triangleBounds.includePoint(triC);
  if (!aabb.overlaps(triangleBounds))
    return 0;
  hkVector4f center, ext;
  aabb.getCenter(center);
  aabb.getHalfExtents(ext);
  hkVector4f V0, V1, V2, f0, f1, f2;
  V0.setSub(triA, center);
  V1.setSub(triB, center);
  V2.setSub(triC, center);
  f0.setSub(triB, triA);
  f1.setSub(triC, triB);
  f2.setSub(triA, triC);
  for (int axis = 0; axis < 3; ++axis) {
    const hkVector4f &basis =
        hkVector4f::getConstant(hkVectorConstant(HK_QUADREAL_1000 + axis));
    hkVector4f a0, a1, a2;
    a0.setCross(basis, f0);
    a1.setCross(basis, f1);
    a2.setCross(basis, f2);
    hkVector4f p0, p1, p2;
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(V0, a0, a1, a2, p0);
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(V1, a0, a1, a2, p1);
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(V2, a0, a1, a2, p2);
    hkVector4f pMin, hi;
    pMin.setMin(p0, p1);
    pMin.setMin(pMin, p2);
    hi.setMax(p0, p1);
    hi.setMax(hi, p2);
    hi.setNeg<4>(hi);
    hi.setMax(hi, pMin);
    a0.setAbs(a0);
    a1.setAbs(a1);
    a2.setAbs(a2);
    hkVector4f r;
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(ext, a0, a1, a2, r);
    if (r.less(hi).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
      return 0;
  }
  hkVector4f plane;
  plane.setCross(f0, f1);
  plane.normalize<3>();
  plane.setW(-plane.dot<3>(V0));
  plane.setAbs(plane);
  return plane.getComponent<3>() <= plane.dot<3>(ext);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
