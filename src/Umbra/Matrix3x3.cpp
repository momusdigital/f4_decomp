// Functions of Umbra/Matrix3x3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include <stdint.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428f7d90
namespace ns_Umbra_Matrix3x3_operator_mul_assign {
namespace Umbra {

// 3x3 matrix stored column-major: element (row, col) lives at m[col * 3 + row].
// src: PDB 1.10.155
struct Matrix3x3 {
    float m[9]; // src: reasoned
    Matrix3x3& operator*=(Matrix3x3& rhs);
};

// Multiplies this matrix by rhs in place and returns the result.
// src: PDB 1.10.155
Matrix3x3& Matrix3x3::operator*=(Matrix3x3& rhs)
{
    // Row 0: reads (m[0], m[3], m[6]) before the stores overwrite them.
    float a00 = m[0];
    float a01 = m[3];
    float a02 = m[6];

    m[0] = a00 * rhs.m[0] + a01 * rhs.m[1] + a02 * rhs.m[2];
    m[3] = a00 * rhs.m[3] + a01 * rhs.m[4] + a02 * rhs.m[5];
    m[6] = a00 * rhs.m[6] + a01 * rhs.m[7] + a02 * rhs.m[8];

    // Row 1: reads (m[1], m[4], m[7]) before the stores overwrite them.
    float a10 = m[1];
    float a11 = m[4];
    float a12 = m[7];

    m[1] = a10 * rhs.m[0] + a11 * rhs.m[1] + a12 * rhs.m[2];
    m[4] = a10 * rhs.m[3] + a11 * rhs.m[4] + a12 * rhs.m[5];
    m[7] = a10 * rhs.m[6] + a11 * rhs.m[7] + a12 * rhs.m[8];

    // Row 2: reads (m[2], m[5], m[8]) before the stores overwrite them.
    float a20 = m[2];
    float a21 = m[5];
    float a22 = m[8];

    m[2] = a20 * rhs.m[0] + a21 * rhs.m[1] + a22 * rhs.m[2];
    m[5] = a20 * rhs.m[3] + a21 * rhs.m[4] + a22 * rhs.m[5];
    m[8] = a20 * rhs.m[6] + a21 * rhs.m[7] + a22 * rhs.m[8];

    return *this;
}

} // namespace Umbra
}   // namespace ns_Umbra_Matrix3x3_operator_mul_assign

// @f4 0x1428f8a50
float Umbra_Matrix3x3_det(float *argument1)

{

  return (argument1[5] * argument1[6] - argument1[3] * argument1[8]) * argument1[1] +

         (argument1[4] * argument1[8] - argument1[7] * argument1[5]) * *argument1 +

         (argument1[7] * argument1[3] - argument1[4] * argument1[6]) * argument1[2];

}

// @f4 0x1428f9510
namespace ns_Umbra_Matrix3x3_getScale {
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

class Matrix3x3
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    Vector3 getScale() const;

    float m[3][3];
};

// src: PDB 1.10.155 0x1428f9510 (Umbra::Matrix3x3::getScale)
Vector3 Matrix3x3::getScale() const
{
    return Vector3(getColumn(0).length(), getColumn(1).length(), getColumn(2).length());
}
}
}   // namespace ns_Umbra_Matrix3x3_getScale

// @f4 0x1428f99b0
namespace ns_Umbra_Matrix3x3_invert {
extern float real_3f800000; // real_3f800000

namespace Umbra
{
    // Private stand-in until include/ has the class; layout unproven.
    struct Vector3
    {
        float x;
        float y;
        float z;
    };

    class Matrix3x3
    {
    public:
        Matrix3x3& invert(const Matrix3x3& other); // src: PDB 1.10.155

        Vector3 m[3];
    };

    Matrix3x3& Matrix3x3::invert(const Matrix3x3& other)
    {
        Vector3 row0 = other.m[0]; // first row of the source matrix, held because the stores below may overwrite the source
        Vector3 row1 = other.m[1]; // second row of the source matrix, held for the same reason
        Vector3 row2 = other.m[2]; // third row of the source matrix, held for the same reason

        float c0 = row2.z * row1.y - row1.z * row2.y; // first component of the cross product of the second and third rows (read again for the determinant and the first store)
        float c1 = row1.z * row2.x - row1.x * row2.z; // second component of that cross product (read twice)
        float c2 = row1.x * row2.y - row1.y * row2.x; // third component of that cross product (read twice)

        float invDet = real_3f800000 / (row0.x * c0 + row0.y * c1 + row0.z * c2); // reciprocal of the determinant (scales all nine stores)

        m[0].x = c0 * invDet;
        m[1].x = c1 * invDet;
        m[2].x = c2 * invDet;

        m[0].y = (row0.z * row2.y - row0.y * row2.z) * invDet;
        m[1].y = (row0.x * row2.z - row0.z * row2.x) * invDet;
        m[2].y = (row0.y * row2.x - row0.x * row2.y) * invDet;

        m[0].z = (row0.y * row1.z - row0.z * row1.y) * invDet;
        m[1].z = (row0.z * row1.x - row0.x * row1.z) * invDet;
        m[2].z = (row0.x * row1.y - row0.y * row1.x) * invDet;

        return *this;
    }
}
}   // namespace ns_Umbra_Matrix3x3_invert

// @f4 0x1428fa800
class NiMatrix3 {
public:
    float m_pEntry[3][3];
};

// Whether the three columns of the matrix have the same length within a relative tolerance (uniform scale).
bool Umbra_Matrix3x3_isUniform(const NiMatrix3& arMatrix) {
    double dLength0 = sqrtf(arMatrix.m_pEntry[0][0] * arMatrix.m_pEntry[0][0] + arMatrix.m_pEntry[1][0] * arMatrix.m_pEntry[1][0] + arMatrix.m_pEntry[2][0] * arMatrix.m_pEntry[2][0]);
    double dTolerance = dLength0 * 1.0e-4;
    double dLength1 = sqrtf(arMatrix.m_pEntry[0][1] * arMatrix.m_pEntry[0][1] + arMatrix.m_pEntry[1][1] * arMatrix.m_pEntry[1][1] + arMatrix.m_pEntry[2][1] * arMatrix.m_pEntry[2][1]);
    if (dTolerance >= fabs(dLength0 - dLength1)) {
        double dLength2 = sqrtf(arMatrix.m_pEntry[0][2] * arMatrix.m_pEntry[0][2] + arMatrix.m_pEntry[1][2] * arMatrix.m_pEntry[1][2] + arMatrix.m_pEntry[2][2] * arMatrix.m_pEntry[2][2]);
        if (dTolerance >= fabs(dLength0 - dLength2))
            return true;
    }
    return false;
}

// @f4 0x1428fb680
namespace ns_Umbra_Matrix3x3_transform {
struct Vector3
{
    float x, y, z;

    Vector3(float xValue, float yValue, float zValue)
        : x(xValue), y(yValue), z(zValue) {}
};

struct Matrix3
{
    Vector3 row0, row1, row2;
    Vector3 Umbra_Matrix3x3_transform(const Vector3& v) const;
};

Vector3 Matrix3::Umbra_Matrix3x3_transform(const Vector3& v) const
{
    return Vector3(
        row0.x * v.x + row0.y * v.y + row0.z * v.z,
        row1.x * v.x + row1.y * v.y + row1.z * v.z,
        row2.x * v.x + row2.y * v.y + row2.z * v.z);
}
}   // namespace ns_Umbra_Matrix3x3_transform
