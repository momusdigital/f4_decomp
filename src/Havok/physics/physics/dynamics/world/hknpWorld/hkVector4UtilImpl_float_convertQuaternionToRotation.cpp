#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"


extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0[4];
extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1[4];

// src: PC_PDB_2019 0x1414d2fd0
void hkVector4UtilImpl_float_convertQuaternionToRotation(hkQuaternionfParameter qi, hkRotationf& rotationOut)
{

	;


	const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
	const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw,xyzw);

	hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, (((1) << 6) | ((0) << 4) | ((0) << 2) | ((1))));
	hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, (((2) << 6) | ((2) << 4) | ((1) << 2) | ((1))) );
	tmp2 = _mm_mul_ps(tmp2,tmp3);

	hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, (((3) << 6) | ((3) << 4) | ((3) << 2) | ((2))) );
	hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, (((0) << 6) | ((1) << 4) | ((2) << 2) | ((2))) );
	tmp4 = _mm_mul_ps(tmp4,tmp5);

	hkQuadFloat32 tmp1 = _mm_mul_ss( xyzw, xyzw2 );


	hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
	tmp6 = _mm_sub_ss( tmp6, tmp1 );
	tmp6 = _mm_sub_ss( tmp6, tmp2 );


	tmp2 = _mm_xor_ps ( tmp2, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0 );
	tmp4 = _mm_xor_ps ( tmp4, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1 );
	tmp4 = _mm_add_ss ( tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
	tmp3 = _mm_sub_ps(tmp4,tmp2);
	rotationOut.setColumn<0>((const hkVector4f&)tmp3);


	tmp2 = _mm_move_ss( tmp2, tmp1 );
	tmp4 = _mm_xor_ps ( tmp4, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0 );
	tmp4 = _mm_sub_ps(tmp4,tmp2);
	tmp4 = _mm_shuffle_ps(tmp4, tmp4, (((2) << 6) | ((3) << 4) | ((0) << 2) | ((1))) );
	rotationOut.setColumn<1>((const hkVector4f&)tmp4);


	tmp3 = _mm_movehl_ps( tmp3, tmp4 );
	tmp3 = _mm_shuffle_ps(tmp3,tmp6, (((2) << 6) | ((0) << 4) | ((3) << 2) | ((1))) );
	rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}
