// src: PC_PDB_2019 0x14197dae0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Writes the matrix as sixteen doubles in row-major order: transpose the
// four float columns into rows, then widen each half row to two doubles.
void hkMatrix4f::get4x4RowMajor(hkDouble64* __restrict d) const
{
    __m128 row0 = m_col0.m_quad;
    __m128 row1 = m_col1.m_quad;
    __m128 row2 = m_col2.m_quad;
    __m128 row3 = m_col3.m_quad;
    _MM_TRANSPOSE4_PS(row0, row1, row2, row3);

    _mm_store_pd(d + 0, _mm_cvtps_pd(row0));
    _mm_store_pd(d + 2, _mm_cvtps_pd(_mm_movehl_ps(row0, row0)));
    _mm_store_pd(d + 4, _mm_cvtps_pd(row1));
    _mm_store_pd(d + 6, _mm_cvtps_pd(_mm_movehl_ps(row1, row1)));
    _mm_store_pd(d + 8, _mm_cvtps_pd(row2));
    _mm_store_pd(d + 10, _mm_cvtps_pd(_mm_movehl_ps(row2, row2)));
    _mm_store_pd(d + 12, _mm_cvtps_pd(row3));
    _mm_store_pd(d + 14, _mm_cvtps_pd(_mm_movehl_ps(row3, row3)));
}
