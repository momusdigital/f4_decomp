#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x142006290
void hkQTransformf::setMulInverseMul(const hkTransformf &t1, const hkQTransformf &qt2) {
  hkQTransformf first;
  first.m_rotation.setAndNormalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>(t1.getRotation());
  first.m_translation = t1.getTranslation();
  _setMulInverseMul(first, qt2);
}
