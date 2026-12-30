#include "f4_common.h"
#include "hkPlanarPrelude.h"

// The quaternion conversion is written out as in the verified hkVector4UtilImpl<double>::convertQuaternionToRotation
// 0x141a96b90: the kit's inline copy reads g_vectordConstants, which the symbol map does not bind yet
// (expected at 0x1438287f0: g_vectorfConstants 0x143828450 + 58 entries of 16 bytes).
extern const __m128d hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskY; // negateMaskY
extern const __m128d hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskX; // negateMaskX
extern const __m128d hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskXY; // negateMaskXY
extern const __m128d g_vectordConstants_29_xy_m128d_f64_0; // g_vectordConstants[HK_QUADREAL_1000].xy

// src: PC_PDB_2019 0x141a95ec0
// Sets the rotation from a unit quaternion (hkVector4UtilImpl<double>::convertQuaternionToRotation inlined).
void hkRotationd::set(hkQuaterniondParameter qi)
{
	// Q14: the body of the inline hkVector4UtilImpl<double>::convertQuaternionToRotation (as in its verified copy 0x141a96b90) is
	// written out with DAT_ constants: the kit inline needs g_vectordConstants, which the map does not name yet.
	const hkQuadDouble64 xyzw = qi.m_vec.m_quad;
	hkQuadDouble64 xyzw2;
	xyzw2.xy = _mm_add_pd(xyzw.xy, xyzw.xy);
	xyzw2.zw = _mm_add_pd(xyzw.zw, xyzw.zw);

	__m128d z2z2 = _mm_unpacklo_pd(xyzw2.zw, xyzw2.zw);
	__m128d tmp1 = _mm_mul_sd(xyzw.xy, xyzw2.xy);

	hkQuadDouble64 tmp2;
	{
		__m128d yx = _mm_shuffle_pd(xyzw.xy, xyzw.xy, 1);
		__m128d y2y2 = _mm_unpackhi_pd(xyzw2.xy, xyzw2.xy);
		tmp2.xy = _mm_mul_pd(yx, y2y2);
		tmp2.zw = _mm_mul_pd(xyzw.xy, z2z2);
	}

	hkQuadDouble64 tmp4;
	{
		__m128d ww = _mm_unpackhi_pd(xyzw.zw, xyzw.zw);
		__m128d y2x2 = _mm_shuffle_pd(xyzw2.xy, xyzw2.xy, 1);
		tmp4.xy = _mm_mul_pd(xyzw.zw, z2z2);
		tmp4.zw = _mm_mul_pd(ww, y2x2);
	}

	__m128d tmp6 = g_vectordConstants_29_xy_m128d_f64_0;
	tmp6 = _mm_sub_sd(tmp6, tmp1);
	tmp6 = _mm_sub_sd(tmp6, tmp2.xy);

	tmp2.xy = _mm_xor_pd(tmp2.xy, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskY);
	tmp2.zw = _mm_xor_pd(tmp2.zw, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskXY);
	tmp4.xy = _mm_xor_pd(tmp4.xy, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskX);
	tmp4.zw = _mm_xor_pd(tmp4.zw, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskXY);
	tmp4.xy = _mm_add_sd(tmp4.xy, g_vectordConstants_29_xy_m128d_f64_0);
	hkVector4d tmp3;
	{
		tmp3.m_quad.xy = _mm_sub_pd(tmp4.xy, tmp2.xy);
		tmp3.m_quad.zw = _mm_sub_pd(tmp4.zw, tmp2.zw);
	}
	setColumn<0>(tmp3);

	tmp2.xy = _mm_move_sd(tmp2.xy, tmp1);
	tmp4.xy = _mm_xor_pd(tmp4.xy, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskY);
	tmp4.zw = _mm_xor_pd(tmp4.zw, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskXY);
	tmp4.xy = _mm_sub_pd(tmp4.xy, tmp2.xy);
	tmp4.zw = _mm_sub_pd(tmp4.zw, tmp2.zw);
	hkVector4d tmp5;
	{
		tmp5.m_quad.xy = _mm_shuffle_pd(tmp4.xy, tmp4.xy, 1);
		tmp5.m_quad.zw = _mm_shuffle_pd(tmp4.zw, tmp4.zw, 1);
	}
	setColumn<1>(tmp5);

	{
		tmp3.m_quad.xy = _mm_unpackhi_pd(tmp5.m_quad.zw, tmp3.m_quad.zw);
		tmp3.m_quad.zw = tmp6;
	}
	setColumn<2>(tmp3);
}
