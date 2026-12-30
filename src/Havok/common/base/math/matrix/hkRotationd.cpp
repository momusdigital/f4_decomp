// Functions of Havok/common/base/math/matrix/hkRotationd in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a95ff0  Havok/common/base/math/matrix/hkRotationd.cpp:18
namespace ns_hkRotationd_setAxisAngle_double {
struct __declspec(align(32)) ParamBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

void hkQuaterniond_setAxisAngle_double(ParamBuffer* params);
void* hkRotationd_set(void* arg, ParamBuffer* params);

void* hkRotationd_setAxisAngle_double(void* arg)
{
    ParamBuffer q;
    hkQuaterniond_setAxisAngle_double(&q);
    return hkRotationd_set(arg, &q);
}
}   // namespace ns_hkRotationd_setAxisAngle_double

// @f4 0x141a96030  Havok/common/base/math/matrix/hkRotationd.cpp:25
namespace ns_hkRotationd_setAxisAngle_hkSimdDouble64 {
class hkSimdDouble64;
class hkVector4d;
// src: PC_PDB_2019 0x141a96030





// Builds a quaternion from an axis and an angle, then installs it as the rotation.
void hkQuaterniond_setAxisAngle_hkSimdDouble64(hkQuaterniond* q, const hkVector4d* axis, const hkSimdDouble64* angle);
void hkRotationd_set(hkRotationd* self, const hkQuaterniond* q);

void hkRotationd_setAxisAngle_hkSimdDouble64(hkRotationd* self, const hkVector4d& axis, const hkSimdDouble64& angle)
{
    hkQuaterniond q;
    hkQuaterniond_setAxisAngle_hkSimdDouble64(&q, &axis, &angle);
    hkRotationd_set(self, &q);
}
}   // namespace ns_hkRotationd_setAxisAngle_hkSimdDouble64

// @f4 0x141a96220  Havok/common/base/math/matrix/hkRotationd.cpp:68
namespace ns_hkRotationd_isOk {
struct Object;

extern double real_3ee7119480000000;

bool hkRotationd_isOrthonormal(Object* object, double tolerance);
bool hkMatrix3d_isOk(Object* object);

bool hkRotationd_isOk(Object* object)
{
    return hkRotationd_isOrthonormal(object, real_3ee7119480000000) && hkMatrix3d_isOk(object);
}
}   // namespace ns_hkRotationd_isOk

// @f4 0x141a96580  Havok/common/base/math/vector/hkVector4d.inl:151
namespace ns_hkVector4d_allEqual_3 {
// src: PC_PDB_2019 0x141a96580

// The double-precision vector pair and its tolerance are not in the shared headers; only the 32-byte
// vector shape this comparison loads is declared here.
struct __declspec(align(32)) hkQuadDouble64
{
    __m128d m_real[2];
};


unsigned int hkVector4d_allEqual_3(const hkQuadDouble64* self, const hkQuadDouble64* v,
                           const hkSimdDouble64* epsilon)
{
    hkQuadDouble64 diff;
    diff.m_real[1] = _mm_sub_pd(self->m_real[1], v->m_real[1]);
    diff.m_real[0] = _mm_sub_pd(self->m_real[0], v->m_real[0]);

    __m128d hi = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(diff.m_real[1]), 1), 1));
    __m128d lo = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(diff.m_real[0]), 1), 1));
    hi = _mm_cmple_pd(hi, epsilon->m_real);
    lo = _mm_cmple_pd(lo, epsilon->m_real);

    unsigned int loMask = (unsigned int)_mm_movemask_pd(lo);
    unsigned int hiMask = (unsigned int)_mm_movemask_pd(hi);
    unsigned int mask = (hiMask << 2) | loMask;

    return (mask & 7u) == 7u;
}
}   // namespace ns_hkVector4d_allEqual_3

// @f4 0x141a968a0  Havok/common/base/math/quaternion/hkQuaterniond.inl:328
namespace ns_hkQuaterniond_set_hkRotationd {
// src: PC_PDB_2019 0x141a968a0


struct __declspec(align(16)) hkVector4d {
    double m_xy[2];
    double m_zw[2];

    __forceinline const double& at(int32_t i) const {
        return (i < 2) ? m_xy[i] : m_zw[i - 2];
    }
};

struct hkRotationd {
    hkVector4d m_col[3];

    __forceinline const double& operator()(int32_t r, int32_t c) const {
        return m_col[c].at(r);
    }
};

struct __declspec(align(32)) hkQuaterniond {
    __m128d m_xy;
    __m128d m_zw;

    void LocalSet(const hkRotationd& r);
};

static __forceinline double sqrt_d(double v) {
    return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&v)));
}

void hkQuaterniond::LocalSet(const hkRotationd& r)
{
    double trace = r.m_col[0].m_xy[0] + r.m_col[1].m_xy[1] + r.m_col[2].m_zw[0];
    __declspec(align(32)) double q[4];

    if (trace > 0.0) {
        double s = sqrt_d(trace + 1.0);
        double t = 0.5 / s;
        q[0] = (r.m_col[1].m_zw[0] - r.m_col[2].m_xy[1]) * t;
        q[1] = (r.m_col[2].m_xy[0] - r.m_col[0].m_zw[0]) * t;
        q[2] = (r.m_col[0].m_xy[1] - r.m_col[1].m_xy[0]) * t;
        q[3] = s * 0.5;
    } else {
        const int32_t next[3] = { 1, 2, 0 };
        int32_t i = 0;
        if (r.m_col[1].m_xy[1] > r.m_col[0].m_xy[0]) {
            i = 1;
        }
        if (r.m_col[2].m_zw[0] > r(i, i)) {
            i = 2;
        }
        int32_t j = next[i];
        int32_t k = next[j];

        double s = sqrt_d(r(i, i) - (r(j, j) + r(k, k)) + 1.0);
        double t = 0.5 / s;
        q[i] = s * 0.5;
        q[3] = (r(k, j) - r(j, k)) * t;
        const double& a = r(j, i); const double& b = r(i, j); q[j] = t * (a + b);
        q[k] = (r(k, i) + r(i, k)) * t;
    }

    m_xy = _mm_load_pd(&q[0]);
    m_zw = _mm_load_pd(&q[2]);
}
}   // namespace ns_hkQuaterniond_set_hkRotationd

// @f4 0x141a96b90  Havok/common/base/math/vector/sse/hkssevector4util_d.inl:433
#pragma push_macro("hkVector4UtilImpl")
namespace ns_hkVector4UtilImpl_double_convertQuaternionToRotation {
// Keep the shared Havok header's own inline specialization from occupying the
// target's decorated name; the game's body is written out below instead.
#define hkVector4UtilImpl hkVector4UtilImplHdr
#undef hkVector4UtilImpl

extern const __m128d hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskY; // negateMaskY
extern const __m128d hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskX; // negateMaskX
extern const __m128d hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskXY; // negateMaskXY
extern const __m128d g_vectordConstants_29_xy_m128d_f64_0; // vectordConstants[HK_QUADREAL_1000].xy

template<typename FT> class hkVector4UtilImpl;
template<> class hkVector4UtilImpl<double> {
public:
	static void __cdecl convertQuaternionToRotation(hkQuaterniond const& qi, hkRotationd& rotationOut);
};

// src: PC_PDB_2019 0x141a96b90
void hkVector4UtilImpl<double>::convertQuaternionToRotation(hkQuaterniond const& qi, hkRotationd& rotationOut)
{
	const hkQuadDouble64 xyzw = qi.m_vec.m_quad;
	hkQuadDouble64 xyzw2;
	xyzw2.xy = _mm_add_pd(xyzw.xy, xyzw.xy);
	xyzw2.zw = _mm_add_pd(xyzw.zw, xyzw.zw);

	__m128d z2z2 = _mm_unpacklo_pd(xyzw2.zw, xyzw2.zw);
	__m128d tmp1 = _mm_mul_sd(xyzw.xy, xyzw2.xy);

	hkQuadDouble64 tmp2;
	{
		__m128d yx = _mm_shuffle_pd(xyzw.xy, xyzw.xy, 1);
		__m128d y2y2 = _mm_unpackhi_pd(xyzw2.xy, xyzw2.xy);
		tmp2.xy = _mm_mul_pd(yx, y2y2);
		tmp2.zw = _mm_mul_pd(xyzw.xy, z2z2);
	}

	hkQuadDouble64 tmp4;
	{
		__m128d ww = _mm_unpackhi_pd(xyzw.zw, xyzw.zw);
		__m128d y2x2 = _mm_shuffle_pd(xyzw2.xy, xyzw2.xy, 1);
		tmp4.xy = _mm_mul_pd(xyzw.zw, z2z2);
		tmp4.zw = _mm_mul_pd(ww, y2x2);
	}

	__m128d tmp6 = g_vectordConstants_29_xy_m128d_f64_0;
	tmp6 = _mm_sub_sd(tmp6, tmp1);
	tmp6 = _mm_sub_sd(tmp6, tmp2.xy);

	tmp2.xy = _mm_xor_pd(tmp2.xy, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskY);
	tmp2.zw = _mm_xor_pd(tmp2.zw, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskXY);
	tmp4.xy = _mm_xor_pd(tmp4.xy, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskX);
	tmp4.zw = _mm_xor_pd(tmp4.zw, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskXY);
	tmp4.xy = _mm_add_sd(tmp4.xy, g_vectordConstants_29_xy_m128d_f64_0);
	hkVector4d tmp3;
	{
		tmp3.m_quad.xy = _mm_sub_pd(tmp4.xy, tmp2.xy);
		tmp3.m_quad.zw = _mm_sub_pd(tmp4.zw, tmp2.zw);
	}
	rotationOut.setColumn<0>(tmp3);

	tmp2.xy = _mm_move_sd(tmp2.xy, tmp1);
	tmp4.xy = _mm_xor_pd(tmp4.xy, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskY);
	tmp4.zw = _mm_xor_pd(tmp4.zw, hkVector4UtilImpl_double_convertQuaternionToRotation_negateMaskXY);
	tmp4.xy = _mm_sub_pd(tmp4.xy, tmp2.xy);
	tmp4.zw = _mm_sub_pd(tmp4.zw, tmp2.zw);
	hkVector4d tmp5;
	{
		tmp5.m_quad.xy = _mm_shuffle_pd(tmp4.xy, tmp4.xy, 1);
		tmp5.m_quad.zw = _mm_shuffle_pd(tmp4.zw, tmp4.zw, 1);
	}
	rotationOut.setColumn<1>(tmp5);

	{
		tmp3.m_quad.xy = _mm_unpackhi_pd(tmp5.m_quad.zw, tmp3.m_quad.zw);
		tmp3.m_quad.zw = tmp6;
	}
	rotationOut.setColumn<2>(tmp3);
}
}   // namespace ns_hkVector4UtilImpl_double_convertQuaternionToRotation
#pragma pop_macro("hkVector4UtilImpl")

// @f4 0x141a96cc0  Havok/common/base/math/quaternion/hkQuaterniond.inl:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkQuaternion_setFromRotationFpu")
namespace ns_hkQuaternion_setFromRotationFpu_hkRotationd {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkQuaternion_setFromRotationFpu hkQuaternion_setFromRotationFpu_prelude
#undef hkQuaternion_setFromRotationFpu

// src: PC_PDB_2019 0x141a96cc0
void hkQuaternion_setFromRotationFpu(const hkRotationd& r, hkVector4d& vec)
{
	const hkDouble64 trace = r(0,0) + r(1,1) + r(2,2);
	const hkDouble64 half = hkDouble64(0.5f);
	__declspec(align(32)) hkDouble64 v[4];
	if (trace > hkDouble64(0))
	{
		hkDouble64 s = hkMath::sqrt(trace + hkDouble64(1));
		hkDouble64 t = half / s;
		v[0] = (r(2,1)-r(1,2)) * t;
		v[1] = (r(0,2)-r(2,0)) * t;
		v[2] = (r(1,0)-r(0,1)) * t;
		v[3] = half * s;
	}
	else
	{
		const int next[] = {1,2,0};
		int i=0;
		if (r(1,1) > r(0,0)) i=1;
		if (r(2,2) > r(i,i)) i=2;
		int j = next[i];
		int k = next[j];
		hkDouble64 s = hkMath::sqrt(r(i,i) - (r(j,j)+r(k,k)) + hkDouble64(1));
		hkDouble64 t = half / s;
		v[i] = half * s;
		v[3] = (r(k,j)-r(j,k)) * t;
		v[j] = (r(j,i)+r(i,j)) * t;
		v[k] = (r(k,i)+r(i,k)) * t;
	}
	vec.load<4>(v);
}
}   // namespace ns_hkQuaternion_setFromRotationFpu_hkRotationd
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkQuaternion_setFromRotationFpu")
