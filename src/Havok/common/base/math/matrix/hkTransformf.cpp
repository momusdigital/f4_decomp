// Functions of Havok/common/base/math/matrix/hkTransformf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141507880  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
__m128i hkMath_quadFabs_hkTransformf(const __m128i& value)
{
    __m128i result = _mm_slli_epi32(value, 1);
    return _mm_srli_epi32(result, 1);
}

// @f4 0x1415078a0  Havok/common/base/math/matrix/hkTransformf.cpp:357
namespace ns_hkTransformf_isApproximatelyEqual {

class hkTransformf
{
public:
    bool isApproximatelyEqual(const hkTransformf& t, float zero) const;
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1415078a0
bool hkTransformf::isApproximatelyEqual(const hkTransformf& t, float zero) const
{
    hkSimdFloat32 sZ;
    sZ.m_real = _mm_shuffle_ps(_mm_load_ss(&zero), _mm_load_ss(&zero), 0);
    if (m_rotation.isApproximatelyEqualSimd(t.m_rotation, sZ)) {
        __m128 diff = _mm_sub_ps(m_translation.m_quad, t.m_translation.m_quad);
    __m128 absDiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(absDiff, sZ.m_real)) & 7) == 7)
            return true;
    }
    return false;
}
}   // namespace ns_hkTransformf_isApproximatelyEqual

// @f4 0x141507920  Havok/common/base/math/matrix/hkTransformf.cpp:364
struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

struct Bounds
{
    Vec4 unk00;
    Vec4 unk10;
    Vec4 unk20;
    Vec4 unk30;
};

int hkTransformf_isApproximatelyEqualSimd(const Bounds* a, const Bounds* b, const Vec4* tolerance)
{
    __m128 d3 = _mm_sub_ps(*(const __m128*)&b->unk30, *(const __m128*)&a->unk30);
    __m128 d2 = _mm_sub_ps(*(const __m128*)&b->unk20, *(const __m128*)&a->unk20);
    __m128 d1 = _mm_sub_ps(*(const __m128*)&b->unk10, *(const __m128*)&a->unk10);

    d3 = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d3), 1), 1));
    d2 = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d2), 1), 1));
    d1 = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d1), 1), 1));

    __m128 m2 = _mm_max_ps(d2, d3);

    __m128 d0 = _mm_sub_ps(*(const __m128*)&b->unk00, *(const __m128*)&a->unk00);
    d0 = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d0), 1), 1));

    __m128 m0 = _mm_max_ps(d0, d1);
    m0 = _mm_max_ps(m0, m2);

    __m128 cmp = _mm_cmple_ps(m0, *(const __m128*)tolerance);
    int mask = _mm_movemask_ps(cmp) & 7;
    return mask == 7;
}

// @f4 0x141507a10  Havok/common/base/math/matrix/hkTransformf.cpp:175
namespace ns_hkTransformf_setMul {
typedef __int64 hkLong;


class hkMatrix3f
{
public:
    const hkVector4f& getColumn(int i) const { return (&m_col0)[i]; }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    const hkRotationf& getRotation() const { return m_rotation; }

    const hkVector4f& getColumn(int i) const { return (&m_rotation.m_col0)[i]; }

    hkVector4f& getColumn(int i) { return (&m_rotation.m_col0)[i]; }

    void setMul(const hkTransformf& aTb, const hkTransformf& bTc);

    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

namespace hkVector4fUtil
{
    __forceinline void rotatePoints(const hkMatrix3f& t, const hkVector4f* vectorsIn, int numVectors, hkVector4f* vectorsOut)
    {
        const __m128 c0 = t.getColumn(0).m_quad;
        const __m128 c1 = t.getColumn(1).m_quad;
        const __m128 c2 = t.getColumn(2).m_quad;
        __int64 i = numVectors - 1;
        const hkVector4f* pIn = vectorsIn + i;
        const hkLong offset = (const char*)vectorsOut - (const char*)vectorsIn;
        for (; i >= 0; --i, --pIn)
        {
            const __m128 b = pIn->m_quad;
            const __m128 x = _mm_shuffle_ps(b, b, _MM_SHUFFLE(0, 0, 0, 0));
            const __m128 y = _mm_shuffle_ps(b, b, _MM_SHUFFLE(1, 1, 1, 1));
            const __m128 z = _mm_shuffle_ps(b, b, _MM_SHUFFLE(2, 2, 2, 2));
            ((hkVector4f*)((char*)pIn + offset))->m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));
        }
    }
}

// src: PC_PDB_2019 0x141507a10 (Havok/Common/Base/Math/Matrix/hkTransformf.cpp)
void hkTransformf::setMul(const hkTransformf& aTb, const hkTransformf& bTc)
{
    hkVector4fUtil::rotatePoints(aTb.getRotation(), &bTc.getColumn(0), 4, &getColumn(0));
    m_translation.add(aTb.m_translation);
}
}   // namespace ns_hkTransformf_setMul

// @f4 0x141507d90  Havok/common/base/math/matrix/hkTransformf.cpp:54
namespace ns_hkTransformf_get4x4ColumnMajor_double {
extern __m128 g_vectorfConstants_3_m128_f32_0;

class hkVector4f { public: float m_values[4]; };
class hkRotationf { public: hkVector4f m_columns[3]; };
class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
    void get4x4ColumnMajor(double* d) const;
};

// src: PC_PDB_2019 0x141507d90
void hkTransformf::get4x4ColumnMajor(double* d) const
{
    __m128 c0 = _mm_load_ps(m_rotation.m_columns[0].m_values);
    __m128 c1 = _mm_load_ps(m_rotation.m_columns[1].m_values);
    __m128 c2 = _mm_load_ps(m_rotation.m_columns[2].m_values);
    __m128 t  = _mm_load_ps(m_translation.m_values);

    c0 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(c0), 4), 4));
    c1 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(c1), 4), 4));
    c2 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(c2), 4), 4));

    __m128 hi = _mm_unpackhi_ps(t, g_vectorfConstants_3_m128_f32_0);
    t = _mm_shuffle_ps(t, hi, 0xc4);

    _mm_store_pd(d,      _mm_cvtps_pd(c0));
    _mm_store_pd(d + 2,  _mm_cvtps_pd(_mm_movehl_ps(c0, c0)));
    _mm_store_pd(d + 4,  _mm_cvtps_pd(c1));
    _mm_store_pd(d + 6,  _mm_cvtps_pd(_mm_movehl_ps(c1, c1)));
    _mm_store_pd(d + 8,  _mm_cvtps_pd(c2));
    _mm_store_pd(d + 10, _mm_cvtps_pd(_mm_movehl_ps(c2, c2)));
    _mm_store_pd(d + 12, _mm_cvtps_pd(t));
    _mm_store_pd(d + 14, _mm_cvtps_pd(_mm_movehl_ps(t, t)));
}
}   // namespace ns_hkTransformf_get4x4ColumnMajor_double

// @f4 0x141507e80  Havok/common/base/math/matrix/hkTransformf.cpp:130
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

// src: PC_PDB_2019 0x141507e80
void setTransformFromDoubleColumns(hkTransformf* __restrict transform, const double* input)
{
    hkVector4f col0, col1, col2, col3;
    col0.load<4>(input + 0);
    col1.load<4>(input + 4);
    col2.load<4>(input + 8);
    col3.load<4>(input + 12);
    col0.zeroComponent<3>();
    col1.zeroComponent<3>();
    col2.zeroComponent<3>();
    col3.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    transform->getRotation().setCols(col0, col1, col2);
    transform->setTranslation(col3);
}
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141507fe0  Havok/common/base/math/matrix/hkTransformf.cpp:347
struct Transform
{
    uint8_t unk00[0x30];
    float x;
    float y;
    float z;
    float w;
};

bool hkRotationf_isOk(void* object);

bool hkTransformf_isOk(void* object)
{
    Transform* transform = (Transform*)object;
    __m128 v = _mm_load_ps(&transform->x);
    int mask = _mm_movemask_ps(_mm_cmpord_ps(v, v)) & 7;
    if (mask == 7)
    {
        if (hkRotationf_isOk(object))
            return true;
    }
    return false;
}

// @f4 0x141508060  Havok/common/base/math/matrix/hkmatrix3util.inl:414
template <typename T>
class hkMatrix3UtilImpl;

template <>
class hkMatrix3UtilImpl<float>
{
public:
    static void _computeMulInverse(const hkMatrix3f& mtxA, const hkRotationf& mtxB, hkMatrix3f& mtxOut);
};

// src: PC_PDB_2019 0x141508060
void hkMatrix3UtilImpl<float>::_computeMulInverse(const hkMatrix3f& mtxA, const hkRotationf& mtxB, hkMatrix3f& mtxOut)
{
    hkMatrix3f invB;
    invB._setTranspose(mtxB);
    const __m128 a0 = mtxA.getColumn<0>().m_quad;
    const __m128 a2 = mtxA.getColumn<2>().m_quad;
    const __m128 a1 = mtxA.getColumn<1>().m_quad;
    hkMatrix3f ret;
    for (int i = 2; i >= 0; --i)
    {
        __m128 col = invB.getColumn(i).m_quad;
        __m128 y = _mm_shuffle_ps(col, col, 0x55);
        __m128 x = _mm_shuffle_ps(col, col, 0x00);
        __m128 z = _mm_shuffle_ps(col, col, 0xaa);
        ret.getColumn(i).m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(y, a1), _mm_mul_ps(x, a0)), _mm_mul_ps(z, a2));
    }
    mtxOut = ret;
}

// @f4 0x141508110  Havok/common/base/math/matrix/hktransformutil.inl:15
namespace ns_hkTransformUtilImpl_float_computeMulInverse {
template <typename FT>
class hkTransformUtilImpl
{
public:
    static void _computeMulInverse(const hkTransformf& t1, const hkTransformf& t2,
                                   hkTransformf& resultOut);
};

// src: PC_PDB_2019 0x141508110
template <>
void hkTransformUtilImpl<float>::_computeMulInverse(const hkTransformf& t1, const hkTransformf& t2,
                                                    hkTransformf& resultOut)
{
    hkRotationf inverse;
    inverse._setTranspose(t2.getRotation());

    hkMatrix3f basis;
    basis.setColumn<0>(t1.getColumn<0>());
    basis.setColumn<2>(t1.getColumn<2>());
    basis.setColumn<1>(t1.getColumn<1>());

    hkRotationf rotation;
    for (int i = 2; i >= 0; --i)
        rotation.getColumn(i)._setRotatedDir(basis, inverse.getColumn(i));

    hkVector4f offset;
    offset._setRotatedDir(rotation, t2.getTranslation());
    hkVector4f translation;
    translation.setSub(t1.getTranslation(), offset);
    resultOut.getRotation() = rotation;
    resultOut.getTranslation() = translation;
}
}   // namespace ns_hkTransformUtilImpl_float_computeMulInverse
