// Functions of Umbra/ReceiverMask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>
#include <math.h>
#include <cmath>
#include "NiPoint3.h"

// @f4 0x1428a8410
struct Grid
{
    Grid* Umbra_ReceiverMask_ctor();

    __m128  unk00; // 0x00
    __m128  unk10;        // 0x10
    __m128  unk20;   // 0x20
    uint8_t cells[0x8000];   // 0x30
};

// Constructor: clears the cells and sets the cell constants.
Grid* Grid::Umbra_ReceiverMask_ctor()
{
    memset(cells, 0, sizeof(cells));
    unk00 = _mm_set1_ps(64.0f);
    unk10 = _mm_set1_ps(128.0f);
    unk20 = _mm_set1_ps(65534.0f);
    return this;
}

// @f4 0x1428a9f50
namespace ns_Umbra_ReceiverMask_addAABB {
namespace Umbra
{

template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }
template <class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }

class Vector3
{
public:
    float x;
    float y;
    float z;
};

class ReceiverMask
{
    uint8_t unknown000[0x30];

public:
    uint16_t cells[128 * 128];

    bool addAABB(const Vector3& minCorner, const Vector3& maxCorner);
};

bool ReceiverMask::addAABB(const Vector3& minCorner, const Vector3& maxCorner) // src: PDB 1.10.155 (function name)
{
    int startX = (int)((minCorner.x + 1.0f) * 0.5f * 128.0f);
    startX = max2(startX, 0);
    int startY = (int)((minCorner.y + 1.0f) * 0.5f * 128.0f);
    startY = max2(startY, 0);
    int endX = 1 - (int)((maxCorner.x + 1.0f) * -0.5f * 128.0f);
    endX = min2(endX, 128);
    int endY = 1 - (int)((maxCorner.y + 1.0f) * -0.5f * 128.0f);
    endY = min2(endY, 128);
    if (startX >= endX || startY >= endY || maxCorner.z < 0.0f)
        return false;

    int depth = min2(1 - (int)(maxCorner.z * -65534.0f), 65535);
    int alignedEndX = endX - ((endX - startX) & 3);
    for (int y = startY; y < endY; ++y)
    {
        for (int x = startX; x < alignedEndX; x += 4)
        {
            uint16_t* cell = &cells[y * 128 + x];
            uint16_t v0 = cell[0];
            uint16_t v1 = cell[1];
            uint16_t v2 = cell[2];
            uint16_t v3 = cell[3];
            cell[0] = max2(v0, (uint16_t)depth);
            cell[1] = max2(v1, (uint16_t)depth);
            cell[2] = max2(v2, (uint16_t)depth);
            cell[3] = max2(v3, (uint16_t)depth);
        }
        for (int x = alignedEndX; x < endX; ++x)
        {
            uint16_t* cell = &cells[y * 128 + x];
            uint16_t v = cell[0];
            cell[0] = max2(v, (uint16_t)depth);
        }
    }
    return true;
}

} // namespace Umbra
}   // namespace ns_Umbra_ReceiverMask_addAABB

// @f4 0x1428ada60
// Projects a normalised-device-space box (min/max corners in [-1, 1]) onto a 128 x 128 raster: the covered
// pixel rectangle is clamped to the raster and the near depth is mapped to 16 bits. False when the rectangle
// is empty or the box lies behind the near plane. Real name unknown.
class Raster {
public:
    bool Umbra_ReceiverMask_getClampedRect(int& riLeft, int& riBottom, int& riRight, int& riTop, int& riDepth,
                       const float* apMin, const float* apMax);
};

bool Raster::Umbra_ReceiverMask_getClampedRect(int& riLeft, int& riBottom, int& riRight, int& riTop, int& riDepth,
                                    const float* apMin, const float* apMax)
{
    riLeft = (int)((apMin[0] + 1.0f) * 0.5f * 128.0f);
    riLeft = std::max(riLeft, 0);
    riTop = (int)((apMin[1] + 1.0f) * 0.5f * 128.0f);
    riTop = std::max(riTop, 0);
    riRight = 1 - (int)((apMax[0] + 1.0f) * -0.5f * 128.0f);
    riRight = std::min(riRight, 128);
    riBottom = 1 - (int)((apMax[1] + 1.0f) * -0.5f * 128.0f);
    riBottom = std::min(riBottom, 128);
    if (riLeft >= riRight || riTop >= riBottom || apMax[2] < 0.0f)
        return false;
    riDepth = 1 - (int)(apMax[2] * -65534.0f);
    riDepth = std::min(riDepth, 0xffff);
    return true;
}

// @f4 0x1428aeb30
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* Umbra_ReceiverMask_getPtr(UnkObject* self) {
    return &self->unk30;
}

// @f4 0x1428b8c80
namespace ns_Umbra_ReceiverMask_testAABB_SIMD {
namespace Umbra {
struct ScreenRegion {
    __m128i rect;
    __m128i depth;

    ScreenRegion() {
        _mm_store_si128(&rect, _mm_setzero_si128());
        depth.m128i_i32[0] = 0;
    }
};

class ReceiverMask {
public:
    __m128 screenScale;
    __m128 screenLimit;
    __m128 depthScale;
    unsigned short depths[128][128];

    bool testAABB_SIMD(const __m128& minimum, const __m128& maximum) const;
};

// src: PC_PDB_2019 0x1428b8c80
bool ReceiverMask::testAABB_SIMD(const __m128& minimum, const __m128& maximum) const
{
    ScreenRegion region;
    __m128 bounds = _mm_movelh_ps(minimum, maximum);
    // Round the upper corner out to the exclusive pixel bounds.
    const __m128 upperBias = _mm_set_ps(1.0f, 1.0f, 0.0f, 0.0f);
    bounds = _mm_add_ps(_mm_add_ps(screenScale, upperBias), _mm_mul_ps(screenScale, bounds));
    bounds = _mm_min_ps(screenLimit, _mm_max_ps(_mm_setzero_ps(), bounds));
    _mm_store_si128(&region.rect, _mm_cvttps_epi32(bounds));

    __m128 z = _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, _MM_SHUFFLE(2, 2, 2, 2)), depthScale);
    z = _mm_min_ps(depthScale, _mm_max_ps(_mm_setzero_ps(), z));
    _mm_store_si128(&region.depth, _mm_cvttps_epi32(z));

    for (int y = region.rect.m128i_i32[1]; y < region.rect.m128i_i32[3]; ++y) {
        for (int x = region.rect.m128i_i32[0]; x < region.rect.m128i_i32[2]; ++x) {
            if (region.depth.m128i_i32[0] < depths[y][x])
                return true;
        }
    }
    return false;
}
}
}   // namespace ns_Umbra_ReceiverMask_testAABB_SIMD
