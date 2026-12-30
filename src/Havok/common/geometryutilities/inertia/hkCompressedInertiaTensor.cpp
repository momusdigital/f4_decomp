// Functions of Havok/common/geometryutilities/inertia/hkCompressedInertiaTensor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e5b0  Havok/common/geometryutilities/inertia/hkCompressedInertiaTensor.cpp:32
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkCompressedMassProperties_pack_hkDiagonalizedMassProperties {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(align(16)) const hkUint32 hkIntVector_setConvertF32toS32_two31[4];
extern "C" const hkVector4f g_vectorfConstants_48_m128_f32_0;
extern "C" const hkUint32 hkPackedUnitVector_m_offset_2[4];

struct hkDiagonalizedMassProperties {
    hkUint32 m_0;
    hkUint32 m_4;
    hkUint64 m_8;
    hkVector4f m_10;
    hkVector4f m_20;
    hkVector4f m_30;
};

struct hkCompressedMassProperties {
    hkPackedVector3 m_0;
    hkPackedVector3 m_8;
    hkUint16 m_10[4];
    hkUint32 m_18;
    hkUint32 m_1c;

    void hkCompressedMassProperties_pack(const hkDiagonalizedMassProperties& src);
};

void hkCompressedMassProperties::hkCompressedMassProperties_pack(const hkDiagonalizedMassProperties& massPropertiesIn) {
    m_0.pack(massPropertiesIn.m_10);
    m_8.pack(massPropertiesIn.m_20);
    hkVector4f v;
    v.setMul(massPropertiesIn.m_30, g_vectorfConstants_48_m128_f32_0);
    hkIntVector iv;
    __m128 two31 = _mm_castsi128_ps(*(const __m128i*)hkIntVector_setConvertF32toS32_two31);
    __m128 cmp = _mm_cmple_ps(two31, v.m_quad);
    __m128i qi = _mm_cvttps_epi32(v.m_quad);
    iv.m_quad = _mm_xor_si128(_mm_castps_si128(cmp), qi);
    hkIntVector packedOffset;
    packedOffset.load<4>(hkPackedUnitVector_m_offset_2);
    iv.setAddU32(packedOffset, iv);
    m_10[0] = iv.getU16<1>();
    m_10[1] = iv.getU16<3>();
    m_10[2] = iv.getU16<5>();
    m_10[3] = iv.getU16<7>();
    m_18 = massPropertiesIn.m_4;
    m_1c = massPropertiesIn.m_0;
}
}   // namespace ns_hkCompressedMassProperties_pack_hkDiagonalizedMassProperties
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14174e780  Havok/common/geometryutilities/inertia/hkCompressedInertiaTensor.cpp:75
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: Havok 2014.1 SDK (hk2014_1_0_r1) Source/Common/Base/Math/Vector/hkPackedVector3.h:38 (hkPackedUnitVector<4>::unpack, inlined by hand with in-place forms); the rest from the listing and PDB layouts
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkCompressedMassProperties::unpack (0x14174e780, 166 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?unpack@hkCompressedMassProperties@@QEBAXPEAUhkDiagonalizedMassProperties@@@Z
// signature:  public: void __cdecl hkCompressedMassProperties::unpack(struct hkDiagonalizedMassProperties *)const
// params:     hkDiagonalizedMassProperties * props
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// lines:      17 statement groups from the dev PDB line table (1.10.155 rva 0x174e770, relocations only)
//   +0x00..+0x00 hkcompressedinertiatensor.cpp:75  0 ins
//   +0x00..+0x04 hkcompressedinertiatensor.cpp:76  1 ins
//   +0x05..+0x0c hkcompressedinertiatensor.cpp:80  3 ins
//   +0x0d..+0x0f hkcompressedinertiatensor.cpp:81  1 ins
//   +0x10..+0x13 hkcompressedinertiatensor.cpp:76  1 ins
//   +0x14..+0x16 hkcompressedinertiatensor.cpp:81  1 ins
//   +0x17..+0x30 hkcompressedinertiatensor.cpp:76  5 ins
//   +0x31..+0x67 hkcompressedinertiatensor.cpp:77  15 ins
//   +0x68..+0x6c hkcompressedinertiatensor.cpp:78  1 ins
//   +0x6d..+0x72 hkcompressedinertiatensor.cpp:77  2 ins
//   +0x73..+0x82 hkcompressedinertiatensor.cpp:78  4 ins
//   +0x83..+0x86 hkcompressedinertiatensor.cpp:82  1 ins
//   +0x87..+0x89 hkcompressedinertiatensor.cpp:78  1 ins
//   +0x8a..+0x91 hkcompressedinertiatensor.cpp:79  2 ins
//   +0x92..+0x95 hkcompressedinertiatensor.cpp:78  1 ins
//   +0x96..+0xa4 hkcompressedinertiatensor.cpp:79  4 ins
//   +0xa5..+0xa5 hkcompressedinertiatensor.cpp:83  1 ins
//   statement order: 75 76 80 81 76 81 76 77 78 77 78 82 78 79 78 79 83
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkCompressedInertiaTensor.obj  (module hkCompressedInertiaTensor.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/GeometryUtilities/Inertia/hkCompressedInertiaTensor.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/GeometryUtilities/hkGeometryUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  havok/source/common/geometryutilities/inertia/hkcompressedinertiatensor.h:58
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkCompressedMassProperties;
struct hkDiagonalizedMassProperties;
// havok/source/common/geometryutilities/inertia/hkcompressedinertiatensor.h:58  (size 0x20)
struct hkCompressedMassProperties
{
    void unpack(hkDiagonalizedMassProperties * props) const;   // the target
    hkPackedVector3 m_centerOfMass;   // 0x0
    hkPackedVector3 m_inertia;   // 0x8
    hkPackedUnitVector<4> m_majorAxisSpace;   // 0x10
    float m_mass;   // 0x18
    float m_volume;   // 0x1c
};
// havok/source/common/geometryutilities/inertia/hkcompressedinertiatensor.h:26  (size 0x40)
struct hkDiagonalizedMassProperties
{
    float m_volume;   // 0x0
    float m_mass;   // 0x4
    unsigned char m_padding[8];   // 0x8
    hkVector4f m_centerOfMass;   // 0x10
    hkVector4f m_inertiaTensor;   // 0x20
    hkQuaternionf m_majorAxisSpace;   // 0x30
};

extern const hkUint32 hkPackedUnitVector_m_offset_2[4];
void hkCompressedMassProperties::unpack(hkDiagonalizedMassProperties* props) const
{
    hkQuaternionf q;
    hkIntVector iv16; iv16.loadNotAligned<2>((const hkUint32*)&m_majorAxisSpace);
    props->m_volume = m_volume;
    props->m_mass = m_mass;
    {
        hkIntVector zero; zero.setZero();
        iv16.setCombineHead16To32(iv16, zero);
        hkIntVector packedOffset; packedOffset.load<4>(hkPackedUnitVector_m_offset_2);
        packedOffset.setAddU32(iv16, packedOffset);
        hkVector4f v; packedOffset.convertS32ToF32(v);
        q.m_vec.setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), v);
    }
    q.normalize();
    hkVector4f inertia;
    m_inertia.unpack(inertia);
    props->m_majorAxisSpace = q;
    m_centerOfMass.unpack(props->m_centerOfMass);
    props->m_inertiaTensor = inertia;
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14174e830  Havok/common/base/math/vector/sse/hksseintvector.inl:1119
// src: PC_PDB_2019 0x14174e830
// The helper has no name in the development build's symbols; it stores the
// fourth component of a four-float vector into every lane of another.

extern "C" void hkIntVector_setBroadcast_3(__m128i* out, const __m128i* a)
{
    *out = _mm_shuffle_epi32(*a, 0xFF);
}

// @f4 0x14174e840  Havok/common/base/math/matrix/hkmatrix3util.inl:154
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_8_hkCompressedInertiaTensor[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_hkCompressedInertiaTensor[4];

void hkMatrix3UtilImpl_float_getDiagonal(const __m128* src, __m128* dst)
{
    __m128 v0 = src[0];
    dst[0] = v0;

    __m128 mask0 = _mm_load_ps(hkVector4fComparison_maskToComparison_8_hkCompressedInertiaTensor);
    __m128 v1 = _mm_and_ps(src[1], mask0);
    mask0 = _mm_andnot_ps(mask0, v0);
    v1 = _mm_or_ps(v1, mask0);
    dst[0] = v1;

    __m128 mask1 = _mm_load_ps(hkVector4fComparison_maskToComparison_16_hkCompressedInertiaTensor);
    __m128 v2 = _mm_and_ps(src[2], mask1);
    mask1 = _mm_andnot_ps(mask1, v1);
    v2 = _mm_or_ps(v2, mask1);
    dst[0] = v2;
}

// @f4 0x14174e880  Havok/common/base/math/vector/sse/hksseintvector.inl:54
namespace ns_hkIntVector_storeAsFloat32BitRepresentation {

struct hkIntVector
{
    __m128i m_quad;

    void storeAsFloat32BitRepresentation(hkVector4f& out) const;
};

// src: PC_PDB_2019 0x14174e880
void hkIntVector::storeAsFloat32BitRepresentation(hkVector4f& out) const
{
    out.m_quad = *reinterpret_cast<__m128 const*>(&m_quad);
}
}   // namespace ns_hkIntVector_storeAsFloat32BitRepresentation

// @f4 0x14174e890  Havok/common/base/math/vector/hkPackedVector3.h:39
void hkPackedVector3_unpack(const void* src, __m128* out)
{
    __m128i packed = _mm_castpd_si128(_mm_load_sd((const double*)src));
    __m128i widened = _mm_unpacklo_epi16(_mm_setzero_si128(), packed);
    __m128 floats = _mm_cvtepi32_ps(widened);
    __m128i last = _mm_shuffle_epi32(widened, 0xff);
    *out = _mm_mul_ps(_mm_castsi128_ps(last), floats);
}
