// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <new>
#include <cstdint>
#include "shared/hkStridedVertices.h"
#include "types/hkInertiaTensorComputer.h"

// @f4 0x141765020  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hkInertiaTensorComputer {
// Four-lane float type of the engine's math library.
typedef __m128 hkQuadReal;

// The approximation's polynomial and the point where it switches to its large-argument
// form. They live in the read-only data of the image.
extern const hkQuadReal linearLimit_hkInertiaTensorComputer;
extern const hkQuadReal coeff4_hkInertiaTensorComputer;
extern const hkQuadReal coeff3_hkInertiaTensorComputer;
extern const hkQuadReal coeff2_hkInertiaTensorComputer;
extern const hkQuadReal coeff1_hkInertiaTensorComputer;
extern const hkQuadReal coeff0_hkInertiaTensorComputer;

// True lanes select the first value, false lanes the second.
static inline hkQuadReal hkQuadSelect(const hkQuadReal& mask, const hkQuadReal& whenSet, const hkQuadReal& whenClear)
{
    return _mm_or_ps(_mm_and_ps(mask, whenSet), _mm_andnot_ps(mask, whenClear));
}

// True lanes where a is below b.
static inline hkQuadReal hkQuadLess(const hkQuadReal& a, const hkQuadReal& b)
{
    return _mm_cmplt_ps(a, b);
}

// src: PC_PDB_2019 0x141765020
namespace hkMath {

hkQuadReal quadAsin(const hkQuadReal& xx)
{
    hkQuadReal signBits = _mm_and_ps(xx, _mm_set1_ps(-0.0f));
    hkQuadReal magnitude = _mm_andnot_ps(_mm_set1_ps(-0.0f), xx);

    hkQuadReal clamped = _mm_min_ps(_mm_set1_ps(1.0f), magnitude);
    hkQuadReal isSmall = hkQuadLess(clamped, linearLimit_hkInertiaTensorComputer);
    hkQuadReal gap = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(1.0f), clamped), _mm_set1_ps(0.5f));
    hkQuadReal root = _mm_sqrt_ps(gap);
    hkQuadReal isLarge = hkQuadLess(_mm_set1_ps(0.5f), clamped);

    hkQuadReal scale = hkQuadSelect(isLarge, root, clamped);
    hkQuadReal argument = hkQuadSelect(isLarge, gap, _mm_mul_ps(clamped, clamped));

    hkQuadReal series = _mm_mul_ps(coeff4_hkInertiaTensorComputer, argument);
    series = _mm_add_ps(series, coeff3_hkInertiaTensorComputer);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff2_hkInertiaTensorComputer);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff1_hkInertiaTensorComputer);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff0_hkInertiaTensorComputer);

    hkQuadReal correction = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(series, argument), scale), scale);
    hkQuadReal result = hkQuadSelect(isLarge, _mm_sub_ps(_mm_set1_ps(1.5707964f), _mm_add_ps(correction, correction)), correction);
    result = hkQuadSelect(isSmall, clamped, result);

    return _mm_xor_ps(result, signBits);
}
}
}   // namespace ns_hkMath_quadAsin_hkInertiaTensorComputer

// @f4 0x141765120  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
namespace ns_hkMath_quadAcos_hkInertiaTensorComputer {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkInertiaTensorComputer;
extern "C" const __m128 coeff4_hkInertiaTensorComputer;
extern "C" const __m128 coeff3_hkInertiaTensorComputer;
extern "C" const __m128 coeff2_hkInertiaTensorComputer;
extern "C" const __m128 coeff1_hkInertiaTensorComputer;
extern "C" const __m128 coeff0_hkInertiaTensorComputer;

namespace hkMath {

// src: PC_PDB_2019 0x141765120
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkInertiaTensorComputer);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkInertiaTensorComputer);
    p = _mm_add_ps(p, coeff3_hkInertiaTensorComputer);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkInertiaTensorComputer);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkInertiaTensorComputer);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkInertiaTensorComputer);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkInertiaTensorComputer

// @f4 0x141765240  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1656
namespace ns_hkMassProperties_scaleToDensity {
// src: PC_PDB_2019 0x141765240


class hkMassProperties
{
public:
	void scaleToDensity(hkSimdFloat32 const& density);
	void scaleToMass(hkSimdFloat32 const& mass);

	float m_volume;
	float m_mass;
	uint32_t m_unkC;
	hkVector4f m_centerOfMass;
	hkMatrix3f m_inertiaTensor;
};

void hkMassProperties::scaleToDensity(hkSimdFloat32 const& density)
{
	hkSimdFloat32 newMass;
	newMass.setMul(m_volume, density);
	scaleToMass(newMass);
}
}   // namespace ns_hkMassProperties_scaleToDensity

// @f4 0x141765270  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1647
namespace ns_hkMassProperties_scaleToMass {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkSimdFloat32
{
public:
    __m128 value;
};

class hkMatrix3f
{
public:
    void mul(const hkSimdFloat32& scale);
};

class hkMassProperties
{
public:
    uint8_t unknown000[4];
    float mass;
    uint8_t unknown008[0x18];
    hkMatrix3f inertia;
public:
    void scaleToMass(const hkSimdFloat32& scale);
};

void hkMassProperties::scaleToMass(const hkSimdFloat32& newMass)
{
    __m128 mass = _mm_load_ss(&this->mass);
    __m128 normalized = _mm_div_ps(newMass.value, _mm_shuffle_ps(mass, mass, 0));
    this->mass = _mm_cvtss_f32(newMass.value);
    hkSimdFloat32 f;
    f.value = normalized;
    inertia.mul(f);
}
}   // namespace ns_hkMassProperties_scaleToMass

// @f4 0x1417652b0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:38
namespace ns_hkInertiaTensorComputer_computeSphereVolumeMassProperties {
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result);
};

// src: PC_PDB_2019 0x1417652b0
hkResult hkInertiaTensorComputer::computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result)
{
    const hkSimdFloat32 massSimd(mass);
    if (massSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 radiusSimd(radius);
    if (radiusSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 inertia = radiusSimd * massSimd * radiusSimd * hkSimdFloat32::fromFloat(0.4f);
    hkVector4f diagonal;
    diagonal.setAll(inertia);
    hkVector4f column0;
    column0.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_1000>());
    hkVector4f column1;
    column1.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0100>());
    hkVector4f column2;
    column2.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0010>());
    result.m_inertiaTensor.setCols(column0, column1, column2);
    result.m_centerOfMass.setZero();
    const hkSimdFloat32 volume = radiusSimd * hkSimdFloat32::getConstant<HK_QUADREAL_FOUR_PI_THIRD>() * radiusSimd * radiusSimd;
    volume.store<1>(&result.m_volume);
    result.m_mass = mass;
    return HK_SUCCESS;
}

}   // namespace ns_hkInertiaTensorComputer_computeSphereVolumeMassProperties

// @f4 0x141765380  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:383
namespace ns_hkInertiaTensorComputer_computeBoxVolumeMassProperties {
// src: PC_PDB_2019 0x141765380 (Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp)
// Mass properties of a solid box: the diagonalized inertia goes on the diagonal of the result's inertia tensor.


// src: Havok (g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0010])
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;

// src: PC_PDB_2019 (hkMatrix3f)
class hkMatrix3f
{
public:
    void setDiagonal(const hkVector4f& d)
    {
        __m128 c0 = _mm_mul_ps(g_vectorfConstants_29_m128_f32_0.m_quad, d.m_quad);
        __m128 c1 = _mm_mul_ps(g_vectorfConstants_30_m128_f32_0.m_quad, d.m_quad);
        __m128 c2 = _mm_mul_ps(g_vectorfConstants_31_m128_f32_0.m_quad, d.m_quad);
        m_col0.m_quad = c0;
        m_col1.m_quad = c1;
        m_col2.m_quad = c2;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// src: PC_PDB_2019 (hkMassProperties)
struct hkMassProperties
{
    float m_volume;                 // 00
    float m_mass;                   // 04
    hkVector4f m_centerOfMass;      // 10
    hkMatrix3f m_inertiaTensor;     // 20
};


// src: PC_PDB_2019 (hkInertiaTensorComputer)
class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f& halfExtents, float mass,
                                                               hkVector4f& inertiaDiagonal, float& volume);
};

hkResult hkInertiaTensorComputer::computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass,
                                                                 hkMassProperties& result)
{
    result.m_mass = mass;
    result.m_centerOfMass.setZero();
    hkVector4f diag;
    diag.setZero();
    hkResult res = computeBoxVolumeMassPropertiesDiagonalized(halfExtents, mass, diag, result.m_volume);
    result.m_inertiaTensor.setDiagonal(diag);
    return res;
}
}   // namespace ns_hkInertiaTensorComputer_computeBoxVolumeMassProperties

// @f4 0x141765400  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:396
extern "C" {
    extern __m128 g_vectorfConstants_3_m128_f32_0;
    extern __m128 g_vectorfConstants_10_m128_f32_0;
    extern __m128 g_vectorfConstants_19_m128_f32_0;
}

int* hkInertiaTensorComputer_computeBoxVolumeMassPropertiesDiagonalized(int* status, const __m128* v, float scale, __m128* out, float* scalarOut)
{
    __m128 scaleVec = _mm_set1_ps(scale);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(scaleVec, zero))
    {
        *status = 1;
        return status;
    }

    __m128 source = *v;
    float* result = scalarOut;
    *status = 0;

    __m128 squared = source;
    squared = _mm_mul_ps(squared, squared);
    __m128 horizontal = squared;
    horizontal = _mm_shuffle_ps(horizontal, squared, 0x5a);
    squared = _mm_shuffle_ps(squared, squared, 0x41);
    horizontal = _mm_add_ps(horizontal, squared);

    __m128 factor = g_vectorfConstants_19_m128_f32_0;
    factor = _mm_mul_ps(factor, scaleVec);
    horizontal = _mm_mul_ps(horizontal, factor);
    *out = horizontal;

    __m128 mixed = horizontal;
    mixed = _mm_unpackhi_ps(mixed, g_vectorfConstants_3_m128_f32_0);
    horizontal = _mm_shuffle_ps(horizontal, mixed, 0xc4);
    *out = horizontal;

    __m128 tail = *v;
    __m128 lane1 = tail;
    __m128 lane0 = tail;
    lane1 = _mm_shuffle_ps(lane1, tail, 0x55);
    lane0 = _mm_shuffle_ps(lane0, tail, 0);
    tail = _mm_shuffle_ps(tail, tail, 0xaa);
    lane1 = _mm_mul_ps(lane1, lane0);
    lane1 = _mm_mul_ps(lane1, tail);
    lane1 = _mm_mul_ps(lane1, g_vectorfConstants_10_m128_f32_0);
    *result = _mm_cvtss_f32(lane1);

    return status;
}

// @f4 0x141765e50  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:67
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkInertiaTensorComputer_computeSphereSurfaceMassProperties {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkInertiaTensorComputer::computeSphereSurfaceMassProperties (0x141765e50, 490 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?computeSphereSurfaceMassProperties@hkInertiaTensorComputer@@SA?AUhkResult@@MMMAEAUhkMassProperties@@@Z
// signature:  public: static struct hkResult __cdecl hkInertiaTensorComputer::computeSphereSurfaceMassProperties(float,float,float,struct hkMassProperties &)
// params:     float radius, float mass, float surfaceThickness, hkMassProperties & result
// locals:     m, resultSmall, resultBig  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1417652b0 hkInertiaTensorComputer::computeSphereVolumeMassProperties
// callee:     0x14169ce20 hkMatrix3f::sub  (by address: hkMatrix3f_sub)
// callee:     0x14169ce90 hkMatrix3f::mul
//   note:     hkMatrix3f::mul is a member of the shared hkMatrix3f: public: void __cdecl hkMatrix3f::mul(class hkSimdFloat32 const &)
// lines:      59 statement groups from the dev PDB line table (1.10.155 rva 0x1765e40, relocations only)
//   +0x00..+0x11 hkinertiatensorcomputer.cpp:67  4 ins
//   +0x12..+0x24 hkinertiatensorcomputer.cpp:69  4 ins
//   +0x25..+0x27 hkinertiatensorcomputer.cpp:67  1 ins
//   +0x28..+0x2a hkinertiatensorcomputer.cpp:70  1 ins
//   +0x2b..+0x2f hkinertiatensorcomputer.cpp:69  1 ins
//   +0x30..+0x31 hkinertiatensorcomputer.cpp:70  1 ins
//   +0x32..+0x3f hkinertiatensorcomputer.cpp:72  3 ins
//   +0x40..+0x43 hkinertiatensorcomputer.cpp:77  1 ins
//   +0x44..+0x47 hkinertiatensorcomputer.cpp:76  1 ins
//   +0x48..+0x4b hkinertiatensorcomputer.cpp:77  1 ins
//   +0x4c..+0x50 hkinertiatensorcomputer.cpp:78  2 ins
//   +0x51..+0x5d hkinertiatensorcomputer.cpp:84  3 ins
//   +0x5e..+0x6d hkinertiatensorcomputer.cpp:92  2 ins
//   +0x6e..+0x77 hkinertiatensorcomputer.cpp:103  2 ins
//   +0x78..+0x80 hkinertiatensorcomputer.cpp:100  1 ins
//   +0x81..+0x91 hkinertiatensorcomputer.cpp:101  2 ins
//   +0x92..+0x95 hkinertiatensorcomputer.cpp:93  1 ins
//   +0x96..+0x99 hkinertiatensorcomputer.cpp:90  1 ins
//   +0x9a..+0x9d hkinertiatensorcomputer.cpp:93  1 ins
//   +0x9e..+0xa1 hkinertiatensorcomputer.cpp:90  1 ins
//   +0xa2..+0xa5 hkinertiatensorcomputer.cpp:93  1 ins
//   +0xa6..+0xa9 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xaa..+0xb8 hkinertiatensorcomputer.cpp:100  3 ins
//   +0xb9..+0xbc hkinertiatensorcomputer.cpp:93  1 ins
//   +0xbd..+0xc0 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xc1..+0xc3 hkinertiatensorcomputer.cpp:103  1 ins
//   +0xc4..+0xc7 hkinertiatensorcomputer.cpp:100  1 ins
//   +0xc8..+0xcb hkinertiatensorcomputer.cpp:101  1 ins
//   +0xcc..+0xcf hkinertiatensorcomputer.cpp:103  1 ins
//   +0xd0..+0xd3 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xd4..+0xdf hkinertiatensorcomputer.cpp:101  3 ins
//   +0xe0..+0xe9 hkinertiatensorcomputer.cpp:103  3 ins  calls ?computeSphereVolumeMassProperties@hkInertiaTensorComputer@@
//   +0xea..+0xf4 hkinertiatensorcomputer.cpp:105  2 ins
//   +0xf5..+0x10e hkinertiatensorcomputer.cpp:107  7 ins  calls ?computeSphereVolumeMassProperties@hkInertiaTensorComputer@@
//   +0x10f..+0x128 hkinertiatensorcomputer.cpp:113  4 ins
//   +0x129..+0x12c hkinertiatensorcomputer.cpp:112  1 ins
//   +0x12d..+0x130 hkinertiatensorcomputer.cpp:114  1 ins
//   +0x131..+0x134 hkinertiatensorcomputer.cpp:112  1 ins
//   +0x135..+0x13c hkinertiatensorcomputer.cpp:113  2 ins
//   +0x13d..+0x140 hkinertiatensorcomputer.cpp:114  1 ins
//   +0x141..+0x148 hkinertiatensorcomputer.cpp:113  2 ins
//   +0x149..+0x14d hkinertiatensorcomputer.cpp:114  1 ins  calls hkMatrix3f_sub
//   +0x14e..+0x153 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x154..+0x159 hkinertiatensorcomputer.cpp:117  1 ins
//   +0x15a..+0x162 hkinertiatensorcomputer.cpp:120  2 ins
//   +0x163..+0x167 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x168..+0x16c hkinertiatensorcomputer.cpp:117  1 ins
//   +0x16d..+0x170 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x171..+0x175 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x176..+0x179 hkinertiatensorcomputer.cpp:117  1 ins
//   +0x17a..+0x17e hkinertiatensorcomputer.cpp:120  1 ins
//   +0x17f..+0x183 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x184..+0x187 hkinertiatensorcomputer.cpp:120  1 ins
//   +0x188..+0x18b hkinertiatensorcomputer.cpp:119  1 ins
//   +0x18c..+0x18e hkinertiatensorcomputer.cpp:120  1 ins
//   +0x18f..+0x193 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x194..+0x1ad hkinertiatensorcomputer.cpp:120  4 ins  calls ?mul@hkMatrix3f@@QEAAXAEBVhkSimdFloat32@@@Z
//   +0x1ae..+0x1d0 hkinertiatensorcomputer.cpp:122  5 ins
//   +0x1d1..+0x1e9 hkinertiatensorcomputer.cpp:123  5 ins
//   statement order: 67 69 67 70 69 70 72 77 76 77 78 84 92 103 100 101 93 90 93 90 93 94 100 93 94 103 100 101 103 94 101 103 105 107 113 112 114 112 113 114 113 114 116 117 120 116 117 119 116 117 120 119 120 119 120 119 120 122 123
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkInertiaTensorComputer.obj  (module hkInertiaTensorComputer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/GeometryUtilities/hkGeometryUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h:80
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkInertiaTensorComputer;
struct hkMassProperties;
// Havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h:80  (size 0x1)
class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereSurfaceMassProperties(float radius, float mass, float surfaceThickness, hkMassProperties & result);   // the target
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties & result);   // callee 0x1417652b0
};
// havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h:27  (size 0x50)
struct hkMassProperties
{
    float m_volume;   // 0x0
    float m_mass;   // 0x4
    hkVector4f m_centerOfMass;   // 0x10
    hkMatrix3f m_inertiaTensor;   // 0x20
};
extern "C" void hkMatrix3f_sub(hkMatrix3f* self, hkMatrix3f const & a);   // hkMatrix3f::sub (its decorated name ?sub@hkMatrix3f@@QEAAXAEBV1@@Z is not in the checker's symbol map, so the call binds by address)

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkInertiaTensorComputer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkMassProperties hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 80 ? 1 : -1];
typedef char hkl_off1_m_volume[offsetof(hkl_t1, m_volume) == 0 ? 1 : -1];
typedef char hkl_off1_m_mass[offsetof(hkl_t1, m_mass) == 4 ? 1 : -1];
typedef int8_t hkl_off1_m_centerOfMass[offsetof(hkl_t1, m_centerOfMass) == 16 ? 1 : -1];
typedef char hkl_off1_m_inertiaTensor[offsetof(hkl_t1, m_inertiaTensor) == 32 ? 1 : -1];

// src: rebuilt from the listing and PDB layouts (Havok hkInertiaTensorComputer.cpp, 2014 SDK has header only)
extern "C" const hkSimdFloat32 g_vectorfConstants_53_m128_f32_0;
hkResult hkInertiaTensorComputer::computeSphereSurfaceMassProperties(float radius, float mass, float surfaceThickness, hkMassProperties& result)
{
    hkSimdFloat32 m(mass);
    if (!m.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 r(radius);
    hkSimdFloat32 t(surfaceThickness);
    if (!r.isGreater(t))
        return HK_FAILURE;
    if (!t.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 bigMass = g_vectorfConstants_53_m128_f32_0 * r * r * r;
    hkSimdFloat32 k = g_vectorfConstants_53_m128_f32_0;
    hkSimdFloat32 smallR = r - t;
    hkSimdFloat32 smallMass = smallR * k * smallR * smallR;
    hkMassProperties resultBig; resultBig.m_volume = 0; resultBig.m_mass = 0;
    hkMassProperties resultSmall; resultSmall.m_volume = 0; resultSmall.m_mass = 0;
    resultBig.m_centerOfMass.setZero(); resultBig.m_inertiaTensor.setZero();
    resultSmall.m_centerOfMass.setZero(); resultSmall.m_inertiaTensor.setZero();
    if (computeSphereVolumeMassProperties(r.getReal(), bigMass.getReal(), resultBig) == HK_FAILURE) return HK_FAILURE;
    if (computeSphereVolumeMassProperties(smallR.getReal(), smallMass.getReal(), resultSmall) == HK_FAILURE) return HK_FAILURE;
    result.m_centerOfMass.setZero();
    result.m_inertiaTensor = resultBig.m_inertiaTensor;
    hkMatrix3f_sub(&result.m_inertiaTensor, resultSmall.m_inertiaTensor);
    result.m_mass = resultBig.m_mass - resultSmall.m_mass;
    result.m_volume = resultBig.m_volume - resultSmall.m_volume;
    m.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(m, bigMass - smallMass);
    hkSimdFloat32 nm; nm.setFromFloat(result.m_mass);
    nm.mul(m);
    result.m_inertiaTensor.mul(m);
    result.m_mass = nm.getReal();
    return HK_SUCCESS;
}
}   // namespace ns_hkInertiaTensorComputer_computeSphereSurfaceMassProperties
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141766040  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:126
namespace ns_hkInertiaTensorComputer_computeBoxSurfaceMassProperties {


struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    void sub(const hkMatrix3f& other);
    void mul(const hkSimdFloat32& scale);
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};


extern "C" {
extern const __m128 g_vectorfConstants_10_m128_f32_0;
void hkMatrix3f_sub(hkMatrix3f* dst, const hkMatrix3f* src);
}

class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxSurfaceMassProperties(const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result);
};

// src: PC_PDB_2019 0x141766040
hkResult hkInertiaTensorComputer::computeBoxSurfaceMassProperties(
    const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 m = _mm_set1_ps(mass);
    if (!_mm_ucomigt_ss(m, zero))
        return hkResult(HK_FAILURE);

    const __m128 thicknessSimd = _mm_set1_ps(surfaceThickness);
    const __m128 he = halfExtents.m_quad;
    if ((_mm_movemask_ps(_mm_cmplt_ps(thicknessSimd, he)) & 7) != 7)
        return hkResult(HK_FAILURE);
    if (_mm_movemask_ps(_mm_cmple_ps(thicknessSimd, zero)) != 0)
        return hkResult(HK_FAILURE);

    hkMassProperties resultBig;
    hkMassProperties resultSmall;
    hkVector4f halfExtentsSmall;

    resultBig.m_volume = 0.0f;
    resultBig.m_mass = 0.0f;
    resultBig.m_centerOfMass.m_quad = zero;
    resultBig.m_inertiaTensor.m_col0.m_quad = zero;
    resultBig.m_inertiaTensor.m_col1.m_quad = zero;
    resultBig.m_inertiaTensor.m_col2.m_quad = zero;

    resultSmall.m_volume = 0.0f;
    resultSmall.m_mass = 0.0f;
    resultSmall.m_centerOfMass.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col0.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col1.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col2.m_quad = zero;

    const __m128 heX = _mm_shuffle_ps(he, he, 0);
    const __m128 heY = _mm_shuffle_ps(he, he, 0x55);
    const __m128 heZ = _mm_shuffle_ps(he, he, 0xaa);
    halfExtentsSmall.m_quad = _mm_sub_ps(he, thicknessSimd);

    const __m128 smallX = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0);
    const __m128 smallY = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0x55);
    const __m128 smallZ = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0xaa);

    const __m128 bigVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(heX, heY), heZ), g_vectorfConstants_10_m128_f32_0);
    const __m128 smallVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(smallX, smallY), smallZ), g_vectorfConstants_10_m128_f32_0);

    if (computeBoxVolumeMassProperties(halfExtents, _mm_cvtss_f32(bigVolume), resultBig).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    if (computeBoxVolumeMassProperties(halfExtentsSmall, _mm_cvtss_f32(smallVolume), resultSmall).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    _mm_store_ps(reinterpret_cast<float*>(&result.m_centerOfMass), zero);
    result.m_inertiaTensor.m_col0.m_quad = resultBig.m_inertiaTensor.m_col0.m_quad;
    result.m_inertiaTensor.m_col1.m_quad = resultBig.m_inertiaTensor.m_col1.m_quad;
    result.m_inertiaTensor.m_col2.m_quad = resultBig.m_inertiaTensor.m_col2.m_quad;
    hkMatrix3f_sub(&result.m_inertiaTensor, &resultSmall.m_inertiaTensor);

    result.m_mass = resultBig.m_mass - resultSmall.m_mass;
    result.m_volume = resultBig.m_volume - resultSmall.m_volume;

    const __m128 massDelta = _mm_sub_ps(bigVolume, smallVolume);
    m = _mm_div_ps(m, massDelta);
    const __m128 storedMass = _mm_load_ss(&result.m_mass);
    const __m128 scaledMass = _mm_mul_ps(_mm_shuffle_ps(storedMass, storedMass, 0), m);
    result.m_inertiaTensor.mul(reinterpret_cast<const hkSimdFloat32&>(m));
    result.m_mass = _mm_cvtss_f32(scaledMass);

    return hkResult(HK_SUCCESS);
}
}   // namespace ns_hkInertiaTensorComputer_computeBoxSurfaceMassProperties

// @f4 0x141766d80  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:811
namespace ns_hkInertiaTensorComputer_computeConvexHullMassProperties {
extern void* hkInertiaTensorComputer_s_computeConvexHullMassPropertiesFunction;

uint32_t __stdcall hkInertiaTensorComputer_computeApproximateConvexHullMassProperties();

struct OutputSlot {
    uint32_t value;
};

OutputSlot* hkInertiaTensorComputer_computeConvexHullMassProperties(OutputSlot* output)
{
    void* local[2];
    void* (*getter)(void*) = (void* (*)(void*))hkInertiaTensorComputer_s_computeConvexHullMassPropertiesFunction;
    if (getter != 0) {
        uint32_t result = *(uint32_t*)getter(&local[0]);
        output->value = result;
    } else {
        hkInertiaTensorComputer_computeApproximateConvexHullMassProperties();
    }
    return output;
}
}   // namespace ns_hkInertiaTensorComputer_computeConvexHullMassProperties

// @f4 0x141766dc0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1666
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    float m_padding[2];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor[3];
};

struct InternalInertiaTensorComputer
{
    static void compGeometryAabb(const float* vertices, int numVertices, int striding,
                                 hkVector4f& aabbCenter, hkVector4f& aabbExtents);
};


extern __declspec(align(16)) const float g_vectorfConstants_18_m128_f32_0[4];
extern const float real_3f800000;

// src: PC_PDB_2019 0x141766dc0
hkResult hkInertiaTensorComputer::computeApproximateConvexHullMassProperties(
    const hkStridedVertices& vertices, float radius, hkMassProperties& result)
{
    hkVector4f aabbCenter;
    hkVector4f paddedHalfExtents;

    InternalInertiaTensorComputer::compGeometryAabb(vertices.m_vertices, vertices.m_numVertices,
                                                    vertices.m_striding, aabbCenter,
                                                    paddedHalfExtents);

    __m128 scale = _mm_load_ps(g_vectorfConstants_18_m128_f32_0);
    __m128 offset = _mm_set1_ps(radius);
    paddedHalfExtents.m_quad = _mm_add_ps(_mm_mul_ps(scale, paddedHalfExtents.m_quad), offset);

    hkResult status = hkInertiaTensorComputer::computeBoxVolumeMassProperties(
        paddedHalfExtents, real_3f800000, result);
    result.m_mass = 1.0f;
    result.m_centerOfMass = aabbCenter;
    return status;
}

// @f4 0x141766e60  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:419
namespace ns_hkInertiaTensorComputer_computeVertexHullVolumeMassProperties {
struct hkResult
{
    int m_value;
};

struct hkSimdFloat32
{
    __m128 m_value;
};

class hkMassProperties
{
};


extern "C" void hkInertiaTensorComputer_computeConvexHullMassProperties(hkResult* result, const float** vertices, float scale, hkMassProperties* mass);
extern "C" void hkMassProperties_scaleToMass(hkMassProperties* mass, const hkSimdFloat32& density);

struct Frame
{
    hkResult local;
    char m_padding1[4];
    const float* vertices;
    int count;
    int stride;
    char m_padding2[8];
    hkSimdFloat32 packed;
};

// src: PC_PDB_2019 0x141766e60
hkResult& hkInertiaTensorComputer_computeVertexHullVolumeMassProperties(hkResult& result, const float* vertexIn, int striding, int numVertices, float density, hkMassProperties& mass)
{
    Frame success;
    success.packed.m_value = _mm_shuffle_ps(_mm_load_ss(&density), _mm_load_ss(&density), 0);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(success.packed.m_value, zero))
    {
        result.m_value = 1;
        return result;
    }
    if (numVertices < 1)
    {
        result.m_value = 1;
        return result;
    }
    success.vertices = vertexIn;
    success.count = numVertices;
    success.stride = striding;
    hkInertiaTensorComputer_computeConvexHullMassProperties(&success.local, &success.vertices, 0.0f, &mass);
    hkMassProperties_scaleToMass(&mass, success.packed);
    result.m_value = success.local.m_value;
    return result;
}
}   // namespace ns_hkInertiaTensorComputer_computeVertexHullVolumeMassProperties

// @f4 0x141767bd0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:936
#pragma push_macro("g_vectorfConstants")
namespace ns_hkInertiaTensorComputer_combineMassProperties {
#define g_vectorfConstants g_vectorfConstants_2

struct hkMassProperties {
    float m_volume, m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};
struct hkMassElement {
    hkMassProperties m_properties;
    hkTransformf m_transform;
};
class hkInertiaTensorComputer {
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result);
    static void shiftInertiaFromCom(const hkVector4f&, const hkSimdFloat32&, hkMatrix3f&);
};
extern void hkMatrix3f_add(hkMatrix3f*, const hkMatrix3f&);

// src: PC_PDB_2019 0x141767bd0
hkResult hkInertiaTensorComputer::combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result) {
    hkSimdFloat32 totalMass, totalVolume;
    hkVector4f center;
    center.setZero();
    totalMass.setZero();
    totalVolume.setZero();

    for (int i = 0; i < elements.getSize(); ++i) {
        hkSimdFloat32 mass = hkSimdFloat32::fromFloat(elements[i].m_properties.m_mass);
        hkVector4f position;
        position._setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        center.addMul(mass, position);
        totalMass.add(mass);
        hkSimdFloat32 volume; volume.load<1>(&elements[i].m_properties.m_volume);
        totalVolume.add(volume);
    }
    if (!totalMass.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 invMass;
    invMass.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(totalMass);
    center.mul(invMass);
    result.m_centerOfMass = center;
    totalMass.store<1>(&result.m_mass);
    totalVolume.store<1>(&result.m_volume);
    result.m_inertiaTensor.setZero();
    for (int i = 0; i < elements.getSize(); ++i) {
        hkMatrix3f inertiaTensorInCommonSpace = elements[i].m_properties.m_inertiaTensor;
        inertiaTensorInCommonSpace.changeBasis(elements[i].m_transform.getRotation());
        hkVector4f position, shift;
        position._setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        hkSimdFloat32 mass = hkSimdFloat32::fromFloat(elements[i].m_properties.m_mass);
        shift.setSub(position, center);
        shiftInertiaFromCom(shift, mass, inertiaTensorInCommonSpace);
        hkMatrix3f_add(&result.m_inertiaTensor, inertiaTensorInCommonSpace);
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkInertiaTensorComputer_combineMassProperties
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141767e90  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1684
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkInertiaTensorComputer_convertInertiaTensorToPrincipleAxis {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkInertiaTensorComputer;
class hkInertiaTensorComputer
{
public:
    static void convertInertiaTensorToPrincipleAxis(hkMatrix3f & inertia, hkRotationf & principleAxisOut);   // the target
};

typedef hkInertiaTensorComputer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
void hkInertiaTensorComputer::convertInertiaTensorToPrincipleAxis(hkMatrix3f& inertia, hkRotationf& principleAxisOut)
{
	hkVector4f eigenVal;
	inertia.diagonalizeSymmetricApproximation(principleAxisOut, eigenVal, 10);
	eigenVal.setMax(eigenVal, hkVector4f::getConstant<HK_QUADREAL_EPS>());
	hkVector4f c0; c0.setMul(hkVector4f::getConstant<HK_QUADREAL_1000>(), eigenVal);
	hkVector4f c1; c1.setMul(hkVector4f::getConstant<HK_QUADREAL_0100>(), eigenVal);
	hkVector4f c2; c2.setMul(hkVector4f::getConstant<HK_QUADREAL_0010>(), eigenVal);
	inertia.setCols(c0, c1, c2);
	principleAxisOut.getColumn<0>().normalize<3>();
	principleAxisOut.getColumn<1>().setCross(principleAxisOut.getColumn<2>(), principleAxisOut.getColumn<0>());
	principleAxisOut.getColumn<1>().normalize<3>();
	principleAxisOut.getColumn<2>().setCross(principleAxisOut.getColumn<0>(), principleAxisOut.getColumn<1>());
	principleAxisOut.getColumn<2>().normalize<3>();
}
}   // namespace ns_hkInertiaTensorComputer_convertInertiaTensorToPrincipleAxis
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417680d0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1039


void hkInertiaTensorComputer_shiftInertiaToCom(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia);

// src: PC_PDB_2019 0x1417680d0
void hkInertiaTensorComputer_shiftInertiaFromCom(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia)
{
    hkSimdFloat32 negatedMass;
    negatedMass.m_real = _mm_sub_ps(_mm_setzero_ps(), arMass.m_real);
    hkInertiaTensorComputer_shiftInertiaToCom(arShift, negatedMass, arInertia);
}

// @f4 0x141768100  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:27
namespace ns_scaleMassProperties {
struct hkSimdFloat32 {
    __m128 values;
};

struct hkMassProperties {
    uint32_t m_volume;
    float m_mass;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

void hkMatrix3f_mul_hkSimdFloat32(void* target, hkSimdFloat32* source);

void scaleMassProperties(hkSimdFloat32* scale, hkMassProperties* massProperties)
{
    __m128 factor = _mm_set1_ps(massProperties->m_mass);
    __m128 product = _mm_mul_ps(factor, scale->values);
    hkMatrix3f_mul_hkSimdFloat32(&massProperties->unk20, scale);
    _mm_store_ss(&massProperties->m_mass, product);
}
}   // namespace ns_scaleMassProperties

// @f4 0x141768230  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1177
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_InternalInertiaTensorComputer_compProjectionIntegrals {
// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp + PC_PDB_2019 0x141768230
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 InternalInertiaTensorComputer_mod3table
extern "C" const int InternalInertiaTensorComputer_mod3table[3];
// src: PC_PDB_2019 InternalInertiaTensorComputer_scaleConst = { 1/6, 1/12, 1/20, 2 }
extern "C" const hkVector4f InternalInertiaTensorComputer_scaleConst;

class InternalInertiaTensorComputer
{
public:
    void compProjectionIntegrals(const hkVector4f* v);

    static inline const hkVector4f forwardSubstitute(int C, hkVector4fParameter n)
    {
        hkVector4f r;
        if (C == 0)
        {
            r.setPermutation<hkVectorPermutation::YZXW>(n);
        }
        else if (C == 1)
        {
            r.setPermutation<hkVectorPermutation::ZXYW>(n);
        }
        else
        {
            r = n;
        }
        return r;
    }

    int m_C;
    int m_A;
    int m_B;

    hkSimdFloat32 m_P1;
    hkSimdFloat32 m_Pab;
    hkSimdFloat32 m_Paab;
    hkSimdFloat32 m_Pabb;
    hkVector4f m_P_a;
    hkVector4f m_P_b;
};

// InternalInertiaTensorComputer::compProjectionIntegrals  // src: PC_PDB_2019 0x141768230
void InternalInertiaTensorComputer::compProjectionIntegrals(const hkVector4f* v)
{
    m_P1.setZero();
    m_Pab.setZero();
    m_Paab.setZero();
    m_Pabb.setZero();

    m_P_a.setZero();
    m_P_b.setZero();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();
    const hkSimdFloat32 four = hkSimdFloat32::getConstant<HK_QUADREAL_4>();

    // We are only dealing with triangle meshes so
    // number of vertices is always 3!
    for (int i = 0; i < 3; i++)
    {
        const hkVector4f v_perm = forwardSubstitute(m_C, v[i]);
        const hkSimdFloat32 a0 = v_perm.getComponent<0>();
        const hkSimdFloat32 b0 = v_perm.getComponent<1>();

        const int next = InternalInertiaTensorComputer_mod3table[i];
        const hkVector4f v1_perm = forwardSubstitute(m_C, v[next]);
        const hkSimdFloat32 a1 = v1_perm.getComponent<0>();
        const hkSimdFloat32 b1 = v1_perm.getComponent<1>();

        const hkSimdFloat32 da = a1 - a0;
        const hkSimdFloat32 db = b1 - b0;
        const hkSimdFloat32 a0_2 = a0 * a0;
        const hkSimdFloat32 a0_3 = a0_2 * a0;
        const hkSimdFloat32 a0_4 = a0_2 * a0_2;
        const hkSimdFloat32 b0_2 = b0 * b0;
        const hkSimdFloat32 b0_3 = b0_2 * b0;
        const hkSimdFloat32 b0_4 = b0_2 * b0_2;
        const hkSimdFloat32 a1_2 = a1 * a1;
        const hkSimdFloat32 a1_3 = a1_2 * a1;
        const hkSimdFloat32 b1_2 = b1 * b1;
        const hkSimdFloat32 b1_3 = b1_2 * b1;

        const hkSimdFloat32 C1 = a1 + a0;
        const hkSimdFloat32 Cab = three*a1_2 + two*a1*a0 + a0_2;
        const hkSimdFloat32 Kab = a1_2 + two*a1*a0 + three*a0_2;
        const hkSimdFloat32 Caab = a0*Cab + four*a1_3;
        const hkSimdFloat32 Kaab = a1*Kab + four*a0_3;
        const hkSimdFloat32 Cabb = four*b1_3 + three*b1_2*b0 + two*b1*b0_2 + b0_3;
        const hkSimdFloat32 Kabb = b1_3 + two*b1_2*b0 + three*b1*b0_2 + four*b0_3;

        m_P1.add(db*C1);

        {
            const hkSimdFloat32 Ca = a1*C1 + a0_2;
            const hkSimdFloat32 Caa = a1*Ca + a0_3;
            const hkSimdFloat32 Caaa = a1*Caa + a0_4;
            hkVector4f P_a; P_a.set(Ca, Caa, Caaa, two);
            m_P_a.addMul(db, P_a);
        }
        {
            const hkSimdFloat32 Cb = b1*(b1 + b0) + b0_2;
            const hkSimdFloat32 Cbb = b1*Cb + b0_3;
            const hkSimdFloat32 Cbbb = b1*Cbb + b0_4;
            hkVector4f P_b; P_b.set(Cb, Cbb, Cbbb, two);
            m_P_b.addMul(da, P_b);
        }

        m_Pab.add(db*(b1*Cab + b0*Kab));
        m_Paab.add(db*(b1*Caab + b0*Kaab));
        m_Pabb.add(da*(a1*Cabb + a0*Kabb));
    }

    const hkSimdFloat32 invTwentyFour = hkSimdFloat32::fromFloat(1.0f / 24.0f);
    const hkSimdFloat32 invSixty = hkSimdFloat32::fromFloat(1.0f / 60.0f);

    hkVector4f scaleA = InternalInertiaTensorComputer_scaleConst;
    hkVector4f scaleB; scaleB.setNeg<4>(scaleA);

    m_P1.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

    m_P_a.mul(scaleA);
    m_P_b.mul(scaleB);

    m_Pab.mul(invTwentyFour);
    m_Paab.mul(invSixty);
    m_Pabb.mul(-invSixty);
}
}   // namespace ns_InternalInertiaTensorComputer_compProjectionIntegrals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417685c0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1263
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_InternalInertiaTensorComputer_compFaceIntegrals {
// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp + PC_PDB_2019 0x1417685c0
#define HK_DISABLE_MATH_CONSTRUCTORS

class InternalInertiaTensorComputer
{
public:
    void compProjectionIntegrals(const hkVector4f* v);
    void compFaceIntegrals(const hkVector4f* v, hkVector4fParameter n);

    static inline const hkVector4f forwardSubstitute(int C, hkVector4fParameter n)
    {
        hkVector4f r;
        if (C == 0)
        {
            r.setPermutation<hkVectorPermutation::YZXW>(n);
        }
        else if (C == 1)
        {
            r.setPermutation<hkVectorPermutation::ZXYW>(n);
        }
        else
        {
            r = n;
        }
        return r;
    }

    int m_C;
    int m_A;
    int m_B;

    hkSimdFloat32 m_P1;
    hkSimdFloat32 m_Pab;
    hkSimdFloat32 m_Paab;
    hkSimdFloat32 m_Pabb;
    hkVector4f m_P_a;
    hkVector4f m_P_b;

    hkSimdFloat32 m_Faab;
    hkSimdFloat32 m_Fbbc;
    hkSimdFloat32 m_Fcca;
    hkVector4f m_F_a;
    hkVector4f m_F_b;
    hkVector4f m_F_c;
};

// InternalInertiaTensorComputer::compFaceIntegrals  // src: PC_PDB_2019 0x1417685c0
void InternalInertiaTensorComputer::compFaceIntegrals(const hkVector4f* v, hkVector4fParameter n)
{
    compProjectionIntegrals(v);

    const hkSimdFloat32 w = -n.dot<3>(v[0]);

    const hkVector4f n_perm = forwardSubstitute(m_C, n);
    hkSimdFloat32 k1; k1.setReciprocal<HK_ACC_FULL,HK_DIV_IGNORE>(n_perm.getComponent<2>());
    const hkSimdFloat32 k2 = k1 * k1;
    const hkSimdFloat32 k3 = k2 * k1;
    const hkSimdFloat32 k4 = k2 * k2;

    hkVector4f n_perm2; n_perm2.setMul(n_perm, n_perm);
    const hkSimdFloat32 nA = n_perm.getComponent<0>();
    const hkSimdFloat32 nB = n_perm.getComponent<1>();
    const hkSimdFloat32 nA_2 = n_perm2.getComponent<0>();
    const hkSimdFloat32 nB_2 = n_perm2.getComponent<1>();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();

    m_F_a.setMul(k1, m_P_a);
    m_F_b.setMul(k1, m_P_b);

    hkVector4f nAPa; nAPa.setMul(nA, m_P_a);
    hkVector4f nBPb; nBPb.setMul(nB, m_P_b);

    m_F_c.set( -k2 * (nAPa.getComponent<0>() + nBPb.getComponent<0>() + w*m_P1),
                k3 * (nA*nAPa.getComponent<1>() + two*nA*nB*m_Pab + nB*nBPb.getComponent<1>() + w*(two*(nAPa.getComponent<0>() + nBPb.getComponent<0>()) + w*m_P1)),
               -k4 * (nA_2*nAPa.getComponent<2>() + three*nA_2*nB*m_Paab
                    + three*nA*nB_2*m_Pabb + nB_2*nBPb.getComponent<2>()
                    + three*w*(nA*nAPa.getComponent<1>() + two*nA*nB*m_Pab + nB*nBPb.getComponent<1>())
                + w*w*(three*(nAPa.getComponent<0>() + nBPb.getComponent<0>()) + w*m_P1)),
                two);

    m_Faab = k1 * m_Paab;
    m_Fbbc = -k2 * (nA*m_Pabb + nBPb.getComponent<2>() + w*m_P_b.getComponent<1>());
    m_Fcca = k3 * (nA*nAPa.getComponent<2>() + two*nA*nB*m_Paab + nB_2*m_Pabb
            + w*(two*(nAPa.getComponent<1>() + nB*m_Pab) + w*m_P_a.getComponent<0>()));
}
}   // namespace ns_InternalInertiaTensorComputer_compFaceIntegrals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141768c50  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1427
namespace ns_InternalInertiaTensorComputer_compGeometryAabb {
class hkVector4f {
public:
    __m128 m_quad;

    void setZero() {
        m_quad = _mm_setzero_ps();
    }

    void setNeg4(const hkVector4f& v) {
        __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
        m_quad = _mm_xor_ps(v.m_quad, signMask);
    }

    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }

    void setSub(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
    }

    void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }

    void mul(const hkVector4f& a) {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }

    void setInterpolate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& t) {
        __m128 diff = _mm_sub_ps(b.m_quad, a.m_quad);
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(diff, t.m_quad));
    }
};

extern const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern const hkVector4f g_vectorfConstants_18_m128_f32_0;

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;

    void setEmpty() {
        m_min.m_quad = g_vectorfConstants_33_m128_f32_0.m_quad;
        m_max.setNeg4(m_min);
    }

    void includePoint(const hkVector4f& point) {
        m_min.setMin(point, m_min);
        m_max.setMax(point, m_max);
    }

    void getCenter(hkVector4f& centerOut) const {
        centerOut.setInterpolate(m_min, m_max, g_vectorfConstants_18_m128_f32_0);
    }

    void getExtents(hkVector4f& extentsOut) const {
        extentsOut.setSub(m_max, m_min);
    }
};

struct InternalInertiaTensorComputer {
    static void compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut);
};

// src: PC_PDB_2019 0x141768c50
void InternalInertiaTensorComputer::compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut) {
    centerOut.setZero();
    aabbExtentsOut.setZero();

    hkAabb aabb;
    aabb.setEmpty();

    const char* pVert = reinterpret_cast<const char*>(vertices);
    for (int i = 0; i < numVerts; ++i) {
        hkVector4f v;
        v.m_quad = _mm_load_ps(reinterpret_cast<const float*>(pVert));
        pVert += striding;
        aabb.includePoint(v);
    }

    if (numVerts != 0) {
        aabb.getCenter(centerOut);
        aabb.getExtents(aabbExtentsOut);
    }
}
}   // namespace ns_InternalInertiaTensorComputer_compGeometryAabb

// @f4 0x141768cd0  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkSimdFloat32 {
class hkSimdFloat32;

namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

template <class T> struct TraitValue { enum { value = 0 }; };

struct hkArrayUtil
{
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141768cd0
template void hkArrayUtil::construct<hkSimdFloat32>(hkSimdFloat32* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_construct_hkSimdFloat32

// @f4 0x141768ce0  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkMassElement {

class hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void constructWithCopy(Element* elements, int count, const Element& value, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141768ce0
template <>
void hkArrayUtil::constructWithCopy<hkMassElement>(
    hkMassElement* elements, int count, const hkMassElement& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkMassElement(value);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkMassElement

// @f4 0x141768d50  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkSimdFloat32 {
class hkBaseObject
{
public:
    virtual void firstVirtualFunction();
};

// src: PC_PDB_2019 0x141768d50
void hkBaseObject::firstVirtualFunction()
{
}
}   // namespace ns_hkArrayUtil_destruct_hkSimdFloat32

// @f4 0x141768d60  Havok/common/base/math/vector/sse/hkssesimdreal.inl:604
void hkSimdFloat32_div_0_0(__m128* value, const __m128* divisor)
{
    *value = _mm_div_ps(*value, *divisor);
}

// @f4 0x141768d70  Havok/common/base/math/vector/sse/hkssesimdreal.inl:20
extern __m128 g_vectorfConstants_5_m128_f32_0;

__m128* hkSimdFloat32_getConstant_5(__m128* result)
{
    *result = g_vectorfConstants_5_m128_f32_0;
    return result;
}

// @f4 0x141768d80  Havok/common/base/math/vector/sse/hkssesimdreal.inl:20
extern __m128 g_vectorfConstants_53_m128_f32_0;

__m128* hkSimdFloat32_getConstant_53(__m128* result)
{
    *result = g_vectorfConstants_53_m128_f32_0;
    return result;
}

// @f4 0x141768d90  Havok/common/base/types/hkBaseTypes.h:57
// hkAddByteOffsetConst_hkMassElement: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_hkMassElement(char* a, size_t b) {
    return a + b;
}

// @f4 0x141768de0  Havok/common/base/math/vector/sse/hkssesimdreal.inl:593
void hkSimdFloat32_setDiv_0_0(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_div_ps(*a, *b);
}

// @f4 0x141768df0  Havok/common/base/math/vector/sse/hkssevector4.inl:931
void hkVector4f_setPermutation_4097(__m128* dst, const __m128* src)
{
    *dst = _mm_shuffle_ps(*src, *src, 0x41);
}

// @f4 0x141768e00  Havok/common/base/math/vector/sse/hkssevector4.inl:931
void hkVector4f_setPermutation_4643(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0xE9);
}

// @f4 0x141768e10  Havok/common/base/math/vector/sse/hkssevector4.inl:931
void hkVector4f_setPermutation_8483(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0xe6);
}

// @f4 0x141768e20  Havok/common/base/math/vector/sse/hkssevector4.inl:931
void hkVector4f_setPermutation_8721(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0x5a);
}

// @f4 0x141768e30  Havok/common/base/math/vector/sse/hkssevector4.inl:309
namespace ns_hkVector4f_setSelect_9 {
struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
    void setSelect(const hkVector4f& a, const hkVector4f& b);
};

extern const __m128 hkVector4fComparison_maskToComparison_36_hkInertiaTensorComputer;

void hkVector4f::setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue)
{
    __m128 selector = hkVector4fComparison_maskToComparison_36_hkInertiaTensorComputer;
    __m128 first = _mm_load_ps(&trueValue.x);
    __m128 fromSecond = _mm_andnot_ps(selector, _mm_load_ps(&falseValue.x));
    __m128 fromFirst = _mm_and_ps(first, hkVector4fComparison_maskToComparison_36_hkInertiaTensorComputer);
    __m128 combined = _mm_or_ps(fromSecond, fromFirst);
    _mm_store_ps(&x, combined);
}
}   // namespace ns_hkVector4f_setSelect_9

// @f4 0x141768e50  Havok/common/base/math/vector/sse/hkssevector4.inl:309
namespace ns_hkVector4f_setSelect_10 {
// The 16-byte component mask the select uses.
extern __m128 hkVector4fComparison_maskToComparison_40_hkInertiaTensorComputer;

class hkVector4f {
public:
    __m128 m_quad;   // +0x00

    template <int MASK>
    void setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue);
};

template <int MASK>
void hkVector4f::setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue)
{
    m_quad = _mm_or_ps(_mm_andnot_ps(hkVector4fComparison_maskToComparison_40_hkInertiaTensorComputer, falseValue.m_quad),
                       _mm_and_ps(trueValue.m_quad, hkVector4fComparison_maskToComparison_40_hkInertiaTensorComputer));
}

// src: PC_PDB_2019 0x141768e50
template void hkVector4f::setSelect<10>(const hkVector4f& trueValue, const hkVector4f& falseValue);
}   // namespace ns_hkVector4f_setSelect_10

// @f4 0x141768e70  Havok/common/base/math/vector/sse/hkssevector4.inl:291
void hkVector4f_setSelect_12(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_shuffle_ps(*b, *a, 0xe4);
}

// @f4 0x141768e80  Havok/common/base/math/vector/sse/hkssesimdreal.inl:652
namespace ns_hkSimdFloat32_sqrt_0_1 {
// addr: 0x141768e80
// src: reasoned from instruction sequence

    struct hkSimdFloat32 { __m128 m_quad;
    hkSimdFloat32* sqrt(hkSimdFloat32* out) const;
};

hkSimdFloat32* hkSimdFloat32::sqrt(hkSimdFloat32* out) const
{
    __m128 v = _mm_load_ps((const float*)this);
    __m128 m = _mm_cmple_ps(v, _mm_setzero_ps());
    __m128 s = _mm_sqrt_ps(v);
    __m128& mask = m;
    out->m_quad = _mm_andnot_ps(mask, s);
    return out;
}
}   // namespace ns_hkSimdFloat32_sqrt_0_1

// @f4 0x141768ea0  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_hkSimdFloat32_hkContainerHeapAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_ctor

// @f4 0x141768ec0  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkSimdFloat32_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_hkSimdFloat32_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_hkSimdFloat32_ctor

// @f4 0x141768ee0  Havok/common/base/container/array/hkarray.inl:612
namespace ns_hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_ctor {
// src: PDB 1.10.155
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    __m128 m_centerOfMass;
    __m128 m_inertiaCol0;
    __m128 m_inertiaCol1;
    __m128 m_inertiaCol2;
};

// src: PDB 1.10.155
struct hkTransformf
{
    __m128 m_rotationCol0;
    __m128 m_rotationCol1;
    __m128 m_rotationCol2;
    __m128 m_translation;
};

// src: PDB 1.10.155
struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
};

// src: PDB 1.10.155
struct hkInplaceMassArray
{
    hkMassElement* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkMassElement m_storage[1];
};

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

// hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_ctor: initializes an inplace mass-element array.
hkInplaceMassArray* hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_ctor(hkInplaceMassArray* thisArray, int size)
{
    thisArray->m_size = size;
    thisArray->m_capacityAndFlags = 0x80000001;
    thisArray->m_data = thisArray->m_storage;

    __m128 zero = _mm_setzero_ps();
    hkMassElement& element = thisArray->m_storage[0];
    element.m_properties.m_volume = 0.0f;
    element.m_properties.m_mass = 0.0f;
    element.m_properties.m_centerOfMass = zero;
    element.m_properties.m_inertiaCol0 = zero;
    element.m_properties.m_inertiaCol1 = zero;
    element.m_properties.m_inertiaCol2 = zero;
    element.m_transform.m_rotationCol0 = g_vectorfConstants_29_m128_f32_0;
    element.m_transform.m_rotationCol1 = g_vectorfConstants_30_m128_f32_0;
    element.m_transform.m_rotationCol2 = g_vectorfConstants_31_m128_f32_0;
    (&element.m_transform.m_translation)[0] = zero;

    return thisArray;
}
}   // namespace ns_hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_ctor

// @f4 0x141768f40  Havok/common/base/container/array/hkarray.inl:612
namespace ns_hkInplaceArray_hkMassElement_3_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141768f40

extern "C" {
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;
}


class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
    __forceinline hkTransformf() {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    __forceinline hkMassProperties() {
        m_volume = 0.0f;
        m_mass = 0.0f;
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
    __forceinline hkMassElement() : m_properties(), m_transform() {}
};


template <typename T, unsigned int N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];

    hkInplaceArray(int size);
};

template <typename T, unsigned int N, typename Allocator>
hkInplaceArray<T, N, Allocator>::hkInplaceArray(int size)
    : hkArray<T, Allocator>(m_storage, size, N)
{
}

template hkInplaceArray<hkMassElement, 3, hkContainerHeapAllocator>::hkInplaceArray(int);
}   // namespace ns_hkInplaceArray_hkMassElement_3_hkContainerHeapAllocator_ctor

// @f4 0x141768fb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141768fb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_dtor

// @f4 0x141769020  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769020)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[18];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_dtor

// @f4 0x141769080  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkMassElement_3_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769080)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[18];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkMassElement_3_hkContainerHeapAllocator_dtor

// @f4 0x141769120  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkSimdFloat32_clearAndDeallocate {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);  // 20
};

class hkSimdFloat32
{
public:
	uint8_t raw[16];
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141769120
template <>
void hkArrayBase<hkSimdFloat32>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkSimdFloat32));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkSimdFloat32_clearAndDeallocate

// @f4 0x141769180  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkMassElement_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Copy-constructs n elements (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};


class hkMatrix3f
{
public:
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
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

struct hkMassProperties
{
    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141769180
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkMassElement>::_pushBack(hkMemoryAllocator& alloc, const hkMassElement& t);
}   // namespace ns_hkArrayBase_hkMassElement_pushBack

// @f4 0x141769220  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkSimdFloat32_reserve {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkSimdFloat32 { public: __m128 m_real; };

// src: PC_PDB_2019 0x141769220
template <>
hkResult hkArrayBase<hkSimdFloat32>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSimdFloat32));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkSimdFloat32_reserve

// @f4 0x1417692e0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkGeometry_Triangle_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417692e0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_setSize

// @f4 0x141769340  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkSimdFloat32_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141769340
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkSimdFloat32_setSize

// @f4 0x141769490  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141769490)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141769560  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_pushBack {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_hkMassElement_hkContainerHeapAllocator_pushBack(Object* apArg1, void* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x90);
    }

    __int64 index = (__int64)apArg1->m8 * 144;
    void* target = (uint8_t*)apArg1->m0 + index;

    if (target != 0)
    {
        const __m128* src = (const __m128*)e;
        _mm_store_ps((float*)target, src[0]);
        _mm_store_ps((float*)((uint8_t*)target + 0x10), src[1]);
        _mm_store_ps((float*)((uint8_t*)target + 0x20), src[2]);
        _mm_store_ps((float*)((uint8_t*)target + 0x30), src[3]);
        _mm_store_ps((float*)((uint8_t*)target + 0x40), src[4]);
        _mm_store_ps((float*)((uint8_t*)target + 0x50), src[5]);
        _mm_store_ps((float*)((uint8_t*)target + 0x60), src[6]);
        _mm_store_ps((float*)((uint8_t*)target + 0x70), src[7]);
        _mm_store_ps((float*)((uint8_t*)target + 0x80), src[8]);
    }

    ++apArg1->m8;
}
}   // namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_pushBack

// @f4 0x141769610  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141769610
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_setSize

// @f4 0x141769670  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141769670
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_setSize
