// Functions of bsshader/BSShadowDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <immintrin.h>
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x1428ccda0  bsshader/BSShadowDirectionalLight.cpp:892
struct __declspec(align(16)) ClipVector {
  float x, y, z, w;
  ClipVector(__m128 value) { _mm_store_ps(&x, value); }

  operator __m128() const { return _mm_load_ps(&x); }
  ClipVector operator+(const ClipVector &rhs) const {
    return _mm_add_ps(*this, rhs);
  }
  ClipVector operator-(const ClipVector &rhs) const {
    return _mm_sub_ps(*this, rhs);
  }
  ClipVector operator-() const { return _mm_sub_ps(_mm_setzero_ps(), *this); }
};
extern const __m128 DirectX_g_XMInfinity;
struct ClipPlane {
  float x, y, z, distance;
  ClipPlane &operator=(const ClipPlane &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    distance = other.distance;
    return *this;
  }
};
struct ClipVolume {
  ClipPlane planes[6];
  unsigned active;
};
extern ClipPlane *NiPlane_ctor_NiPoint3_2(ClipPlane *, const ClipVector &,
                                const ClipVector &, const ClipVector &);
extern ClipPlane *NiPlane_ctor_NiPoint3(ClipPlane *, const ClipVector &,
                                const ClipVector &);

static inline float edgeLength(__m128 difference) {
  __m128 square = _mm_mul_ps(difference, difference);
  __m128 zy = _mm_shuffle_ps(square, square, 0x66);
  __m128 sum = _mm_add_ss(square, zy);
  sum = _mm_add_ss(sum, _mm_shuffle_ps(zy, zy, 0x55));
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmp_ps(DirectX_g_XMInfinity, length, _CMP_NEQ_UQ), length));
}

void BSShadowDirectionalLight_ComputeCullingPlanesFromHull(void *, ClipVolume &aPlanes, const ClipVector *apFrustumCorners,
                   const unsigned *pHullSegmentIndices, unsigned auiHullIndexCount,
                   const ClipVector &arProjectionDir, const ClipVector &arCameraPosition,
                   unsigned auiMaxDepthIndex) {
  aPlanes.active = NVAPI_INACTIVE;
  float fpsegmentlength[5];
  unsigned shortest = 0;
  ClipPlane plane;
  unsigned i = 0;
  for (; i < auiHullIndexCount; ++i) {

    unsigned slot = i;
    float length =
        edgeLength(apFrustumCorners[pHullSegmentIndices[i]] - apFrustumCorners[pHullSegmentIndices[(i + 1) % auiHullIndexCount]]);
    if (i > 4 && length > fpsegmentlength[shortest]) {
      fpsegmentlength[shortest] = length;
      slot = shortest;
      shortest = 0;
      for (unsigned j = 1; j < i; ++j) {
        if (j >= 5)
          break;
        if (fpsegmentlength[j] < fpsegmentlength[shortest])
          shortest = j;
      }
    }
    if (slot < 5) {
      fpsegmentlength[slot] = length;
      if (length < fpsegmentlength[shortest])
        shortest = slot;

      aPlanes.planes[slot] =
          *NiPlane_ctor_NiPoint3_2(&plane, apFrustumCorners[pHullSegmentIndices[i]] + arCameraPosition,
                         apFrustumCorners[pHullSegmentIndices[(i + 1) % auiHullIndexCount]] + arCameraPosition,
                         apFrustumCorners[pHullSegmentIndices[i]] + arCameraPosition - arProjectionDir);
      aPlanes.active |= 1u << slot;
    }
  }
  unsigned cap = i < 5 ? i : 5;
  aPlanes.planes[cap] =
      *NiPlane_ctor_NiPoint3(&plane, -arProjectionDir, apFrustumCorners[auiMaxDepthIndex] + arCameraPosition);
  aPlanes.active |= 1u << cap;
}
