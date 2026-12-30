// Functions of Havok/common/base/math/matrix/hkMatrix3f in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x14169c440  Havok/common/base/math/matrix/hkMatrix3f.cpp:134
namespace ns_hkMatrix3f_isApproximatelyEqual {
struct hkMatrix3f
{
    __m128 columns[3];

    bool hkMatrix3f_isApproximatelyEqual(const hkMatrix3f& other, float tolerance) const;
};

static inline bool ColumnMatches(__m128 left, __m128 right, __m128 tolerance)
{
    const __m128 difference = _mm_sub_ps(left, right);
    const __m128i bits = _mm_castps_si128(difference);
    const __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, tolerance)) & 7) == 7;
}

bool hkMatrix3f::hkMatrix3f_isApproximatelyEqual(const hkMatrix3f& m, float zero) const
{
    const __m128 scalar = _mm_load_ss(&zero);
    const __m128 threshold = _mm_shuffle_ps(scalar, scalar, _MM_SHUFFLE(0, 0, 0, 0));
    if (ColumnMatches(columns[0], m.columns[0], threshold)
        && ColumnMatches(columns[1], m.columns[1], threshold)
        && ColumnMatches(columns[2], m.columns[2], threshold))
        return true;
    return false;
}
}   // namespace ns_hkMatrix3f_isApproximatelyEqual

// @f4 0x14169c4c0  Havok/common/base/math/matrix/hkMatrix3f.cpp:145
extern "C" uint8_t hkMatrix3f_isApproximatelyEqualSimd(const void* a, const void* b, const void* c)
{
    const __m128* pa = static_cast<const __m128*>(a);
    const __m128* pb = static_cast<const __m128*>(b);
    const __m128* pc = static_cast<const __m128*>(c);
    __m128i d0 = _mm_castps_si128(_mm_sub_ps(pb[1], pa[1]));
    __m128i d1 = _mm_castps_si128(_mm_sub_ps(pb[0], pa[0]));
    d0 = _mm_srli_epi32(_mm_slli_epi32(d0, 1), 1);
    d1 = _mm_srli_epi32(_mm_slli_epi32(d1, 1), 1);
    __m128 m = _mm_max_ps(_mm_castsi128_ps(d1), _mm_castsi128_ps(d0));
    __m128i d2 = _mm_castps_si128(_mm_sub_ps(pb[2], pa[2]));
    d2 = _mm_srli_epi32(_mm_slli_epi32(d2, 1), 1);
    m = _mm_max_ps(m, _mm_castsi128_ps(d2));
    __m128 cmp = _mm_cmple_ps(m, pc[0]);
    int mask = _mm_movemask_ps(cmp) & 7;
    return mask == 7;
}

// @f4 0x14169c520  Havok/common/base/math/matrix/hkMatrix3f.cpp:159
namespace ns_hkMatrix3f_isSymmetric {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    bool isApproximatelyEqual(const hkMatrix3f& other, float epsilon) const;
    bool isSymmetric(float epsilon) const;
    void transpose()
    {
        __m128 low = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        __m128 high = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        __m128 col0 = _mm_movelh_ps(low, m_col2.m_quad);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(col0, low), m_col2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        m_col2.m_quad = _mm_shuffle_ps(high, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        m_col0.m_quad = col0;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// src: PC_PDB_2019 0x14169c520
bool hkMatrix3f::isSymmetric(float epsilon) const
{
    // Build the transpose and compare it with this matrix.
    hkMatrix3f T = *this;
    T.transpose();
    return isApproximatelyEqual(T, epsilon);
}
}   // namespace ns_hkMatrix3f_isSymmetric

// @f4 0x14169c9f0  Havok/common/base/math/matrix/hkMatrix3f.cpp:37
namespace ns_hkMatrix3f_transpose {
struct hkMatrix3f { __m128 a,b,c; void hkMatrix3f_transpose(); };
void hkMatrix3f::hkMatrix3f_transpose() { __m128 tmp=_mm_unpacklo_ps(a,b); __m128 last=_mm_shuffle_ps(_mm_unpackhi_ps(a,b),c,0xe4); a=_mm_movelh_ps(tmp,c); tmp=_mm_movehl_ps(a,tmp); b=_mm_shuffle_ps(tmp,c,0xd4); c=last; }
}   // namespace ns_hkMatrix3f_transpose

// @f4 0x14169ca30  Havok/common/base/math/matrix/hkMatrix3f.cpp:56
namespace ns_hkMatrix3f_setTranspose {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3f.h and hkMatrix3f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

typedef const hkVector4f& hkVector4fParameter;


class hkMatrix3f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    // src: PC_PDB_2019 0x14169ca30
    void setTranspose(const hkMatrix3f& s);
    void _setTranspose(const hkMatrix3f& s);

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

template <int N>
inline const hkVector4f& hkMatrix3f::getColumn() const
{
    return (&m_col0)[N];
}

inline void hkMatrix3f::_setTranspose(const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c2.m_quad = ctmp;
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
}

// src: PC_PDB_2019 0x14169ca30 (function name)
void hkMatrix3f::setTranspose(const hkMatrix3f& s)
{
    _setTranspose(s);
}
}   // namespace ns_hkMatrix3f_setTranspose

// @f4 0x14169ca70  Havok/common/base/math/matrix/hkMatrix3f.cpp:62
namespace ns_hkMatrix3f_setMul {
struct hkVector4f {
 __m128 packed;
 hkVector4f() {}
 hkVector4f(const hkVector4f& other):packed(other.packed) {}
 template<int lane> void splat(const hkVector4f& v) { packed=_mm_shuffle_ps(v.packed,v.packed,lane); }
 void multiply(const hkVector4f& a,const hkVector4f& b) { packed=_mm_mul_ps(a.packed,b.packed); }
 void addProduct(const hkVector4f& a,const hkVector4f& b) { packed=_mm_add_ps(packed,_mm_mul_ps(a.packed,b.packed)); }
 void operator=(const hkVector4f& other) { packed=other.packed; }
};
struct hkMatrix3f {
 hkVector4f columns[3];
 void hkMatrix3f_setMul(const hkMatrix3f& left, const hkMatrix3f& right);
};
// Computes three column combinations, preserving the left input for aliasing.
void hkMatrix3f::hkMatrix3f_setMul(const hkMatrix3f& aTb, const hkMatrix3f& bTc) {
 hkMatrix3f saved=aTb;
 for(int i=2;i>=0;--i) {
  const hkVector4f& v=bTc.columns[i];
  hkVector4f x,y,z,result;
  x.splat<0>(v); y.splat<85>(v); z.splat<170>(v);
  result.multiply(x,saved.columns[0]);
  result.addProduct(y,saved.columns[1]);
  result.addProduct(z,saved.columns[2]);
  columns[i]=result;
 }
}
}   // namespace ns_hkMatrix3f_setMul

// @f4 0x14169cb80  Havok/common/base/math/matrix/hkMatrix3f.cpp:80
namespace ns_hkMatrix3f_setMulInverseMul {
struct SimdMatrix3
{
    __m128 columns[3];
    void hkMatrix3f_setMulInverseMul(const SimdMatrix3& left, const SimdMatrix3& right);
};

void SimdMatrix3::hkMatrix3f_setMulInverseMul(const SimdMatrix3& bTa, const SimdMatrix3& bTc)
{
    const __m128 third = bTa.columns[2];
    const __m128 low = _mm_unpacklo_ps(bTa.columns[0], bTa.columns[1]);
    const __m128 high = _mm_unpackhi_ps(bTa.columns[0], bTa.columns[1]);
    const __m128 row2 = _mm_shuffle_ps(high, third, 0xe4);
    const __m128 row0 = _mm_movelh_ps(low, third);
    const __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, low), third, 0xd4);
    for (int i = 0; i < 3; ++i)
    {
        const __m128 column = bTc.columns[i];
        const __m128 x = _mm_mul_ps(row0, _mm_shuffle_ps(column, column, 0x00));
        const __m128 y = _mm_mul_ps(row1, _mm_shuffle_ps(column, column, 0x55));
        const __m128 z = _mm_mul_ps(row2, _mm_shuffle_ps(column, column, 0xaa));
        columns[i] = _mm_add_ps(_mm_add_ps(x, y), z);
    }
}
}   // namespace ns_hkMatrix3f_setMulInverseMul

// @f4 0x14169cbf0  Havok/common/base/math/matrix/hkMatrix3f.cpp:119
namespace ns_hkMatrix3f_setMul_hkSimdFloat32 {
// src: reasoned; three SSE columns
struct hkMatrix3f {
    __m128 c0;  // 00
    __m128 c1;  // 10
    __m128 c2;  // 20
    void setMul(const __m128* scale, const hkMatrix3f& m);
};

// src: reasoned; scales each column of the matrix by the vector into the result. Name unknown.
void hkMatrix3f::setMul(const __m128* scale, const hkMatrix3f& a)
{
    c0 = _mm_mul_ps(*scale, a.c0);
    c1 = _mm_mul_ps(a.c1, *scale);
    c2 = _mm_mul_ps(a.c2, *scale);
}
}   // namespace ns_hkMatrix3f_setMul_hkSimdFloat32

// @f4 0x14169cd60  Havok/common/base/math/matrix/hkMatrix3f.cpp:129
namespace ns_hkMatrix3f_addMul {
struct PackedVector3 {
    __m128 x;
    __m128 y;
    __m128 z;
};

// src: reasoned name from accumulating three packed components after scaling them lane by lane.
void AccumulateScaledPackedVector3(PackedVector3* sum, const __m128* scale, const PackedVector3* a)
{
    sum->x = _mm_add_ps(_mm_mul_ps(*scale, a->x), sum->x);
    sum->y = _mm_add_ps(_mm_mul_ps(*scale, a->y), sum->y);
    sum->z = _mm_add_ps(_mm_mul_ps(*scale, a->z), sum->z);
}
}   // namespace ns_hkMatrix3f_addMul

// @f4 0x14169cda0  Havok/common/base/math/matrix/hkMatrix3f.cpp:68
extern "C" void hkMatrix3f_setMulInverse(void* self, void* a, void* b);
extern "C" void hkMatrix3f_setMul(void* self, void* a, void* b);

extern "C" void hkMatrix3f_changeBasis(void* self, void* a)
{
    uint8_t buf[0x30];
    hkMatrix3f_setMulInverse(buf, self, a);
    hkMatrix3f_setMul(self, a, buf);
}

// @f4 0x14169cdf0  Havok/common/base/math/matrix/hkMatrix3f.cpp:217
namespace ns_hkMatrix3f_add {
struct hkMatrix3f { __m128 a,b,c; void hkMatrix3f_add(const hkMatrix3f& other); };
void hkMatrix3f::hkMatrix3f_add(const hkMatrix3f& other) { a=_mm_add_ps(a,other.a);b=_mm_add_ps(b,other.b);c=_mm_add_ps(c,other.c); }
}   // namespace ns_hkMatrix3f_add

// @f4 0x14169ce20  Havok/common/base/math/matrix/hkMatrix3f.cpp:224
namespace ns_hkMatrix3f_sub {
struct Vector
{
    __m128 value;
    void subtract(const Vector& other) { value = _mm_sub_ps(value, other.value); }
};
struct hkMatrix3f
{
    Vector a,b,c;
    Vector& column(int i) { return (&a)[i]; }
    const Vector& column(int i) const { return (&a)[i]; }
    void hkMatrix3f_sub(const hkMatrix3f& other);
};
void hkMatrix3f::hkMatrix3f_sub(const hkMatrix3f& a)
{
    column(0).subtract(a.column(0));
    column(1).subtract(a.column(1));
    column(2).subtract(a.column(2));
}
}   // namespace ns_hkMatrix3f_sub

// @f4 0x14169ce50  Havok/common/base/math/matrix/hkMatrix3f.cpp:231
namespace ns_hkMatrix3f_mul {
extern "C" void hkMatrix3f_setMul(void* out, void* a, void* b);

struct hkMatrix3f {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

extern "C" void hkMatrix3f_mul(hkMatrix3f* self, void* a, void* b)
{
    hkMatrix3f temp;
    hkMatrix3f_setMul(&temp, self, a);
    self->unk00 = temp.unk00;
    self->unk10 = temp.unk10;
    self->unk20 = temp.unk20;
}
}   // namespace ns_hkMatrix3f_mul

// @f4 0x14169ce90  Havok/common/base/math/matrix/hkMatrix3f.cpp:94
namespace ns_hkMatrix3f_mul_hkSimdFloat32 {
struct hkMatrix3f
{
    __m128 col[3];

    void hkMatrix3f_mul_hkSimdFloat32(const __m128& scale);
};

static void ScaleColumn(__m128& column, const __m128& scale)
{
    column = _mm_mul_ps(column, scale);
}

void hkMatrix3f::hkMatrix3f_mul_hkSimdFloat32(const __m128& scale)
{
    col[0] = _mm_mul_ps(scale, col[0]);
    ScaleColumn(col[1], scale);
    ScaleColumn(col[2], scale);
}
}   // namespace ns_hkMatrix3f_mul_hkSimdFloat32

// @f4 0x14169cec0  Havok/common/base/math/matrix/hkMatrix3f.cpp:14
namespace ns_hkMatrix3f_isOk {
// Three rows of a 3x4 matrix.
struct hkMatrix3f
{
    __m128 rows[3];
    bool isOk() const;
};

// True when no x, y or z lane of any row is NaN.
inline bool IsValid3(__m128 v)
{
    return (_mm_movemask_ps(_mm_cmpord_ps(v, v)) & 7) == 7;
}

bool hkMatrix3f::isOk() const
{
    return IsValid3(rows[0]) && IsValid3(rows[1]) && IsValid3(rows[2]);
}
}   // namespace ns_hkMatrix3f_isOk

// @f4 0x14169cf10  Havok/common/base/math/matrix/hkMatrix3f.cpp:239
__m128* hkMatrix3f_getDeterminant(const __m128* input, __m128* output)
{
    __m128* result = output;
    __m128 xmm2 = input[2];
    __m128 xmm4 = input[0];
    __m128 xmm1 = xmm4;
    xmm4 = _mm_unpackhi_ps(xmm4, input[1]);
    xmm1 = _mm_unpacklo_ps(xmm1, input[1]);
    xmm4 = _mm_shuffle_ps(xmm4, xmm2, 0xe4);
    __m128 xmm3 = xmm1;
    xmm3 = _mm_movelh_ps(xmm3, xmm2);
    __m128 xmm0 = xmm3;
    xmm0 = _mm_movehl_ps(xmm0, xmm1);
    xmm0 = _mm_shuffle_ps(xmm0, xmm2, 0xd4);
    xmm2 = xmm4;
    xmm2 = _mm_shuffle_ps(xmm2, xmm4, 0xc9);
    xmm2 = _mm_mul_ps(xmm2, xmm0);
    xmm0 = _mm_shuffle_ps(xmm0, xmm0, 0xc9);
    xmm0 = _mm_mul_ps(xmm0, xmm4);
    xmm2 = _mm_sub_ps(xmm2, xmm0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    xmm2 = _mm_mul_ps(xmm2, xmm3);
    xmm1 = xmm2;
    xmm0 = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0 = _mm_shuffle_ps(xmm0, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_add_ps(xmm1, xmm0);
    xmm1 = _mm_add_ps(xmm1, xmm2);
    *result = xmm1;
    return result;
}

// @f4 0x14169dc40  Havok/common/base/math/matrix/hkMatrix3f.cpp:42
namespace ns_hkMatrix3f_setMulMat3Mat3 {
struct hkVector4f {
 __m128 packed;
 hkVector4f() {}
 hkVector4f(const hkVector4f& other):packed(other.packed) {}
 template<int lane> void splat(const hkVector4f& v) { packed=_mm_shuffle_ps(v.packed,v.packed,lane); }
 void multiply(const hkVector4f& a,const hkVector4f& b) { packed=_mm_mul_ps(a.packed,b.packed); }
 void addProduct(const hkVector4f& a,const hkVector4f& b) { packed=_mm_add_ps(packed,_mm_mul_ps(a.packed,b.packed)); }
 void operator=(const hkVector4f& other) { packed=other.packed; }
};
struct hkMatrix3f {
 hkVector4f columns[3];
 void hkMatrix3f_setMulMat3Mat3_2(const hkMatrix3f& left, const hkMatrix3f& right);
};
// Computes three column combinations, preserving the left input for aliasing.
void hkMatrix3f::hkMatrix3f_setMulMat3Mat3_2(const hkMatrix3f& aTb, const hkMatrix3f& bTc) {
 hkMatrix3f saved=aTb;
 for(int i=2;i>=0;--i) {
  const hkVector4f& v=bTc.columns[i];
  hkVector4f x,y,z,result;
  x.splat<0>(v); y.splat<85>(v); z.splat<170>(v);
  result.multiply(x,saved.columns[0]);
  result.addProduct(y,saved.columns[1]);
  result.addProduct(z,saved.columns[2]);
  columns[i]=result;
 }
}
}   // namespace ns_hkMatrix3f_setMulMat3Mat3

// @f4 0x14169dca0  Havok/common/base/math/matrix/hkMatrix3f.cpp:49
void hkMatrix3f_invertSymmetric_2();

void hkMatrix3f_invertSymmetric_3(void)
{
    hkMatrix3f_invertSymmetric_2();
    return;
}

// @f4 0x14169dd70  Havok/common/base/math/matrix/hkMatrix3f.cpp:281
extern float real_3f800000;
extern __m128 hkMath_hkSse_floatOne;

struct SchurMatrix
{
    double c;
    uint32_t p;
    uint32_t q;
    double s;

};

void constructSchurMatrixUnchecked_hkMatrix3f(const hkMatrix3f& M, int p, int q, SchurMatrix& S)
{
    float one = real_3f800000;
    const float* matrix = (const float*)&M;
    S.q = q;
    S.p = p;
    S.q = q;


    float ratio =
        (matrix[(int64_t)q + (int64_t)q * 4] -
         matrix[(int64_t)p + (uint64_t)p * 4]) /
        (*(matrix + (int64_t)p + (int)q * 4) * 2.0f);

    float temp = ratio * ratio + one;
    __m128 rootVector = _mm_sqrt_ss(_mm_load_ss(&temp));
    float root = _mm_cvtss_f32(rootVector);

    float tangent;
    tangent = (ratio >= 0.0f) ? one / (root + ratio) : one / (ratio - root);
    float normTemp = tangent * tangent + one;
    __m128 normRootVector = _mm_sqrt_ss(_mm_load_ss(&normTemp));
    __m128 scaleVector = _mm_div_ss(hkMath_hkSse_floatOne, normRootVector);
    float scale = _mm_cvtss_f32(scaleVector);

    *(float*)((uint8_t*)&S + 0x00) = scale;
    *(float*)((uint8_t*)&S + 0x04) = scale * tangent;
}

// @f4 0x14169de20  Havok/common/base/math/matrix/hkMatrix3f.cpp:294
uint64_t frobeniusNormSqr_hkMatrix3f(uint64_t arg1, uint64_t arg2)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(arg1), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 85), _mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 0)), _mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 170)), _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 85), _mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 0)), _mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 170))), _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 85), _mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 0)), _mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 170))));
    return arg1;
}

// @f4 0x14169de90  Havok/common/base/math/matrix/hkMatrix3f.cpp:305
namespace ns_offDiagNormSqr {


struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

extern __m128 g_vectorfConstants_4_m128_f32_0;

hkSimdFloat32 *offDiagNormSqr(hkSimdFloat32 *result, const hkMatrix3f *M) // src: PDB 1.10.155
{
    __m128 v4 = _mm_shuffle_ps(M->m_col1.m_quad, M->m_col1.m_quad, 0);
    __m128 quad = M->m_col2.m_quad;
    __m128 v5 = _mm_shuffle_ps(quad, quad, 0);
    __m128 v6 = _mm_shuffle_ps(quad, quad, 0x55);
    v4 = _mm_mul_ps(v4, v4);
    v5 = _mm_mul_ps(v5, v5);
    v6 = _mm_mul_ps(v6, v6);
    v5 = _mm_add_ps(v5, v4);
    v5 = _mm_add_ps(v5, v6);
    v5 = _mm_mul_ps(v5, g_vectorfConstants_4_m128_f32_0);
    result->m_real = v5;
    return result;
}
}   // namespace ns_offDiagNormSqr

// @f4 0x14169ded0  Havok/common/base/math/matrix/hkMatrix3f.cpp:314
namespace ns_findLargestOffDiagEntry {
// src: PC_PDB_2019 0x14169ded0
// _findLargestOffDiagEntry (Havok/Common/Base/Math/Matrix/hkMatrix3f.cpp): the largest off-diagonal entry of a
// symmetric 3x3 matrix (by magnitude) and its row/column, for the Jacobi eigen solver.


namespace hkMath
{
    // src: Havok hkMath (absolute value by clearing the sign bit)
    inline float fabs(const float r)
    {
        __m128i bits = _mm_castps_si128(_mm_load_ss(&r));
        bits = _mm_srli_epi32(_mm_slli_epi32(bits, 1), 1);
        return _mm_cvtss_f32(_mm_castsi128_ps(bits));
    }
}

float _findLargestOffDiagEntry(const hkMatrix3f& M, int& p, int& q)
{
    p = 0;
    q = 1;
    float maxOff = hkMath::fabs(M(0, 1));
    float m02 = hkMath::fabs(M(0, 2));
    float m12 = hkMath::fabs(M(1, 2));
    if (m02 > maxOff) {
        p = 0;
        q = 2;
        maxOff = m02;
    }
    if (m12 > maxOff) {
        p = 1;
        q = 2;
        maxOff = m12;
    }
    return maxOff;
}
}   // namespace ns_findLargestOffDiagEntry

// @f4 0x14169df60  Havok/common/base/math/matrix/hkMatrix3f.cpp:333
namespace ns_constructJacobiRotation_0 {
struct RotationParams
{
    float cosine;
    float sine;
    int32_t indexA;
    int32_t indexB;
};

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 xmm_80000000800000008000000080000000;

void constructJacobiRotation_0(__m128* J, const RotationParams* S)
{
    J[0] = g_vectorfConstants_29_m128_f32_0;
    J[1] = g_vectorfConstants_30_m128_f32_0;
    J[2] = g_vectorfConstants_31_m128_f32_0;

    J[S->indexA].m128_f32[S->indexA] = S->cosine;
    J[S->indexB].m128_f32[S->indexA] = S->sine;
    J[S->indexA].m128_f32[S->indexB] =
        _mm_cvtss_f32(_mm_xor_ps(_mm_load_ss(&S->sine), xmm_80000000800000008000000080000000));
    J[S->indexB].m128_f32[S->indexB] = S->cosine;
}
}   // namespace ns_constructJacobiRotation_0

// @f4 0x14169dfe0  Havok/common/base/math/matrix/hkMatrix3f.cpp:333
namespace ns_constructJacobiRotation_1 {
extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

struct hkMatrix3f
{
    __m128 col0;
    __m128 col1;
    __m128 col2;
};

struct JacobiRotation
{
    float c;        // 0x00
    float s;        // 0x04
    int p;          // 0x08
    int q;          // 0x0c
};

// src: PC_PDB_2019 0x14169dfe0
void constructJacobiRotation_1(hkMatrix3f* J, const JacobiRotation* S)
{
    J->col0 = g_vectorfConstants_29_m128_f32_0;
    J->col1 = g_vectorfConstants_30_m128_f32_0;
    J->col2 = g_vectorfConstants_31_m128_f32_0;
    float* m = (float*)J;
    m[S->p * 5] = S->c;
    m[S->p + S->q * 4] = -S->s;
    m[S->q + S->p * 4] = S->s;
    m[S->q * 5] = S->c;
}
}   // namespace ns_constructJacobiRotation_1

// @f4 0x14169e060  Havok/common/base/math/matrix/hkMatrix3f.inl:70
namespace ns_hkMatrix3f_getElement_1_1 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class hkMatrix3f {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_1_1() const;
};

// src: reasoned; broadcasts lane 1 of row 1. Name unknown.
Vector hkMatrix3f::hkMatrix3f_getElement_1_1() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row1, row1, 0x55);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_1_1

// @f4 0x14169e070  Havok/common/base/math/matrix/hkMatrix3f.inl:70
namespace ns_hkMatrix3f_getElement_1_2 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class hkMatrix3f {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_1_2() const;
};

// src: reasoned; broadcasts lane 1 of row 2. Name unknown.
Vector hkMatrix3f::hkMatrix3f_getElement_1_2() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row2, row2, 0x55);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_1_2

// @f4 0x14169e080  Havok/common/base/math/matrix/hkMatrix3f.inl:70
namespace ns_hkMatrix3f_getElement_2_2 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class hkMatrix3f {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_2_2() const;
};

// src: reasoned; broadcasts lane 2 of row 2. Name unknown.
Vector hkMatrix3f::hkMatrix3f_getElement_2_2() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row2, row2, 0xaa);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_2_2

// @f4 0x14169e090  Havok/common/base/math/matrix/hkMatrix3f.inl:70
namespace ns_hkMatrix3f_getElement_0_1 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class hkMatrix3f {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_0_1() const;
};

// src: reasoned; broadcasts lane 0 of row 1. Name unknown.
Vector hkMatrix3f::hkMatrix3f_getElement_0_1() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row1, row1, 0);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_0_1

// @f4 0x14169e0a0  Havok/common/base/math/matrix/hkMatrix3f.inl:70
namespace ns_hkMatrix3f_getElement_0_2 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class hkMatrix3f {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_0_2() const;
};

// src: reasoned; broadcasts lane 0 of row 2. Name unknown.
Vector hkMatrix3f::hkMatrix3f_getElement_0_2() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row2, row2, 0);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_0_2

// @f4 0x14169e0b0  Havok/common/base/math/matrix/hkMatrix3f.inl:70
namespace ns_hkMatrix3f_getElement_0_0 {
// src: reasoned; a 16-byte SSE vector returned by value
struct Vector {
    __m128 v;
};

// src: reasoned layout: three SSE rows
class hkMatrix3f {
public:
    __m128 row0;  // 00
    __m128 row1;  // 10
    __m128 row2;  // 20
    Vector hkMatrix3f_getElement_0_0() const;
};

// src: reasoned; broadcasts lane 0 of row 0. Name unknown.
Vector hkMatrix3f::hkMatrix3f_getElement_0_0() const
{
    Vector r;
    r.v = _mm_shuffle_ps(row0, row0, 0);
    return r;
}
}   // namespace ns_hkMatrix3f_getElement_0_0

// @f4 0x14169e0c0  Havok/common/base/math/vector/sse/hkssesimdreal.inl:144
// src: reasoned - compares the low vector component using the unordered less-or-equal scalar intrinsic.
bool IsLowComponentLessOrEqual(const __m128* left, const __m128* right)
{
    return _mm_ucomile_ss(*left, *right) != 0;
}

// @f4 0x14169e0d0  Havok/common/base/math/matrix/hkMatrix3f.inl:351
namespace ns_hkMatrix3f_addMul_2 {
struct PackedVector3 {
    __m128 x;
    __m128 y;
    __m128 z;
};

// src: reasoned name from accumulating three packed components after scaling them lane by lane.
void AccumulateScaledPackedVector3(PackedVector3* sum, const __m128* scale, const PackedVector3* a)
{
    sum->x = _mm_add_ps(_mm_mul_ps(*scale, a->x), sum->x);
    sum->y = _mm_add_ps(_mm_mul_ps(*scale, a->y), sum->y);
    sum->z = _mm_add_ps(_mm_mul_ps(*scale, a->z), sum->z);
}
}   // namespace ns_hkMatrix3f_addMul_2

// @f4 0x14169e100  Havok/common/base/math/matrix/hkmatrix3util.inl:220
// hkMatrix3UtilImpl<float>::_computeTransposeMul(const hkMatrix3f&, const hkMatrix3f&, hkMatrix3f&)
// src: PC_PDB_2019 0x14169e100 (function name)
// src: Havok 2013.2.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h, hkMatrix3Util.inl (hkMatrix3UtilImpl, _computeTransposeMul)
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h, hkMatrix3Util.inl (every line used here reads the same)

template <typename FT>
class hkMatrix3UtilImpl
{
public:
    /// Sets aTb = Transpose(a) * b.
    static void __cdecl _computeTransposeMul(const typename hkRealTypes<FT>::Matrix3& a, const typename hkRealTypes<FT>::Matrix3& b, typename hkRealTypes<FT>::Matrix3& aTb);
};

template <>
void hkMatrix3UtilImpl<hkFloat32>::_computeTransposeMul(const hkRealTypes<hkFloat32>::Matrix3& a, const hkRealTypes<hkFloat32>::Matrix3& b, hkRealTypes<hkFloat32>::Matrix3& aTb)
{
    hkRealTypes<hkFloat32>::Vector c0, c1, c2;
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<0>(), a.getColumn<1>(), b.getColumn<0>(), a.getColumn<2>(), b.getColumn<0>(), c0);
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<1>(), a.getColumn<1>(), b.getColumn<1>(), a.getColumn<2>(), b.getColumn<1>(), c1);
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a.getColumn<0>(), b.getColumn<2>(), a.getColumn<1>(), b.getColumn<2>(), a.getColumn<2>(), b.getColumn<2>(), c2);

    aTb.setCols(c0, c1, c2);
}

// @f4 0x14169e280  Havok/common/base/math/matrix/hkMatrix3f.inl:262
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

// src: PC_PDB_2019 0x14169e280
void hkMatrix3f_setInverseSymmetric(hkMatrix3f* matrix, const hkMatrix3f& src)
{
    const hkMatrix3f input(src);
    const hkVector4f& col0 = input.getColumn<0>();
    const hkVector4f& col1 = input.getColumn<1>();
    const hkVector4f& col2 = input.getColumn<2>();

    hkVector4f cofactor0;
    hkVector4f cofactor1;
    hkVector4f cofactor2;
    cofactor0.setCross(col1, col2);
    cofactor1.setCross(col2, col0);
    cofactor2.setCross(col0, col1);

    const hkSimdFloat32 determinant = col0.dot<3>(cofactor0);
    hkSimdFloat32 absDeterminant;
    absDeterminant.setAbs(determinant);

    hkVector4f absCol0;
    hkVector4f absCol1;
    hkVector4f absCol2;
    absCol0.setAbs(col0);
    absCol1.setAbs(col1);
    absCol2.setAbs(col2);

    const hkSimdFloat32 tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
                                    absCol0.horizontalAdd<3>() * absCol1.horizontalAdd<3>() *
                                    absCol2.horizontalAdd<3>();
    const hkVector4fComparison isInvertible = absDeterminant.greater(tolerance);

    hkSimdFloat32 inverseDeterminant;
    inverseDeterminant.setReciprocal(determinant);
    inverseDeterminant.zeroIfFalse(isInvertible);

    matrix->getColumn<0>().setMul(cofactor0, inverseDeterminant);
    matrix->getColumn<1>().setMul(cofactor1, inverseDeterminant);
    matrix->getColumn<2>().setMul(cofactor2, inverseDeterminant);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
