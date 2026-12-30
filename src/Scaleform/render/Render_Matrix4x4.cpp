// Functions of Scaleform/render/Render_Matrix4x4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x1423256c0  Scaleform/render/Render_Matrix4x4.cpp:865
namespace ns_Scaleform_Render_Matrix4x4_float_EncloseTransformHomogeneous {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.cpp, Matrix4F::EncloseTransformHomogeneous (SSE)
// src: PC_PDB_2019 0x1423256c0

extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;

namespace Scaleform { namespace Render {

template<class T>
class RectData
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
};
typedef Rect<float> RectF;

namespace SIMD {
typedef __m128 Vector4f;
struct IS
{
    static Vector4f LoadAligned(const float* p) { return _mm_load_ps(p); }
    static void StoreAligned(float* p, Vector4f r) { _mm_store_ps(p, r); }
    template<int word> static Vector4f Splat(Vector4f r0) { return Shuffle<word,word,word,word>(r0,r0); }
    template<int f0, int f1, int f2, int f3> static Vector4f Shuffle(Vector4f r0, Vector4f r1)
    { return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(f3, f2, f1, f0)); }
    static Vector4f UnpackLo(Vector4f r0, Vector4f r1) { return _mm_unpacklo_ps(r0, r1); }
    static Vector4f Multiply(Vector4f r0, Vector4f r1) { return _mm_mul_ps(r0, r1); }
    static Vector4f Divide(Vector4f r0, Vector4f r1) { return _mm_div_ps(r0, r1); }
    static Vector4f Add(Vector4f r0, Vector4f r1) { return _mm_add_ps(r0, r1); }
    static Vector4f Min(Vector4f r0, Vector4f r1) { return _mm_min_ps(r0, r1); }
    static Vector4f Max(Vector4f r0, Vector4f r1) { return _mm_max_ps(r0, r1); }
    static Vector4f Dot3(Vector4f r0, Vector4f r1)
    {
        Vector4f r = Multiply(r0, r1);
        return Add(Add(Splat<0>(r), Splat<1>(r)), Splat<2>(r));
    }
};
}

template<class T>
class Matrix4x4
{
public:
    __declspec(align(16)) T M[4][4];
    void EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const;
};
typedef Matrix4x4<float> Matrix4F;

template<> void Matrix4F::EncloseTransformHomogeneous(RectF *pr, const RectF& r) const
{
    using namespace SIMD;

    Vector4f c0000 = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;

    Vector4f r0 = IS::LoadAligned(&r.x1);
    Vector4f m0 = IS::LoadAligned(M[0]);
    Vector4f m1 = IS::LoadAligned(M[1]);
    Vector4f m2 = IS::LoadAligned(M[2]);
    Vector4f m3 = IS::LoadAligned(M[3]);

    Vector4f t0  = IS::Shuffle<3,3,3,3>( m0, m1);
    Vector4f t1  = IS::Shuffle<3,3,3,3>( m2, m3);
    Vector4f mc3 = IS::Shuffle<0,2,0,2>( t0, t1 );

    Vector4f tl = IS::Shuffle<0, 1, 0, 0>(r0, c0000);
    Vector4f tr = IS::Shuffle<2, 1, 0, 0>(r0, c0000);
    Vector4f br = IS::Shuffle<2, 3, 0, 0>(r0, c0000);
    Vector4f bl = IS::Shuffle<0, 3, 0, 0>(r0, c0000);

    Vector4f x,y,z,w;
    Vector4f p0,p1,p2,p3;

    x = IS::Dot3( tl, m0 );
    y = IS::Dot3( tl, m1 );
    z = IS::Dot3( tl, m2 );
    w = IS::Dot3( tl, m3 );
    w = IS::Add( w, IS::Splat<3>(mc3));
    p0 = IS::UnpackLo( x, y );
    p0 = IS::Shuffle<0,1,0,0>( p0, z);
    p0 = IS::Add(p0, mc3);
    p0 = IS::Divide( p0, w );

    x = IS::Dot3( tr, m0 );
    y = IS::Dot3( tr, m1 );
    z = IS::Dot3( tr, m2 );
    w = IS::Dot3( tr, m3 );
    w = IS::Add( w, IS::Splat<3>(mc3));
    p1 = IS::UnpackLo( x, y );
    p1 = IS::Shuffle<0,1,0,0>( p1, z);
    p1 = IS::Add(p1, mc3);
    p1 = IS::Divide( p1, w );

    x = IS::Dot3( br, m0 );
    y = IS::Dot3( br, m1 );
    z = IS::Dot3( br, m2 );
    w = IS::Dot3( br, m3 );
    w = IS::Add( w, IS::Splat<3>(mc3));
    p2 = IS::UnpackLo( x, y );
    p2 = IS::Shuffle<0,1,0,0>( p2, z);
    p2 = IS::Add(p2, mc3);
    p2 = IS::Divide( p2, w );

    x = IS::Dot3( bl, m0 );
    y = IS::Dot3( bl, m1 );
    z = IS::Dot3( bl, m2 );
    w = IS::Dot3( bl, m3 );
    w = IS::Add( w, IS::Splat<3>(mc3));
    p3 = IS::UnpackLo( x, y );
    p3 = IS::Shuffle<0,1,0,0>( p3, z);
    p3 = IS::Add(p3, mc3);
    p3 = IS::Divide( p3, w );

    Vector4f min, max;
    min = IS::Min(p0, p1);
    min = IS::Min(min, p2);
    min = IS::Min(min, p3);
    max = IS::Max(p0, p1);
    max = IS::Max(max, p2);
    max = IS::Max(max, p3);

    Vector4f result;
    result = IS::Shuffle<0,1,0,1>(min,max);
    IS::StoreAligned( (float*)pr, result );
}

} }
}   // namespace ns_Scaleform_Render_Matrix4x4_float_EncloseTransformHomogeneous

// @f4 0x1423259f0  Scaleform/render/Render_Matrix4x4.cpp:680
namespace ns_Scaleform_Render_Matrix4x4_float_MultiplyMatrix {
// src: PC_PDB_2019 0x1423259f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layout, base class, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class Matrix4x4Data;

        // src: PDB 1.10.155 (member); the library declares the float rows 16-byte aligned
        template <>
        class Matrix4x4Data<float>
        {
        public:
            __declspec(align(16)) float M[4][4];
        };

        // src: PDB 1.10.155 (base, MultiplyMatrix)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2);
        };

        template <>
        void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2)
        {
            __m128 left0 = _mm_load_ps(m1.M[0]);
            __m128 left1 = _mm_load_ps(m1.M[1]);
            __m128 left2 = _mm_load_ps(m1.M[2]);
            __m128 left3 = _mm_load_ps(m1.M[3]);

            __m128 right0 = _mm_load_ps(m2.M[0]);
            __m128 right1 = _mm_load_ps(m2.M[1]);
            __m128 right2 = _mm_load_ps(m2.M[2]);
            __m128 right3 = _mm_load_ps(m2.M[3]);

            // each lane of a left row is spread over a register and scales one right row; the four rows of the product are built up together
            __m128 row0 = _mm_mul_ps(_mm_shuffle_ps(left0, left0, 0x00), right0);
            __m128 row1 = _mm_mul_ps(_mm_shuffle_ps(left1, left1, 0x00), right0);
            __m128 row2 = _mm_mul_ps(_mm_shuffle_ps(left2, left2, 0x00), right0);
            __m128 row3 = _mm_mul_ps(_mm_shuffle_ps(left3, left3, 0x00), right0);

            row0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left0, left0, 0x55), right1), row0);
            row1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left1, left1, 0x55), right1), row1);
            row2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left2, left2, 0x55), right1), row2);
            row3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left3, left3, 0x55), right1), row3);

            row0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left0, left0, 0xaa), right2), row0);
            row1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left1, left1, 0xaa), right2), row1);
            row2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left2, left2, 0xaa), right2), row2);
            row3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left3, left3, 0xaa), right2), row3);

            row0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left0, left0, 0xff), right3), row0);
            row1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left1, left1, 0xff), right3), row1);
            row2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left2, left2, 0xff), right3), row2);
            row3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(left3, left3, 0xff), right3), row3);

            _mm_store_ps(M[0], row0);
            _mm_store_ps(M[1], row1);
            _mm_store_ps(M[2], row2);
            _mm_store_ps(M[3], row3);
        }
    }
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_MultiplyMatrix

// @f4 0x142325b30  Scaleform/render/Render_Matrix4x4.cpp:830
namespace ns_Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix2x4 {
// src: PC_PDB_2019 0x142325b30 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts, template arguments)
namespace Scaleform
{
    // The mask that keeps the last two of four floats: the function-local static of the library's SIMD constant
    // helper (src: PDB 1.10.155), through its DAT_ placeholder.
    extern __m128i Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_4294967295_4294967295_v;

    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix2x4Data
        {
        public:
            Element M[2][4];
        };

        // src: PDB 1.10.155 (base)
        template <class Element>
        class Matrix2x4 : public Matrix2x4Data<Element>
        {
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, MultiplyMatrix and its parameters)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix2x4<Element>& m2);
        };

        // this = m1 * m2, the 2 x 4 matrix m2 taken as a 4 x 4 one whose last two rows are those of the identity: each
        // row of the result is the row's first entry times m2's first row, plus its second entry times m2's second
        // row, plus the row's own last two entries. Written with SSE, one row per register.
        template <>
        void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4<float>& m1, const Matrix2x4<float>& m2)
        {
            __m128 lastTwo = *(const __m128*)&Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_4294967295_4294967295_v;

            __m128 row0 = _mm_load_ps(m1.M[0]);
            __m128 row1 = _mm_load_ps(m1.M[1]);
            __m128 row2 = _mm_load_ps(m1.M[2]);
            __m128 row3 = _mm_load_ps(m1.M[3]);

            __m128 first = _mm_load_ps(m2.M[0]);
            __m128 second = _mm_load_ps(m2.M[1]);

            __m128 result0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, _MM_SHUFFLE(0, 0, 0, 0)), first);
            __m128 result1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, _MM_SHUFFLE(0, 0, 0, 0)), first);
            __m128 result2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, _MM_SHUFFLE(0, 0, 0, 0)), first);
            __m128 result3 = _mm_mul_ps(_mm_shuffle_ps(row3, row3, _MM_SHUFFLE(0, 0, 0, 0)), first);

            result0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row0, row0, _MM_SHUFFLE(1, 1, 1, 1)), second), result0);
            result1 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row1, row1, _MM_SHUFFLE(1, 1, 1, 1)), second), result1);
            result2 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row2, row2, _MM_SHUFFLE(1, 1, 1, 1)), second), result2);
            result3 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row3, row3, _MM_SHUFFLE(1, 1, 1, 1)), second), result3);

            result0 = _mm_add_ps(result0, _mm_and_ps(row0, lastTwo));
            result1 = _mm_add_ps(result1, _mm_and_ps(row1, lastTwo));
            result2 = _mm_add_ps(result2, _mm_and_ps(row2, lastTwo));
            result3 = _mm_add_ps(result3, _mm_and_ps(row3, lastTwo));

            _mm_store_ps(this->M[0], result0);
            _mm_store_ps(this->M[1], result1);
            _mm_store_ps(this->M[2], result2);
            _mm_store_ps(this->M[3], result3);
        }
    }
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix2x4

// @f4 0x142325c00  Scaleform/render/Render_Matrix4x4.cpp:757
namespace ns_Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4 {
extern const __m128i Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v; // src: Selects the fourth component of a row.

namespace Scaleform {
namespace Render {

template <class T>
class Matrix3x4Data;

template <>
class Matrix3x4Data<float> {
public:
    __declspec(align(16)) float rows[3][4];
};

template <class T>
class Matrix4x4Data;

template <>
class Matrix4x4Data<float> {
public:
    __declspec(align(16)) float rows[4][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T> {};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);
};

// src: PC_PDB_2019 0x142325c00
template <>
void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<float>& m2)
{
    const __m128 translationMask = _mm_castsi128_ps(Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v);
    const __m128 left0 = _mm_load_ps(m1.rows[0]);
    const __m128 left1 = _mm_load_ps(m1.rows[1]);
    const __m128 left2 = _mm_load_ps(m1.rows[2]);
    const __m128 left3 = _mm_load_ps(m1.rows[3]);
    const __m128 right0 = _mm_load_ps(m2.rows[0]);
    const __m128 right1 = _mm_load_ps(m2.rows[1]);
    const __m128 right2 = _mm_load_ps(m2.rows[2]);

    const __m128 x0 = _mm_mul_ps(_mm_shuffle_ps(left0, left0, _MM_SHUFFLE(0, 0, 0, 0)), right0);
    const __m128 y0 = _mm_mul_ps(_mm_shuffle_ps(left0, left0, _MM_SHUFFLE(1, 1, 1, 1)), right1);
    const __m128 z0 = _mm_mul_ps(_mm_shuffle_ps(left0, left0, _MM_SHUFFLE(2, 2, 2, 2)), right2);
    _mm_store_ps(rows[0], _mm_add_ps(_mm_add_ps(_mm_add_ps(y0, x0), z0), _mm_and_ps(left0, translationMask)));

    const __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(left1, left1, _MM_SHUFFLE(0, 0, 0, 0)), right0);
    const __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(left1, left1, _MM_SHUFFLE(1, 1, 1, 1)), right1);
    const __m128 z1 = _mm_mul_ps(_mm_shuffle_ps(left1, left1, _MM_SHUFFLE(2, 2, 2, 2)), right2);
    _mm_store_ps(rows[1], _mm_add_ps(_mm_add_ps(_mm_add_ps(y1, x1), z1), _mm_and_ps(left1, translationMask)));

    const __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(left2, left2, _MM_SHUFFLE(0, 0, 0, 0)), right0);
    const __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(left2, left2, _MM_SHUFFLE(1, 1, 1, 1)), right1);
    const __m128 z2 = _mm_mul_ps(_mm_shuffle_ps(left2, left2, _MM_SHUFFLE(2, 2, 2, 2)), right2);
    _mm_store_ps(rows[2], _mm_add_ps(_mm_add_ps(_mm_add_ps(y2, x2), z2), _mm_and_ps(left2, translationMask)));

    const __m128 x3 = _mm_mul_ps(_mm_shuffle_ps(left3, left3, _MM_SHUFFLE(0, 0, 0, 0)), right0);
    const __m128 y3 = _mm_mul_ps(_mm_shuffle_ps(left3, left3, _MM_SHUFFLE(1, 1, 1, 1)), right1);
    const __m128 z3 = _mm_mul_ps(_mm_shuffle_ps(left3, left3, _MM_SHUFFLE(2, 2, 2, 2)), right2);
    _mm_store_ps(rows[3], _mm_add_ps(_mm_add_ps(_mm_add_ps(y3, x3), z3), _mm_and_ps(left3, translationMask)));
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4

// @f4 0x142325d30  Scaleform/render/Render_Matrix4x4.cpp:799
void Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix2x4(float* out, const float* translation, const float* matrix)
{
    __m128 t0 = _mm_load_ps(translation);
    __m128 t1 = _mm_load_ps(translation + 4);
    __m128 m0 = _mm_load_ps(matrix);
    __m128 m1 = _mm_load_ps(matrix + 4);
    __m128 m2 = _mm_load_ps(matrix + 8);
    __m128 m3 = _mm_load_ps(matrix + 12);

    __m128 t0x = _mm_shuffle_ps(t0, t0, 0x00);
    __m128 t0y = _mm_shuffle_ps(t0, t0, 0x55);
    __m128 t0z = _mm_shuffle_ps(t0, t0, 0xaa);
    __m128 t0w = _mm_shuffle_ps(t0, t0, 0xff);

    __m128 row0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(t0x, m0), _mm_mul_ps(t0y, m1)), _mm_mul_ps(t0z, m2));
    row0 = _mm_add_ps(row0, _mm_mul_ps(t0w, m3));
    _mm_store_ps(out, row0);

    __m128 t1x = _mm_shuffle_ps(t1, t1, 0x00);
    __m128 t1y = _mm_shuffle_ps(t1, t1, 0x55);
    __m128 t1z = _mm_shuffle_ps(t1, t1, 0xaa);
    __m128 t1w = _mm_shuffle_ps(t1, t1, 0xff);

    __m128 row1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(t1x, m0), _mm_mul_ps(t1y, m1)), _mm_mul_ps(t1z, m2));
    row1 = _mm_add_ps(row1, _mm_mul_ps(t1w, m3));
    _mm_store_ps(out + 4, row1);

    _mm_store_ps(out + 8, m2);
    _mm_store_ps(out + 12, m3);
}

// @f4 0x142325df0  Scaleform/render/Render_Matrix4x4.cpp:721
struct TransformMatrix
{
    __m128 row[4];
};

struct AffineMatrix
{
    __m128 row[3];
};

inline __m128 TransformRow(__m128 row, const TransformMatrix& right)
{
    const __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(0, 0, 0, 0)), right.row[0]);
    const __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(1, 1, 1, 1)), right.row[1]);
    const __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(2, 2, 2, 2)), right.row[2]);
    const __m128 w = _mm_mul_ps(_mm_shuffle_ps(row, row, _MM_SHUFFLE(3, 3, 3, 3)), right.row[3]);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
}

void Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4_2(TransformMatrix* destination, const AffineMatrix& leftMatrix, const TransformMatrix& rightMatrix)
{
    const AffineMatrix left = leftMatrix;
    const TransformMatrix right = rightMatrix;
    _mm_store_ps(reinterpret_cast<float*>(&destination->row[0]), TransformRow(left.row[0], right));
    _mm_store_ps(reinterpret_cast<float*>(&destination->row[1]), TransformRow(left.row[1], right));
    destination->row[2] = TransformRow(left.row[2], right);
    _mm_store_ps(reinterpret_cast<float*>(&destination->row[3]), right.row[3]);
}
