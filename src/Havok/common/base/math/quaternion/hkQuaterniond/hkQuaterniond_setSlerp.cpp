#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

extern __declspec(align(16)) const hkInt64 linearLimit_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 limit_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 morebits_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 R0_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 R1_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 R2_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 R3_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 R4_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 S1_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 S2_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 S3_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 S4_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 P0_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 P1_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 P2_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 P3_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 P4_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 P5_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 Q1_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 Q2_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 Q3_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 Q4_hkQuaterniond[2];
extern __declspec(align(16)) const hkInt64 Q5_hkQuaterniond[2];
// Polynomial coefficients and evaluation order follow the shared Havok twoAsin helper.
__forceinline static __m128d __cdecl slerpAsin(const __m128d& xx)
{

    __m128d a = _mm_andnot_pd( *(__m128d*)::hkMath::hkSse_D_signMask, xx); a = _mm_min_pd(*(__m128d*)::hkMath::hkSse_doubleOne,a);
    __m128d sign = _mm_and_pd(*(__m128d*)::hkMath::hkSse_D_signMask, xx);

    __m128d lessLimit = _mm_cmplt_pd(a,*reinterpret_cast<const __m128d*>(linearLimit_hkQuaterniond));

    __m128d selectGT = _mm_cmpgt_pd(a, *reinterpret_cast<const __m128d*>(limit_hkQuaterniond));

    __m128d zGT;
    {
        __m128d zz = _mm_sub_pd(*(__m128d*)::hkMath::hkSse_doubleOne, a);

        __m128d polR = _mm_mul_pd(*reinterpret_cast<const __m128d*>(R0_hkQuaterniond), zz);
        polR = _mm_add_pd(polR, *reinterpret_cast<const __m128d*>(R1_hkQuaterniond));
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *reinterpret_cast<const __m128d*>(R2_hkQuaterniond));
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *reinterpret_cast<const __m128d*>(R3_hkQuaterniond));
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *reinterpret_cast<const __m128d*>(R4_hkQuaterniond));
        polR = _mm_mul_pd(polR, zz);

        __m128d polS = zz;
        polS = _mm_add_pd(polS, *reinterpret_cast<const __m128d*>(S1_hkQuaterniond));
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *reinterpret_cast<const __m128d*>(S2_hkQuaterniond));
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *reinterpret_cast<const __m128d*>(S3_hkQuaterniond));
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *reinterpret_cast<const __m128d*>(S4_hkQuaterniond));

        __m128d p = _mm_div_pd(polR,polS);
        zz = _mm_sqrt_pd(_mm_add_pd(zz,zz));
        zGT = _mm_sub_pd(*(__m128d*)::hkMath::hkSse_D_piOver4, zz);
        zz = _mm_sub_pd(_mm_mul_pd(zz,p),*reinterpret_cast<const __m128d*>(morebits_hkQuaterniond));
        zGT = _mm_sub_pd(zGT,zz);
        zGT = _mm_add_pd(zGT, *(__m128d*)::hkMath::hkSse_D_piOver4);
    }

    __m128d zLT;
    {
        __m128d zz = _mm_mul_pd(a,a);

        __m128d polP = _mm_mul_pd(*reinterpret_cast<const __m128d*>(P0_hkQuaterniond), zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(P1_hkQuaterniond));
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(P2_hkQuaterniond));
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(P3_hkQuaterniond));
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(P4_hkQuaterniond));
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *reinterpret_cast<const __m128d*>(P5_hkQuaterniond));
        polP = _mm_mul_pd(polP, zz);

        __m128d polQ = zz;
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(Q1_hkQuaterniond));
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(Q2_hkQuaterniond));
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(Q3_hkQuaterniond));
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(Q4_hkQuaterniond));
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *reinterpret_cast<const __m128d*>(Q5_hkQuaterniond));

        zLT = _mm_div_pd(polP,polQ);
        zLT = _mm_mul_pd(a,zLT);
        zLT = _mm_add_pd(a,zLT);
    }

    __m128d z;

    z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT),_mm_and_pd(selectGT, zGT));
    z = _mm_or_pd(_mm_andnot_pd(lessLimit, z),_mm_and_pd(lessLimit, a));

    z = _mm_xor_pd(z, sign);

    return z;
}

// src: PC_PDB_2019 0x141aae800
void setSlerp(hkQuaterniond& result, const hkQuaterniond& q0, const hkQuaterniond& q1, hkSimdDouble64Parameter t)
{
    const hkVector4d& second = q1.m_vec;
    const hkVector4d& first = q0.m_vec;
    const hkSimdDouble64 one = hkSimdDouble64::getConstant<HK_QUADREAL_1>();
    hkSimdDouble64 dot = first.dot<4>(second);
    const hkVector4dComparison negative = dot.lessZero();
    dot.setFlipSign(dot, negative);
    hkSimdDouble64 left, right;
    if (dot.isLess(hkSimdDouble64::fromFloat(1.0 - 0.001f)))
    {
        hkSimdDouble64 angle = hkSimdDouble64::convert(_mm_sub_pd(*(__m128d*)hkMath::hkSse_D_piOver2,slerpAsin(dot.m_real)));
        const hkSimdDouble64 inverse = (one - dot * dot).sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        const hkSimdDouble64 rightAngle = t * angle;
        const hkSimdDouble64 leftAngle = angle - rightAngle;
        const hkDouble64 leftSine = hkMath::sin(leftAngle.getReal());
        const hkDouble64 rightSine = hkMath::sin(rightAngle.getReal());
        left = hkSimdDouble64::fromFloat(leftSine) * inverse;
        right = hkSimdDouble64::fromFloat(rightSine) * inverse;
    }
    else
    {
        left = one - t;
        right = t;
    }
    right.setFlipSign(right, negative);
    hkVector4d blend;
    blend.setMul(left, first);
    blend.addMul(right, second);
    blend.normalize<4>();
    result.m_vec = blend;
}
