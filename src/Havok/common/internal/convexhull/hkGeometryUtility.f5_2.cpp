// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a14c0  Havok/common/internal/convexhull/hkGeometryUtility.cpp:1196
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS
extern const hkSimdFloat32 epsilon_hkGeometryUtility;
extern const char str_SphereFinder_SimplexBoundingSphere_Expan[], str_ConvexHull_hkGeometryUtility_cpp[];
extern const hkSimdFloat32 g_vectorfConstants_18_m128_f32_0, g_vectorfConstants_2_m128_f32_0;
namespace {
class MinBoundingSphereFinder {
public:
  class SimplexBoundingSphere {
  public:
    hkVector4f sphere, orientation;
    hkSimdFloat32 toleranceRadiusSquared;
    hkInplaceArray<hkVector4f, 4> simplex;
    hkArray<hkVector4f> pending;

    void Expand(const hkVector4f &newVert);
  };
};
}
extern const hkSimdFloat32 g_vectorfConstants_33_m128_f32_0;

// The sphere arrives in the first argument register before the two references.
// @f4-second-body 0x1416a1b50
int MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert(MinBoundingSphereFinder::SimplexBoundingSphere* self,
                  const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) {
  int first = -1;
  hkSimdFloat32 best = g_vectorfConstants_33_m128_f32_0;
  for (int i = 0; i < verts.getSize(); ++i) {
    hkVector4f offset;
    offset.setSub(verts[i], self->sphere);
    if (offset.lengthSquared<3>().isGreaterEqual(self->toleranceRadiusSquared)) {
      const hkSimdFloat32 distance = verts[i].dot<3>(orientation);
      if (distance.isLess(best)) {
        best = distance;
        first = i;
      }
    }
  }
  return first;
}

// src: PC_PDB_2019 0x1416a14c0
void MinBoundingSphereFinder::SimplexBoundingSphere::Expand(const hkVector4f &newVert) {
  simplex.pushBack(newVert);
  int size = simplex.getSize();
  switch (size) {
  case 1:
    sphere = newVert;
    sphere.setW(g_vectorfConstants_2_m128_f32_0);
    break;
  case 2: {
    sphere.add(newVert);
    sphere.mul(g_vectorfConstants_18_m128_f32_0);
    hkVector4f offset;
    offset.setSub(newVert, sphere);
    hkVector4f squared;
    squared.setMul(offset, offset);
    const hkSimdFloat32 radiusSq = squared.horizontalAdd<3>();
    sphere.setW(radiusSq);
    orientation = offset;
    break;
  }
  case 3:
  case 4: {
    hkVector4f altitude, oblique;
    hkVector4f &projected = size == 3 ? oblique : altitude;
    hkVector4f &remainder = size == 3 ? altitude : oblique;
    hkVector4f delta;
    delta.setSub(newVert, sphere);
    const hkSimdFloat32& dot = delta.dot<3>(orientation);
    const hkSimdFloat32 ratio = orientation.lengthSquared<3>().reciprocal() * dot;
    projected.setMul(orientation, ratio);
    remainder = delta;
    remainder.sub(projected);
    hkSimdFloat32 obliqueSq = oblique.lengthSquared<3>();
    hkSimdFloat32 altitudeSq = altitude.lengthSquared<3>();
    hkSimdFloat32 radiusSq = sphere.getComponent<3>();
    if (obliqueSq.isGreater(radiusSq)) {
      hkInplaceArray<hkVector4f, 4> oldSimplex(simplex);
      simplex.clear();
      Expand(newVert);
      int a = MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert(this, oldSimplex, oblique);
      if (a >= 0)
        Expand(oldSimplex[a]);
      int b = MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert(this, oldSimplex, oblique);
      if (b >= 0) {
        if (oldSimplex.getSize() < 4)
        {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << str_SphereFinder_SimplexBoundingSphere_Expan;
          if (hkError::messageError(0x4c74ccb1, assertBuf, str_ConvexHull_hkGeometryUtility_cpp, 1279))
            __debugbreak();
        }
        Expand(oldSimplex[b]);
        const ptrdiff_t last = 3 - ptrdiff_t(a) - ptrdiff_t(b);
        hkVector4f offset;
        const hkVector4f& remaining = oldSimplex.begin()[last];
        offset.setSub(remaining, sphere);
        if (offset.lengthSquared<3>().isGreaterEqual(toleranceRadiusSquared))
        {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << str_SphereFinder_SimplexBoundingSphere_Expan;
          if (hkError::messageError(0x4c74ccb1, assertBuf, str_ConvexHull_hkGeometryUtility_cpp, 1287))
            __debugbreak();
        }
      }
      for (int i = 0; i < oldSimplex.getSize() - 1; ++i)
        if (i != a && i != b)
          pending.pushBack(oldSimplex[i]);
    } else {
      hkSimdFloat32 factor = ((altitudeSq + obliqueSq - radiusSq) * g_vectorfConstants_18_m128_f32_0) * altitudeSq.reciprocal();
      altitude.mul(factor);
      sphere.add(altitude);
      hkVector4f offset;
      offset.setSub(newVert, sphere);
      sphere.setW(offset.lengthSquared<3>());
      if (size == 3) {
        hkVector4f first, second;
        const hkVector4f& a = simplex[0];
        const hkVector4f& b = simplex[1];
        const hkVector4f& c = simplex[2];
        first.setSub(a, b);
        second.setSub(b, c);
        orientation.setCross(first, second);
      }
    }
    break;
  }
  }
  const hkSimdFloat32 square = sphere.getComponent<3>();
  const hkVector4fComparison& nonpositive = square.lessEqualZero();
  toleranceRadiusSquared = square.sqrt<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
  toleranceRadiusSquared.zeroIfTrue(nonpositive);
  toleranceRadiusSquared.add(epsilon_hkGeometryUtility);
  const hkSimdFloat32 tolerance = toleranceRadiusSquared;
  toleranceRadiusSquared.mul(tolerance);
  for (int i = 0; i < pending.getSize(); ++i) {
    hkVector4f offset;
    offset.setSub(pending[i], sphere);
    if (offset.lengthSquared<3>().isGreaterEqual(toleranceRadiusSquared)) {
      hkVector4f temp = pending[i];
      pending.removeAt(i);
      Expand(temp);
    }
  }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
