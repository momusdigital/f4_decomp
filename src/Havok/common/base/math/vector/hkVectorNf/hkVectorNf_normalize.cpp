#include "f4_common.h"
#include "hkPlanarPrelude.h"

extern const float real_2edbe6ff;
extern const __m128 hkMath_hkSse_floatTwo;
extern const __m128 xmm_0000000000000000000000003f800000;

// src: PC_PDB_2019 0x1419b9040
hkSimdFloat32 hkVectorNf::normalize()
{
    hkSimdFloat32 len = length();
    if (_mm_cvtss_f32(len.m_real) > real_2edbe6ff)
    {
        hkSimdFloat32 invLen;
        __m128 estimate = _mm_rcp_ps(len.m_real);
        invLen.m_real = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatTwo, _mm_mul_ps(len.m_real, estimate)), estimate);
        mul(invLen);
    }
    else
    {
        int numVecs = (m_size + 3) >> 2;
        m_elements[0].m_quad = xmm_0000000000000000000000003f800000;
        hkVector4f* end = m_elements + numVecs;
        for (hkVector4f* cur = m_elements + 1; cur < end; ++cur)
        {
            cur->m_quad = _mm_setzero_ps();
        }
    }
    return len;
}
