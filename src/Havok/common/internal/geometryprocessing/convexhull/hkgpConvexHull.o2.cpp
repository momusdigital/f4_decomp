// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14181bbd0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:272
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

// src: PC_PDB_2019 0x14181bbd0
void _intersectPlanes(const hkVector4f *planes, int indexA, int indexB,
                      int indexC, const hkVector4f &crossBC,
                      const hkVector4f &crossCA, const hkVector4f &crossAB,
                      int numPlanes, const hkSimdFloat32 &distanceTolerance,
                      hkArrayBase<hkVector4f> &pointsOut) {
  hkSimdFloat32 det = crossAB.dot<3>(planes[indexC]);
  hkSimdFloat32 magnitude;
  magnitude.setAbs(det);
  if (magnitude.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
    const hkSimdFloat32 invDet = det.reciprocal();
    hkVector4f termA = crossBC;
    termA.mul(planes[indexA].getComponent<3>());
    hkVector4f termB = crossCA;
    termB.mul(planes[indexB].getComponent<3>());
    hkVector4f termC;
    termC.setMul(planes[indexC].getComponent<3>(), crossAB);
    hkVector4f point;
    point.setAdd(termA, termB);
    point.add(termC);
    point.mul(-invDet);
    int i = 0;
    for (; i < indexA; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < indexB; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < indexC; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < numPlanes; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    pointsOut._pushBack(hkContainerTempAllocator_s_alloc, point);
  }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
