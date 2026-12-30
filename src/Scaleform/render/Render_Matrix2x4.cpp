// Functions of Scaleform/render/Render_Matrix2x4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1421ad600  Scaleform/kernel/sf_simd_sse.h:109
extern __declspec(align(16)) __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;

__m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295()
{
	return Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;
}

// @f4 0x1421ad610  Scaleform/kernel/sf_simd_sse.h:109
extern __declspec(align(16)) __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_v_4294967295_0;

__m128 Scaleform_SIMD_SSE_InstructionSet_Constant_4294967295_0()
{
	return Scaleform_SIMD_SSE_InstructionSet_Constant_v_4294967295_0;
}

// @f4 0x1421ad620  Scaleform/kernel/sf_simd_sse.h:141
// Takes lane 1 of a twice and lane 1 of b twice: { a.y, a.y, b.y, b.y }.
__m128 Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_1_1_1(__m128 a, __m128 b)
{
    return _mm_shuffle_ps(a, b, _MM_SHUFFLE(1, 1, 1, 1));
}

// @f4 0x1421ad630  Scaleform/kernel/sf_simd_sse.h:141
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_0_3_2 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 Shuffle(__m128 r0, __m128 r1);
};

// src: PC_PDB_2019 0x1421ad630 (template instance InstructionSet::Shuffle<1,0,3,2>)
// Swaps neighbouring lanes: { r0[1], r0[0], r1[3], r1[2] }.
__m128 InstructionSet::Shuffle(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(2, 3, 0, 1));
}

} } }
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_1_0_3_2

// @f4 0x1421ad640  Scaleform/kernel/sf_simd_sse.h:141
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_3_3_3_3 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 Shuffle(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<3,3,3,3> (its neighbours are Shuffle instances).
// Takes the last lane of each: { r0[3], r0[3], r1[3], r1[3] }.
__m128 InstructionSet::Shuffle(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(3, 3, 3, 3));
}

} } }
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_3_3_3_3

// @f4 0x1421ad650  Scaleform/kernel/sf_simd_sse.h:141
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_0_2_0_2 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 Shuffle(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<0,2,0,2> (its neighbours are Shuffle instances).
// Takes the even lanes of each: { r0[0], r0[2], r1[0], r1[2] }.
__m128 InstructionSet::Shuffle(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(2, 0, 2, 0));
}

} } }
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_0_2_0_2

// @f4 0x1421ad660  Scaleform/kernel/sf_simd_sse.h:141
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_0_0_0_0 {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 Shuffle(__m128 r0, __m128 r1);
};

// Likely the template instance InstructionSet::Shuffle<0,0,0,0> (its neighbours are Shuffle instances).
// Takes the first lane of each: { r0[0], r0[0], r1[0], r1[0] }.
__m128 InstructionSet::Shuffle(__m128 r0, __m128 r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(0, 0, 0, 0));
}

} } }
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Shuffle_0_0_0_0

// @f4 0x1421ad670  Scaleform/kernel/sf_simd_sse.h:179
// src: PC_PDB_2019 0x1421ad670
__m128 Scaleform_SIMD_SSE_InstructionSet_Add(const __m128 *r0, const __m128 *r1)
{
    return _mm_add_ps(*r0, *r1);
}

// @f4 0x1421ad680  Scaleform/kernel/sf_simd_sse.h:209
namespace ns_Scaleform_SIMD_SSE_InstructionSet_And {
// SSE instruction-set helpers: the renderer picks this set at start-up.
namespace Scaleform
{
namespace SIMD
{
namespace SSE
{
class InstructionSet
{
public:
    static __m128 And(const __m128& r0, const __m128& r1);
};
}
}
}

// src: PC_PDB_2019 0x1421ad680
__m128 Scaleform::SIMD::SSE::InstructionSet::And(const __m128& r0, const __m128& r1)
{
    return _mm_and_ps(r0, r1);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_And

// @f4 0x1421ad690  Scaleform/render/Render_Matrix2x4.cpp:500
namespace ns_Scaleform_Render_Matrix2x4_float_Append {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_v_4294967295_0;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4& Append(const Matrix2x4& m);

    __declspec(align(16)) T M[2][4];
};

// Applies m after this matrix (this = m * this), on SSE rows.
// src: PC_PDB_2019 0x1421ad690
template<>
Matrix2x4<float>& Matrix2x4<float>::Append(const Matrix2x4<float>& m)
{
    const __m128 transMask = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;
    const __m128 rowMask = Scaleform_SIMD_SSE_InstructionSet_Constant_v_4294967295_0;
    __m128 m0 = _mm_load_ps(m.M[0]);
    __m128 m1 = _mm_load_ps(m.M[1]);
    __m128 r0 = _mm_load_ps(M[0]);
    __m128 r1 = _mm_load_ps(M[1]);

    __m128 x0 = _mm_shuffle_ps(m0, m0, 0x00);
    __m128 y0 = _mm_shuffle_ps(m0, m0, 0x55);
    __m128 t0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x0, r0), _mm_mul_ps(y0, r1)), _mm_and_ps(m0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(t0, rowMask));

    __m128 x1 = _mm_shuffle_ps(m1, m1, 0x00);
    __m128 y1 = _mm_shuffle_ps(m1, m1, 0x55);
    __m128 t1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x1, r0), _mm_mul_ps(y1, r1)), _mm_and_ps(m1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(t1, rowMask));
    return *this;
}

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_Append

// @f4 0x1421ad710  Scaleform/render/Render_Matrix2x4.cpp:397
namespace ns_Scaleform_Render_Matrix2x4_float_EncloseTransform {
namespace Scaleform { namespace Render
{
    template<typename T>
    class RectData
    {
    public:
        T x1, y1, x2, y2;
    };

    template<typename T>
    class Rect : public RectData<T>
    {
    };

    template<typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template<typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    };

    // Transforms the four corners of r and stores their bounding box in pr.
    // src: PC_PDB_2019 0x1421ad710
    template<>
    void Matrix2x4<float>::EncloseTransform(Rect<float>* pr, const Rect<float>& r) const
    {
        __m128 rect = _mm_load_ps(&r.x1);
        __m128 m0 = _mm_load_ps(M[0]);
        __m128 m1 = _mm_load_ps(M[1]);
        __m128 trans = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(3, 3, 3, 3));
        __m128 scale = _mm_unpacklo_ps(m0, m1);
        __m128 p1 = _mm_mul_ps(_mm_unpacklo_ps(rect, rect), scale);
        __m128 p2 = _mm_mul_ps(_mm_unpackhi_ps(rect, rect), scale);
        trans = _mm_shuffle_ps(trans, trans, _MM_SHUFFLE(2, 0, 2, 0));
        __m128 lo = _mm_unpacklo_ps(p1, p2);
        __m128 hi = _mm_unpackhi_ps(p1, p2);
        __m128 corners02 = _mm_add_ps(hi, lo);
        __m128 corners13 = _mm_add_ps(_mm_shuffle_ps(lo, lo, _MM_SHUFFLE(2, 3, 0, 1)), hi);

        __m128 mn = _mm_min_ps(corners02, corners13);
        __m128 mx = _mm_max_ps(corners02, corners13);
        mn = _mm_min_ps(mn, _mm_shuffle_ps(mn, mn, _MM_SHUFFLE(2, 3, 0, 1)));
        mx = _mm_max_ps(mx, _mm_shuffle_ps(mx, mx, _MM_SHUFFLE(2, 3, 0, 1)));

        _mm_store_ps(&pr->x1, _mm_add_ps(_mm_shuffle_ps(mn, mx, _MM_SHUFFLE(2, 0, 2, 0)), trans));
    }
} }
}   // namespace ns_Scaleform_Render_Matrix2x4_float_EncloseTransform

// @f4 0x1421ad780  Scaleform/kernel/sf_simd_sse.h:84
namespace ns_Scaleform_SIMD_SSE_InstructionSet_LoadAligned {
namespace Scaleform {
namespace SIMD {
namespace SSE {

class InstructionSet {
public:
    // src: PC_PDB_2019 0x1421ad780
    static __m128 LoadAligned(float const* p);
};

__m128 InstructionSet::LoadAligned(float const* p)
{
    return _mm_load_ps(p);
}

} // namespace SSE
} // namespace SIMD
} // namespace Scaleform
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_LoadAligned

// @f4 0x1421ad790  Scaleform/kernel/sf_simd_sse.h:203
// src: PC_PDB_2019 0x1421ad790
__m128 Scaleform_SIMD_SSE_InstructionSet_Max(const __m128* a, const __m128* b)
{
    return _mm_max_ps(_mm_load_ps(reinterpret_cast<const float*>(a)),
                      _mm_load_ps(reinterpret_cast<const float*>(b)));
}

// @f4 0x1421ad7a0  Scaleform/kernel/sf_simd_sse.h:197
namespace ns_Scaleform_SIMD_SSE_InstructionSet_Min {
namespace Scaleform { namespace SIMD { namespace SSE {

struct InstructionSet
{
    static __m128 Min(__m128 r0, __m128 r1);
};

} } }

// src: PC_PDB_2019 0x1421ad7a0
__m128 Scaleform::SIMD::SSE::InstructionSet::Min(__m128 r0, __m128 r1)
{
    return _mm_min_ps(r0, r1);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_Min

// @f4 0x1421ad7b0  Scaleform/kernel/sf_simd_sse.h:159
// Multiplies two four-component vectors held in memory.
__m128 Scaleform_SIMD_SSE_InstructionSet_Multiply(const __m128* a, const __m128* b)
{
    return _mm_mul_ps(*a, *b);
}

// @f4 0x1421ad7c0  Scaleform/kernel/sf_simd_sse.h:191
namespace ns_Scaleform_SIMD_SSE_InstructionSet_MultiplyAdd {
namespace Scaleform { namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static __m128 MultiplyAdd(__m128 r0, __m128 r1, __m128 r2);
};

} } }

// src: PC_PDB_2019 0x1421ad7c0
__m128 Scaleform::SIMD::SSE::InstructionSet::MultiplyAdd(__m128 r0, __m128 r1, __m128 r2)
{
    return _mm_add_ps(_mm_mul_ps(r0, r1), r2);
}
}   // namespace ns_Scaleform_SIMD_SSE_InstructionSet_MultiplyAdd

// @f4 0x1421ad7d0  Scaleform/render/Render_Matrix2x4.cpp:459
namespace ns_Scaleform_Render_Matrix2x4_float_SetToAppend {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_v_4294967295_0;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1, const Matrix2x4& m2);

    __declspec(align(16)) T M[2][4];
};

// Sets this matrix to m0 followed by m1 and then m2 (this = m2 * m1 * m0), on SSE rows.
// src: PC_PDB_2019 0x1421ad7d0
template<>
void Matrix2x4<float>::SetToAppend(const Matrix2x4<float>& m0, const Matrix2x4<float>& m1, const Matrix2x4<float>& m2)
{
    const __m128 transMask = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;
    const __m128 rowMask = Scaleform_SIMD_SSE_InstructionSet_Constant_v_4294967295_0;
    __m128 a0 = _mm_load_ps(m0.M[0]);
    __m128 a1 = _mm_load_ps(m0.M[1]);
    __m128 b0 = _mm_load_ps(m1.M[0]);
    __m128 b1 = _mm_load_ps(m1.M[1]);
    __m128 c0 = _mm_load_ps(m2.M[0]);
    __m128 c1 = _mm_load_ps(m2.M[1]);

    // m2 * m1
    __m128 t0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c0, c0, 0x00), b0), _mm_mul_ps(_mm_shuffle_ps(c0, c0, 0x55), b1)), _mm_and_ps(c0, transMask));
    __m128 t1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c1, c1, 0x00), b0), _mm_mul_ps(_mm_shuffle_ps(c1, c1, 0x55), b1)), _mm_and_ps(c1, transMask));

    // ... * m0
    __m128 r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(t0, t0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(t0, t0, 0x55), a1)), _mm_and_ps(t0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(r0, rowMask));
    __m128 r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(t1, t1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(t1, t1, 0x55), a1)), _mm_and_ps(t1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(r1, rowMask));
}

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetToAppend

// @f4 0x1421ad8c0  Scaleform/render/Render_Matrix2x4.cpp:435
namespace ns_Scaleform_Render_Matrix2x4_float_SetToAppend_2 {
// Lane masks: keeps only the translation lane / clears the unused third lane.
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;
extern const __m128 Scaleform_SIMD_SSE_InstructionSet_Constant_v_4294967295_0;

namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1);

    __declspec(align(16)) T M[2][4];
};

// Sets this matrix to m0 followed by m1 (this = m1 * m0), on SSE rows.
// src: PC_PDB_2019 0x1421ad8c0
template<>
void Matrix2x4<float>::SetToAppend(const Matrix2x4<float>& m0, const Matrix2x4<float>& m1)
{
    const __m128 transMask = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_4294967295_v;
    const __m128 rowMask = Scaleform_SIMD_SSE_InstructionSet_Constant_v_4294967295_0;
    __m128 b0 = _mm_load_ps(m1.M[0]);
    __m128 b1 = _mm_load_ps(m1.M[1]);
    __m128 a0 = _mm_load_ps(m0.M[0]);
    __m128 a1 = _mm_load_ps(m0.M[1]);

    __m128 r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)), _mm_and_ps(b0, transMask));
    _mm_store_ps(M[0], _mm_and_ps(r0, rowMask));
    __m128 r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)), _mm_and_ps(b1, transMask));
    _mm_store_ps(M[1], _mm_and_ps(r1, rowMask));
}

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetToAppend_2
