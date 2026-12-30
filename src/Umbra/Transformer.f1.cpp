// Functions of Umbra/Transformer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <fvec.h>
#include <emmintrin.h>
#include <float.h>

// @f4 0x1428fbe00
// A list of plane indices: how many, then the indices.
struct PlaneIndexList
{
    int32_t iCount;
    int32_t aiPlanes[22];
};

// A set of up to 22 planes kept as SIMD vectors, with the active subset listed by index.
class SIMDPlaneVolume
{
public:
    enum
    {
        MAX_PLANES = 22
    };

    bool Umbra_Transformer_computeActivePlaneSet_2(PlaneIndexList* apOutside, const PlaneIndexList* apSubset, const __m128& arPositiveCorner, const __m128& arNegativeCorner) const;

    uint8_t ucVolumeHeader[0x1e0];
    __m128 PlaneA[MAX_PLANES];
    __m128 PositiveMaskA[MAX_PLANES];
    uint8_t ucBounds[0xc];
    int32_t iActivePlanes;
    uint8_t ucActiveHeader[0x24];
    int32_t aiActivePlanes[MAX_PLANES];
};

static inline __m128 SelectVector(const __m128& arMask, const __m128& arTrue, const __m128& arFalse)
{
    return _mm_or_ps(_mm_and_ps(arMask, arTrue), _mm_andnot_ps(arMask, arFalse));
}

static inline __m128 HorizontalSum(const __m128& arVector)
{
    __m128 vY = _mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 vX = _mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 vZ = _mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 vW = _mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(3, 3, 3, 3));
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(vY, vX), vZ), vW);
}

// Collects the planes the box (given by its two corners) lies entirely behind; returns true if there are any.
bool SIMDPlaneVolume::Umbra_Transformer_computeActivePlaneSet_2(PlaneIndexList* apOutside, const PlaneIndexList* apSubset, const __m128& arPositiveCorner, const __m128& arNegativeCorner) const
{
    float afDistances[MAX_PLANES];

    int32_t iPlaneCount = iActivePlanes;
    const int32_t* piPlanes = aiActivePlanes;
    if (apSubset)
    {
        iPlaneCount = apSubset->iCount;
        piPlanes = apSubset->aiPlanes;
    }

    int32_t iDistance = 0;
    for (int32_t i = 0; i < iPlaneCount; ++i)
    {
        int32_t iPlane = piPlanes[i];
        __m128 vCorner = SelectVector(PositiveMaskA[iPlane], arPositiveCorner, arNegativeCorner);
        _mm_store_ss(&afDistances[iDistance++], HorizontalSum(_mm_mul_ps(vCorner, PlaneA[iPlane])));
    }

    int32_t iOutside = 0;
    for (int32_t i = 0; i < iPlaneCount; ++i)
    {
        if (afDistances[i] <= 0.0f)
            apOutside->aiPlanes[iOutside++] = static_cast<uint8_t>(i);
    }

    apOutside->iCount = iOutside;
    return iOutside > 0;
}

// @f4 0x1428fbf10
namespace ns_Umbra_Transformer_frustumShrinkBox {
extern "C" {
extern const F32vec4 Umbra_Transformer_frustumShrinkBox_data; // Umbra_Transformer_frustumShrinkBox_data
extern const F32vec4 Umbra_Transformer_frustumShrinkBox_data_3; // Umbra_Transformer_frustumShrinkBox_data_3
extern const F32vec4 Umbra_Transformer_frustumShrinkBox_data_4; // Umbra_Transformer_frustumShrinkBox_data_4
extern const F32vec4 Umbra_Transformer_frustumShrinkBox_data_5; // Umbra_Transformer_frustumShrinkBox_data_5
extern const F32vec4 Umbra_Transformer_frustumShrinkBox_data_6; // Umbra_Transformer_frustumShrinkBox_data_6
}
static const __m128 Umbra_Transformer_frustumShrinkBox_data_2 = _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, -1)); // x-lane select mask, set up at load time (the game keeps it in writable data)

namespace Umbra
{
    struct ActivePlaneSet
    {
        int count;
        int indices[32];
    };

    class Transformer
    {
        unsigned char unknown000[0x1e0];
        __m128 planes[32];
        unsigned char unknown03e0[0xcc];
        int planeCount;
        unsigned char unknown04b0[0x24];
        int planeIndices[23];
        __m128 frustumMin;
        __m128 frustumMax;

    public:
        void frustumShrinkBox(const ActivePlaneSet* pActivePlanes, __m128 minCorner, __m128 maxCorner, __m128& shrunkMin, __m128& shrunkMax) const;
    };

    // src: PDB 1.10.155
    void Transformer::frustumShrinkBox(const ActivePlaneSet* pActivePlanes, __m128 minCorner, __m128 maxCorner, __m128& shrunkMin, __m128& shrunkMax) const
    {
        int count = planeCount;
        const int* indices = planeIndices;
        if (pActivePlanes)
        {
            count = pActivePlanes->count;
            indices = pActivePlanes->indices;
        }
        while (count > 0 && *indices <= 1)
        {
            --count;
            ++indices;
        }
        minCorner = _mm_max_ps(minCorner, frustumMin);
        maxCorner = _mm_min_ps(maxCorner, frustumMax);
        __m128 corners[8] = {
            minCorner,
            _mm_or_ps(_mm_and_ps(maxCorner, Umbra_Transformer_frustumShrinkBox_data_2), _mm_andnot_ps(Umbra_Transformer_frustumShrinkBox_data_2, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, Umbra_Transformer_frustumShrinkBox_data_4), _mm_andnot_ps(Umbra_Transformer_frustumShrinkBox_data_4, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, Umbra_Transformer_frustumShrinkBox_data_5), _mm_andnot_ps(Umbra_Transformer_frustumShrinkBox_data_5, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, Umbra_Transformer_frustumShrinkBox_data), _mm_andnot_ps(Umbra_Transformer_frustumShrinkBox_data, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, Umbra_Transformer_frustumShrinkBox_data_6), _mm_andnot_ps(Umbra_Transformer_frustumShrinkBox_data_6, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, Umbra_Transformer_frustumShrinkBox_data_3), _mm_andnot_ps(Umbra_Transformer_frustumShrinkBox_data_3, minCorner)),
            maxCorner};
        int outside[8];
        __m128 distances[22][8];
        const ptrdiff_t numPlanes = count; // widened plane count shared by both plane loops
        const __m128 zero = _mm_setzero_ps();
        for (int i = 0; i < 8; ++i)
        {
            __m128 mask = zero;
            for (ptrdiff_t j = 0; j < numPlanes; ++j)
            {
                __m128 v = _mm_mul_ps(planes[indices[j]], corners[i]);
                __m128 d = _mm_add_ps(_mm_shuffle_ps(v, v, 0), _mm_shuffle_ps(v, v, 0x55));
                d = _mm_add_ps(d, _mm_shuffle_ps(v, v, 0xaa));
                d = _mm_add_ps(d, _mm_shuffle_ps(v, v, 0xff));
                distances[j][i] = d;
                mask = _mm_or_ps(mask, _mm_cmplt_ps(d, _mm_set1_ps(-0.001f)));
            }
            outside[i] = _mm_movemask_ps(mask);
        }
        __m128 minPoint = _mm_set1_ps(FLT_MAX), maxPoint = _mm_set1_ps(-FLT_MAX);
        for (int i = 0; i < 8; ++i)
        {
            if (outside[i])
            {
                for (int axis = 0; axis < 3; ++axis)
                {
                    int other = (1 << axis) ^ i;
                    const __m128 one = _mm_set1_ps(1);
                    __m128 t = one;
                    for (ptrdiff_t j = 0; j < numPlanes; ++j)
                    {
                        __m128 start = distances[j][i], end = distances[j][other];
                        if (_mm_movemask_ps(_mm_andnot_ps(_mm_cmplt_ps(zero, start), _mm_cmplt_ps(zero, end))))
                        {
                            __m128 delta = _mm_sub_ps(end, start);
                            const __m128 ones = _mm_set1_ps(1); // Q14: the guard's one, kept for the bytes (the PDB lists no such local): 873 vs 868 bytes, 505 differing bytes without it
                            const __m128 isZero = _mm_cmpeq_ps(delta, zero);
                            const __m128 nonzero = _mm_andnot_ps(isZero, delta);
                            const __m128 reciprocal = _mm_rcp_ps(_mm_or_ps(nonzero, _mm_and_ps(ones, isZero)));
                            t = _mm_min_ps(t, _mm_mul_ps(reciprocal, end));
                        }
                    }
                    if (_mm_movemask_ps(_mm_cmplt_ps(t, one)))
                    {
                        __m128 point = _mm_add_ps(corners[other], _mm_mul_ps(_mm_sub_ps(corners[i], corners[other]), t));
                        minPoint = _mm_min_ps(minPoint, point);
                        maxPoint = _mm_max_ps(maxPoint, point);
                    }
                }
            }
            else
            {
                minPoint = _mm_min_ps(minPoint, corners[i]);
                maxPoint = _mm_max_ps(maxPoint, corners[i]);
            }
        }
        if (_mm_movemask_ps(_mm_cmplt_ps(maxPoint, minPoint)))
        {
            shrunkMin = corners[0];
            shrunkMax = corners[7];
        }
        else
        {
            shrunkMin = minPoint;
            shrunkMax = maxPoint;
        }
    }
}
}   // namespace ns_Umbra_Transformer_frustumShrinkBox

// @f4 0x1428fcfd0
namespace ns_Umbra_Transformer_setScissor {
extern void UmbraMatrix4x4SetIdentity(float *);

namespace Umbra {
template <class T> const T &componentMin(const T &a, const T &b) { return a <= b ? a : b; }
template <class T> const T &componentMax(const T &a, const T &b) { return a >= b ? a : b; }

class Vector3 {
  public:
    float x, y, z;
    static Vector3 min(const Vector3 &a, const Vector3 &b) {
        return Vector3(componentMin(a.x, b.x), componentMin(a.y, b.y), componentMin(a.z, b.z));
    }
    static Vector3 max(const Vector3 &a, const Vector3 &b) {
        return Vector3(componentMax(a.x, b.x), componentMax(a.y, b.y), componentMax(a.z, b.z));
    }

    Vector3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};
struct Bounds {
    Vector3 low, high;
    Bounds() : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    void grow(const Vector3 &point) {
        low = Vector3::min(low, point);
        high = Vector3::max(high, point);
    }
};
class Vector4 {
  public:
    float v[4];
    Vector4() {}
    Vector4(float x, float y, float z, float w) {
        v[0] = x;
        v[1] = y;
        v[2] = z;
        v[3] = w;
    }
    Vector4 operator+(const Vector4 &b) const {
        return Vector4(v[0] + b.v[0], v[1] + b.v[1], v[2] + b.v[2], v[3] + b.v[3]);
    }
    Vector4 operator-(const Vector4 &b) const {
        return Vector4(v[0] - b.v[0], v[1] - b.v[1], v[2] - b.v[2], v[3] - b.v[3]);
    }
};
struct __declspec(align(16)) HomogeneousPoint {
    float x, y, z, w;
    HomogeneousPoint(const Vector3 &v) : x(v.x), y(v.y), z(v.z), w(1.0f) {}
    __m128 load() const { return _mm_load_ps(&x); }
};
class Vector4i {
  public:
    int xMin, yMin, xMax, yMax;
};
class Matrix4x4 {
  public:
    Vector4 m[4];
    Matrix4x4() {}
    Matrix4x4(const Matrix4x4 &rhs) {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                m[i].v[j] = rhs.m[i].v[j];
    }
    const Vector4 &getRow(int i) const { return m[i]; }
};
extern Matrix4x4 Umbra_operator_mul_Matrix4x4(const Matrix4x4 &, const Matrix4x4 &);
static inline __m128 selectVector(__m128 mask, __m128 on, __m128 off) {
    return _mm_or_ps(_mm_and_ps(on, mask), _mm_andnot_ps(mask, off));
}
class Transformer {
  public:
    Matrix4x4 matrices[2];
    Vector4 planes[22];
    __m128 packed[22];
    __m128 positive[22];
    int clipState[3];
    int count;
    unsigned char clipping[0x20];
    bool unbounded;
    int order[22];
    __m128 minimum, maximum;
    unsigned char projection[0x10];
    bool hasFarPlane;
    Vector3 getFrustumCorner(int corner) const;
    unsigned char projectionState[15];
    Vector4i scissor;

    void applyMargin(__m128 mask, __m128 margin) {
        minimum = _mm_sub_ps(minimum, _mm_or_ps(_mm_and_ps(margin, mask),
                                                _mm_andnot_ps(mask, _mm_setzero_ps())));
        maximum = _mm_add_ps(maximum, selectVector(positive[1], _mm_setzero_ps(), margin));
    }
    void setBounds(const Bounds &bounds) {
        minimum = HomogeneousPoint(bounds.low).load();
        maximum = HomogeneousPoint(bounds.high).load();
        applyMargin(positive[1], _mm_mul_ps(_mm_sub_ps(maximum, minimum), _mm_set1_ps(0.0001f)));
    }
    void setScissor(const Vector4i &rect);
};

// src: PDB 1.10.155
void Transformer::setScissor(const Vector4i &rect) {
    scissor.xMin = rect.xMin;
    scissor.yMin = rect.yMin;
    scissor.xMax = rect.xMax;
    scissor.yMax = rect.yMax;
    const float scaleX = 64.0f / (rect.xMax - rect.xMin);
    const float scaleY = 64.0f / (rect.yMax - rect.yMin);
    const float offsetX = rect.xMin * (1.0f / 64.0f);
    const float offsetY = rect.yMin * (1.0f / 64.0f);
    Matrix4x4 clip;
    UmbraMatrix4x4SetIdentity(clip.m[0].v);
    clip.m[0].v[0] = scaleX;
    clip.m[1].v[1] = scaleY;
    clip.m[0].v[3] = (scaleX - 1.0f) - (2.0f * offsetX) * scaleX;
    clip.m[1].v[3] = (scaleY - 1.0f) - (2.0f * offsetY) * scaleY;
    const Matrix4x4 transform = Umbra_operator_mul_Matrix4x4(matrices[0], clip);
    const Vector4 a = transform.getRow(3);
    planes[2] = a - transform.getRow(0);
    planes[3] = a + transform.getRow(0);
    planes[4] = a - transform.getRow(1);
    planes[5] = a + transform.getRow(1);
    for (int i = 0; i < count; ++i) {
        order[i] = i;
        __m128 p = _mm_loadu_ps(planes[i].v);
        packed[i] = p;
        positive[i] = _mm_cmpgt_ps(p, _mm_setzero_ps());
    }
    if (!unbounded && hasFarPlane) {
        Bounds bounds;
        for (int i = 0; i < 8; ++i) {
            bounds.grow(getFrustumCorner(i));
        }
        setBounds(bounds);
    } else {
        minimum = _mm_set1_ps(-FLT_MAX);
        maximum = _mm_set1_ps(FLT_MAX);
    }
}

}
}   // namespace ns_Umbra_Transformer_setScissor

// @f4 0x1428ffdf0
namespace ns_Umbra_Transformer_getMaxDeviceZ {
// Target: Umbra_Transformer_getMaxDeviceZ (151 bytes)

struct Vec4 {
    __m128 m_quad;
    void setSelect(const __m128& mask, const Vec4& t, const Vec4& f)
    {
        m_quad = _mm_or_ps(_mm_and_ps(mask, t.m_quad), _mm_andnot_ps(mask, f.m_quad));
    }
    __m128 dot4(const Vec4& o) const
    {
        const __m128 x2 = _mm_mul_ps(m_quad, o.m_quad);
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)));
        const __m128 sum1 = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 sum2 = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(3, 3, 3, 3));
        return _mm_add_ps(_mm_add_ps(sum0, sum1), sum2);
    }
};

struct Obj {
    char pad0[0x20];
    Vec4 row0;
    Vec4 row1;
    char pad1[0x340 - 0x40];
    __m128 mask;
};

struct __declspec(align(16)) V2 { float x, y; };

float Umbra_Transformer_getMaxDeviceZ(Obj* self, const Vec4& a, const Vec4& b)
{
    Vec4 v;
    v.setSelect(self->mask, b, a);
    V2 r = { 0.0f, 0.0f };
    _mm_store_ps(&r.x, _mm_unpacklo_ps(self->row0.dot4(v), self->row1.dot4(v)));
    if (r.x <= 0.0f) return 0.0f;
    return r.x / r.y;
}
}   // namespace ns_Umbra_Transformer_getMaxDeviceZ
