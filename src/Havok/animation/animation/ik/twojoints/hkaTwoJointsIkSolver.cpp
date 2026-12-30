// Functions of Havok/animation/animation/ik/twojoints/hkaTwoJointsIkSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418be430  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hkaTwoJointsIkSolver {
namespace hkMath {

// src: PC_PDB_2019 0x1418be430
__m128 quadAsin(const __m128& xx)
{
    const __m128 one = _mm_set1_ps(1.0f);
    const __m128 signMask = _mm_set1_ps(-0.0f);
    const __m128 halfPi = _mm_set1_ps(1.5707963705062866f);
    const __m128 linearLimit = _mm_set1_ps(9.999999747378752e-05f);
    const __m128 coeff4 = _mm_set1_ps(0.04216320067644119f);
    const __m128 coeff3 = _mm_set1_ps(0.024181311950087547f);
    const __m128 coeff2 = _mm_set1_ps(0.04547002539038658f);
    const __m128 coeff1 = _mm_set1_ps(0.07495300471782684f);
    const __m128 coeff0 = _mm_set1_ps(0.16666752099990845f);

    const __m128 magnitude = _mm_andnot_ps(signMask, xx);
    const __m128 sign = _mm_and_ps(xx, signMask);
    const __m128 clamped = _mm_min_ps(one, magnitude);
    const __m128 linearRange = _mm_cmplt_ps(clamped, linearLimit);

    const __m128 remainder = _mm_mul_ps(_mm_sub_ps(one, clamped), _mm_set1_ps(0.5f));
    const __m128 root = _mm_sqrt_ps(remainder);
    const __m128 highRange = _mm_cmplt_ps(_mm_set1_ps(0.5f), clamped);
    const __m128 scale = _mm_or_ps(_mm_and_ps(highRange, root), _mm_andnot_ps(highRange, clamped));
    const __m128 square = _mm_mul_ps(clamped, clamped);
    const __m128 argument = _mm_or_ps(_mm_andnot_ps(highRange, square), _mm_and_ps(highRange, remainder));

    __m128 polynomial = _mm_mul_ps(coeff4, argument);
    polynomial = _mm_add_ps(polynomial, coeff3);
    polynomial = _mm_mul_ps(polynomial, argument);
    polynomial = _mm_add_ps(polynomial, coeff2);
    polynomial = _mm_mul_ps(polynomial, argument);
    polynomial = _mm_add_ps(polynomial, coeff1);
    polynomial = _mm_mul_ps(polynomial, argument);
    polynomial = _mm_add_ps(polynomial, coeff0);
    polynomial = _mm_mul_ps(polynomial, argument);

    const __m128 arc = _mm_add_ps(_mm_mul_ps(polynomial, scale), scale);
    const __m128 complement = _mm_sub_ps(halfPi, _mm_add_ps(arc, arc));
    const __m128 curved = _mm_or_ps(_mm_and_ps(highRange, complement), _mm_andnot_ps(highRange, arc));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearRange, curved), _mm_and_ps(linearRange, clamped));
    return _mm_xor_ps(result, sign);
}

} // namespace hkMath
}   // namespace ns_hkMath_quadAsin_hkaTwoJointsIkSolver

// @f4 0x1418be530  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
namespace ns_hkMath_quadAcos_hkaTwoJointsIkSolver {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkaTwoJointsIkSolver;
extern "C" const __m128 coeff4_hkaTwoJointsIkSolver;
extern "C" const __m128 coeff3_hkaTwoJointsIkSolver;
extern "C" const __m128 coeff2_hkaTwoJointsIkSolver;
extern "C" const __m128 coeff1_hkaTwoJointsIkSolver;
extern "C" const __m128 coeff0_hkaTwoJointsIkSolver;

namespace hkMath {

// src: PC_PDB_2019 0x1418be530
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkaTwoJointsIkSolver);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkaTwoJointsIkSolver);
    p = _mm_add_ps(p, coeff3_hkaTwoJointsIkSolver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkaTwoJointsIkSolver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkaTwoJointsIkSolver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkaTwoJointsIkSolver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkaTwoJointsIkSolver

// @f4 0x1418be650  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2156
namespace ns_hkMath_acos_hkaTwoJointsIkSolver {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkaTwoJointsIkSolver;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkaTwoJointsIkSolver;   // coeff4
extern const __m128 coeff3_hkaTwoJointsIkSolver;   // coeff3
extern const __m128 coeff2_hkaTwoJointsIkSolver;   // coeff2
extern const __m128 coeff1_hkaTwoJointsIkSolver;   // coeff1
extern const __m128 coeff0_hkaTwoJointsIkSolver;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkaTwoJointsIkSolver);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_hkaTwoJointsIkSolver);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkaTwoJointsIkSolver

// @f4 0x1418c0970  Havok/animation/animation/rig/hkaPose.inl:206
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hkaPose {
  enum BoneFlag { LocalDirty = 1, ModelDirty = 2, Descendant = 4 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  mutable hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;
  const hkQsTransformf &calculateBoneModelSpace(int) const;
  // src: Havok 2014.1 hkaPose.inl:86; __forceinline = HK_FORCE_INLINE hkaPose.h:101
  __forceinline const hkQsTransformf &getBoneModelSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & ModelDirty))
      return m_modelPose[boneIdx];
    return calculateBoneModelSpace(boneIdx);
  }
  // src: Havok 2014.1 hkaPose.inl:99; __forceinline = HK_FORCE_INLINE hkaPose.h:97
  __forceinline const hkQsTransformf &getBoneLocalSpace(int boneIdx) const {
    if (!(m_boneFlags[boneIdx] & LocalDirty))
      return m_localPose[boneIdx];
    const hkQsTransformf &modelFromBone = m_modelPose[boneIdx];
    const short parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
      const hkQsTransformf &modelFromParent = getBoneModelSpace(parentIdx);
      m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
    } else {
      m_localPose[boneIdx] = modelFromBone;
    }
    m_boneFlags[boneIdx] &= ~unsigned(LocalDirty);
    return m_localPose[boneIdx];
  }
  // src: Havok 2014.1 hkaPose.inl:134; __forceinline = HK_FORCE_INLINE hkaPose.h:240
  __forceinline void makeAllChildrenLocalSpace(int boneIdx) const {
    const int numBones = m_skeleton->m_bones.getSize();
    m_boneFlags[boneIdx] |= Descendant;
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const short parentId = m_skeleton->m_parentIndices[i];
      if (parentId != -1 && (m_boneFlags[parentId] & Descendant)) {
        getBoneLocalSpace(i);
        m_boneFlags[i] |= Descendant;
        m_modelInSync = false;
      }
    }
    for (int i = boneIdx + 1; i < numBones; ++i) {
      unsigned f = m_boneFlags[i];
      if (f & Descendant) {
        f |= ModelDirty;
        f &= ~unsigned(Descendant);
        m_boneFlags[i] = f;
      }
    }
  }
  // src: Havok 2014.1 hkaPose.inl:172; __forceinline = HK_FORCE_INLINE hkaPose.h:241
  __forceinline void makeFirstChildrenModelSpace(int boneIdx) const {
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = boneIdx + 1; i < numBones; ++i) {
      const short parentId = m_skeleton->m_parentIndices[i];
      if (parentId == boneIdx) {
        getBoneModelSpace(i);
        m_boneFlags[i] = LocalDirty;
        m_localInSync = false;
      }
    }
  }

public:
  enum PropagateOrNot { DONT_PROPAGATE, PROPAGATE };
  void setBoneModelSpace(int boneIdx, const hkQsTransformf &boneModel, PropagateOrNot propagateOrNot);
};
// src: PC_PDB_2019 0x1418c0970; Havok 2014.1 hkaPose.inl:205
void hkaPose::setBoneModelSpace(int boneIdx, const hkQsTransformf &boneModel, PropagateOrNot propagateOrNot) {
  if (!propagateOrNot)
    makeFirstChildrenModelSpace(boneIdx);
  else
    makeAllChildrenLocalSpace(boneIdx);
  m_modelPose[boneIdx] = boneModel;
  m_boneFlags[boneIdx] = LocalDirty;
  m_localInSync = false;
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
