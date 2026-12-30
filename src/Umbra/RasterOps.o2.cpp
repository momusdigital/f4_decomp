// Functions of Umbra/RasterOps in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>
#include <functional>
#include <emmintrin.h>

// @f4 0x142925340
// src: PC_PDB_2019 0x142924f50 (class name)
struct BlockRasterBuffer
{
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    const uint16_t* blocks;
};

// src: reasoned name from the four clipping coordinates
struct RasterBounds
{
    RasterBounds(int leftEdge, int topEdge, int rightEdge, int bottomEdge)
        : left(leftEdge), top(topEdge), right(rightEdge), bottom(bottomEdge)
    {
    }

    int left;
    int top;
    int right;
    int bottom;
};

// src: reasoned name from the per-pixel depth lookup
struct DepthBuffer
{
    uint64_t storage;
    const float* pixels;
};

// src: reasoned name for a clipped coverage and depth test
bool Umbra_RasterOps_testRectAnyReference(const BlockRasterBuffer& mask, const RasterBounds& bounds, const DepthBuffer* depth, float minDepth)
{
    const int blockLeft = mask.left;
    const int blockTop = mask.top;
    const int blockRight = mask.right;
    const int blockBottom = mask.bottom;
    const RasterBounds& pixelBounds = RasterBounds(
        blockLeft * 8,
        blockTop * 4,
        blockRight * 8,
        blockBottom * 4);
    const int* const boundBottom = &bounds.bottom;
    const int* const boundRight = &bounds.right;

    // Q14: Select edge addresses before copying the clipped coordinates.
    const int left = std::max(pixelBounds.left, bounds.left);
    const int top = std::max(pixelBounds.top, bounds.top);
    const int right = *(pixelBounds.right > *boundRight ? boundRight : &pixelBounds.right);
    const int bottom = *(pixelBounds.bottom > *boundBottom ? boundBottom : &pixelBounds.bottom);

    if (left >= right || top >= bottom)
        return false;

    for (int y = top; y < bottom; ++y)
    {
        const int64_t blockY = static_cast<int64_t>(y) >> 2;
        const int rowBit = (y & 3) << 2;
        const int64_t width = static_cast<int64_t>(mask.right) - mask.left;
        const int64_t row = (blockY - mask.top) * width;
        for (int x = left; x < right; ++x)
        {
            const int64_t blockX = static_cast<int64_t>(x) >> 2;
            const int bit = (x & 3) + rowBit;
            if (mask.blocks[blockX + (row - mask.left) * 2] & (1 << bit))
            {
                if (!depth || depth->pixels[(x & 3) + ((y & 3) + (blockX + blockY * 16) * 4) * 4] >= minDepth)
                    return true;
            }
        }
    }
    return false;
}
