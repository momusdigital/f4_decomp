// src: PC_PDB_2019 0x142006570
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkQTransformf::setMulInverseMul(const hkQTransformf& qt1, const hkTransformf& t2) { hkQTransformf qt2; qt2.m_rotation.setAndNormalize(t2.getRotation()); qt2.m_translation = t2.getTranslation(); _setMulInverseMul(qt1, qt2); }
