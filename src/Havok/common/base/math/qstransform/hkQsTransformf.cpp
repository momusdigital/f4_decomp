// Functions of Havok/common/base/math/qstransform/hkQsTransformf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418711b0  Havok/common/base/math/qstransform/hkQsTransformf.cpp:113
namespace ns_hkQsTransformf_setFromTransformNoScale {
extern __m128 g_vectorfConstants_3_m128_f32_0;

void hkQuaternionf_set(void* target);

struct hkQsTransformf {
    __m128 unk00;
    uint64_t unk10;
    uint64_t unk18;
    __m128 unk20;
};

struct hkTransformf {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    __m128 unk30;
};

void hkQsTransformf_setFromTransformNoScale(hkQsTransformf* self, const hkTransformf& transform)
{
    hkQuaternionf_set(&self->unk10);
    self->unk00 = transform.unk30;
    self->unk20 = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_hkQsTransformf_setFromTransformNoScale

// @f4 0x1418711f0  Havok/common/base/math/qstransform/hkQsTransformf.cpp:120
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Src {
    Vec4 vec;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Vec4 vec;
};

void hkRotationf_set(Dst* dst, uint64_t* src);

void hkQsTransformf_copyToTransformNoScale(Src* src, Dst* dst)
{
    hkRotationf_set(dst, &src->unk10);
    __m128 v = *(__m128*)&src->vec;
    *(__m128*)&dst->vec = v;
}

// @f4 0x141871230  Havok/common/base/math/qstransform/hkQsTransformf.cpp:125
void hkQsTransformf_set4x4ColumnMajor();

void hkQsTransformf_setFromTransform_hkTransformf(void)
{
    hkQsTransformf_set4x4ColumnMajor();
    return;
}

// @f4 0x141871240  Havok/common/base/math/qstransform/hkQsTransformf.cpp:133
// src: PC_PDB_2019 0x141871240
extern const __m128 g_vectorfConstants_3_m128_f32_0;
// src: PC_PDB_2019 0x141871240
void hkQsTransformf_setFromTransform_hkQTransformf(void* dst, const float* src) {
    __m128 first = _mm_load_ps(src);
    __m128* pDst = (__m128*)dst;
    pDst[1] = first;
    __m128 second = _mm_load_ps(src + 4);
    pDst[0] = second;
    pDst[2] = g_vectorfConstants_3_m128_f32_0;
}

// @f4 0x141871260  Havok/common/base/math/qstransform/hkQsTransformf.cpp:140
void hkQsTransformf_get4x4ColumnMajor();

void hkQsTransformf_copyToTransform(void)
{
    hkQsTransformf_get4x4ColumnMajor();
    return;
}

// @f4 0x141871340  Havok/common/base/math/qstransform/hkQsTransformf.cpp:93
namespace ns_hkQsTransformf_set4x4ColumnMajor {
struct hkQsTransformf
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct ParseResult
{
    hkQsTransformf data;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint8_t unke0;
    uint8_t flag;
};

void hkMatrixDecompositionImpl_float_decompose4x4ColTransform(void* source, ParseResult* result);

bool hkQsTransformf_set4x4ColumnMajor(hkQsTransformf* output, void* p)
{
    ParseResult decomposition;
    hkMatrixDecompositionImpl_float_decompose4x4ColTransform(p, &decomposition);
    *output = decomposition.data;
    return decomposition.flag == 0;
}
}   // namespace ns_hkQsTransformf_set4x4ColumnMajor

// @f4 0x1418713a0  Havok/common/base/math/qstransform/hkQsTransformf.cpp:103
namespace ns_hkQsTransformf_set {
struct hkQsTransformf
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct ParseResult
{
    hkQsTransformf data;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint8_t unke0;
    uint8_t flag;
};

void hkMatrixDecompositionImpl_float_decomposeMatrix(void* source, ParseResult* result);

bool hkQsTransformf_set(hkQsTransformf* output, void* m)
{
    ParseResult decomposition;
    hkMatrixDecompositionImpl_float_decomposeMatrix(m, &decomposition);
    *output = decomposition.data;
    return decomposition.flag == 0;
}
}   // namespace ns_hkQsTransformf_set

// @f4 0x141871400  Havok/common/base/math/qstransform/hkQsTransformf.cpp:146
namespace ns_hkQsTransformf_isOk {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;



class hkQsTransformf
{
public:
    bool isOk(float epsilon) const;

    hkVector4f    m_translation;
    hkQuaternionf m_rotation;
    hkVector4f    m_scale;
};

// True when translation and scale have no NaN in x, y, z and the rotation is a valid (normalized) quaternion.
// src: PC_PDB_2019 0x141871400
bool hkQsTransformf::isOk(float epsilon) const
{
    const __m128 translationOrdered = _mm_cmpord_ps(m_translation.m_quad, m_translation.m_quad);
    const __m128 scaleOrdered = _mm_cmpord_ps(m_scale.m_quad, m_scale.m_quad);
    const bool rotationOk = m_rotation.isOk(epsilon) != 0;
    return ((_mm_movemask_ps(translationOrdered) & 7) == 7) && ((_mm_movemask_ps(scaleOrdered) & 7) == 7) && rotationOk;
}
}   // namespace ns_hkQsTransformf_isOk

// @f4 0x141871470  Havok/common/base/math/qstransform/hkQsTransformf.cpp:154
namespace ns_hkQsTransformf_isApproximatelyEqual {

static __forceinline __m128 absVec(__m128 v)
{
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
}

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
    bool isApproximatelyEqual(const hkQsTransformf& other, float epsilon) const;
};

// src: PC_PDB_2019 0x141871470
bool hkQsTransformf::isApproximatelyEqual(const hkQsTransformf& other, float epsilon) const
{
    __m128 q = m_rotation.m_vec.m_quad;
    __m128 d = _mm_mul_ps(other.m_rotation.m_vec.m_quad, q);
    __m128 t = _mm_shuffle_ps(d, d, 0x4e);
    t = _mm_add_ps(t, d);
    d = _mm_shuffle_ps(t, t, 0xb1);
    d = _mm_add_ps(d, t);

    __m128 eps = _mm_load_ss(&epsilon);
    eps = _mm_shuffle_ps(eps, eps, 0);
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(d), 31), 31));
    __m128 flipped = _mm_xor_ps(sign, other.m_rotation.m_vec.m_quad);
    return _mm_movemask_ps(_mm_cmple_ps(absVec(_mm_sub_ps(q, flipped)), eps)) == 0xf &&
           (_mm_movemask_ps(_mm_cmple_ps(absVec(_mm_sub_ps(m_translation.m_quad, other.m_translation.m_quad)), eps)) & 7) == 7 &&
           (_mm_movemask_ps(_mm_cmple_ps(absVec(_mm_sub_ps(m_scale.m_quad, other.m_scale.m_quad)), eps)) & 7) == 7;
}
}   // namespace ns_hkQsTransformf_isApproximatelyEqual

// @f4 0x141871570  Havok/common/base/math/qstransform/hkQsTransformf.cpp:59
namespace ns_hkQsTransformf_fastRenormalizeBatch_2 {
// src: PC_PDB_2019 0x141871570

extern "C" const __m128 hkMath_hkSse_floatTwo;

struct hkSimdFloat32 {
    __m128 m_real;
    inline void setFromFloat(const float& x) {
        __m128 fx = _mm_load_ss(&x);
        m_real = _mm_shuffle_ps(fx, fx, 0);
    }
    inline void setReciprocal(const hkSimdFloat32& a) {
        __m128 rb = _mm_rcp_ps(a.m_real);
        __m128 rbr = _mm_mul_ps(a.m_real, rb);
        __m128 d = _mm_sub_ps(hkMath_hkSse_floatTwo, rbr);
        m_real = _mm_mul_ps(rb, d);
    }
};

struct hkVector4f {
    __m128 m_quad;
    inline void mul(const hkSimdFloat32& r) {
        m_quad = _mm_mul_ps(r.m_real, m_quad);
    }
};


class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;

    static void fastRenormalizeBatch(hkQsTransformf* poseOut, float weight, unsigned int numTransforms);
    static void fastRenormalizeQuaternionBatch(hkQsTransformf* poseOut, unsigned int numTransforms);
};

void hkQsTransformf::fastRenormalizeBatch(hkQsTransformf* poseOut, float weight, unsigned int numTransforms) {
    hkSimdFloat32 w;
    w.setFromFloat(weight);
    hkSimdFloat32 invWeight;
    invWeight.setReciprocal(w);

    for (unsigned int i = 0; i < numTransforms; ++i) {
        hkSimdFloat32 a = invWeight;
        hkSimdFloat32 b = invWeight;
        poseOut[i].m_translation.mul(a);
        poseOut[i].m_scale.mul(b);
    }

    fastRenormalizeQuaternionBatch(poseOut, numTransforms);
}
}   // namespace ns_hkQsTransformf_fastRenormalizeBatch_2

// @f4 0x1418717b0  Havok/common/base/math/matrix/hkmatrixdecomposition.inl:11
extern void hkMatrixDecompositionImpl_float_decomposeMatrix(uint64_t, uint64_t);
extern void hkMatrix4f_set4x4ColumnMajor(uint64_t, uint64_t);

void hkMatrixDecompositionImpl_float_decompose4x4ColTransform(uint64_t matrixIn,uint64_t decompOut)
{
  uint8_t buffer48 [64];

  hkMatrix4f_set4x4ColumnMajor((uint64_t)(buffer48), (uint64_t)(matrixIn));
  hkMatrixDecompositionImpl_float_decomposeMatrix((uint64_t)(buffer48), (uint64_t)(decompOut));
  return;
}
