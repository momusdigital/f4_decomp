#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"


// Unit-local copy of hkMath::quadAsin: the constant tables are this unit's instances.
extern __declspec(align(16)) const hkInt32 linearLimit_hkGeometryUtils[4];
extern __declspec(align(16)) const hkInt32 coeff4_hkGeometryUtils[4];
extern __declspec(align(16)) const hkInt32 coeff3_hkGeometryUtils[4];
extern __declspec(align(16)) const hkInt32 coeff2_hkGeometryUtils[4];
extern __declspec(align(16)) const hkInt32 coeff1_hkGeometryUtils[4];
extern __declspec(align(16)) const hkInt32 coeff0_hkGeometryUtils[4];
static __forceinline __m128 unitQuadAsin(const __m128& xx)
	{

		__m128 a = _mm_andnot_ps( *(__m128*)hkMath::hkSse_signMask, xx); a = _mm_min_ps(*(__m128*)hkMath::hkSse_floatOne,a);
		__m128 sign = _mm_and_ps(*(__m128*)hkMath::hkSse_signMask, xx);


		__m128 lessLimit = _mm_cmplt_ps(a,*(__m128*)linearLimit_hkGeometryUtils);


		__m128 zGT = _mm_mul_ps(*(__m128*)hkMath::hkSse_floatHalf, _mm_sub_ps(*(__m128*)hkMath::hkSse_floatOne, a));
		__m128 xGT = _mm_sqrt_ps(zGT);


		__m128 xLE = a;
		__m128 zLE = _mm_mul_ps(xLE,xLE);


		__m128 rangeMask = _mm_cmpgt_ps(a, *(__m128*)hkMath::hkSse_floatHalf);

		__m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE),_mm_and_ps(rangeMask, xGT));
		__m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE),_mm_and_ps(rangeMask, zGT));


		__m128 zz = _mm_mul_ps(*(__m128*)coeff4_hkGeometryUtils, z);
		zz = _mm_add_ps(*(__m128*)coeff3_hkGeometryUtils, zz);
		zz = _mm_mul_ps(zz,z);
		zz = _mm_add_ps(*(__m128*)coeff2_hkGeometryUtils, zz);
		zz = _mm_mul_ps(zz,z);
		zz = _mm_add_ps(*(__m128*)coeff1_hkGeometryUtils, zz);
		zz = _mm_mul_ps(zz,z);
		zz = _mm_add_ps(*(__m128*)coeff0_hkGeometryUtils, zz);
		zz = _mm_mul_ps(zz,z);
		zz = _mm_mul_ps(zz,x);
		zz = _mm_add_ps(zz,x);


		__m128 zzGT = _mm_add_ps(zz,zz);
		zzGT = _mm_sub_ps(*(__m128*)hkMath::hkSse_piOver2,zzGT);


		zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz),_mm_and_ps(rangeMask, zzGT));

		zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz),_mm_and_ps(lessLimit, a));


		zz = _mm_xor_ps(zz, sign);

		return zz;
	}

// src: PC_PDB_2019 0x141837160
hkSimdFloat32 hkVector4UtilImpl_float_aSin(hkSimdFloat32Parameter r)
{
    hkSimdFloat32 result;
    result.m_real = unitQuadAsin(r.m_real);
    return result;
}
