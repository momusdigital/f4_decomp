#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141a7e0d0
void hkMatrix4d::transpose()
{
	__m128d t1 = m_col1.m_quad.xy;
	m_col1.m_quad.xy = _mm_unpackhi_pd(m_col0.m_quad.xy, m_col1.m_quad.xy);
	m_col0.m_quad.xy = _mm_unpacklo_pd(m_col0.m_quad.xy, t1);

	__m128d t2 = m_col3.m_quad.zw;
	m_col3.m_quad.zw = _mm_unpackhi_pd(m_col2.m_quad.zw, m_col3.m_quad.zw);
	m_col2.m_quad.zw = _mm_unpacklo_pd(m_col2.m_quad.zw, t2);

	t1 = m_col0.m_quad.zw;
	t2 = m_col1.m_quad.zw;
	m_col0.m_quad.zw = _mm_unpacklo_pd(m_col2.m_quad.xy, m_col3.m_quad.xy);
	m_col1.m_quad.zw = _mm_unpackhi_pd(m_col2.m_quad.xy, m_col3.m_quad.xy);
	m_col2.m_quad.xy = _mm_unpacklo_pd(t1, t2);
	m_col3.m_quad.xy = _mm_unpackhi_pd(t1, t2);
}
