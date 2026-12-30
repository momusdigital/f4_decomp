// Functions of Umbra/Vector3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <emmintrin.h>
#include <cmath>
#include <xmmintrin.h>
#include <math.h>
#include <float.h>

// @f4 0x1428a3260
namespace ns_Umbra_Vector3_operator_index {
struct Object
{
    uint32_t* Umbra_Vector3_operator_index(int32_t index);

    uint32_t values[1]; // 0x00
};

// The address of the value at the index.
uint32_t* Object::Umbra_Vector3_operator_index(int32_t index)
{
    return &values[index];
}
}   // namespace ns_Umbra_Vector3_operator_index

// @f4 0x1428a3270
namespace ns_Umbra_Vector3_operator_index_2 {
struct Object
{
    uint32_t* Umbra_Vector3_operator_index_2(int32_t index);

    uint32_t values[1]; // 0x00
};

// The address of the value at the index.
uint32_t* Object::Umbra_Vector3_operator_index_2(int32_t index)
{
    return &values[index];
}
}   // namespace ns_Umbra_Vector3_operator_index_2

// @f4 0x1428b2da0
extern "C" double sqrt_2(double x);

struct Vec3 {
    float x;
    float y;
    float z;
};

extern "C" Vec3* Umbra_Vector3_normalize(Vec3* self, float scale)
{
    float fx = self->x;
    float sum = fx * fx;
    float fy = self->y;
    float fz = self->z;
    sum += fy * fy;
    sum += fz * fz;
    double dsum = static_cast<double>(sum);
    if (dsum != 0.0) {
        double s = static_cast<double>(scale) / sqrt_2(dsum);
        double nx = static_cast<double>(self->x);
        double ny = static_cast<double>(self->y);
        double nz = static_cast<double>(self->z);
        self->x = static_cast<float>(nx * s);
        self->y = static_cast<float>(ny * s);
        self->z = static_cast<float>(nz * s);
    }
    return self;
}

// @f4 0x1428b2e50
namespace Umbra
{
class Vector3
{
 public:
    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    Vector3 normalized(float len) const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 0x1428b2e50 (Umbra::Vector3::normalized)
Vector3 Vector3::normalized(float len) const
{
    Vector3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    double l = v.lengthSqr();
    if (l == 0.0)
        return v;
    double s = len / sqrt(l);
    v.x = (float)(v.x * s);
    v.y = (float)(v.y * s);
    v.z = (float)(v.z * s);
    return v;
}
}

// @f4 0x14290eb90
namespace ns_Umbra_Vector3_normalizeAndGetLength {
// A three-component vector.  src: reasoned name
struct Vector3 {
    float m_x;
    float m_y;
    float m_z;
};

// The unit scale used when normalising.  src: reasoned name
extern "C" float real_3f800000;

// Normalises the vector in place and reports its original length.
// src: reasoned name
Vector3* NormalizeVector(Vector3* vector, float* length)
{
    float len = sqrtf(vector->m_x * vector->m_x + vector->m_y * vector->m_y +
                      vector->m_z * vector->m_z);
    *length = len;

    if (len != 0.0f) {
        float scale = real_3f800000 / len;
        vector->m_x *= scale;
        vector->m_y *= scale;
        vector->m_z *= scale;
    }

    return vector;
}
}   // namespace ns_Umbra_Vector3_normalizeAndGetLength
