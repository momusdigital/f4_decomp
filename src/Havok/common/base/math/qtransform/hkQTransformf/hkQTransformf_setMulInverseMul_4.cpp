#include "f4_common.h"
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

// src: PC_PDB_2019 0x142006860
void hkQTransformf::setMulInverseMul(const hkTransformf &t1, const hkTransformf &t2)
{
    hkQuaternionf q1;
    q1.setAndNormalize(t1.getRotation());
    hkQuaternionf q2;
    q2.setAndNormalize(t2.getRotation());
    hkQTransformf qt1(q1, t1.getTranslation());
    hkQTransformf qt2(q2, t2.getTranslation());
    _setMulInverseMul(qt1, qt2);
}
