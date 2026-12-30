// Functions of Umbra/BlockRasterBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <algorithm>

// @f4 0x142911c20
struct TileRect {
    int minX;
    int minY;
    int maxX;
    int maxY;
};

// Umbra_BlockRasterBuffer_boundsToBlockRect: 44 bytes. Shifts the minimum edges right by 3 (x) and 2 (y), and the maximum edges up to a multiple of 8 (x) or 4 (y) before shifting.
TileRect Umbra_BlockRasterBuffer_boundsToBlockRect(TileRect source)
{
    TileRect result;
    result.minX = source.minX >> 3;
    result.minY = source.minY >> 2;
    result.maxX = (source.maxX + 7) >> 3;
    result.maxY = (source.maxY + 3) >> 2;
    return result;
}

// @f4 0x142924f50
namespace Umbra
{
class BlockRasterBuffer
{
 public:
    int getWidth() const
    {
        return m_x1 - m_x0;
    }

    bool testPixel(int x, int y) const;

    unsigned int* getBlockPtr(int bx, int by) const
    {
        return &m_data[getWidth() * (by - m_y0) - m_x0 + bx];
    }

    unsigned char m_x0;
    unsigned char m_y0;
    unsigned char m_x1;
    unsigned char m_y1;
    unsigned int* m_data;
};

// src: PDB 1.10.155 0x142924f50 (Umbra::BlockRasterBuffer::testPixel)
bool BlockRasterBuffer::testPixel(int x, int y) const
{
    int bit = (x & 3) + ((y & 3) << 2);
    const unsigned short* block = (const unsigned short*)getBlockPtr(0, y >> 2);
    return (block[x >> 2] & (1 << bit)) != 0;
}
}
