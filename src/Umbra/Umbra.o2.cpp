// Functions of Umbra/Umbra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <cmath>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1428b2a30
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float x;
    float y;
    float z;
};

class Math
{
 public:
    template <class T> static const T& max2(const T& a, const T& b)
    {
        return a >= b ? a : b;
    }
};

// src: PDB 1.10.155 0x1428b2a30 (Umbra::max(const Vector3&, const Vector3&))
Vector3 max(const Vector3& a, const Vector3& b)
{
    return Vector3(Math::max2(a.x, b.x), Math::max2(a.y, b.y), Math::max2(a.z, b.z));
}
}
