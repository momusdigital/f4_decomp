// Functions of Havok/common/base/math/matrix/hkMatrix3f in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14169dcb0  Havok/common/base/math/matrix/hkMatrix3f.cpp:260
struct hkMatrix3f
{
    float m_col[3][4];
};

struct SchurMatrix
{
    float c;
    float s;
    int p;
    int q;
};

static inline float hkSqrt(float x)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&x)));
}

extern const __m128 hkMath_hkSse_floatOne;

static inline float hkSqrtInverse(float x)
{
    return _mm_cvtss_f32(_mm_div_ss(hkMath_hkSse_floatOne, _mm_sqrt_ss(_mm_load_ss(&x))));
}

// src: PC_PDB_2019 0x14169dcb0
void _constructSchurMatrix(const hkMatrix3f& M, int p, int q, SchurMatrix& S)
{
    S.q = q;
    S.p = p;

    float off = M.m_col[q][p];
    if (off != 0.0f)
    {
        float tau = (M.m_col[q][q] - M.m_col[p][p]) / (2.0f * off);
        float root = hkSqrt(1.0f + tau * tau);
        float t;
        if (tau >= 0.0f)
        {
            t = 1.0f / (tau + root);
        }
        else
        {
            t = 1.0f / (tau - root);
        }
        float c = hkSqrtInverse(1.0f + t * t);
        S.c = c;
        S.s = c * t;
    }
    else
    {
        S.c = 1.0f;
        S.s = 0.0f;
    }
}
