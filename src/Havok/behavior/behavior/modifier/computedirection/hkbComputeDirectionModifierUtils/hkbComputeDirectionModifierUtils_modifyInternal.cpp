#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_signMask hkMath_hkSse_signMask
#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern const float real_42652ee1;
extern __declspec(align(16)) const hkInt32 linearLimit_hkbComputeDirectionModifierUtils[4];
extern __declspec(align(16)) const hkInt32 coeff4_hkbComputeDirectionModifierUtils[4];
extern __declspec(align(16)) const hkInt32 coeff3_hkbComputeDirectionModifierUtils[4];
extern __declspec(align(16)) const hkInt32 coeff2_hkbComputeDirectionModifierUtils[4];
extern __declspec(align(16)) const hkInt32 coeff1_hkbComputeDirectionModifierUtils[4];
extern __declspec(align(16)) const hkInt32 coeff0_hkbComputeDirectionModifierUtils[4];

static __forceinline hkFloat32 asinApprox(const hkFloat32 r) {
  __m128 xx = _mm_load_ss(&r);
  __m128 a = _mm_andnot_ps(*(__m128 *)hkMath::hkSse_signMask, xx);
  a = _mm_min_ps(*(__m128 *)hkMath::hkSse_floatOne, a);
  __m128 sign = _mm_and_ps(*(__m128 *)hkMath::hkSse_signMask, xx);
  __m128 lessLimit = _mm_cmplt_ps(a, *(__m128 *)linearLimit_hkbComputeDirectionModifierUtils);
  __m128 zGT = _mm_mul_ps(*(__m128 *)hkMath::hkSse_floatHalf, _mm_sub_ps(*(__m128 *)hkMath::hkSse_floatOne, a));
  __m128 xGT = _mm_sqrt_ps(zGT);
  __m128 xLE = a;
  __m128 zLE = _mm_mul_ps(xLE, xLE);
  __m128 rangeMask = _mm_cmpgt_ps(a, *(__m128 *)hkMath::hkSse_floatHalf);
  __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
  __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
  __m128 zz = _mm_mul_ps(*(__m128 *)coeff4_hkbComputeDirectionModifierUtils, z);
  zz = _mm_add_ps(*(__m128 *)coeff3_hkbComputeDirectionModifierUtils, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)coeff2_hkbComputeDirectionModifierUtils, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)coeff1_hkbComputeDirectionModifierUtils, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)coeff0_hkbComputeDirectionModifierUtils, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_mul_ps(zz, x);
  zz = _mm_add_ps(zz, x);
  __m128 zzGT = _mm_add_ps(zz, zz);
  zzGT = _mm_sub_ps(*(__m128 *)hkMath::hkSse_piOver2, zzGT);
  zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
  zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
  zz = _mm_xor_ps(zz, sign);
  return _mm_cvtss_f32(zz);
}

class hkbGeneratorOutput {
public:
  enum { TRACK_WORLD_FROM_MODEL = 0, TRACK_POSE = 2 };
  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes;
    hkInt32 m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  bool trackExists(int trackId) const { return m_tracks->m_numTracks > trackId; }
  const TrackHeader &getTrackHeader(int trackId) const { return m_tracks->m_trackHeaders[trackId]; }
  __forceinline int getNumPoseLocal() const {
    return (trackExists(TRACK_POSE) && !(getTrackHeader(TRACK_POSE).m_flags & 16))
               ? getTrackHeader(TRACK_POSE).m_numData
               : 0;
  }
  const hkQsTransformf &getWorldFromModel() const {
    return *reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(m_tracks) +
                                                     m_tracks->m_trackHeaders[TRACK_WORLD_FROM_MODEL].m_dataOffset);
  }
  Tracks *m_tracks;
};

class hkbComputeDirectionModifier {
public:
  char m_pad[0x60];
  hkVector4f m_pointIn;
  hkVector4f m_pointOut;
  hkReal m_groundAngleOut;
  hkReal m_upAngleOut;
  hkReal m_verticalOffset;
  hkBool m_reverseGroundAngle;
  hkBool m_reverseUpAngle;
  hkBool m_projectPoint;
  hkBool m_normalizePoint;
  hkBool m_computeOnlyOnce;
  hkBool m_computedOutput;
};

class hkbComputeDirectionModifierUtils {
public:
  static void modifyInternal(const hkVector4f &modelUpMS, const hkVector4f &modelForwardMS,
                             const hkVector4f &modelRightMS, hkbGeneratorOutput &inOut,
                             hkbComputeDirectionModifier &mod);
};

// src: PC_PDB_2019 0x141fca6c0
void hkbComputeDirectionModifierUtils::modifyInternal(const hkVector4f &modelUpMS, const hkVector4f &modelForwardMS,
                                                      const hkVector4f &modelRightMS, hkbGeneratorOutput &inOut,
                                                      hkbComputeDirectionModifier &mod) {
  if (inOut.getNumPoseLocal() == 0)
    return;
  if (mod.m_computedOutput && mod.m_computeOnlyOnce)
    return;
  mod.m_pointOut.setTransformedInversePos(inOut.getWorldFromModel(), mod.m_pointIn);
  mod.m_pointOut.addMul(hkSimdFloat32::fromFloat(mod.m_verticalOffset), modelUpMS);
  const hkReal right = mod.m_pointOut.dot<3>(modelRightMS).getReal();
  const hkReal forward = mod.m_pointOut.dot<3>(modelForwardMS).getReal();
  const hkReal groundAngle = atan2f(right, forward) * real_42652ee1;
  mod.m_groundAngleOut = groundAngle;
  const hkSimdFloat32 length = mod.m_pointOut.length<3>();
  if (length.getReal() == 0.0f) {
    mod.m_upAngleOut = 0.0f;
  } else {
    const hkReal s = mod.m_pointOut.dot<3>(modelUpMS).getReal() / length.getReal();
    mod.m_upAngleOut = asinApprox(s) * real_42652ee1;
  }
  if (mod.m_reverseGroundAngle)
    mod.m_groundAngleOut = -groundAngle;
  if (mod.m_reverseUpAngle)
    mod.m_upAngleOut = -mod.m_upAngleOut;
  if (mod.m_projectPoint) {
    const hkReal upComponent = mod.m_pointOut.dot<3>(modelUpMS).getReal();
    hkVector4f upProjection;
    upProjection.setAll(upComponent);
    mod.m_pointOut.subMul(upProjection, modelUpMS);
  }
  if (mod.m_normalizePoint)
    mod.m_pointOut.normalizeIfNotZero<3>();
  mod.m_computedOutput = true;
}
