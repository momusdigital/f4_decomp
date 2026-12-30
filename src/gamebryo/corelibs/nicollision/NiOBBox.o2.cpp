// Functions of gamebryo/corelibs/nicollision/NiOBBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141c07eb0  gamebryo/corelibs/nicollision/NiOBBox.cpp:35
struct NiPoint3
{
    float x, y, z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other)
    {
        y = other.y;
        x = other.x;
        z = other.z;
    }
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator=(const NiPoint3& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) PackedBoxVector {
    // The world-space center uses the three spatial lanes.
    union {
        float coordinates[3];
        __m128 packed;
    };

    PackedBoxVector operator*(float scale) const {
        PackedBoxVector result;
        result.packed = _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
        return result;
    }

    PackedBoxVector& operator+=(PackedBoxVector rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    PackedBoxVector operator+(PackedBoxVector rhs) const {
        PackedBoxVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct NiMatrix3
{
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3& point) const
    {
        const float xFromX = entry[0][0] * point.x;
        return NiPoint3(xFromX + entry[1][0] * point.y + entry[2][0] * point.z,
                         entry[0][1] * point.x + entry[1][1] * point.y + entry[2][1] * point.z,
                         entry[0][2] * point.x + entry[1][2] * point.y + entry[2][2] * point.z);
    }
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct BoxFrame
{
    NiPoint3 center;
    NiPoint3 axis[3];
    float extent[3];
};

struct NiOBBox
{
    BoxFrame model, world;
};

void NiOBBox_Transform(NiOBBox& box, const NiTransform& xform)
{
    PackedBoxVector offset;
    offset.coordinates[0] = xform.m_Translate.x;
    offset.coordinates[1] = xform.m_Translate.y;
    offset.coordinates[2] = xform.m_Translate.z;
    PackedBoxVector rotated;
    const NiPoint3 point = box.model.center;
    rotated.coordinates[0] =
        xform.m_Rotate.entry[0][0] * point.x + xform.m_Rotate.entry[1][0] * point.y +
        xform.m_Rotate.entry[2][0] * point.z;
    rotated.coordinates[1] =
        xform.m_Rotate.entry[0][1] * point.x + xform.m_Rotate.entry[1][1] * point.y +
        xform.m_Rotate.entry[2][1] * point.z;
    rotated.coordinates[2] =
        xform.m_Rotate.entry[0][2] * point.x + xform.m_Rotate.entry[1][2] * point.y +
        xform.m_Rotate.entry[2][2] * point.z;
    PackedBoxVector result = offset + rotated * xform.m_fScale;
    __m128 center = result.packed;
    box.world.center = NiPoint3(center.m128_f32[0], center.m128_f32[1], center.m128_f32[2]);
    box.world.axis[0] = xform.m_Rotate.rotate(box.model.axis[0]);
    box.world.axis[1] = xform.m_Rotate.rotate(box.model.axis[1]);
    box.world.axis[2] = xform.m_Rotate.rotate(box.model.axis[2]);
    for (int axis = 0; axis < 3; ++axis)
        box.world.extent[axis] = box.model.extent[axis] * xform.m_fScale;
}
