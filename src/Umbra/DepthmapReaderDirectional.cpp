// Functions of Umbra/DepthmapReaderDirectional in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>

// @f4 0x1428a71f0
namespace Umbra {
struct Vector3 {
    float v[3];
};

struct Coordinates {
    int u, v, face;

    Coordinates() {}
    Coordinates(int x, int y, int side) : u(x), v(y), face(side) {}
    Coordinates(const Coordinates& other) : u(other.u), v(other.v), face(other.face) {}

    // src: 0x1428b2880, dominant-axis projection onto a 16x16 cube face.
    static __forceinline Coordinates project(const Vector3& direction)
    {
        const float z = direction.v[2];
        const float y = direction.v[1];
        const float x = direction.v[0];
        const int magnitude[3] = {
            *reinterpret_cast<const int*>(&x) & 0x7fffffff,
            *reinterpret_cast<const int*>(&y) & 0x7fffffff,
            *reinterpret_cast<const int*>(&z) & 0x7fffffff
        };

        int axis;
        if (magnitude[0] >= magnitude[1])
            axis = magnitude[0] >= magnitude[2] ? 0 : 2;
        else
            axis = magnitude[1] < magnitude[2] ? 2 : 1;

        const int next = (1 << axis) & 3;
        if (magnitude[axis] == 0)
            return Coordinates(0, 0, 0);

        Coordinates result;
        const float scale = 8.0f / fabsf(direction.v[axis]);
        const unsigned sign = *reinterpret_cast<const unsigned*>(&direction.v[axis]) >> 31;
        result.face = (axis << 1) | (~sign & 1);
        result.u = int(scale * direction.v[next] + 8.0f);
        result.v = int(scale * direction.v[(1 << next) & 3] + 8.0f);
        return result;
    }
};

struct DepthmapReaderDirectional {
    uint64_t state[3];
    uint32_t flags;
    __declspec(align(8)) Coordinates coords;
    int reserved;
    uint64_t tail;

    DepthmapReaderDirectional(const Vector3& direction);
};

// src: reasoned from the dominant-axis projection onto a 16x16 cube face.
DepthmapReaderDirectional::DepthmapReaderDirectional(const Vector3& direction)
{
    state[0] = 0;
    state[1] = 0;
    state[2] = 0;
    flags = 0;
    coords.u = 0;
    coords.v = 0;
    coords.face = 0;
    reserved = 0;
    tail = 0;

    const Coordinates result = Coordinates::project(direction);
    coords.u = result.u;
    coords.v = result.v;
    coords.face = result.face;
}
}
