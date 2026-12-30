// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSplineCompressedAnimation
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ec5e60  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:719
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSplineCompressedAnimation

class hkaSplineCompressedAnimation {
  static int readKnots(const hkUint8 *__restrict &, int *__restrict, int *__restrict, hkUint8,
                       float, float *__restrict);
  static void evaluateSimple1(float, int, const float *__restrict, const hkVector4f *__restrict,
                              hkVector4f &);
  static void evaluateSimple2(float, int, const float *__restrict, const hkVector4f *__restrict,
                              hkVector4f &);
  static void evaluateSimple3(float, int, const float *__restrict, const hkVector4f *__restrict,
                              hkVector4f &);
  template <int Q>
  void readNURBSCurve(const hkUint8 *__restrict &, hkUint8, float, float, hkUint8,
                      const hkVector4f &, hkVector4f &) const;
};

static inline float readFloat(const hkUint8 *__restrict &data) {
  float value = *reinterpret_cast<const float *>(data);
  data += sizeof(float);
  return value;
}

template <>
// src: PC_PDB_2019 0x141ec5e60
void hkaSplineCompressedAnimation::readNURBSCurve<1>(const hkUint8 *__restrict &dataInOut,
                                                     hkUint8 quantizedTime, float frameDuration,
                                                     float u, hkUint8 mask, const hkVector4f &I,
                                                     hkVector4f &out) const {
  // The knot count, static channels and packed control point have disjoint lifetimes.
  union CurveScratch {
    int knotCount;
    __m128 fixed;
    hkUint16 packed[4];
  } scratch;
  int p, n, span = 0;
  __declspec(align(16)) float U[6];
  {
    int degree = 0;
    scratch.knotCount = 0;
    if (mask & 0xf0) {
      span = readKnots(dataInOut, &scratch.knotCount, &degree, quantizedTime, frameDuration, U);
      p = degree;
      n = scratch.knotCount;
    } else {
      p = 0;
      n = 0;
    }
  }
  dataInOut = reinterpret_cast<const hkUint8 *>((hkUlong(dataInOut) + 3) & ~hkUlong(3));

  const int channels = mask;
  scratch.fixed = _mm_setzero_ps();
  hkVector4f minp_v;
  minp_v.setAll(0.0f);
  __declspec(align(16)) float maxp_v[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  if (channels & 1)
    scratch.fixed.m128_f32[0] = readFloat(dataInOut);
  else if (channels & 16) {
    minp_v(0) = readFloat(dataInOut);
    maxp_v[0] = readFloat(dataInOut);
  }
  if (channels & 2)
    scratch.fixed.m128_f32[1] = readFloat(dataInOut);
  else if (channels & 32) {
    minp_v(1) = readFloat(dataInOut);
    maxp_v[1] = readFloat(dataInOut);
  }
  if (channels & 4)
    scratch.fixed.m128_f32[2] = readFloat(dataInOut);
  else if (channels & 64) {
    minp_v(2) = readFloat(dataInOut);
    maxp_v[2] = readFloat(dataInOut);
  }

  hkVector4fComparison statMask, identityMask;
  statMask.set(hkVector4ComparisonMask::Mask(channels & 15));
  hkVector4f stat;
  stat.load<4, HK_IO_SIMD_ALIGNED>(&scratch.fixed.m128_f32[0]);
  identityMask.set(hkVector4ComparisonMask::Mask((~channels & (~channels >> 4)) & 15));
  if (!(mask & 0xf0)) {
    hkVector4f initial = out;
    out.setSelect(statMask, stat, initial);
    hkVector4f fixed = out;
    out.setSelect(identityMask, I, fixed);
    return;
  }
  dataInOut = reinterpret_cast<const hkUint8 *>((hkUlong(dataInOut) + 1) & ~hkUlong(1));
  hkVector4f minp;
  minp.load<4, HK_IO_SIMD_ALIGNED>(&minp_v(0));
  hkVector4f maxp;
  maxp.load<4, HK_IO_SIMD_ALIGNED>(maxp_v);

  int dyncomponents;
  {
    int numDynamicArr[] = {0, 1, 1, 2, 1, 2, 2, 3};
    dyncomponents = numDynamicArr[(mask >> 4) & 7];
  }

  const hkUint16 *control =
      reinterpret_cast<const hkUint16 *>(dataInOut + 2 * ((span - p) * dyncomponents));
  {
    hkVector4f P[4];
    scratch.packed[0] = scratch.packed[1] = scratch.packed[2] = scratch.packed[3] = 0;
    if (p >= 0) {
      for (unsigned i = 0; i <= unsigned(p); ++i) {
        if (channels & 16)
          scratch.packed[0] = *control++;
        if (channels & 32)
          scratch.packed[1] = *control++;
        if (channels & 64)
          scratch.packed[2] = *control++;
        hkVector4f values;
        __m128i components =
            _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double *>(scratch.packed)));
        values.m_quad = _mm_cvtepi32_ps(_mm_unpacklo_epi16(components, _mm_setzero_si128()));
        values.mul(hkSimdFloat32::fromFloat(1.0f / 65535.0f));

        hkVector4f range;
        range.setSub(maxp, minp);
        values.setAddMul(minp, values, range);
        values.setSelect(statMask, stat, values);
        P[i].setSelect(identityMask, I, values);
      }
    }

    switch (p) {
    case 1:
      evaluateSimple1(u, 1, U, P, out);
      break;
    case 2:
      evaluateSimple2(u, 2, U, P, out);
      break;
    case 3:
      evaluateSimple3(u, 3, U, P, out);
      break;
    }
  }
  dataInOut += 2 * ((n + 1) * dyncomponents);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
