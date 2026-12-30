// Functions of Umbra/RasterizerImpl/TileIterator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x14291fc10
extern const __m128 Umbra_RasterizerImpl_rasterize_data;
extern const __m128 Umbra_RasterizerImpl_iterateTiles_data;

struct TileRange
{
    TileRange(int minX, int minY, int maxX, int maxY,
              const __m128& origin, const __m128& axisX, const __m128& axisY);

    __m128 vUnknown00;  // meaning unknown
    __m128 vUnknown10;  // meaning unknown
    __m128 vUnknown20;  // meaning unknown
    __m128 vUnknown30;  // meaning unknown
    __m128 vUnknown40;  // meaning unknown
    __m128 vUnknown50;  // meaning unknown
    __m128 vUnknown60;  // meaning unknown
    __m128 vUnknown70;  // meaning unknown
    __m128 vUnknown80;  // meaning unknown
    int iUnknown90;  // meaning unknown
    int iUnknown94;  // meaning unknown
    int iUnknown98;  // meaning unknown
    int iUnknown9C;  // meaning unknown
    int iUnknownA0;  // meaning unknown
};

// src: reasoned from the four-unit grid and the stored tile bounds
TileRange::TileRange(int minX, int minY, int maxX, int maxY,
                     const __m128& origin, const __m128& axisX, const __m128& axisY)
{
    const int beginX = minX >> 2;
    const int beginY = minY >> 2;
    const int endX = (maxX + 3) >> 2;

    vUnknown30 = _mm_mul_ps(axisX, Umbra_RasterizerImpl_rasterize_data);
    vUnknown40 = _mm_mul_ps(axisY, Umbra_RasterizerImpl_rasterize_data);
    const __m128 stepX = _mm_mul_ps(axisX, Umbra_RasterizerImpl_iterateTiles_data);
    vUnknown50 = stepX;
    const __m128 stepY = _mm_mul_ps(axisY, Umbra_RasterizerImpl_iterateTiles_data);  // Q14: loading Y before calculating the X offset preserves scheduling.
    const __m128 offsetX = _mm_mul_ps(_mm_set1_ps(static_cast<float>(minX & 3)), stepX);
    vUnknown70 = offsetX;
    vUnknown60 = stepY;
    const __m128 offsetY = _mm_mul_ps(_mm_set1_ps(static_cast<float>(minY & 3)), stepY);
    vUnknown80 = offsetY;

    const __m128 gridX = _mm_cvtepi32_ps(_mm_set1_epi32(beginX));
    const __m128 gridY = _mm_cvtepi32_ps(_mm_set1_epi32(beginY));
    const __m128 rowOrigin = _mm_add_ps(_mm_mul_ps(gridX, vUnknown30), origin);
    const __m128 tileOrigin = _mm_add_ps(rowOrigin, _mm_mul_ps(gridY, vUnknown40));
    iUnknown90 = beginX;
    iUnknown94 = endX - 1;
    iUnknown98 = beginX;
    iUnknown9C = beginY;
    vUnknown20 = _mm_add_ps(offsetY, offsetX);  // Q14: keeping this store with the final writes preserves scheduling.
    vUnknown10 = tileOrigin;
    vUnknown00 = tileOrigin;
    const int endY = (maxY + 3) >> 2;
    iUnknownA0 = (endY - beginY) * (endX - beginX);
}
