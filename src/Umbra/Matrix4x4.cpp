// Functions of Umbra/Matrix4x4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1428a7e50
namespace ns_Umbra_Matrix4x4_ctor {
void UmbraMatrix4x4SetIdentity(float* matrix);  // src: modding community (Buffout 4 PDB)

namespace Umbra {

// Matrix4x4: a 4x4 float matrix.
class Matrix4x4 {
public:
    Matrix4x4();  // src: modding community (Buffout 4 PDB)

private:
    float m[4][4];
};

// Constructs an identity matrix.
Matrix4x4::Matrix4x4()
{
    UmbraMatrix4x4SetIdentity(&m[0][0]);
}

}  // namespace Umbra
}   // namespace ns_Umbra_Matrix4x4_ctor

// @f4 0x1428a90d0
namespace ns_Umbra_Matrix4x4_operator_assign {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o);

    float m[4][4];
};

// src: PDB 1.10.155 0x1428a90d0 (Umbra::Matrix4x4::operator=)
Matrix4x4& Matrix4x4::operator=(const Matrix4x4& o)
{
    float* d = &m[0][0];
    const float* s = &o.m[0][0];
    for (int i = 0; i < 16; i++)
        d[i] = s[i];
    return *this;
}
}
}   // namespace ns_Umbra_Matrix4x4_operator_assign

// @f4 0x1428b9560
struct Vec3f {
    float x, y, z;
};

struct Mat4f {
    float m[4][4];
};

// Transforms a point by a 4x4 matrix and divides by the resulting w.
Vec3f* Umbra_Matrix4x4_transformDivByW(const Mat4f* mat, Vec3f* __restrict out, const Vec3f* in)
{
    float y = in->y;
    float z = in->z;
    float x = in->x;
    double invW = 1.0 / (x * mat->m[3][0] + y * mat->m[3][1] + z * mat->m[3][2] + mat->m[3][3]);
    out->x = static_cast<float>((x * mat->m[0][0] + y * mat->m[0][1] + z * mat->m[0][2] + mat->m[0][3]) * invW);
    out->y = static_cast<float>((x * mat->m[1][0] + y * mat->m[1][1] + z * mat->m[1][2] + mat->m[1][3]) * invW);
    out->z = static_cast<float>((x * mat->m[2][0] + y * mat->m[2][1] + z * mat->m[2][2] + mat->m[2][3]) * invW);
    return out;
}

// @f4 0x1428b9650
// Reference: saved FNV SpeedTree leafgeometry_ob1_variant.cpp affine transform. Target matrix has three contiguous four-float rows and returns the point by value.
struct Vector {float x,y,z;Vector(){}};
struct Transform {float m00,m01,m02,t0,m10,m11,m12,t1,m20,m21,m22,t2;Vector Umbra_Matrix4x4_transformProjectToXYZ(const Vector&)const;};
Vector Transform::Umbra_Matrix4x4_transformProjectToXYZ(const Vector& input)const{float y=input.y,z=input.z,x=input.x;Vector result;result.x=y*m01+m00*x+m02*z+t0;result.y=x*m10+y*m11+m12*z+t1;result.z=m20*x+m21*y+z*m22+t2;return result;}

// @f4 0x1428f8220
namespace ns_Umbra_Matrix4x4_operator_mul_assign {
struct Matrix4 {
    float value[4][4];
};

// src: reasoned from the four column updates of an in-place matrix product
Matrix4 &PremultiplyMatrix4(Matrix4 &matrix, const Matrix4 &left) {
    {
        const float x = matrix.value[0][0];
        const float y = matrix.value[1][0];
        const float z = matrix.value[2][0];
        const float w = matrix.value[3][0];
        matrix.value[0][0] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][0] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][0] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][0] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][1];
        const float y = matrix.value[1][1];
        const float z = matrix.value[2][1];
        const float w = matrix.value[3][1];
        matrix.value[0][1] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][1] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][1] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][1] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][2];
        const float y = matrix.value[1][2];
        const float z = matrix.value[2][2];
        const float w = matrix.value[3][2];
        matrix.value[0][2] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][2] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][2] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][2] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    {
        const float x = matrix.value[0][3];
        const float y = matrix.value[1][3];
        const float z = matrix.value[2][3];
        const float w = matrix.value[3][3];
        matrix.value[0][3] = left.value[0][0] * x + left.value[0][1] * y + left.value[0][2] * z +
                             left.value[0][3] * w;
        matrix.value[1][3] = left.value[1][0] * x + left.value[1][1] * y + left.value[1][2] * z +
                             left.value[1][3] * w;
        matrix.value[2][3] = left.value[2][0] * x + left.value[2][1] * y + left.value[2][2] * z +
                             left.value[2][3] * w;
        matrix.value[3][3] = left.value[3][0] * x + left.value[3][1] * y + left.value[3][2] * z +
                             left.value[3][3] * w;
    }
    return matrix;
}
}   // namespace ns_Umbra_Matrix4x4_operator_mul_assign

// @f4 0x1428f8570
namespace ns_Umbra_Matrix4x4_operator_mul_assign_Matrix4x3 {
struct Matrix4 {
    float row[4][4];
};

struct AffineMatrix {
    float row[3][4];
};

Matrix4& Umbra_Matrix4x4_operator_mul_assign_Matrix4x3(Matrix4& matrix, const AffineMatrix& transform)
{
    {
        const float x = matrix.row[0][0];
        const float y = matrix.row[1][0];
        const float z = matrix.row[2][0];
        const float w = matrix.row[3][0];
        matrix.row[0][0] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][0] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][0] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][1];
        const float y = matrix.row[1][1];
        const float z = matrix.row[2][1];
        const float w = matrix.row[3][1];
        matrix.row[0][1] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][1] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][1] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][2];
        const float y = matrix.row[1][2];
        const float z = matrix.row[2][2];
        const float w = matrix.row[3][2];
        matrix.row[0][2] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][2] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][2] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }

    {
        const float x = matrix.row[0][3];
        const float y = matrix.row[1][3];
        const float z = matrix.row[2][3];
        const float w = matrix.row[3][3];
        matrix.row[0][3] = x * transform.row[0][0] + y * transform.row[0][1]
                              + z * transform.row[0][2] + w * transform.row[0][3];
        matrix.row[1][3] = x * transform.row[1][0] + y * transform.row[1][1]
                              + z * transform.row[1][2] + w * transform.row[1][3];
        matrix.row[2][3] = x * transform.row[2][0] + y * transform.row[2][1]
                              + z * transform.row[2][2] + w * transform.row[2][3];
    }
    return matrix;
}
}   // namespace ns_Umbra_Matrix4x4_operator_mul_assign_Matrix4x3

// @f4 0x1428f89a0
float Umbra_Matrix4x4_det3x3(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
{
    return (((((arg5 * arg9) - (arg6 * arg8)) * arg1) - (((arg2 * arg9) - (arg3 * arg8)) * arg4)) + (((arg2 * arg6) - (arg3 * arg5)) * arg7));
}

// @f4 0x1428f8ae0
namespace ns_Umbra_Matrix4x4_det {
struct Matrix4 { float row[4][4]; };

static inline float minor2(float a, float b, float c, float d)
{
    return a * d - b * c;
}

static inline float minor3(float a, float d, float g,
                           float b, float e, float h,
                           float c, float f, float i)
{
    return a * minor2(e, f, h, i) - b * minor2(d, f, g, i) + c * minor2(d, e, g, h);
}

float Umbra_Matrix4x4_det(const Matrix4& matrix)
{
    const float (&m)[4][4] = matrix.row;
    return m[0][0] * minor3(m[1][1], m[2][1], m[3][1],
                                m[1][2], m[2][2], m[3][2],
                                m[1][3], m[2][3], m[3][3])
         - m[0][1] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][2], m[2][2], m[3][2],
                                m[1][3], m[2][3], m[3][3])
         + m[0][2] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][1], m[2][1], m[3][1],
                                m[1][3], m[2][3], m[3][3])
         - m[0][3] * minor3(m[1][0], m[2][0], m[3][0],
                                m[1][1], m[2][1], m[3][1],
                                m[1][2], m[2][2], m[3][2]);
}
}   // namespace ns_Umbra_Matrix4x4_det

// @f4 0x1428f9710
namespace ns_Umbra_Matrix4x4_getScale {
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

class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z + w * w;
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Vector4 getColumn(int i) const
    {
        return Vector4(m[0][i], m[1][i], m[2][i], m[3][i]);
    }

    Vector3 getScale() const;

    float m[4][4];
};

// src: PDB 1.10.155 0x1428f9710 (Umbra::Matrix4x4::getScale)
Vector3 Matrix4x4::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace ns_Umbra_Matrix4x4_getScale

// @f4 0x1428f98f0
// src: reasoned name (Umbra visibility library): sets a row-major 4x4 float matrix to identity.
void UmbraMatrix4x4SetIdentity(float* m)
{
    m[0] = 1.0f;  m[1] = 0.0f;  m[2] = 0.0f;  m[3] = 0.0f;
    m[4] = 0.0f;  m[5] = 1.0f;  m[6] = 0.0f;  m[7] = 0.0f;
    m[8] = 0.0f;  m[9] = 0.0f;  m[10] = 1.0f; m[11] = 0.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
}

// @f4 0x1428f9e20
namespace ns_Umbra_Matrix4x4_invert {
struct Matrix4 {
    float row[4][4];
};

extern const float real_3f800000;
// The affine inverse takes the first three rows of each matrix at the same address.
extern Matrix4& Umbra_Matrix4x3_invert(Matrix4& inverse, const Matrix4& matrix);

Matrix4& Umbra_Matrix4x4_invert(Matrix4& inverse, const Matrix4& matrix)
{
    if (matrix.row[3][0] == 0.0f && matrix.row[3][1] == 0.0f &&
        matrix.row[3][2] == 0.0f && matrix.row[3][3] == real_3f800000) {
        Umbra_Matrix4x3_invert(inverse, matrix);
        inverse.row[3][0] = 0.0f;
        inverse.row[3][1] = 0.0f;
        inverse.row[3][2] = 0.0f;
        inverse.row[3][3] = 1.0f;
        return inverse;
    }

    // Snapshot the input before writing cofactors so inversion can run in place.
    float row2[4];
    const float m30 = matrix.row[3][0];
    const float m31 = matrix.row[3][1];
    const float m32 = matrix.row[3][2];
    const float m33 = matrix.row[3][3];
    const float m00 = matrix.row[0][0];
    const float m01 = matrix.row[0][1];
    const float m02 = matrix.row[0][2];
    const float m03 = matrix.row[0][3];
    const float m10 = matrix.row[1][0];
    const float m11 = matrix.row[1][1];
    const float m12 = matrix.row[1][2];
    const float m13 = matrix.row[1][3];
    row2[0] = matrix.row[2][0];
    row2[1] = matrix.row[2][1];
    row2[2] = matrix.row[2][2];
    row2[3] = matrix.row[2][3];

    // Each minor is named by its pair of rows and pair of columns.
    const float det23_01 = row2[0] * m31 - row2[1] * m30;
    const float det23_02 = row2[0] * m32 - row2[2] * m30;
    const float det23_03 = row2[0] * m33 - row2[3] * m30;
    const float det23_12 = row2[1] * m32 - row2[2] * m31;
    const float det23_13 = row2[1] * m33 - row2[3] * m31;
    const float det23_23 = row2[2] * m33 - row2[3] * m32;

    inverse.row[0][0] = m11 * det23_23 - m12 * det23_13 + m13 * det23_12;
    inverse.row[1][0] = -(m10 * det23_23 - m12 * det23_03 + m13 * det23_02);
    inverse.row[2][0] = m10 * det23_13 - m11 * det23_03 + m13 * det23_01;
    inverse.row[3][0] = -(m10 * det23_12 - m11 * det23_02 + m12 * det23_01);

    inverse.row[0][1] = -(m01 * det23_23 - m02 * det23_13 + m03 * det23_12);
    inverse.row[1][1] = m00 * det23_23 - m02 * det23_03 + m03 * det23_02;
    inverse.row[2][1] = -(m00 * det23_13 - m01 * det23_03 + m03 * det23_01);
    inverse.row[3][1] = m00 * det23_12 - m01 * det23_02 + m02 * det23_01;

    const float det13_03 = m10 * m33 - m13 * m30;
    const float det13_01 = m10 * m31 - m11 * m30;
    const float det13_02 = m10 * m32 - m12 * m30;
    const float det13_12 = m11 * m32 - m12 * m31;
    const float det13_13 = m11 * m33 - m13 * m31;
    const float det13_23 = m12 * m33 - m13 * m32;

    inverse.row[0][2] = m01 * det13_23 - m02 * det13_13 + m03 * det13_12;
    inverse.row[1][2] = -(m00 * det13_23 - m02 * det13_03 + m03 * det13_02);
    inverse.row[2][2] = m00 * det13_13 - m01 * det13_03 + m03 * det13_01;
    inverse.row[3][2] = -(m00 * det13_12 - m01 * det13_02 + m02 * det13_01);

    const float det12_01 = m10 * row2[1] - m11 * row2[0];
    const float det12_02 = m10 * row2[2] - m12 * row2[0];
    const float det12_03 = m10 * row2[3] - m13 * row2[0];
    const float det12_12 = m11 * row2[2] - m12 * row2[1];
    const float det12_13 = m11 * row2[3] - m13 * row2[1];
    const float det12_23 = m12 * row2[3] - m13 * row2[2];

    inverse.row[0][3] = -(m01 * det12_23 - m02 * det12_13 + m03 * det12_12);
    inverse.row[1][3] = m00 * det12_23 - m02 * det12_03 + m03 * det12_02;
    inverse.row[2][3] = -(m00 * det12_13 - m01 * det12_03 + m03 * det12_01);
    inverse.row[3][3] = m00 * det12_12 - m01 * det12_02 + m02 * det12_01;

    const float det = m00 * inverse.row[0][0] + m01 * inverse.row[1][0]
                    + m02 * inverse.row[2][0] + m03 * inverse.row[3][0];
    if (det != 1.0f) {
        const float scale = 1.0f / det;
        inverse.row[0][0] *= scale;
        inverse.row[0][1] *= scale;
        inverse.row[0][2] *= scale;
        inverse.row[0][3] *= scale;
        inverse.row[1][0] *= scale;
        inverse.row[1][1] *= scale;
        inverse.row[1][2] *= scale;
        inverse.row[1][3] *= scale;
        inverse.row[2][0] *= scale;
        inverse.row[2][1] *= scale;
        inverse.row[2][2] *= scale;
        inverse.row[2][3] *= scale;
        inverse.row[3][0] *= scale;
        inverse.row[3][1] *= scale;
        inverse.row[3][2] *= scale;
        inverse.row[3][3] *= scale;
    }
    return inverse;
}
}   // namespace ns_Umbra_Matrix4x4_invert

// @f4 0x1428fa660
namespace ns_Umbra_Matrix4x4_invert_Matrix4x3 {
struct Object {
    char pad00[0x30];
    void* data;      // 30
    uint32_t count;  // 38
    float scale;     // 3C
};
void Umbra_Matrix4x3_invert(Object* object);

// Initializes through Umbra_Matrix4x3_invert, then clears the data with a scale of 1.
Object* Umbra_Matrix4x4_invert_Matrix4x3(Object* object)
{
    Umbra_Matrix4x3_invert(object);
    object->data = 0;
    object->count = 0;
    object->scale = 1.0f;
    return object;
}
}   // namespace ns_Umbra_Matrix4x4_invert_Matrix4x3

// @f4 0x1428faa00
namespace ns_Umbra_Matrix4x4_isUniform {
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

class Matrix4x4
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    bool isUniform() const;

    float m[4][4];
};

// src: PDB 1.10.155 0x1428faa00 (Umbra::Matrix4x4::isUniform)
bool Matrix4x4::isUniform() const
{
    if (m[3][0] != 0.0f || m[3][1] != 0.0f || m[3][2] != 0.0f || m[3][3] != 1.0f)
        return false;
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001 && fabs(sx - getColumn(2).length()) <= sx * 0.0001;
}
}
}   // namespace ns_Umbra_Matrix4x4_isUniform

// @f4 0x1428fb7b0
namespace ns_Umbra_Matrix4x4_transform {
struct Vector4
{
	Vector4() {}
	Vector4(float afX, float afY, float afZ, float afW) : x(afX), y(afY), z(afZ), w(afW) {}

	float x;
	float y;
	float z;
	float w;
};

struct Matrix4x4
{
	Vector4 transform(const Vector4& arVector) const;

	float m[4][4];
};

// Transforms a 4-component vector by the matrix rows.
Vector4 Matrix4x4::transform(const Vector4& arVector) const
{
	return Vector4(m[0][0] * arVector.x + m[0][1] * arVector.y + m[0][2] * arVector.z + m[0][3] * arVector.w,
		m[1][0] * arVector.x + m[1][1] * arVector.y + m[1][2] * arVector.z + m[1][3] * arVector.w,
		m[2][0] * arVector.x + m[2][1] * arVector.y + m[2][2] * arVector.z + m[2][3] * arVector.w,
		m[3][0] * arVector.x + m[3][1] * arVector.y + m[3][2] * arVector.z + m[3][3] * arVector.w);
}
}   // namespace ns_Umbra_Matrix4x4_transform

// @f4 0x1428fbb50
// src: reasoned name (Umbra visibility library): transposes a row-major 4x4 float matrix in place.
void UmbraMatrix4x4Transpose(float (*rows)[4])
{
    float t;
    t = rows[0][1]; rows[0][1] = rows[1][0]; rows[1][0] = t;
    t = rows[0][2]; rows[0][2] = rows[2][0]; rows[2][0] = t;
    t = rows[0][3]; rows[0][3] = rows[3][0]; rows[3][0] = t;
    t = rows[1][2]; rows[1][2] = rows[2][1]; rows[2][1] = t;
    t = rows[1][3]; rows[1][3] = rows[3][1]; rows[3][1] = t;
    t = rows[2][3]; rows[2][3] = rows[3][2]; rows[3][2] = t;
}
