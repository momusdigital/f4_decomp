#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"


// src: PC_PDB_2019 0x142006d00
void hkQTransformf::setMulMulInverse(const hkQTransformf& qt1, const hkQTransformf& qt2)
{
    _setMulMulInverse(qt1, qt2);
}
