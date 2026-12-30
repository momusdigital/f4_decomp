// Functions of Scaleform/render/Render_Matrix3x4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1422d09a0  Scaleform/render/Render_Matrix3x4.cpp:193
namespace ns_Scaleform_Render_Matrix3x4_float_MultiplyMatrix {
// src: PC_PDB_2019 0x1422d09a0
// Scaleform/Render/Render_Matrix3x4.cpp, SSE build: this = m1 * m2 (rows of three-by-four matrices,
// the translation column of m1 passes through via the w mask).

// Mask that keeps only the w lane {0, 0, 0, ~0}.
extern const __m128i Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;

namespace Scaleform
{
namespace Render
{
    template <typename T>
    class Matrix3x4Data
    {
    public:
        T M[3][4];
    };

    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        void MultiplyMatrix(const Matrix3x4<T>& m1, const Matrix3x4<T>& m2);
    };

    template <>
    void Matrix3x4<float>::MultiplyMatrix(const Matrix3x4<float>& m1, const Matrix3x4<float>& m2)
    {
        __m128 r0 = _mm_load_ps(m1.M[0]);
        __m128 r1 = _mm_load_ps(m1.M[1]);
        __m128 r2 = _mm_load_ps(m1.M[2]);
        __m128 m20 = _mm_load_ps(m2.M[0]);
        __m128 m21 = _mm_load_ps(m2.M[1]);
        __m128 m22 = _mm_load_ps(m2.M[2]);
        const __m128 mask = _mm_castsi128_ps(Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v);
        _mm_store_ps(M[0], _mm_add_ps(_mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(2, 2, 2, 2)), m22)),
            _mm_and_ps(r0, mask)));
        _mm_store_ps(M[1], _mm_add_ps(_mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(2, 2, 2, 2)), m22)),
            _mm_and_ps(r1, mask)));
        _mm_store_ps(M[2], _mm_add_ps(_mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(2, 2, 2, 2)), m22)),
            _mm_and_ps(r2, mask)));
    }
}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_MultiplyMatrix

// @f4 0x1422d0a90  Scaleform/render/Render_Matrix3x4.cpp:227
namespace ns_Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Matrix2x4 {
// src: PC_PDB_2019 0x1422d0a90
// Scaleform/Render/Render_Matrix3x4.cpp, SSE build: this = m1 * m2 with a 2D matrix m2 (its rows act on
// x and y only; the z and w columns of m1 pass through via the mask).

// Mask that keeps only the z and w lanes {0, 0, ~0, ~0}.
extern const __m128i Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_4294967295_4294967295_v;

namespace Scaleform
{
namespace Render
{
    template <typename T>
    class Matrix3x4Data
    {
    public:
        T M[3][4];
    };

    template <typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    };

    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        void MultiplyMatrix(const Matrix3x4<T>& m1, const Matrix2x4<T>& m2);
    };

    template <>
    void Matrix3x4<float>::MultiplyMatrix(const Matrix3x4<float>& m1, const Matrix2x4<float>& m2)
    {
        __m128 r0 = _mm_load_ps(m1.M[0]);
        __m128 r1 = _mm_load_ps(m1.M[1]);
        __m128 r2 = _mm_load_ps(m1.M[2]);
        __m128 m20 = _mm_load_ps(m2.M[0]);
        __m128 m21 = _mm_load_ps(m2.M[1]);
        const __m128 mask = _mm_castsi128_ps(Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_4294967295_4294967295_v);
        _mm_store_ps(M[0], _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_and_ps(r0, mask)));
        _mm_store_ps(M[1], _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_and_ps(r1, mask)));
        _mm_store_ps(M[2], _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(0, 0, 0, 0)), m20),
            _mm_mul_ps(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(1, 1, 1, 1)), m21)),
            _mm_and_ps(r2, mask)));
    }
}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Matrix2x4

// @f4 0x1422d0b30  Scaleform/render/Render_Matrix3x4.cpp:256
namespace ns_Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Matrix2x4_2 {
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;

namespace Scaleform
{
namespace Render
{
template <typename T>
class Matrix2x4Data
{
 public:
    T M[2][4];
};

template <typename T>
class Matrix3x4Data
{
 public:
    T M[3][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
 public:
    void MultiplyMatrix(const Matrix2x4<T>& m1, const Matrix3x4<T>& m2);
};

// src: PC_PDB_2019 0x1422d0b30
void Matrix3x4<float>::MultiplyMatrix(const Matrix2x4<float>& m1, const Matrix3x4<float>& m2)
{
    __m128 a0 = _mm_load_ps(m1.M[0]);
    __m128 a1 = _mm_load_ps(m1.M[1]);
    __m128 b0 = _mm_load_ps(m2.M[0]);
    __m128 b1 = _mm_load_ps(m2.M[1]);
    __m128 b2 = _mm_load_ps(m2.M[2]);
    __m128 mask = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;

    __m128 r0 = _mm_mul_ps(_mm_shuffle_ps(a0, a0, 0x55), b1);
    r0 = _mm_add_ps(r0, _mm_mul_ps(_mm_shuffle_ps(a0, a0, 0x00), b0));
    r0 = _mm_add_ps(r0, _mm_mul_ps(_mm_shuffle_ps(a0, a0, 0xaa), b2));
    r0 = _mm_add_ps(r0, _mm_and_ps(mask, a0));

    __m128 r1 = _mm_mul_ps(_mm_shuffle_ps(a1, a1, 0x55), b1);
    r1 = _mm_add_ps(r1, _mm_mul_ps(_mm_shuffle_ps(a1, a1, 0x00), b0));
    r1 = _mm_add_ps(r1, _mm_mul_ps(_mm_shuffle_ps(a1, a1, 0xaa), b2));
    r1 = _mm_add_ps(r1, _mm_and_ps(mask, a1));

    _mm_store_ps(M[0], r0);
    _mm_store_ps(M[1], r1);
    _mm_store_ps(M[2], b2);
}
}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Matrix2x4_2
