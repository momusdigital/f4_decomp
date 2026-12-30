#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern __declspec(align(16)) const hkInt32 linearLimit_hkbHandIkDriver[4];
extern __declspec(align(16)) const hkInt32 coeff4_hkbHandIkDriver[4];
extern __declspec(align(16)) const hkInt32 coeff3_hkbHandIkDriver[4];
extern __declspec(align(16)) const hkInt32 coeff2_hkbHandIkDriver[4];
extern __declspec(align(16)) const hkInt32 coeff1_hkbHandIkDriver[4];
extern __declspec(align(16)) const hkInt32 coeff0_hkbHandIkDriver[4];

extern const hkReal real_3f800000;
extern const hkReal real_b4000000;
extern const hkReal real_38d1b717;

static __forceinline hkFloat32 acosApprox(const hkFloat32 r) {
  __m128 xx = _mm_load_ss(&r);
  __m128 a = _mm_andnot_ps(*(__m128 *)hkMath::hkSse_signMask, xx);
  a = _mm_min_ps(*(__m128 *)hkMath::hkSse_floatOne, a);
  __m128 sign = _mm_and_ps(*(__m128 *)hkMath::hkSse_signMask, xx);
  __m128 lessLimit = _mm_cmplt_ps(a, *(__m128 *)linearLimit_hkbHandIkDriver);
  __m128 zGT = _mm_mul_ps(*(__m128 *)hkMath::hkSse_floatHalf, _mm_sub_ps(*(__m128 *)hkMath::hkSse_floatOne, a));
  __m128 xGT = _mm_sqrt_ps(zGT);
  __m128 xLE = a;
  __m128 zLE = _mm_mul_ps(xLE, xLE);
  __m128 rangeMask = _mm_cmpgt_ps(a, *(__m128 *)hkMath::hkSse_floatHalf);
  __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
  __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
  __m128 zz = _mm_mul_ps(*(__m128 *)coeff4_hkbHandIkDriver, z);
  zz = _mm_add_ps(*(__m128 *)coeff3_hkbHandIkDriver, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)coeff2_hkbHandIkDriver, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)coeff1_hkbHandIkDriver, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_add_ps(*(__m128 *)coeff0_hkbHandIkDriver, zz);
  zz = _mm_mul_ps(zz, z);
  zz = _mm_mul_ps(zz, x);
  zz = _mm_add_ps(zz, x);
  __m128 zzGT = _mm_add_ps(zz, zz);
  zzGT = _mm_sub_ps(*(__m128 *)hkMath::hkSse_piOver2, zzGT);
  zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
  zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
  zz = _mm_xor_ps(zz, sign);
  return _mm_cvtss_f32(_mm_sub_ps(*(__m128 *)hkMath::hkSse_piOver2, zz));
}

class hkaSkeleton;
class hkaPose {
public:
  enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
  enum PropagateOrNot { DONT_PROPAGATE, PROPAGATE };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
  }
  hkQsTransformf &accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
};

class hkbHandIkDriverInfo : public hkReferencedObject {
public:
  struct Hand {
    hkVector4f m_elbowAxisLS;
    hkVector4f m_backHandNormalLS;
    hkVector4f m_handOffsetLS;
    hkQuaternionf m_handOrienationOffsetLS;
    hkReal m_maxElbowAngleDegrees;
    hkReal m_minElbowAngleDegrees;
    hkInt16 m_shoulderIndex;
    hkInt16 m_shoulderSiblingIndex;
    hkInt16 m_elbowIndex;
    hkInt16 m_elbowSiblingIndex;
    hkInt16 m_wristIndex;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    hkStringPtr m_localFrameName;
  };
  hkArray<Hand> m_hands;
};

class hkbHandIkDriver {
private:
  void orientHand(int handIndex, hkReal fractionToRotate, const hkVector4f &desiredUpMS,
                  const hkQsTransformf &worldFromModel, const hkbHandIkDriverInfo &info, hkaPose &poseInOut);
};

// src: PC_PDB_2019 0x14187c220
void hkbHandIkDriver::orientHand(int handIndex, hkReal fractionToRotate, const hkVector4f &desiredUpMS,
                                 const hkQsTransformf &worldFromModel, const hkbHandIkDriverInfo &info,
                                 hkaPose &poseInOut) {
  const hkbHandIkDriverInfo::Hand &hand = info.m_hands[handIndex];
  const int wristIndex = hand.m_wristIndex;
  const hkQuaternionf currentHandRotation = poseInOut.getBoneModelSpace(wristIndex).m_rotation;
  hkVector4f currentUpMS;
  currentUpMS.setRotatedDir(currentHandRotation, hand.m_backHandNormalLS);
  const hkReal dot = desiredUpMS.dot<3>(currentUpMS).getReal();
  hkQuaternionf extraRotation;
  extraRotation.setIdentity();
  if (!(dot - real_3f800000 >= real_b4000000)) {
    const hkReal angle = acosApprox(dot);
    hkVector4f rotationAxis;
    rotationAxis.setCross(currentUpMS, desiredUpMS);
    if (rotationAxis.length<3>().getReal() > real_38d1b717) {
      rotationAxis.normalize<3>();
      extraRotation.setAxisAngle(rotationAxis, angle * fractionToRotate);
    }
  }
  hkQuaternionf newRotation;
  newRotation.setMul(extraRotation, currentHandRotation);
  newRotation.normalize();
  poseInOut.accessBoneModelSpace(wristIndex, hkaPose::PROPAGATE).m_rotation = newRotation;
}
