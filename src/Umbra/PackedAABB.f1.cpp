// Functions of Umbra/PackedAABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>

// @f4 0x1428a55a0
extern const __m128 Umbra_g_intScale;

namespace Umbra
{
    struct Vector3
    {
        float x, y, z;
    };

    struct AABB
    {
        Vector3 lower, upper;
    };

    struct PackedAABB
    {
        std::uint16_t minY, minX, maxX, minZ, maxZ, maxY;

        void unpack(const AABB& bounds, Vector3& lower, Vector3& upper) const;
    };
}

// src: reasoned from interpolation of packed corners within the enclosing bounds
void Umbra::PackedAABB::unpack(const AABB& bounds, Vector3& lower, Vector3& upper) const
{
    const auto fractions = [](std::uint16_t x, std::uint16_t y, std::uint16_t z, float* out) {
        const __m128 coords = _mm_cvtepi32_ps(_mm_set_epi32(0, z, y, x));
        _mm_storeu_ps(out, _mm_mul_ps(coords, Umbra_g_intScale));
    };
    float lo[4], hi[4];
    fractions(minX, minY, minZ, lo);
    fractions(maxX, maxY, maxZ, hi);

    const auto interpolate = [](float a, float b, float t) {
        return (1.0f - t) * a + t * b;
    };

    lower.x = interpolate(bounds.lower.x, bounds.upper.x, lo[0]);
    upper.x = interpolate(bounds.lower.x, bounds.upper.x, hi[0]);
    lower.y = interpolate(bounds.lower.y, bounds.upper.y, lo[1]);
    upper.y = interpolate(bounds.lower.y, bounds.upper.y, hi[1]);
    lower.z = interpolate(bounds.lower.z, bounds.upper.z, lo[2]);
    upper.z = interpolate(bounds.lower.z, bounds.upper.z, hi[2]);
}
