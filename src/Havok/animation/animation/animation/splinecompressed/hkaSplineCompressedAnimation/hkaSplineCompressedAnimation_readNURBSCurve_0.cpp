#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSplineCompressedAnimation
#include "hkPlanarPrelude.h"
#include "havok_base.h"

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
  const float *__restrict &stream = reinterpret_cast<const float *__restrict &>(data);
  return *stream++;
}

template <>
// src: PC_PDB_2019 0x141ec6250
void hkaSplineCompressedAnimation::readNURBSCurve<0>(const hkUint8 *__restrict &dataInOut,
                                                     hkUint8 quantizedTime, float frameDuration,
                                                     float u, hkUint8 mask, const hkVector4f &I,
                                                     hkVector4f &out) const {
  int p, n, span = 0;
  __declspec(align(16)) float U[6];

  // Once the knot count is saved, the aligned word holds one packed control point.
  union __declspec(align(16)) CurveScratch {
    int knotCount;
    hkUint8 packed[4];
  } scratch;
  {
    int degree = 0;
    scratch.knotCount = 0;
    if (mask & 0xf0) {
      span = readKnots(dataInOut, &scratch.knotCount, &degree, quantizedTime, frameDuration, U);
      p = degree;
      n = scratch.knotCount;
    } else {
      n = p = 0;
    }
  }

  dataInOut = reinterpret_cast<const hkUint8 *>((hkUlong(dataInOut) + 3) & ~hkUlong(3));
  hkVector4fComparison statMask, identityMask;
  hkVector4f minp_v, maxp_v, stat_v;
  {
    hkVector4f stat;
    stat.setZero();
    hkVector4f minp;
    minp.setAll(0.f);
    __declspec(align(16)) float maxp[4] = {0.f, 0.f, 0.f, 0.f};
    for (int axis = 0; axis < 3; ++axis) {
      if (mask & (1 << axis))
        stat(axis) = readFloat(dataInOut);
      else if (mask & (16 << axis)) {
        minp(axis) = readFloat(dataInOut);
        maxp[axis] = readFloat(dataInOut);
      }
    }
    stat_v.load<4>(&stat(0));
    statMask.set(hkVector4ComparisonMask::Mask(mask & 15));
    identityMask.set(hkVector4ComparisonMask::Mask((~mask & (~mask >> 4)) & 15));
    if (!(mask & 0xf0)) {
      out.setSelect(statMask, stat_v, out);
      hkVector4f fixed = out;
      out.setSelect(identityMask, I, fixed);
      return;
    }
    minp_v.load<4>(&minp(0));
    maxp_v.load<4>(maxp);
  }

  dataInOut = reinterpret_cast<const hkUint8 *>((hkUlong(dataInOut) + 1) & ~hkUlong(1));
  int dyncomponents;
  {
    const int numDynamicArr[] = {0, 1, 1, 2, 1, 2, 2, 3};
    dyncomponents = numDynamicArr[(mask >> 4) & 7];
  }
  {
    const hkUint8 *control = dataInOut + (span - p) * dyncomponents;
    hkVector4f P[4];
    scratch.packed[0] = scratch.packed[1] = scratch.packed[2] = scratch.packed[3] = 0;
    for (unsigned i = 0; int(i) <= p; ++i) {
      for (int axis = 0; axis < 3; ++axis)
        if (mask & (16 << axis))
          scratch.packed[axis] = *control++;
      hkVector4f values;
      hkIntVector channels;
      channels.load<1>(reinterpret_cast<const hkUint32 *>(scratch.packed));
      channels.setSplit8To32(channels);
      channels.convertS32ToF32(values);
      values.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
      hkVector4f range;
      range.setSub(maxp_v, minp_v);
      values.setAddMul(minp_v, range, values);
      values.setSelect(statMask, stat_v, values);
      P[i].setSelect(identityMask, I, values);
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
    dataInOut += (n + 1) * dyncomponents;
  }
}
