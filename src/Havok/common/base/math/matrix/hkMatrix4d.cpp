// Functions of Havok/common/base/math/matrix/hkMatrix4d in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141a7dd80  Havok/common/base/math/matrix/hkMatrix4d.cpp:79
// src: PC_PDB_2019 0x141a7dd80
void get4x4RowMajor(const hkMatrix4d* self, hkFloat32* __restrict values)
{
    hkVector4d row0, row1, row2, row3;
    self->getRows(row0, row1, row2, row3);
    row0.store<4>(values + 0);
    row1.store<4>(values + 4);
    row2.store<4>(values + 8);
    row3.store<4>(values + 12);
}

// @f4 0x141a7de50  Havok/common/base/math/matrix/hkMatrix4d.cpp:111
// src: PC_PDB_2019 0x141a7de50
void get4x4RowMajor(const hkMatrix4d* self, hkDouble64* __restrict values)
{
    hkVector4d row0, row1, row2, row3;
    self->getRows(row0, row1, row2, row3);
    row0.store<4>(values + 0);
    row1.store<4>(values + 4);
    row2.store<4>(values + 8);
    row3.store<4>(values + 12);
}

// @f4 0x141a7df10  Havok/common/base/math/matrix/hkMatrix4d.cpp:143
// src: PC_PDB_2019 0x141a7df10
void set4x4RowMajor(hkMatrix4d* self, const hkFloat32* values)
{
    hkVector4d r0, r1, r2, r3;
    r0.load<4>(values);
    r1.load<4>(values + 4);
    r2.load<4>(values + 8);
    r3.load<4>(values + 12);
    __m128d xy = r1.m_quad.xy;
    r1.m_quad.xy = _mm_unpackhi_pd(r0.m_quad.xy, r1.m_quad.xy);
    r0.m_quad.xy = _mm_unpacklo_pd(r0.m_quad.xy, xy);
    __m128d zw = r3.m_quad.zw;
    r3.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.zw, r3.m_quad.zw);
    r2.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.zw, zw);
    xy = r0.m_quad.zw;
    zw = r1.m_quad.zw;
    r0.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.xy, r3.m_quad.xy);
    r1.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.xy, r3.m_quad.xy);
    r2.m_quad.xy = _mm_unpacklo_pd(xy, zw);
    r3.m_quad.xy = _mm_unpackhi_pd(xy, zw);
    self->setCols(r0, r1, r2, r3);
}

// @f4 0x141a7dfe0  Havok/common/base/math/matrix/hkMatrix4d.cpp:175
// src: PC_PDB_2019 0x141a7dfe0
void set4x4RowMajor(hkMatrix4d* self, const hkDouble64* values)
{
    hkVector4d r0, r1, r2, r3;
    r0.load<4>(values);
    r1.load<4>(values + 4);
    r2.load<4>(values + 8);
    r3.load<4>(values + 12);
    __m128d xy = r1.m_quad.xy;
    r1.m_quad.xy = _mm_unpackhi_pd(r0.m_quad.xy, r1.m_quad.xy);
    r0.m_quad.xy = _mm_unpacklo_pd(r0.m_quad.xy, xy);
    __m128d zw = r3.m_quad.zw;
    r3.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.zw, r3.m_quad.zw);
    r2.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.zw, zw);
    xy = r0.m_quad.zw;
    zw = r1.m_quad.zw;
    r0.m_quad.zw = _mm_unpacklo_pd(r2.m_quad.xy, r3.m_quad.xy);
    r1.m_quad.zw = _mm_unpackhi_pd(r2.m_quad.xy, r3.m_quad.xy);
    r2.m_quad.xy = _mm_unpacklo_pd(xy, zw);
    r3.m_quad.xy = _mm_unpackhi_pd(xy, zw);
    self->setCols(r0, r1, r2, r3);
}

// @f4 0x141a7e0a0  Havok/common/base/math/matrix/hkMatrix4d.cpp:34
void hkMatrix4UtilAlgo_setInverse_hkMatrix4d(void*, void*, void*);

void* hkMatrix4d_setInverse(void* apArg1, void* apArg2, void* apArg3)
{
    hkMatrix4UtilAlgo_setInverse_hkMatrix4d(apArg2, apArg3, apArg1);
    return apArg2;
}

// @f4 0x141a7e160  Havok/common/base/math/matrix/hkMatrix4d.cpp:44
namespace ns_hkMatrix4d_add {


class hkMatrix4d
{
public:
    void add(const hkMatrix4d& a);

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// src: PC_PDB_2019 0x141a7e160
void hkMatrix4d::add(const hkMatrix4d& a)
{
    m_col0.add(a.m_col0);
    m_col1.add(a.m_col1);
    m_col2.add(a.m_col2);
    m_col3.add(a.m_col3);
}
}   // namespace ns_hkMatrix4d_add

// @f4 0x141a7e1e0  Havok/common/base/math/matrix/hkMatrix4d.cpp:52
namespace ns_hkMatrix4d_sub {


class hkMatrix4d
{
public:
    void sub(const hkMatrix4d& a);

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// src: PC_PDB_2019 0x141a7e1e0
void hkMatrix4d::sub(const hkMatrix4d& a)
{
    m_col0.sub(a.m_col0);
    m_col1.sub(a.m_col1);
    m_col2.sub(a.m_col2);
    m_col3.sub(a.m_col3);
}
}   // namespace ns_hkMatrix4d_sub

// @f4 0x141a7e260  Havok/common/base/math/matrix/hkMatrix4d.cpp:13
namespace ns_hkMatrix4d_isOk {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;


class hkVector4d
{
public:
    // True when no component is NaN.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkBool32 isOk4() const
    {
        return (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) == 3) && (_mm_movemask_pd(_mm_cmpord_pd(m_quad.zw, m_quad.zw)) == 3);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix4d
{
public:
    bool isOk() const;

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// True when no element of the four columns is NaN.
// src: PC_PDB_2019 0x141a7e260
bool hkMatrix4d::isOk() const
{
    const bool col0Ok = m_col0.isOk4() != 0;
    const bool col1Ok = m_col1.isOk4() != 0;
    const bool col2Ok = m_col2.isOk4() != 0;
    const bool col3Ok = m_col3.isOk4() != 0;
    return col0Ok && col1Ok && col2Ok && col3Ok;
}
}   // namespace ns_hkMatrix4d_isOk

// @f4 0x141a7e900  Havok/common/base/math/matrix/hkTransformd.inl:106
namespace ns_hkTransformd_set {




class hkTransformd
{
public:
    void set(const hkQuaterniond& q, const hkVector4d& t);

    hkRotationd m_rotation;
    hkVector4d m_translation;
};

// src: PC_PDB_2019 0x141a7e900
void hkTransformd::set(const hkQuaterniond& q, const hkVector4d& t)
{
    m_rotation.set(q);
    m_translation = t;
}
}   // namespace ns_hkTransformd_set

// @f4 0x141a7e980  Havok/common/base/math/matrix/hkMatrix4Util.inl:119
void hkMatrix4UtilAlgo_setInverse_hkMatrix4d(void*);

void* hkMatrix4UtilImpl_double_setInverse(void* apArg1)
{
    hkMatrix4UtilAlgo_setInverse_hkMatrix4d(apArg1);
    return apArg1;
}
