// Functions of Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ff74a0  Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates.cpp:536
typedef hkcdPlanarGeometryPrimitives::Plane Plane;
typedef hkSimdInt<256> Determinant;
typedef hkSimdInt<512> Product;

// Compare the absolute X to Y ratios of AB and BC without dividing by W.
int hkcdPlanarGeometryPredicatesImpl_compareFinalFractions_exactWinding(const Plane (&planesA)[3], const Plane (&planesB)[3],
                  const Plane (&planesC)[3], int axisX, int axisY) {
    Determinant ax, ay, bx, by, bw, cx, cy;
    Product abX, abY, bcX, bcY;
    {
        Determinant cw;
        Product awBy;
        {
            Determinant aw;
            Determinant *coords[3] = { 0 };
            coords[axisX] = &ax;
            coords[axisY] = &ay;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesA, coords[0], coords[1], coords[2], &aw);

            coords[axisX] = &bx;
            coords[axisY] = &by;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesB, coords[0], coords[1], coords[2], &bw);

            coords[axisX] = &cx;
            coords[axisY] = &cy;
            hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(
                planesC, coords[0], coords[1], coords[2], &cw);

            abX.setMul(bw, ax);
            abX.subMul(aw, bx);
            abX.setAbs(abX);
            abY.setMul(bw, ay);
            awBy.setMul(aw, by);
        }
        abY.setSub(abY, awBy);
        abY.setAbs(abY);

        bcX.setMul(cw, bx);
        bcX.subMul(bw, cx);
        bcX.setAbs(bcX);
        bcY.setMul(cw, by);
    }
    bcY.subMul(bw, cy);
    bcY.setAbs(bcY);
    return Product::compareFractions(abX, abY, bcX, bcY);
}

// @f4 0x141ff7f00  Havok/common/base/math/largeint/hkInt128Vector4.inl:273
struct hkSimdInt128 {
    __m128i m_value;
};



extern "C" void hkSimdInt_128_setSub(void* result, const void* a, const void* b);

struct hkInt128Vector4Target : hkInt128Vector4 {
    // src: PC_PDB_2019 0x141ff7f00
    hkVector4fComparison const less(hkInt128Vector4 const& v) const;
};

hkVector4fComparison const hkInt128Vector4Target::less(hkInt128Vector4 const& v) const
{
    __m128i amb[4];
    hkSimdInt_128_setSub(&amb[0], &m_x, &v.m_x);
    hkSimdInt_128_setSub(&amb[1], &m_y, &v.m_y);
    hkSimdInt_128_setSub(&amb[2], &m_z, &v.m_z);

    __m128i t0 = _mm_unpackhi_epi32(amb[1], amb[0]);
    __m128i t1 = _mm_unpackhi_epi32(amb[3], amb[2]);
    __m128 t2 = _mm_shuffle_ps(_mm_castsi128_ps(t0), _mm_castsi128_ps(t1), 0xbb);

    hkVector4fComparison result;
    result.m_mask = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(t2), 31));
    return result;
}

// @f4 0x141ff86b0  Havok/common/base/math/largeint/hkInt128Vector4.inl:249
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_128_setUnsignedDiv(void*, void*, void*);

void hkInt128Vector4_setUnsignedDiv_3(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    hkSimdInt_128_setUnsignedDiv(apArg1, apArg2, apArg3);
    hkSimdInt_128_setUnsignedDiv(&apArg1->m10, &apArg2->m10, &apArg3->m10);
    hkSimdInt_128_setUnsignedDiv(&apArg1->m20, &apArg2->m20, &apArg3->m20);
}

// @f4 0x141ffb620  Havok/common/base/math/largeint/hksimdint.inl:182
namespace ns_hkSimdInt_512_setSub {
extern "C" const __m128i xmm_ffffffffffffffffffffffffffffffff;
extern "C" void hkSimdInt_512_increment(void*);
extern "C" void hkSimdInt_512_setAdd(void*, const void*, const void*);

struct Simd { __m128i v[4]; void setSub(const Simd& a, const Simd& b); };

// src: PC_PDB_2019 0x141ffb620
void Simd::setSub(const Simd& a, const Simd& b)
{
    __m128i mask = _mm_load_si128(&xmm_ffffffffffffffffffffffffffffffff);
    Simd negB;
    negB.v[0] = _mm_andnot_si128(b.v[0], mask);
    negB.v[1] = _mm_andnot_si128(b.v[1], mask);
    negB.v[2] = _mm_andnot_si128(b.v[2], mask);
    negB.v[3] = _mm_andnot_si128(b.v[3], mask);
    hkSimdInt_512_increment(&negB);
    hkSimdInt_512_setAdd(this, &a, &negB);
}
}   // namespace ns_hkSimdInt_512_setSub

// @f4 0x141ffc3a0  Havok/common/base/math/largeint/hksimdint.inl:202
namespace ns_hkSimdInt_512_subMul {
struct Matrix
{
    __m128i row0;
    __m128i row1;
    __m128i row2;
    __m128i row3;
};

extern const __m128i xmm_ffffffffffffffffffffffffffffffff;

void hkSimdInt_512_setMul(Matrix* out);
void hkSimdInt_512_increment(Matrix* matrix);
void hkSimdInt_512_setAdd(void* dst, void* src, Matrix* matrix);

void hkSimdInt_512_subMul(void* dst)
{
    Matrix tmp;
    hkSimdInt_512_setMul(&tmp);

    const __m128i mask = xmm_ffffffffffffffffffffffffffffffff;
    Matrix inverted;
    inverted.row0 = _mm_andnot_si128(tmp.row0, mask);
    inverted.row1 = _mm_andnot_si128(tmp.row1, mask);
    inverted.row2 = _mm_andnot_si128(tmp.row2, mask);
    inverted.row3 = _mm_andnot_si128(tmp.row3, mask);

    hkSimdInt_512_increment(&inverted);
    hkSimdInt_512_setAdd(dst, dst, &inverted);
}
}   // namespace ns_hkSimdInt_512_subMul
