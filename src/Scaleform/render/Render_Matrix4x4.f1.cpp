// Functions of Scaleform/render/Render_Matrix4x4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142325ef0  Scaleform/render/Render_Matrix4x4.cpp:945
// src: PC_PDB_2019 0x142325ef0
// Scaleform::Render::Matrix4x4<float>::TransformHomogeneousAndScaleCorners,
// from Scaleform/Render/Render_Matrix4x4.cpp.

namespace Scaleform { namespace Render {

typedef __m128 Vector4f;

template <typename T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <typename T>
class Rect : public RectData<T>
{
};

template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T M[Rows][4];
};

template <>
class Matrix4x4Data<float>
{
public:
    static const unsigned Rows = 4;
    __declspec(align(16)) float M[Rows][4];
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    void TransformHomogeneousAndScaleCorners(const Rect<T>& bounds,
                                             float sx, float sy, float* dest) const;
};

static __forceinline Vector4f LoadAligned(const float* p)
{
    return _mm_load_ps(p);
}

template <int f0, int f1, int f2, int f3>
static __forceinline Vector4f Shuffle(Vector4f r0, Vector4f r1)
{
    return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(f3, f2, f1, f0));
}

template <int word>
static __forceinline Vector4f Splat(Vector4f r0)
{
    return Shuffle<word, word, word, word>(r0, r0);
}

static __forceinline Vector4f UnpackLo(Vector4f r0, Vector4f r1)
{
    return _mm_unpacklo_ps(r0, r1);
}

static __forceinline Vector4f Multiply(Vector4f r0, Vector4f r1)
{
    return _mm_mul_ps(r0, r1);
}

static __forceinline Vector4f Add(Vector4f r0, Vector4f r1)
{
    return _mm_add_ps(r0, r1);
}

static __forceinline Vector4f Divide(Vector4f r0, Vector4f r1)
{
    return _mm_div_ps(r0, r1);
}

static __forceinline Vector4f Dot3(Vector4f r0, Vector4f r1)
{
    Vector4f r = Multiply(r0, r1);
    return Add(Add(Splat<0>(r), Splat<1>(r)), Splat<2>(r));
}

} } // Scaleform::Render

// The four SSE constants the original keeps in static template storage.
extern Scaleform::Render::Vector4f Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;
extern Scaleform::Render::Vector4f Scaleform_SIMD_SSE_InstructionSet_Constant_v_1065353216_3212836864;
extern Scaleform::Render::Vector4f Scaleform_SIMD_SSE_InstructionSet_Constant_v_1065353216;
extern Scaleform::Render::Vector4f Scaleform_SIMD_SSE_InstructionSet_Constant_v_1056964608;

namespace Scaleform { namespace Render {

template <>
void Matrix4x4<float>::TransformHomogeneousAndScaleCorners(const Rect<float>& bounds,
                                                           float sx, float sy, float* dest) const
{
    __declspec(align(16)) float sxsy_scalar[4];
    sxsy_scalar[0] = sx;
    sxsy_scalar[1] = sy;
    Vector4f sxsy = LoadAligned(sxsy_scalar);
    sxsy = Shuffle<0, 1, 0, 1>(sxsy, sxsy);

    Vector4f c0000 = Scaleform_SIMD_SSE_InstructionSet_Constant_0_0_0_0_v;
    Vector4f c1N1N = Scaleform_SIMD_SSE_InstructionSet_Constant_v_1065353216_3212836864;
    Vector4f c1111 = Scaleform_SIMD_SSE_InstructionSet_Constant_v_1065353216;
    Vector4f cHALF = Scaleform_SIMD_SSE_InstructionSet_Constant_v_1056964608;

    Vector4f r0 = LoadAligned(&bounds.x1);
    Vector4f m0 = LoadAligned(M[0]);
    Vector4f m1 = LoadAligned(M[1]);
    Vector4f m2 = LoadAligned(M[2]);
    Vector4f m3 = LoadAligned(M[3]);

    Vector4f t0  = Shuffle<3, 3, 3, 3>(m0, m1);
    Vector4f t1  = Shuffle<3, 3, 3, 3>(m2, m3);
    Vector4f mc3 = Shuffle<0, 2, 0, 2>(t0, t1);

    // Make three corners of the rectangle.
    Vector4f tl = Shuffle<0, 1, 0, 0>(r0, c0000);
    Vector4f tr = Shuffle<2, 1, 0, 0>(r0, c0000);
    Vector4f br = Shuffle<2, 3, 0, 0>(r0, c0000);

    Vector4f x, y, z, w;
    Vector4f p0, p1, p2;

    Vector4f mc3_4 = Splat<3>(mc3);
    // Transform each corner by the matrix, divide the result by W.
    x = Dot3(tl, m0);
    y = Dot3(tl, m1);
    z = Dot3(tl, m2);
    w = Dot3(tl, m3);
    w = Add(w, mc3_4);
    p0 = UnpackLo(x, y);
    p0 = Shuffle<0, 1, 0, 0>(p0, z);
    p0 = Add(p0, mc3);
    p0 = Divide(p0, w);

    x = Dot3(tr, m0);
    y = Dot3(tr, m1);
    z = Dot3(tr, m2);
    w = Dot3(tr, m3);
    w = Add(w, mc3_4);
    p1 = UnpackLo(x, y);
    p1 = Shuffle<0, 1, 0, 0>(p1, z);
    p1 = Add(p1, mc3);
    p1 = Divide(p1, w);

    x = Dot3(br, m0);
    y = Dot3(br, m1);
    z = Dot3(br, m2);
    w = Dot3(br, m3);
    w = Add(w, mc3_4);
    p2 = UnpackLo(x, y);
    p2 = Shuffle<0, 1, 0, 0>(p2, z);
    p2 = Add(p2, mc3);
    p2 = Divide(p2, w);

    Vector4f sxsy_2 = Multiply(sxsy, cHALF);
    Vector4f out0 = Multiply(Add(Multiply(Shuffle<0, 1, 0, 1>(p0, p1), c1N1N), c1111), sxsy_2);
    Vector4f out1 = Multiply(Add(Multiply(p2, c1N1N), c1111), sxsy_2);

    _mm_store_ps(dest, out0);
    _mm_store_ps(dest + 4, out1);
}

} } // Scaleform::Render
