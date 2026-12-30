#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define g_vectordConstants g_vectordConstants_2
#include "hkPlanarPrelude.h"

extern const double real_3f50624de0000000;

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

__forceinline __m128d __cdecl arcSineOfAlignedAxes(const __m128d& xx)
    {

        __m128d a = _mm_andnot_pd( *(__m128d*)hkMath::hkSse_D_signMask, xx); a = _mm_min_pd(*(__m128d*)hkMath::hkSse_doubleOne,a);
        __m128d sign = _mm_and_pd(*(__m128d*)hkMath::hkSse_D_signMask, xx);

        __m128d lessLimit = _mm_cmplt_pd(a,*(__m128d*)linearLimit_hkQuaterniond);

        __m128d selectGT = _mm_cmpgt_pd(a, *(__m128d*)limit_hkQuaterniond);

        __m128d zGT;
        {
            __m128d zz = _mm_sub_pd(*(__m128d*)hkMath::hkSse_doubleOne, a);

            __m128d polR = _mm_mul_pd(*(__m128d*)R0_hkQuaterniond, zz);
            polR = _mm_add_pd(polR, *(__m128d*)R1_hkQuaterniond);
            polR = _mm_mul_pd(polR, zz);
            polR = _mm_add_pd(polR, *(__m128d*)R2_hkQuaterniond);
            polR = _mm_mul_pd(polR, zz);
            polR = _mm_add_pd(polR, *(__m128d*)R3_hkQuaterniond);
            polR = _mm_mul_pd(polR, zz);
            polR = _mm_add_pd(polR, *(__m128d*)R4_hkQuaterniond);
            polR = _mm_mul_pd(polR, zz);

            __m128d polS = zz;
            polS = _mm_add_pd(polS, *(__m128d*)S1_hkQuaterniond);
            polS = _mm_mul_pd(polS, zz);
            polS = _mm_add_pd(polS, *(__m128d*)S2_hkQuaterniond);
            polS = _mm_mul_pd(polS, zz);
            polS = _mm_add_pd(polS, *(__m128d*)S3_hkQuaterniond);
            polS = _mm_mul_pd(polS, zz);
            polS = _mm_add_pd(polS, *(__m128d*)S4_hkQuaterniond);

            __m128d p = _mm_div_pd(polR,polS);
            zz = _mm_sqrt_pd(_mm_add_pd(zz,zz));
            zGT = _mm_sub_pd(*(__m128d*)hkMath::hkSse_D_piOver4, zz);
            zz = _mm_sub_pd(_mm_mul_pd(zz,p),*(__m128d*)morebits_hkQuaterniond);
            zGT = _mm_sub_pd(zGT,zz);
            zGT = _mm_add_pd(zGT, *(__m128d*)hkMath::hkSse_D_piOver4);
        }

        __m128d zLT;
        {
            __m128d zz = _mm_mul_pd(a,a);

            __m128d polP = _mm_mul_pd(*(__m128d*)P0_hkQuaterniond, zz);
            polP = _mm_add_pd(polP, *(__m128d*)P1_hkQuaterniond);
            polP = _mm_mul_pd(polP, zz);
            polP = _mm_add_pd(polP, *(__m128d*)P2_hkQuaterniond);
            polP = _mm_mul_pd(polP, zz);
            polP = _mm_add_pd(polP, *(__m128d*)P3_hkQuaterniond);
            polP = _mm_mul_pd(polP, zz);
            polP = _mm_add_pd(polP, *(__m128d*)P4_hkQuaterniond);
            polP = _mm_mul_pd(polP, zz);
            polP = _mm_add_pd(polP, *(__m128d*)P5_hkQuaterniond);
            polP = _mm_mul_pd(polP, zz);

            __m128d polQ = zz;
            polQ = _mm_add_pd(polQ, *(__m128d*)Q1_hkQuaterniond);
            polQ = _mm_mul_pd(polQ, zz);
            polQ = _mm_add_pd(polQ, *(__m128d*)Q2_hkQuaterniond);
            polQ = _mm_mul_pd(polQ, zz);
            polQ = _mm_add_pd(polQ, *(__m128d*)Q3_hkQuaterniond);
            polQ = _mm_mul_pd(polQ, zz);
            polQ = _mm_add_pd(polQ, *(__m128d*)Q4_hkQuaterniond);
            polQ = _mm_mul_pd(polQ, zz);
            polQ = _mm_add_pd(polQ, *(__m128d*)Q5_hkQuaterniond);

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

// src: PC_PDB_2019 0x141aae050
void removeQuaternionAxisComponent(hkQuaterniond* rotation, hkVector4dParameter axis)
{
    hkVector4d rotatedAxis;
    rotatedAxis._setRotatedDir(*rotation, axis);
    const hkSimdDouble64 alignment = rotatedAxis.dot<3>(axis);
    const hkSimdDouble64 one = hkSimdDouble64::getConstant<HK_QUADREAL_1>();
    const hkSimdDouble64 tolerance = hkSimdDouble64::fromFloat(real_3f50624de0000000);

    hkSimdDouble64 zero;
    zero.setZero();

    if ((alignment - one).isGreater(zero - tolerance))
    {
        rotation->setIdentity();
    }
    else if ((one + alignment).isLess(tolerance))
    {
        hkVector4d rotationAxis;
        hkVector4dUtil::calculatePerpendicularVector(axis, rotationAxis);
        rotationAxis.normalize<3>();
        rotation->m_vec = rotationAxis;
        rotation->m_vec.setComponent<3>(zero);
    }
    else
    {
        const hkSimdDouble64 rotationAngle = hkSimdDouble64::convert(_mm_sub_pd(*(__m128d*)hkMath::hkSse_D_piOver2, arcSineOfAlignedAxes(alignment.m_real)));
        hkVector4d rotationAxis;
        rotationAxis.setCross(axis, rotatedAxis);
        rotationAxis.normalize<3>();
        rotation->setAxisAngle(rotationAxis, rotationAngle);
    }
}

