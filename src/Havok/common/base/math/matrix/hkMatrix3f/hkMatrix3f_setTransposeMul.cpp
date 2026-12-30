#include "f4_common.h"
#include "hkPlanarPrelude.h"

// this = Transpose(a) * b.  Each 3x3 block of products is transposed, and the three rows of a block
// add up lane-wise to a column of the result.
void hkMatrix3f::setTransposeMul(const hkMatrix3f& a, const hkMatrix3f& b)  // src: PC_PDB_2019 0x14169cc20
{
	hkVector4f c0, c1, c2;
	hkVector4f d0, d1, d2;
	hkVector4f e0, e1, e2;

	c0.setMul(a.m_col0, b.m_col0);
	c1.setMul(a.m_col1, b.m_col0);
	c2.setMul(a.m_col2, b.m_col0);
	{
		const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
		const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
		c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
		c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
		c2.m_quad = ctmp;
	}

	d0.setMul(a.m_col0, b.m_col1);
	d1.setMul(a.m_col1, b.m_col1);
	d2.setMul(a.m_col2, b.m_col1);
	{
		const hkQuadFloat32 tmp = _mm_unpacklo_ps(d0.m_quad, d1.m_quad);
		const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(d0.m_quad, d1.m_quad), d2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
		d0.m_quad = _mm_movelh_ps(tmp, d2.m_quad);
		d1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(d0.m_quad, tmp), d2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
		d2.m_quad = ctmp;
	}

	e0.setMul(a.m_col0, b.m_col2);
	e1.setMul(a.m_col1, b.m_col2);
	e2.setMul(a.m_col2, b.m_col2);
	{
		const hkQuadFloat32 tmp = _mm_unpacklo_ps(e0.m_quad, e1.m_quad);
		const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(e0.m_quad, e1.m_quad), e2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
		e0.m_quad = _mm_movelh_ps(tmp, e2.m_quad);
		e1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(e0.m_quad, tmp), e2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
		e2.m_quad = ctmp;
	}

	m_col0.setAdd(c0, c1);
	m_col0.add(c2);
	m_col1.setAdd(d0, d1);
	m_col1.add(d2);
	m_col2.setAdd(e0, e1);
	m_col2.add(e2);
}
