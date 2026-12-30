#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_pi hkMath_hkSse_pi
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"


// Unit-local copy of hkMath::quadAtan2: the constant tables are this unit's instances.
extern __declspec(align(16)) const hkInt32 a1_hkpInternalConstraintUtils[4];
extern __declspec(align(16)) const hkInt32 e1_hkpInternalConstraintUtils[4];
extern __declspec(align(16)) const hkInt32 a0_hkpInternalConstraintUtils[4];
extern __declspec(align(16)) const hkInt32 d1_hkpInternalConstraintUtils[4];
extern __declspec(align(16)) const hkInt32 e0_hkpInternalConstraintUtils[4];
extern __declspec(align(16)) const hkInt32 b1_hkpInternalConstraintUtils[4];
extern __declspec(align(16)) const hkInt32 b0_hkpInternalConstraintUtils[4];
extern __declspec(align(16)) const hkInt32 d0_hkpInternalConstraintUtils[4];
static __forceinline __m128 unitQuadAtan(const __m128& inX)
	{

		__m128 x = inX;


		__m128 sign = _mm_and_ps(*(__m128*)hkMath::hkSse_signMask, x);
		__m128 xabs = _mm_andnot_ps(*(__m128*)hkMath::hkSse_signMask, x);


		__m128 inv_x = hkMath::quadReciprocal(x);
		inv_x = _mm_xor_ps(inv_x, *(__m128*)hkMath::hkSse_signMask);


		__m128 select = _mm_cmpgt_ps(xabs, *(__m128*)hkMath::hkSse_floatOne);


		sign = _mm_or_ps(sign, *(__m128*)hkMath::hkSse_piOver2);
		__m128 bias = _mm_and_ps(sign, select);

		x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));


		__m128  z  = _mm_mul_ps(x,x);
		__m128  zm = _mm_mul_ps(z,x);
		bias = _mm_add_ps(bias,x);


		__m128 y  = _mm_add_ps(_mm_mul_ps(z, *(__m128*)a1_hkpInternalConstraintUtils), *(__m128*)a0_hkpInternalConstraintUtils);
		__m128 z0 = _mm_add_ps(z, *(__m128*)b1_hkpInternalConstraintUtils);
		__m128 z1 = _mm_add_ps(z, *(__m128*)d1_hkpInternalConstraintUtils);
		__m128 z2 = _mm_add_ps(z, *(__m128*)e1_hkpInternalConstraintUtils);
		__m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z),*(__m128*)b0_hkpInternalConstraintUtils);
		__m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z),*(__m128*)d0_hkpInternalConstraintUtils);
		__m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z),*(__m128*)e0_hkpInternalConstraintUtils);
		y   = _mm_mul_ps(zm,y);
		y0  = _mm_mul_ps(y1,y0);
		y2  = _mm_mul_ps(y,y2);
		y0  = _mm_add_ps(_mm_mul_ps(y0,y2),bias);

		return y0;
	}
static __forceinline __m128 unitQuadAtan2(const __m128& y, const __m128& x)
	{
		__m128 xIsZero  = _mm_cmpeq_ps(x, _mm_setzero_ps());
		__m128 yIsZero  = _mm_cmpeq_ps(y, _mm_setzero_ps());
		__m128 xIsNeg   = _mm_cmplt_ps(x, _mm_setzero_ps());
		__m128 ySign    = _mm_and_ps(*(__m128*)hkMath::hkSse_signMask, y);

		__m128 ratio = _mm_div_ps(y, x);
		__m128 z = unitQuadAtan( ratio );
		z = _mm_andnot_ps(_mm_or_ps(xIsZero,yIsZero), z);


		__m128 wx = _mm_and_ps(xIsNeg, *(__m128*)hkMath::hkSse_pi);
		wx = _mm_xor_ps(wx, ySign);


		__m128 wy = _mm_xor_ps(*(__m128*)hkMath::hkSse_piOver2, ySign);
		wy = _mm_andnot_ps(yIsZero, wy);

		__m128 w = _mm_or_ps(_mm_and_ps(xIsZero,wy), _mm_andnot_ps(xIsZero, wx));


		__m128 result = _mm_add_ps(w, z);

		return result;
	}

// src: PC_PDB_2019 0x141932150
hkSimdFloat32 hkVector4UtilImpl_float_atan2_hkSimdFloat32(hkSimdFloat32Parameter y, hkSimdFloat32Parameter x)
{
    hkSimdFloat32 result;
    result.m_real = unitQuadAtan2(y.m_real, x.m_real);
    return result;
}
