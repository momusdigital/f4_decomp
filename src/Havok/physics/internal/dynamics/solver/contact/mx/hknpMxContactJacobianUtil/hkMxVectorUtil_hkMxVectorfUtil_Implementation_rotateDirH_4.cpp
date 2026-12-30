#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141998d10
// Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactJacobianUtil.cpp

extern const __m128 g_vectorfConstants_18_m128_f32_0;

namespace hkMxVectorUtil
{
namespace hkMxVectorfUtil_Implementation
{

__forceinline void RotDir(hkVector4f& out, const hkQuaternionf& quat, const hkVector4f& direction)
{
	const __m128 q = quat.m_vec.m_quad;
	const __m128 d = direction.m_quad;

	const __m128 qreal = _mm_shuffle_ps(q, q, 0xff);
	const __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(qreal, qreal), g_vectorfConstants_18_m128_f32_0);

	const __m128 prod = _mm_mul_ps(d, q);
	const __m128 imagDotDir = _mm_add_ps(
		_mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55), _mm_shuffle_ps(prod, prod, 0x00)),
		_mm_shuffle_ps(prod, prod, 0xaa));

	__m128 ret = _mm_mul_ps(d, q2minus1);
	ret = _mm_add_ps(ret, _mm_mul_ps(q, imagDotDir));

	__m128 cross = _mm_sub_ps(
		_mm_mul_ps(_mm_shuffle_ps(d, d, 0xc9), q),
		_mm_mul_ps(_mm_shuffle_ps(q, q, 0xc9), d));
	cross = _mm_shuffle_ps(cross, cross, 0xc9);

	ret = _mm_add_ps(ret, _mm_mul_ps(cross, qreal));
	out.m_quad = _mm_add_ps(ret, ret);
}

template <>
void rotateDirH<4>(const hkQuaternionf* mat, const hkVector4f* vIn, hkVector4f* vOut)
{
	RotDir(vOut[0], mat[0], vIn[0]);
	RotDir(vOut[1], mat[1], vIn[1]);
	RotDir(vOut[2], mat[2], vIn[2]);
	RotDir(vOut[3], mat[3], vIn[3]);
}

}
}
