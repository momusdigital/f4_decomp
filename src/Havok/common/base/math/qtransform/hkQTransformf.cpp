// Functions of Havok/common/base/math/qtransform/hkQTransformf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1420055e0  Havok/common/base/math/qtransform/hkQTransformf.cpp:15
namespace ns_hkQTransformf_setInverse {
// src: PC_PDB_2019 0x1420055e0
// hkQTransformf::setInverse(hkQTransformf const& qt)

extern const __m128 g_vectorfConstants_18_m128_f32_0;

class hkSimdFloat32
{
public:
    __m128 m_quad;
    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_quad(q) {}
    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& o) const {
        return _mm_mul_ps(m_quad, o.m_quad);
    }
    __forceinline hkSimdFloat32 operator-(const hkSimdFloat32& o) const {
        return _mm_sub_ps(m_quad, o.m_quad);
    }
};

class hkQuaternionf;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void setMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_mul_ps(a.m_quad, r.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.m_quad, a.m_quad));
    }
    __forceinline void addMul(const hkSimdFloat32& r, const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, r.m_quad));
    }
    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return _mm_add_ps(xy, z);
    }
    __forceinline void setCross(const hkVector4f& a, const hkVector4f& b)
    {
        __m128 a_shuf = _mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9);
        __m128 b_shuf = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9);
        __m128 p1 = _mm_mul_ps(b_shuf, a.m_quad);
        __m128 p2 = _mm_mul_ps(a_shuf, b.m_quad);
        __m128 diff = _mm_sub_ps(p1, p2);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }
    __forceinline void _setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction);
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline const hkVector4f& getImag() const { return m_vec; }
    __forceinline hkSimdFloat32 getRealPart() const {
        return _mm_shuffle_ps(m_vec.m_quad, m_vec.m_quad, 0xff);
    }
    __forceinline void setInverse(const hkQuaternionf& q, __m128i sign) {
        m_vec.m_quad = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(sign, 0x40)), q.m_vec.m_quad);
    }
};

__forceinline void hkVector4f::_setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkVector4f& u = quat.getImag();
    const hkSimdFloat32 s = quat.getRealPart();

    hkVector4f result;
    result.setMul(direction, s * s - g_vectorfConstants_18_m128_f32_0);
    result.addMul(u, u.dot3(direction));

    hkVector4f cross;
    cross.setCross(u, direction);
    result.addMul(cross, s);

    setAdd(result, result);
}

class hkQTransformf
{
public:
    hkQuaternionf m_rotation;    // 0x00 (16 bytes)
    hkVector4f m_translation;    // 0x10 (16 bytes)
    void setInverse(const hkQTransformf& qt);
};

void hkQTransformf::setInverse(const hkQTransformf& qt)
{
    __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);

    m_rotation.setInverse(qt.m_rotation, sign);

    hkVector4f t;
    t._setRotatedDir(m_rotation, qt.m_translation);
    m_translation.m_quad = _mm_xor_ps(t.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0)));
}
}   // namespace ns_hkQTransformf_setInverse

// @f4 0x142006f30  Havok/common/base/math/qtransform/hkQTransformf.cpp:164
namespace ns_hkQTransformf_isOk {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkQTransformf
{
    hkQuaternionf rotation;
    __m128 translation;
    bool isOk() const;
};

extern float real_3a83126f;

bool hkQTransformf::isOk() const
{
    __m128 ordered = _mm_cmpord_ps(translation, translation);
    int mask = _mm_movemask_ps(ordered);
    if ((mask & 7) == 7 && rotation.isOk(real_3a83126f))
        return true;
    return false;
}
}   // namespace ns_hkQTransformf_isOk
