// Functions of Havok/common/base/math/matrix/hkMatrix3d in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ab3590  Havok/common/base/math/matrix/hkMatrix3d.cpp:264
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141ab3590
extern const __m128d hkMath_hkSse_doubleOne;

struct Schur
{
    hkDouble64 m_c;
    hkDouble64 m_s;
    int m_p;
    int m_q;
};

__forceinline hkDouble64 invSqrt(hkDouble64 r)
{
    const __m128d s = _mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&r));
    return _mm_cvtsd_f64(_mm_div_sd(hkMath_hkSse_doubleOne, s));
}

void constructSchurMatrix(const hkMatrix3d& M, int p, int q, Schur* S)
{
    S->m_p = p;
    S->m_q = q;

    const hkDouble64 a = M(p, q);
    if (a != 0.0)
    {
        const hkDouble64 t = (M(q, q) - M(p, p)) / (a * 2.0);
        const hkDouble64 h = hkMath::sqrt(t * t + 1.0);
        const hkDouble64 tau = (t >= 0.0) ? (1.0 / (h + t)) : (1.0 / (t - h));
        const hkDouble64 c = invSqrt(tau * tau + 1.0);
        S->m_c = c;
        S->m_s = c * tau;
    }
    else
    {
        S->m_c = 1.0;
        S->m_s = 0.0;
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
