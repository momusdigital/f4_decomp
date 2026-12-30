// Functions of Havok/common/base/math/vector/hkVector4f in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>
#include "types/hkSimdFloat32.h"

// @f4 0x1416540a0  Havok/common/base/math/vector/hkVector4f.cpp:12
struct Matrix
{
    __m128 row0;
    __m128 row1;
    __m128 row2;
};

void hkVector4f_setRotatedDir_hkMatrix3f(__m128* output, const Matrix* matrix, const __m128* vector)
{
    __m128 v = *vector;
    __m128 y = _mm_shuffle_ps(v, v, 0x55);
    __m128 x = _mm_shuffle_ps(v, v, 0);
    __m128 z = _mm_shuffle_ps(v, v, 0xaa);
    y = _mm_mul_ps(y, matrix->row1);
    x = _mm_mul_ps(x, matrix->row0);
    z = _mm_mul_ps(z, matrix->row2);
    y = _mm_add_ps(y, x);
    y = _mm_add_ps(y, z);
    *output = y;
}

// @f4 0x141654140  Havok/common/base/math/vector/hkVector4f.cpp:22
namespace ns_hkVector4f_setTransformedPos_hkTransformf {
class hkTransformf;

class hkVector4f
{
public:
    // src: PC_PDB_2019 0x141654140
    void setTransformedPos(const hkTransformf& a, const hkVector4f& b);

    __m128 m_quad;
};

class hkRotationf
{
public:
    __m128 m_rows[3];
};

class hkTransformf
{
public:
    hkRotationf m_rotation;   // 0x00, 0x10, 0x20
    hkVector4f m_translation; // 0x30
};

void hkVector4f::setTransformedPos(const hkTransformf& a, const hkVector4f& b)
{
    const __m128 v = b.m_quad;
    const __m128 y = _mm_shuffle_ps(v, v, 0x55);
    const __m128 x = _mm_shuffle_ps(v, v, 0x00);
    const __m128 z = _mm_shuffle_ps(v, v, 0xAA);

    m_quad = _mm_add_ps(
        _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(y, a.m_rotation.m_rows[1]), _mm_mul_ps(x, a.m_rotation.m_rows[0])),
            _mm_mul_ps(z, a.m_rotation.m_rows[2])),
        a.m_translation.m_quad);
}
}   // namespace ns_hkVector4f_setTransformedPos_hkTransformf

// @f4 0x1416541e0  Havok/common/base/math/vector/hkVector4f.cpp:52
namespace ns_hkVector4f_setRotatedDir_hkQuaternionf {
// g_vectorfConstants[HK_QUADREAL_INV_2]: (0.5, 0.5, 0.5, 0.5).
extern const __m128 g_vectorfConstants_18_m128_f32_0;

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkVector4f {
public:
    void setRotatedDir(const class hkQuaternionf& quat, const hkVector4f& direction);

    hkSimdFloat32 getW() const {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        return r;
    }

    hkSimdFloat32 dot3(const hkVector4f& a) const {
        const __m128 x2 = _mm_mul_ps(m_quad, a.m_quad);
        hkSimdFloat32 r;
        r.m_real = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)),
                                         _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0))),
                              _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2)));
        return r;
    }

    void setCross(const hkVector4f& v1, const hkVector4f& v2) {
        const __m128 cross0 = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v2.m_quad, v2.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross1 = _mm_mul_ps(v2.m_quad, _mm_shuffle_ps(v1.m_quad, v1.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
    }

    void setMul(const hkVector4f& a, const hkSimdFloat32& r) { m_quad = _mm_mul_ps(r.m_real, a.m_quad); }
    void addMul(const hkVector4f& a, const hkSimdFloat32& r) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.m_real, a.m_quad)); }
    void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkQuaternionf {
public:
    const hkVector4f& getImag() const { return m_vec; }
    hkSimdFloat32 getRealPart() const { return m_vec.getW(); }

    hkVector4f m_vec;
};

// src: PC_PDB_2019 0x1416541e0
void hkVector4f::setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction) {
    const hkSimdFloat32 qreal = quat.getRealPart();
    hkSimdFloat32 q2minus1;
    q2minus1.m_real = _mm_sub_ps(_mm_mul_ps(qreal.m_real, qreal.m_real), g_vectorfConstants_18_m128_f32_0);

    hkVector4f ret;
    ret.setMul(direction, q2minus1);

    const hkSimdFloat32 imagDotDir = quat.getImag().dot3(direction);
    ret.addMul(quat.getImag(), imagDotDir);

    hkVector4f imagCrossDir;
    imagCrossDir.setCross(quat.getImag(), direction);
    ret.addMul(imagCrossDir, qreal);

    setAdd(ret, ret);
}
}   // namespace ns_hkVector4f_setRotatedDir_hkQuaternionf

// @f4 0x141654260  Havok/common/base/math/vector/hkVector4f.cpp:57
namespace ns_hkVector4f_setRotatedInverseDir_hkQuaternionf {
// (0.5, 0.5, 0.5, 0.5)
extern const __m128 g_vectorfConstants_18_m128_f32_0;


class hkVector4f
{
public:
    void setRotatedInverseDir(const class hkQuaternionf& quat, const hkVector4f& direction);

    hkSimdFloat32 getW() const
    {
        hkSimdFloat32 result;
        result.m_real = _mm_shuffle_ps(m_quad, m_quad, 0xff);
        return result;
    }

    hkSimdFloat32 dot3(const hkVector4f& other) const
    {
        const __m128 product = _mm_mul_ps(m_quad, other.m_quad);
        hkSimdFloat32 result;
        result.m_real = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0x00)),
                                   _mm_shuffle_ps(product, product, 0xaa));
        return result;
    }

    void setCross(const hkVector4f& a, const hkVector4f& b)
    {
        const __m128 ab = _mm_mul_ps(_mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9), b.m_quad);
        const __m128 ba = _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9), a.m_quad);
        const __m128 difference = _mm_sub_ps(ab, ba);
        m_quad = _mm_shuffle_ps(difference, difference, 0xc9);
    }

    void setMul(const hkVector4f& v, const hkSimdFloat32& s) { m_quad = _mm_mul_ps(v.m_quad, s.m_real); }
    void addMul(const hkVector4f& v, const hkSimdFloat32& s) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(v.m_quad, s.m_real)); }
    void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: PC_PDB_2019 0x141654260
void hkVector4f::setRotatedInverseDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkSimdFloat32 w = quat.m_vec.getW();
    hkVector4f cross;
    cross.setCross(quat.m_vec, direction);
    const hkSimdFloat32 dot = quat.m_vec.dot3(direction);
    hkSimdFloat32 scale;
    scale.m_real = _mm_sub_ps(_mm_mul_ps(w.m_real, w.m_real), g_vectorfConstants_18_m128_f32_0);

    hkVector4f result;
    result.setMul(quat.m_vec, dot);
    result.addMul(direction, scale);
    result.addMul(cross, w);
    setAdd(result, result);
}
}   // namespace ns_hkVector4f_setRotatedInverseDir_hkQuaternionf

// @f4 0x141654640  Havok/common/base/math/vector/hkVector4f.inl:703
namespace ns_hkVector4f_setTransformedPos_hkQTransformf_2 {
// src: PC_PDB_2019 0x141654640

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
class hkQTransformf;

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
    void _setTransformedPos(const hkQTransformf& a, const hkVector4f& b);
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline const hkVector4f& getImag() const { return m_vec; }
    __forceinline hkSimdFloat32 getRealPart() const {
        return _mm_shuffle_ps(m_vec.m_quad, m_vec.m_quad, 0xff);
    }
};

__forceinline void hkVector4f::_setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkVector4f& u = quat.getImag();
    const hkSimdFloat32 s = quat.getRealPart();

    hkVector4f cross;
    __m128 b_shuf = _mm_shuffle_ps(direction.m_quad, direction.m_quad, 0xc9);
    __m128 a_shuf = _mm_shuffle_ps(u.m_quad, u.m_quad, 0xc9);
    __m128 p1 = _mm_mul_ps(b_shuf, u.m_quad);
    __m128 p2 = _mm_mul_ps(a_shuf, direction.m_quad);
    cross.m_quad = _mm_shuffle_ps(_mm_sub_ps(p1, p2), _mm_sub_ps(p1, p2), 0xc9);

    hkVector4f result;
    result.setMul(direction, s * s - g_vectorfConstants_18_m128_f32_0);
    result.addMul(u, u.dot3(direction));
    result.addMul(cross, s);

    setAdd(result, result);
}

class hkQTransformf
{
public:
    hkQuaternionf m_rotation;    // 0x00 (16 bytes)
    hkVector4f m_translation;    // 0x10 (16 bytes)
};

void hkVector4f::_setTransformedPos(const hkQTransformf& a, const hkVector4f& b)
{
    hkVector4f v;
    hkVector4f dir(*(__m128*)&b.m_quad);
    v._setRotatedDir(a.m_rotation, dir);
    v.m_quad = _mm_add_ps(v.m_quad, a.m_translation.m_quad);
    m_quad = v.m_quad;
}
}   // namespace ns_hkVector4f_setTransformedPos_hkQTransformf_2

// @f4 0x1416546c0  Havok/common/base/math/vector/hkVector4f.inl:685
namespace ns_hkVector4f_setTransformedPos_hkQsTransformf_2 {
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

struct hkVector4f
{
    __m128 m_quad;

    __forceinline void mul(const hkVector4f& a)
    {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    __forceinline void setMul(const hkVector4f& a, __m128 r)
    {
        m_quad = _mm_mul_ps(a.m_quad, r);
    }

    __forceinline void addMul(const hkVector4f& a, __m128 r)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, r));
    }

    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }

    __forceinline __m128 dot3(const hkVector4f& a) const
    {
        const __m128 x2 = _mm_mul_ps(m_quad, a.m_quad);
        const __m128 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0x00));
        const __m128 z = _mm_shuffle_ps(x2, x2, 0xaa);
        return _mm_add_ps(z, xySum);
    }

    __forceinline void setCross(const hkVector4f& v0, const hkVector4f& v1)
    {
        const __m128 cross0 = _mm_mul_ps(v0.m_quad, _mm_shuffle_ps(v1.m_quad, v1.m_quad, 0xc9));
        const __m128 cross1 = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v0.m_quad, v0.m_quad, 0xc9));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }

    __forceinline void _setRotatedDir(const hkVector4f& quat, const hkVector4f& direction)
    {
        __m128 qreal = _mm_shuffle_ps(quat.m_quad, quat.m_quad, 0xff);
        __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(qreal, qreal), g_vectorfConstants_18_m128_f32_0);

        hkVector4f ret;
        ret.setMul(direction, q2minus1);

        __m128 imagDotDir = quat.dot3(direction);
        ret.addMul(quat, imagDotDir);

        hkVector4f imagCrossDir;
        imagCrossDir.setCross(quat, direction);
        ret.addMul(imagCrossDir, qreal);

        setAdd(ret, ret);
    }

    void _setTransformedPos(const struct hkQsTransformf& a, const hkVector4f& b);
};

struct hkQsTransformf
{
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

// src: PC_PDB_2019 0x1416546c0
void hkVector4f::_setTransformedPos(const hkQsTransformf& a, const hkVector4f& b)
{
    hkVector4f temp = b;
    temp.mul(a.m_scale);
    temp._setRotatedDir(a.m_rotation, temp);
    setAdd(temp, a.m_translation);
}
}   // namespace ns_hkVector4f_setTransformedPos_hkQsTransformf_2
