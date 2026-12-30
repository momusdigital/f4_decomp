// Functions of Umbra/Matrix2x2 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428f94a0
// Computes the two 2D lengths of the two halves of a 4-float vector.  src: reasoned name
float* Umbra_Matrix2x2_getScale(const float* values, float* result)
{
    float x = values[0];
    float z = values[2];
    float y = values[1];
    float w = values[3];
    result[0] = sqrtf(z * z + x * x);
    result[1] = sqrtf(w * w + y * y);
    return result;
}

// @f4 0x1428f9930
namespace ns_Umbra_Matrix2x2_invert {
namespace Umbra
{
    // src: PDB 1.10.155 (class Matrix2x2 and the member invert with its parameter and return types, from the function's public symbol;
    // the PDB has no type record for the class)
    class Matrix2x2
    {
    public:
        Matrix2x2& invert(const Matrix2x2& other);

        float elements[4];
    };

    Matrix2x2& Matrix2x2::invert(const Matrix2x2& other)
    {
        Matrix2x2 source = other; // Q14: a copy of the argument matrix, kept for the bytes (the PDB lists no such local; reading the argument directly makes the target DIFFER)
        float determinant = source.elements[0] * source.elements[3] - source.elements[1] * source.elements[2]; // Q14: the determinant, kept for the bytes (the PDB lists no such local; folded into the reciprocal it makes the target DIFFER)
        float scale = 1.0f / determinant; // Q14: the reciprocal determinant, kept for the bytes (the PDB lists no such local; inlined into each assignment it makes the target DIFFER)
        elements[0] = source.elements[3] * scale;
        elements[1] = -(source.elements[1] * scale);
        elements[2] = -(source.elements[2] * scale);
        elements[3] = source.elements[0] * scale;
        return *this;
    }
}
}   // namespace ns_Umbra_Matrix2x2_invert

// @f4 0x1428fa780
namespace ns_Umbra_Matrix2x2_isUniform {
namespace Umbra
{
class Vector2
{
 public:
    Vector2(float ax, float ay)
    {
        y = ay;
        x = ax;
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y;
    }

    float x;
    float y;
};

class Matrix2x2
{
 public:
    Vector2 getColumn(int i) const
    {
        return Vector2(m[0][i], m[1][i]);
    }

    bool isUniform() const;

    float m[2][2];
};

// src: PDB 1.10.155 0x1428fa780 (Umbra::Matrix2x2::isUniform)
bool Matrix2x2::isUniform() const
{
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001;
}
}
}   // namespace ns_Umbra_Matrix2x2_isUniform
