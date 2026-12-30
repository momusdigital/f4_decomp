// Functions of Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include "types/hkpParametricCurve.h"

// @f4 0x141f751a0  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:348
// Havok's four-float vector.
class hkVector4f {
public:
    void setRotatedDir(const class hkRotationf& r, const hkVector4f& v);
    void setTransformedPos(const class hkTransformf& t, const hkVector4f& v);

    __m128 m_quad;
};

// A 3x3 rotation stored as three column vectors.
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// A rotation and a translation.
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

inline void hkVector4f::setRotatedDir(const hkRotationf& r, const hkVector4f& v)
{
    const __m128 v0 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 v1 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 v2 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 a = _mm_mul_ps(r.m_col0.m_quad, v0);
    const __m128 b = _mm_mul_ps(r.m_col1.m_quad, v1);
    const __m128 c = _mm_mul_ps(r.m_col2.m_quad, v2);
    m_quad = _mm_add_ps(_mm_add_ps(b, a), c);
}

inline void hkVector4f::setTransformedPos(const hkTransformf& t, const hkVector4f& v)
{
    hkVector4f rotated;
    rotated.setRotatedDir(t.m_rotation, v);
    m_quad = _mm_add_ps(rotated.m_quad, t.m_translation.m_quad);
}

// Havok's array: data, size, capacity and flags.
template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};




// A path made of straight segments between points.
class hkpLinearParametricCurve : public hkpParametricCurve {
public:
    virtual void transformPoints(const hkTransformf& transformation);

    float m_smoothingFactor;
    bool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    hkArray<float, hkContainerHeapAllocator> m_distance;
};

// Moves every point of the path by the transform.  src: PC_PDB_2019 0x141f751a0
void hkpLinearParametricCurve::transformPoints(const hkTransformf& transformation)
{
    const int numPoints = m_points.getSize();
    for (int i = 0; i < numPoints; i++)
    {
        m_points[i].setTransformedPos(transformation, m_points[i]);
    }
}
