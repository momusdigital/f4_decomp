#include "f4_common.h"
#include <xmmintrin.h>
#include "types/hkVector4f.h"
#include "types/hkSimdFloat32.h"
#include "types/hkMatrix4f.h"


#define SPLAT(v, i) _mm_shuffle_ps(v, v, _MM_SHUFFLE(i, i, i, i))

static inline __m128 sumXYZ(__m128 v)
{
    return _mm_add_ps(_mm_add_ps(SPLAT(v, 1), SPLAT(v, 0)), SPLAT(v, 2));
}

static inline void setY(hkVector4f& dst, __m128 value)
{
    __m128 old = dst.m_quad;
    dst.m_quad = _mm_shuffle_ps(_mm_unpacklo_ps(old, value), old, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkgpConvexHullImpl
{
public:
    template <int I, int J, int K>
    void accumulateMass(const hkMatrix4f& mTransposed, const hkSimdFloat32& det, hkVector4f& diag, hkVector4f& offd);
};

// src: PC_PDB_2019 0x14181d390
template <>
void hkgpConvexHullImpl::accumulateMass<1, 2, 0>(const hkMatrix4f& mTransposed, const hkSimdFloat32& det, hkVector4f& diag, hkVector4f& offd)
{
    __m128 a = mTransposed.m_col1.m_quad;
    __m128 t = _mm_mul_ps(_mm_add_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)), a), a);
    __m128 d = _mm_add_ps(_mm_mul_ps(sumXYZ(t), det.m_real), SPLAT(diag.m_quad, 1));
    setY(diag, d);

    __m128 c = mTransposed.m_col2.m_quad;
    __m128 b = mTransposed.m_col0.m_quad;
    __m128 o = _mm_add_ps(_mm_mul_ps(sumXYZ(b), sumXYZ(c)), sumXYZ(_mm_mul_ps(b, c)));
    o = _mm_add_ps(_mm_mul_ps(o, det.m_real), SPLAT(offd.m_quad, 1));
    setY(offd, o);
}
