// Functions of Umbra/Matrix4x3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include <stdint.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428f7f80
namespace ns_Umbra_Matrix4x3_operator_mul_assign {
// Umbra math types.  // src: PDB 1.10.155
namespace Umbra {
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4x3 {
    Vector4 m[3];
};

// Umbra::Matrix4x3::operator*=  // src: PDB 1.10.155
Matrix4x3* Umbra_Matrix4x3_operator_mul_assign(Matrix4x3* ptrThis, Matrix4x3* rhs)
{
    float x0 = ptrThis->m[0].x;
    float x1 = ptrThis->m[1].x;
    float x2 = ptrThis->m[2].x;

    ptrThis->m[0].x = x0 * rhs->m[0].x + x1 * rhs->m[0].y + x2 * rhs->m[0].z;
    ptrThis->m[1].x = x0 * rhs->m[1].x + x1 * rhs->m[1].y + x2 * rhs->m[1].z;
    ptrThis->m[2].x = x0 * rhs->m[2].x + x1 * rhs->m[2].y + x2 * rhs->m[2].z;

    float y0 = ptrThis->m[0].y;
    float y1 = ptrThis->m[1].y;
    float y2 = ptrThis->m[2].y;

    ptrThis->m[0].y = y0 * rhs->m[0].x + y1 * rhs->m[0].y + y2 * rhs->m[0].z;
    ptrThis->m[1].y = y0 * rhs->m[1].x + y1 * rhs->m[1].y + y2 * rhs->m[1].z;
    ptrThis->m[2].y = y0 * rhs->m[2].x + y1 * rhs->m[2].y + y2 * rhs->m[2].z;

    float z0 = ptrThis->m[0].z;
    float z1 = ptrThis->m[1].z;
    float z2 = ptrThis->m[2].z;

    ptrThis->m[0].z = z0 * rhs->m[0].x + z1 * rhs->m[0].y + z2 * rhs->m[0].z;
    ptrThis->m[1].z = z0 * rhs->m[1].x + z1 * rhs->m[1].y + z2 * rhs->m[1].z;
    ptrThis->m[2].z = z0 * rhs->m[2].x + z1 * rhs->m[2].y + z2 * rhs->m[2].z;

    float w0 = ptrThis->m[0].w;
    float w1 = ptrThis->m[1].w;
    float w2 = ptrThis->m[2].w;

    ptrThis->m[0].w = w0 * rhs->m[0].x + w1 * rhs->m[0].y + w2 * rhs->m[0].z + rhs->m[0].w;
    ptrThis->m[1].w = w0 * rhs->m[1].x + w1 * rhs->m[1].y + w2 * rhs->m[1].z + rhs->m[1].w;
    ptrThis->m[2].w = w0 * rhs->m[2].x + w1 * rhs->m[2].y + w2 * rhs->m[2].z + rhs->m[2].w;

    return ptrThis;
}
} // namespace Umbra
}   // namespace ns_Umbra_Matrix4x3_operator_mul_assign

// @f4 0x1428f9610
namespace ns_Umbra_Matrix4x3_getScale {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Matrix4x3
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    Vector3 getScale() const;

    float m[3][4];
};

// src: PDB 1.10.155 0x1428f9610 (Umbra::Matrix4x3::getScale)
Vector3 Matrix4x3::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace ns_Umbra_Matrix4x3_getScale

// @f4 0x1428f9bb0
struct AffineMatrix
{
    float row[3][4];
};

AffineMatrix& Umbra_Matrix4x3_invert(AffineMatrix& inverse, const AffineMatrix& matrix)
{
    float a = matrix.row[0][0];
    float b = matrix.row[0][1];
    float c = matrix.row[0][2];
    const float translateX = matrix.row[0][3];
    const float d = matrix.row[1][0];
    const float e = matrix.row[1][1];
    const float f = matrix.row[1][2];
    const float translateY = matrix.row[1][3];
    const float g = matrix.row[2][0];
    const float h = matrix.row[2][1];
    const float i = matrix.row[2][2];
    const float translateZ = matrix.row[2][3];

    float firstColumn[3];
    firstColumn[0] = e * i - f * h;
    firstColumn[1] = f * g - d * i;
    firstColumn[2] = d * h - e * g;

    const float scale = 1.0f / (firstColumn[0] * a + firstColumn[1] * b + firstColumn[2] * c);
    a *= scale;
    b *= scale;
    c *= scale;
    firstColumn[0] *= scale;
    firstColumn[1] *= scale;
    firstColumn[2] *= scale;

    const float r00 = firstColumn[0];
    const float r01 = c * h - b * i;
    const float r02 = b * f - c * e;
    inverse.row[0][0] = r00;
    inverse.row[0][1] = r01;
    inverse.row[0][2] = r02;
    inverse.row[0][3] = -(r00 * translateX + r01 * translateY + r02 * translateZ);

    const float r10 = firstColumn[1];
    const float r12 = c * d - a * f;
    const float r11 = a * i - c * g;
    inverse.row[1][0] = r10;
    inverse.row[1][2] = r12;
    inverse.row[1][1] = r11;
    inverse.row[1][3] = -(r10 * translateX + r11 * translateY + r12 * translateZ);

    const float r20 = firstColumn[2];
    const float r21 = b * g - a * h;
    const float r22 = a * e - b * d;
    inverse.row[2][0] = r20;
    inverse.row[2][1] = r21;
    inverse.row[2][2] = r22;
    inverse.row[2][3] = -(r20 * translateX + r21 * translateY + r22 * translateZ);
    return inverse;
}

// @f4 0x1428fa900
namespace ns_Umbra_Matrix4x3_isUniform {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az)
    {
        z = az;
        y = ay;
        x = ax;
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Matrix4x3
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    bool isUniform() const;

    float m[3][4];
};

// src: PDB 1.10.155 0x1428fa900 (Umbra::Matrix4x3::isUniform)
bool Matrix4x3::isUniform() const
{
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001 && fabs(sx - getColumn(2).length()) <= sx * 0.0001;
}
}
}   // namespace ns_Umbra_Matrix4x3_isUniform

// @f4 0x1428fb710
namespace ns_Umbra_Matrix4x3_transform {
// Umbra math types.  // src: PDB 1.10.155
namespace Umbra {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4x3 {
    Vector4 m[3];

    // Umbra::Matrix4x3::transform  // src: PDB 1.10.155
    Vector3 transform(const Vector3& v) const;
};

// Transforms a point by the affine 4x3 matrix.  // src: PDB 1.10.155
Vector3 Matrix4x3::transform(const Vector3& v) const
{
    Vector3 res;
    res.x = v.x * m[0].x + v.y * m[0].y + v.z * m[0].z + m[0].w;
    res.y = v.x * m[1].x + v.y * m[1].y + v.z * m[1].z + m[1].w;
    res.z = v.x * m[2].x + v.y * m[2].y + v.z * m[2].z + m[2].w;
    return res;
}
} // namespace Umbra
}   // namespace ns_Umbra_Matrix4x3_transform
