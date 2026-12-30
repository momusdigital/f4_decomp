// Functions of Umbra/RasterOps in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <algorithm>
#include <string.h>
#include <functional>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1429200c0
namespace ns_Umbra_RasterOps_blit {
namespace Umbra
{
class BlockRasterBuffer
{
 public:
    int getWidth() const
    {
        return m_x1 - m_x0;
    }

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

class RasterOps
{
 public:
    static void blit(BlockRasterBuffer& dst, const BlockRasterBuffer& src);
};

// src: PDB 1.10.155 0x1429200c0 (Umbra::RasterOps::blit)
void RasterOps::blit(BlockRasterBuffer& dst, const BlockRasterBuffer& src)
{
    int y1 = src.m_y1;
    int y0 = src.m_y0;
    int x0 = src.m_x0;
    int x1 = src.m_x1;
    const unsigned int* s = src.m_data;
    for (int y = y0; y < y1; y++)
    {
        unsigned int* d = dst.getBlockPtr(x0, y);
        int n = x1 - x0;
        do
        {
            *d++ = *s++;
        } while (--n);
    }
}
}
}   // namespace ns_Umbra_RasterOps_blit

// @f4 0x142920150
namespace ns_Umbra_RasterOps_blitOr {
// src: PDB 1.10.155 0x142920150

namespace Umbra
{
    class BlockRasterBuffer
    {
    public:
        unsigned char minX;
        unsigned char minY;
        unsigned char maxX;
        unsigned char maxY;
        unsigned int* pBits;
    };

    class RasterOps
    {
    public:
        static bool blitOr(BlockRasterBuffer& arDest, const BlockRasterBuffer& arSrc);
    };
}

bool Umbra::RasterOps::blitOr(Umbra::BlockRasterBuffer& arDest, const Umbra::BlockRasterBuffer& arSrc)
{
    unsigned int uiChanged = 0;
    const int iMaxY = (int)arSrc.maxY;
    const int iMinX = (int)arSrc.minX;
    const int iMaxX = (int)arSrc.maxX;
    const unsigned int* pSrc = arSrc.pBits;

    for (int iY = (int)arSrc.minY; iY < iMaxY; ++iY)
    {
        int iCount = iMaxX - iMinX;
        const int iPitch = (int)arDest.maxX - (int)arDest.minX;
        const int iOffset = iPitch * (iY - (int)arDest.minY) - (int)arDest.minX + iMinX;
        unsigned int* pDest = arDest.pBits + iOffset;

        do
        {
            const unsigned int& rSrc = *pSrc++;
            uiChanged |= (rSrc | *pDest) ^ *pDest;
            *pDest = rSrc | *pDest;
            pDest += 1;
        }
        while (--iCount != 0);
    }

    return uiChanged != 0;
}
}   // namespace ns_Umbra_RasterOps_blitOr

// @f4 0x142920550
namespace ns_Umbra_RasterOps_expandBlit {
namespace Umbra
{
// src: Umbra symbols for the type and reasoned field names from the block bounds and storage.
class BlockRasterBuffer
{
public:
    uint8_t minX;
    uint8_t minY;
    uint8_t maxX;
    uint8_t maxY;
    uint32_t* blocks;
};
}

// src: reasoned name CopyRasterWithPadding, which copies blocks and clears the border.
void Umbra_RasterOps_expandBlit(Umbra::BlockRasterBuffer& destination, const Umbra::BlockRasterBuffer& source)
{
    // src: reasoned name for the bounds used in the block calculations.
    struct Bounds
    {
        int minX;
        int minY;
        int maxX;
        int maxY;

    };
    const Bounds destinationBounds = {
        destination.minX, destination.minY, destination.maxX, destination.maxY
    };
    const Bounds sourceBounds = { source.minX, source.minY, source.maxX, source.maxY };

    const int sourceWidth = sourceBounds.maxX - sourceBounds.minX;
    const int sourceHeight = sourceBounds.maxY - sourceBounds.minY;
    const int destinationHeight = destinationBounds.maxY - destinationBounds.minY;
    const int rowOffset = sourceBounds.minY - destinationBounds.minY;
    const int destinationWidth = destinationBounds.maxX - destinationBounds.minX;

    // Q14: Keep the block offsets explicit before forming the pointers.
    const int destinationSize = destinationHeight * destinationWidth;
    const int bottomStart = (sourceHeight + rowOffset) * destinationWidth;

    uint32_t* firstBottomBlock = destination.blocks + bottomStart;
    uint32_t* output = destination.blocks + destinationSize - 1;
    while (output >= firstBottomBlock)
        *output-- = 0;

    if (sourceWidth == destinationWidth)
    {
        if (rowOffset == 0 && destination.blocks == source.blocks)
            return;

        int blocksLeft = sourceWidth * sourceHeight;
        const uint32_t* input = source.blocks + blocksLeft - 1;
        while (blocksLeft != 0)
        {
            *output-- = *input--;
            --blocksLeft;
        }
    }
    else
    {
        const int rightPadding = destinationBounds.maxX - sourceBounds.maxX;
        const int leftPadding = sourceBounds.minX - destinationBounds.minX;
        const uint32_t* input = source.blocks + sourceWidth * sourceHeight - 1;
        int rowsLeft = sourceHeight;
        while (rowsLeft != 0)
        {
            --rowsLeft;
            for (int column = 0; column < rightPadding; ++column)
                *output-- = 0;
            for (int column = 0; column < sourceWidth; ++column)
                *output-- = *input--;
            for (int column = 0; column < leftPadding; ++column)
                *output-- = 0;
        }
    }

    uint32_t* firstBlock = destination.blocks;
    while (output >= firstBlock)
        *output-- = 0;
}
}   // namespace ns_Umbra_RasterOps_expandBlit

// @f4 0x142920970
// src: unnamed fill helper (Q9) — repeats a fixed 16-byte pattern across dst.
extern "C" __m128i xmm_ffffffffffffffffffffffffffffffff;

extern "C" void Umbra_RasterOps_fillOnes(unsigned char* arg)
{
    unsigned char* dst = *(unsigned char**)(arg + 8);
    __m128 pat = _mm_castsi128_ps(_mm_load_si128(&xmm_ffffffffffffffffffffffffffffffff));

    int n = ((int)(arg[3] - arg[1]) * (int)(arg[2] - arg[0]) + 3) >> 2;

    while (n--) {
        _mm_store_ps((float*)dst, pat);
        dst += 16;
    }
}

// @f4 0x142923870
namespace ns_Umbra_RasterOps_rasterizePortal {
extern const __m128 Umbra_RasterizerImpl_edgeSetup_data_3, Umbra_RasterizerImpl_edgeSetup_data_2, Umbra_RasterizerImpl_edgeSetup_data_4, Umbra_RasterizerImpl_edgeSetup_data;
extern const __m128 Umbra_RasterizerImpl_iterateTiles_data, Umbra_RasterizerImpl_rasterize_data;
// Q14: Give the four column offsets their startup values here so mask writes cannot alias the vector.
static const __m128 Umbra_RasterizerImpl_processTileBlocks_data = _mm_setr_ps(0.0f, 1.0f, 2.0f, 3.0f);
extern const __m128i xmm_80000000800000008000000080000000;

// The game symbols identify the method and its argument types. The field, helper, parameter and local names are ours.
namespace Umbra {
class BlockRasterBuffer {
public:
    unsigned char firstX, firstY, endX, endY;
    unsigned short *masks;

    int width() const { return endX - firstX; }

    unsigned int *wordAt(int x, int y) const {
        return reinterpret_cast<unsigned int *>(masks) + ((y - firstY) * width() - firstX + x);
    }

    unsigned short *at(int x, int y) const { return masks + (x + 2 * ((y - firstY) * width() - firstX)); }
};

struct RasterCursor {
    unsigned short *dst;
    const unsigned short *src;
    __m128 edges, rowEdges, stepX, stepY;
    int last, across, dstSkip, srcSkip, count;

    RasterCursor(int left, int top, int right, int bottom, const __m128 &start, const __m128 &xStep,
                 const __m128 &yStep, const BlockRasterBuffer &dest, const BlockRasterBuffer &incoming) {
        rowEdges = start;
        edges = start;
        stepX = xStep;
        stepY = yStep;
        last = right - left;
        dst = dest.at(left, top);
        src = incoming.at(left, top);
        dstSkip = dest.width() * 2 - last + 1;
        srcSkip = incoming.width() * 2 - last + 1;
        count = (bottom - top) * last;
        --last;
        across = last;
    }

    // Q14: Read samples through this reference. The medium scan also uses it for the corner tests.
    const __m128 &position() const { return edges; }

    void advance() {
        if (across == 0) {
            across = last;
            dst += dstSkip;
            src += srcSkip;
            rowEdges = _mm_add_ps(stepY, rowEdges);
            edges = rowEdges;
        } else {
            --across;
            ++dst;
            ++src;
            edges = _mm_add_ps(stepX, edges);
        }
    }
};

class Vector4i {
public:
    int left, top, right, bottom;
};

struct VQuad {
    __m128 x, y, w, extrusion;
};
struct AxisNormals {
    __m128 x, y, w;
};

// Q14: Keep lane selection, row coverage and corner tests inline. Their boundaries affect cursor count operands.
template <int Lane> inline __m128 laneOf(__m128 value) {
    return _mm_shuffle_ps(value, value, Lane * 85);
}

struct BlockCursor {
    __m128 edges, rowEdges, offset, stepX, stepY, tileX, tileY, xOffset, yOffset;
    int firstX, lastX, x, y, count;

    BlockCursor(int left, int top, int right, int bottom, const __m128 &base, __m128 dx, __m128 dy) {
        stepX = _mm_mul_ps(dx, Umbra_RasterizerImpl_rasterize_data);
        stepY = _mm_mul_ps(dy, Umbra_RasterizerImpl_rasterize_data);
        tileX = _mm_mul_ps(dx, Umbra_RasterizerImpl_iterateTiles_data);
        tileY = _mm_mul_ps(dy, Umbra_RasterizerImpl_iterateTiles_data);
        // Q14: Set y directly and keep the bottom limit and both offset broadcasts in their expressions.
        int blockLeft = left >> 2;
        y = top >> 2;
        int blockRight = (right + 3) >> 2;
        xOffset = _mm_mul_ps(_mm_set1_ps(float(left & 3)), tileX);
        yOffset = _mm_mul_ps(_mm_set1_ps(float(top & 3)), tileY);
        offset = _mm_add_ps(yOffset, xOffset);
        firstX = blockLeft;
        lastX = blockRight - 1;
        x = blockLeft;
        count = (((bottom + 3) >> 2) - y) * (blockRight - firstX);
        edges = rowEdges = _mm_add_ps(_mm_add_ps(base, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(x)), stepX)),
                                      _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(y)), stepY));
    }

    void advance() {
        if (x == lastX) {
            x = firstX;
            ++y;
            rowEdges = _mm_add_ps(stepY, rowEdges);
            edges = rowEdges;
            offset = xOffset;
            yOffset = _mm_setzero_ps();
        } else {
            ++x;
            edges = _mm_add_ps(stepX, edges);
            offset = yOffset;
        }
    }
};

struct EdgeRasterizer {
    BlockRasterBuffer *destination;
    const BlockRasterBuffer *source;
    Vector4i pixels;
    __m128 base, dx, dy;
    // Q14: Inline the two larger scans with four scalar limits each to preserve the stack layout.
    __forceinline unsigned scanMedium(int left, int top, int right, int bottom) const;
    __forceinline unsigned scanLarge(int left, int top, int right, int bottom) const;
    // Q14: Keep the three corner calculations separate for operand order. The medium scan binds sign masks by
    // reference, the tile scan uses values, and the block scan tests Y first and updates X in place.
    void bounds(__m128 &nearest, __m128 &farthest, const __m128 &stepX, const __m128 &stepY) const {
        __m128 spanX = _mm_sub_ps(stepX, dx);
        __m128 spanY = _mm_sub_ps(stepY, dy);
        const __m128 &negX = _mm_cmplt_ps(dx, _mm_setzero_ps());
        const __m128 &negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
    void tileBounds(__m128 &nearest, __m128 &farthest, const BlockCursor &block) const {
        __m128 spanX = _mm_sub_ps(block.tileX, dx);
        __m128 spanY = _mm_sub_ps(block.tileY, dy);
        const __m128 negX = _mm_cmplt_ps(dx, _mm_setzero_ps());
        const __m128 negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
    void blockBounds(__m128 &nearest, __m128 &farthest, const BlockCursor &block) const {
        const __m128 negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        __m128 negX = dx;
        __m128 spanX = _mm_sub_ps(block.stepX, dx);
        __m128 spanY = _mm_sub_ps(block.stepY, dy);
        negX = _mm_cmplt_ps(negX, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
};

static inline const int &larger(const int &a, const int &b) {
    return a >= b ? a : b;
}
static inline const int &smaller(const int &a, const int &b) {
    return a <= b ? a : b;
}

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d) {
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

inline int cornerMask(const __m128 &edge, const __m128 &offset) {
    return _mm_movemask_ps(_mm_add_ps(edge, offset));
}

__forceinline unsigned EdgeRasterizer::scanLarge(int left, int top, int right, int bottom) const {
    BlockCursor block(left, top, right, bottom, base, dx, dy);
    __m128 blockMin, blockMax, tileMin, tileMax;
    blockBounds(blockMin, blockMax, block);
    tileBounds(tileMin, tileMax, block);
    unsigned changes = 0;
    int blockNear, blockFar;
    blockNear = cornerMask(block.edges, blockMin);
    blockFar = cornerMask(block.edges, blockMax);
    while (block.count) {
        --block.count;
        bool outside = blockNear != 15, inside = blockFar == 15;
        // Q14: Bind the two products to temporaries before moving to the next block.
        const int &tileLeft = block.x * 4, &tileTop = block.y * 4;
        __m128 at = _mm_add_ps(block.offset, block.edges);
        block.advance();
        blockNear = cornerMask(block.edges, blockMin);
        blockFar = cornerMask(block.edges, blockMax);
        if (outside)
            continue;
        int x0 = larger(left, tileLeft), y0 = larger(top, tileTop);
        int x1 = smaller(right, tileLeft + 4), y1 = smaller(bottom, tileTop + 4);
        if (inside) {
            // Fully covered blocks merge pairs of adjacent masks as words.
            int first = x0 >> 1, width = ((x1 + 1) >> 1) - first;
            int rows = y1 - y0;
            unsigned int *dst = destination->wordAt(first, y0);
            const unsigned int *src = source->wordAt(first, y0);
            int dstSkip = destination->width() - width, srcSkip = source->width() - width;
            while (rows--) {
                // Q14: The post-decrement test keeps the word count separate from the change bits.
                int n = width;
                while (n--) {
                    unsigned int old = *dst;
                    unsigned int value = *src++ | old;
                    changes |= value ^ old;
                    *dst++ = value;
                }
                dst += dstSkip;
                src += srcSkip;
            }
        } else {
            RasterCursor cursor(x0, y0, x1, y1, at, block.tileX, block.tileY, *destination, *source);
            // Q14: Start coverage before the mask here. The medium scan needs the opposite register order.
            unsigned coverage = 0, partial = 0, mask = 0;
            unsigned short *previous = cursor.dst;
            int nearMask, farMask;
            nearMask = cornerMask(cursor.edges, tileMin);
            farMask = cornerMask(cursor.edges, tileMax);
            while (cursor.count) {
                --cursor.count;
                // Advance the cursor before committing the previous tile.
                unsigned oldCoverage = coverage, oldMask = mask;
                coverage = *cursor.src;
                unsigned short *output = previous;
                previous = cursor.dst;
                __m128 sample = cursor.position();
                bool empty = nearMask != 15, full = farMask == 15;
                cursor.advance();
                nearMask = cornerMask(cursor.edges, tileMin);
                farMask = cornerMask(cursor.edges, tileMax);
                if (empty || !coverage) {
                    mask = 0;
                } else if (full) {
                    mask = 0xffff;
                } else {
                    // Q14: Expand all four edges in both partial-tile paths and pack the rows from high to low.
                    const __m128 adx = laneOf<0>(dx);
                    const __m128 aOrigin = laneOf<0>(sample);
                    const __m128 ady = laneOf<0>(dy);
                    const __m128 a0 = _mm_add_ps(_mm_mul_ps(adx, Umbra_RasterizerImpl_processTileBlocks_data), aOrigin);
                    const __m128 a1 = _mm_add_ps(a0, ady);
                    const __m128 a2 = _mm_add_ps(a1, ady);
                    const __m128 a3 = _mm_add_ps(a2, ady);
                    const __m128 bdx = laneOf<1>(dx);
                    const __m128 bOrigin = laneOf<1>(sample);
                    const __m128 bdy = laneOf<1>(dy);
                    const __m128 b0 = _mm_add_ps(_mm_mul_ps(bdx, Umbra_RasterizerImpl_processTileBlocks_data), bOrigin);
                    const __m128 b1 = _mm_add_ps(b0, bdy);
                    const __m128 b2 = _mm_add_ps(b1, bdy);
                    const __m128 b3 = _mm_add_ps(b2, bdy);
                    const __m128 cdx = laneOf<2>(dx);
                    const __m128 cOrigin = laneOf<2>(sample);
                    const __m128 cdy = laneOf<2>(dy);
                    const __m128 c0 = _mm_add_ps(_mm_mul_ps(cdx, Umbra_RasterizerImpl_processTileBlocks_data), cOrigin);
                    const __m128 c1 = _mm_add_ps(c0, cdy);
                    const __m128 c2 = _mm_add_ps(c1, cdy);
                    const __m128 c3 = _mm_add_ps(c2, cdy);
                    const __m128 ddx = laneOf<3>(dx);
                    const __m128 dOrigin = laneOf<3>(sample);
                    const __m128 ddy = laneOf<3>(dy);
                    const __m128 d0 = _mm_add_ps(_mm_mul_ps(ddx, Umbra_RasterizerImpl_processTileBlocks_data), dOrigin);
                    const __m128 d1 = _mm_add_ps(d0, ddy);
                    const __m128 d2 = _mm_add_ps(d1, ddy);
                    const __m128 d3 = _mm_add_ps(d2, ddy);
                    unsigned row0 = coveredRow(a0, b0, c0, d0);
                    unsigned row1 = coveredRow(a1, b1, c1, d1);
                    unsigned row2 = coveredRow(a2, b2, c2, d2);
                    unsigned row3 = coveredRow(a3, b3, c3, d3);
                    mask = (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
                }
                unsigned int old = *output, value = old | (oldMask & oldCoverage);
                *output = static_cast<unsigned short>(value);
                partial |= old ^ value;
            }
            unsigned int old = *previous, value = old | (coverage & mask);
            *previous = static_cast<unsigned short>(value);
            changes |= partial | (value ^ old);
        }
    }
    return changes;
}

__forceinline unsigned EdgeRasterizer::scanMedium(int left, int top, int right, int bottom) const {
    // Q14: Reuse the two step vectors for the corner bounds after the cursor copies them.
    // Broadcast both tile indices before forming the row origin.
    __m128 tileMin = _mm_mul_ps(dx, Umbra_RasterizerImpl_iterateTiles_data);
    __m128 tileMax = _mm_mul_ps(dy, Umbra_RasterizerImpl_iterateTiles_data);
    const __m128 x = _mm_cvtepi32_ps(_mm_set1_epi32(left));
    const __m128 y = _mm_cvtepi32_ps(_mm_set1_epi32(top));
    const __m128 rowEdges = _mm_add_ps(_mm_add_ps(base, _mm_mul_ps(x, tileMin)), _mm_mul_ps(y, tileMax));
    RasterCursor cursor(left, top, right, bottom, rowEdges, tileMin, tileMax, *destination, *source);
    bounds(tileMin, tileMax, cursor.stepX, cursor.stepY);
    // Q14: Save the output pointer first and initialize the mask before coverage.
    unsigned short *previous = cursor.dst;
    unsigned mask = 0, partial = 0, coverage = 0;
    int nearMask, farMask;
    nearMask = cornerMask(cursor.position(), tileMin);
    farMask = cornerMask(cursor.position(), tileMax);
    while (cursor.count) {
        --cursor.count;
        // Advance the cursor before committing the previous tile.
        unsigned oldCoverage = coverage, oldMask = mask;
        coverage = *cursor.src;
        unsigned short *output = previous;
        previous = cursor.dst;
        __m128 sample = cursor.position();
        bool empty = nearMask != 15, full = farMask == 15;
        cursor.advance();
        nearMask = cornerMask(cursor.position(), tileMin);
        farMask = cornerMask(cursor.position(), tileMax);
        if (empty || !coverage) {
            mask = 0;
        } else if (full) {
            mask = 0xffff;
        } else {
            const __m128 adx = laneOf<0>(dx);
            const __m128 aOrigin = laneOf<0>(sample);
            const __m128 ady = laneOf<0>(dy);
            const __m128 a0 = _mm_add_ps(_mm_mul_ps(adx, Umbra_RasterizerImpl_processTileBlocks_data), aOrigin);
            const __m128 a1 = _mm_add_ps(a0, ady);
            const __m128 a2 = _mm_add_ps(a1, ady);
            const __m128 a3 = _mm_add_ps(a2, ady);
            const __m128 bdx = laneOf<1>(dx);
            const __m128 bOrigin = laneOf<1>(sample);
            const __m128 bdy = laneOf<1>(dy);
            const __m128 b0 = _mm_add_ps(_mm_mul_ps(bdx, Umbra_RasterizerImpl_processTileBlocks_data), bOrigin);
            const __m128 b1 = _mm_add_ps(b0, bdy);
            const __m128 b2 = _mm_add_ps(b1, bdy);
            const __m128 b3 = _mm_add_ps(b2, bdy);
            const __m128 cdx = laneOf<2>(dx);
            const __m128 cOrigin = laneOf<2>(sample);
            const __m128 cdy = laneOf<2>(dy);
            const __m128 c0 = _mm_add_ps(_mm_mul_ps(cdx, Umbra_RasterizerImpl_processTileBlocks_data), cOrigin);
            const __m128 c1 = _mm_add_ps(c0, cdy);
            const __m128 c2 = _mm_add_ps(c1, cdy);
            const __m128 c3 = _mm_add_ps(c2, cdy);
            const __m128 ddx = laneOf<3>(dx);
            const __m128 dOrigin = laneOf<3>(sample);
            const __m128 ddy = laneOf<3>(dy);
            const __m128 d0 = _mm_add_ps(_mm_mul_ps(ddx, Umbra_RasterizerImpl_processTileBlocks_data), dOrigin);
            const __m128 d1 = _mm_add_ps(d0, ddy);
            const __m128 d2 = _mm_add_ps(d1, ddy);
            const __m128 d3 = _mm_add_ps(d2, ddy);
            unsigned row0 = coveredRow(a0, b0, c0, d0);
            unsigned row1 = coveredRow(a1, b1, c1, d1);
            unsigned row2 = coveredRow(a2, b2, c2, d2);
            unsigned row3 = coveredRow(a3, b3, c3, d3);
            mask = (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
        }
        unsigned int old = *output, value = old | (oldMask & oldCoverage);
        *output = static_cast<unsigned short>(value);
        partial |= old ^ value;
    }
    unsigned int old = *previous, value = old | (coverage & mask);
    *previous = static_cast<unsigned short>(value);
    return partial | (value ^ old);
}

class RasterOps {
public:
    static bool rasterizePortal(BlockRasterBuffer &, const Vector4i &, const VQuad &, const AxisNormals &,
                                const BlockRasterBuffer &);
};

// src: PDB 1.10.155 0x142923870
bool RasterOps::rasterizePortal(BlockRasterBuffer &destination, const Vector4i &pixels, const VQuad &vertices,
                                const AxisNormals &planes, const BlockRasterBuffer &source) {
    EdgeRasterizer raster;
    raster.destination = &destination;
    raster.source = &source;
    raster.pixels.left = pixels.left;
    raster.pixels.top = pixels.top;
    raster.pixels.right = pixels.right;
    raster.pixels.bottom = pixels.bottom;
    // Q14: Stage the vertex loads in Y, Z, X order and the planes in Y, X, Z order.
    // Interleave the next-vertex shuffles and the masked translations to keep the same live ranges.
    const __m128 translation = vertices.extrusion;
    __m128 y = vertices.y;
    __m128 z = vertices.w;
    __m128 x = vertices.x;
    const __m128 planeY = planes.y;
    const __m128 planeX = planes.x;
    const __m128 planeZ = planes.w;
    const __m128 dot = _mm_add_ps(_mm_add_ps(_mm_mul_ps(planeZ, z), _mm_mul_ps(planeY, y)), _mm_mul_ps(planeX, x));
    __m128 ny = _mm_shuffle_ps(y, y, 0x39);
    __m128 nx = _mm_shuffle_ps(x, x, 0x39);
    __m128 moveX = laneOf<0>(translation);
    __m128 nz = _mm_shuffle_ps(z, z, 0x39);
    const __m128 facing = _mm_cmpgt_ps(dot, _mm_setzero_ps());
    __m128 moveY = laneOf<1>(translation);
    __m128 moveZ = laneOf<3>(translation);
    moveX = _mm_and_ps(moveX, facing);
    moveY = _mm_and_ps(moveY, facing);
    moveZ = _mm_and_ps(moveZ, facing);
    x = _mm_add_ps(x, moveX);
    nx = _mm_add_ps(nx, moveX);
    ny = _mm_add_ps(ny, moveY);
    y = _mm_add_ps(y, moveY);
    z = _mm_add_ps(z, moveZ);
    nz = _mm_add_ps(nz, moveZ);
    // Q14: Write both gradients before scaling them in place, then apply each origin adjustment separately.
    raster.dx = _mm_sub_ps(_mm_mul_ps(y, nz), _mm_mul_ps(z, ny));
    raster.dy = _mm_sub_ps(_mm_mul_ps(z, nx), _mm_mul_ps(x, nz));
    raster.base = _mm_sub_ps(_mm_mul_ps(x, ny), _mm_mul_ps(y, nx));
    raster.dx = _mm_mul_ps(raster.dx, Umbra_RasterizerImpl_edgeSetup_data_3);
    raster.dy = _mm_mul_ps(raster.dy, Umbra_RasterizerImpl_edgeSetup_data_3);
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(raster.dx, Umbra_RasterizerImpl_edgeSetup_data_2));
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(raster.dy, Umbra_RasterizerImpl_edgeSetup_data_2));
    const __m128 magnitude = _mm_add_ps(_mm_andnot_ps(_mm_castsi128_ps(xmm_80000000800000008000000080000000), raster.dx),
                                        _mm_andnot_ps(_mm_castsi128_ps(xmm_80000000800000008000000080000000), raster.dy));
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(_mm_max_ps(magnitude, Umbra_RasterizerImpl_edgeSetup_data_4), Umbra_RasterizerImpl_edgeSetup_data));

    Vector4i tiles = {raster.pixels.left >> 2, raster.pixels.top >> 2, (raster.pixels.right + 3) >> 2,
                      (raster.pixels.bottom + 3) >> 2};
    const int width = tiles.right - tiles.left, height = tiles.bottom - tiles.top;
    const int area = width * height;
    unsigned changedBits;
    if (area > 10 && width != 1 && height != 1) {
        if (area <= 40) {
            changedBits = raster.scanMedium(tiles.left, tiles.top, tiles.right, tiles.bottom);
        } else {
            changedBits = raster.scanLarge(tiles.left, tiles.top, tiles.right, tiles.bottom);
        }
    } else {
        const int left = tiles.left;
        const int top = tiles.top;
        const int right = tiles.right;
        const int bottom = tiles.bottom;
        // Q14: Bind both steps by reference for the spill reload order. Keep the first tile separate
        // and let the compiler share the lane products with the following tiles.
        const __m128 &stepX = _mm_mul_ps(raster.dx, Umbra_RasterizerImpl_iterateTiles_data);
        const __m128 &stepY = _mm_mul_ps(raster.dy, Umbra_RasterizerImpl_iterateTiles_data);
        const __m128 rowEdges =
            _mm_add_ps(_mm_add_ps(raster.base, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(left)), stepX)),
                       _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(top)), stepY));
        RasterCursor cursor(left, top, right, bottom, rowEdges, stepX, stepY, *raster.destination, *raster.source);
        unsigned changed = 0;
        // Sample four pixel rows against all four edges of the first tile.
        unsigned mask;
        {
            const __m128 position = cursor.edges;
            const __m128 slopeX = raster.dx;
            const __m128 slopeY = raster.dy;
            const __m128 aBase = laneOf<0>(position);
            const __m128 aX = laneOf<0>(slopeX);
            const __m128 aY = laneOf<0>(slopeY);
            const __m128 a = _mm_add_ps(_mm_mul_ps(aX, Umbra_RasterizerImpl_processTileBlocks_data), aBase);
            const __m128 a1 = _mm_add_ps(a, aY);
            const __m128 a2 = _mm_add_ps(a1, aY);
            const __m128 a3 = _mm_add_ps(a2, aY);
            const __m128 bBase = laneOf<1>(position);
            const __m128 bX = laneOf<1>(slopeX);
            const __m128 bY = laneOf<1>(slopeY);
            const __m128 b = _mm_add_ps(_mm_mul_ps(bX, Umbra_RasterizerImpl_processTileBlocks_data), bBase);
            const __m128 b1 = _mm_add_ps(b, bY);
            const __m128 b2 = _mm_add_ps(b1, bY);
            const __m128 b3 = _mm_add_ps(b2, bY);
            const __m128 cBase = laneOf<2>(position);
            const __m128 cX = laneOf<2>(slopeX);
            const __m128 cY = laneOf<2>(slopeY);
            const __m128 c = _mm_add_ps(_mm_mul_ps(cX, Umbra_RasterizerImpl_processTileBlocks_data), cBase);
            const __m128 c1 = _mm_add_ps(c, cY);
            const __m128 c2 = _mm_add_ps(c1, cY);
            const __m128 c3 = _mm_add_ps(c2, cY);
            const __m128 dBase = laneOf<3>(position);
            const __m128 dX = laneOf<3>(slopeX);
            const __m128 dY = laneOf<3>(slopeY);
            const __m128 d = _mm_add_ps(_mm_mul_ps(dX, Umbra_RasterizerImpl_processTileBlocks_data), dBase);
            const __m128 d1 = _mm_add_ps(d, dY);
            const __m128 d2 = _mm_add_ps(d1, dY);
            const __m128 d3 = _mm_add_ps(d2, dY);
            const unsigned row0 = coveredRow(a, b, c, d);
            const unsigned row1 = coveredRow(a1, b1, c1, d1);
            const unsigned row2 = coveredRow(a2, b2, c2, d2);
            const unsigned row3 = coveredRow(a3, b3, c3, d3);
            mask = ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
        }
        if (--cursor.count) {
            do {
                --cursor.count;
                const unsigned incoming = *cursor.src;
                const unsigned coverage = mask;
                unsigned short *prior = cursor.dst;
                // Prepare the next tile before merging the saved source and coverage.
                cursor.advance();
                const __m128 aBase = laneOf<0>(cursor.edges);
                const __m128 aX = laneOf<0>(raster.dx);
                const __m128 aY = laneOf<0>(raster.dy);
                const __m128 a = _mm_add_ps(_mm_mul_ps(aX, Umbra_RasterizerImpl_processTileBlocks_data), aBase);
                const __m128 a1 = _mm_add_ps(a, aY);
                const __m128 a2 = _mm_add_ps(a1, aY);
                const __m128 a3 = _mm_add_ps(a2, aY);
                const __m128 bBase = laneOf<1>(cursor.edges);
                const __m128 bX = laneOf<1>(raster.dx);
                const __m128 bY = laneOf<1>(raster.dy);
                const __m128 b = _mm_add_ps(_mm_mul_ps(bX, Umbra_RasterizerImpl_processTileBlocks_data), bBase);
                const __m128 b1 = _mm_add_ps(b, bY);
                const __m128 b2 = _mm_add_ps(b1, bY);
                const __m128 b3 = _mm_add_ps(b2, bY);
                const __m128 cBase = laneOf<2>(cursor.edges);
                const __m128 cX = laneOf<2>(raster.dx);
                const __m128 cY = laneOf<2>(raster.dy);
                const __m128 c = _mm_add_ps(_mm_mul_ps(cX, Umbra_RasterizerImpl_processTileBlocks_data), cBase);
                const __m128 c1 = _mm_add_ps(c, cY);
                const __m128 c2 = _mm_add_ps(c1, cY);
                const __m128 c3 = _mm_add_ps(c2, cY);
                const __m128 dBase = laneOf<3>(cursor.edges);
                const __m128 dX = laneOf<3>(raster.dx);
                const __m128 dY = laneOf<3>(raster.dy);
                const __m128 d = _mm_add_ps(_mm_mul_ps(dX, Umbra_RasterizerImpl_processTileBlocks_data), dBase);
                const __m128 d1 = _mm_add_ps(d, dY);
                const __m128 d2 = _mm_add_ps(d1, dY);
                const __m128 d3 = _mm_add_ps(d2, dY);
                const unsigned row0 = coveredRow(a, b, c, d);
                const unsigned row1 = coveredRow(a1, b1, c1, d1);
                const unsigned row2 = coveredRow(a2, b2, c2, d2);
                const unsigned row3 = coveredRow(a3, b3, c3, d3);
                mask = ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
                const unsigned previous = *prior;
                const unsigned covered = coverage & incoming;
                const unsigned combined = covered | previous;
                *prior = static_cast<unsigned short>(combined);
                changed |= combined ^ previous;
            } while (cursor.count);
        }
        const unsigned incoming = *cursor.src;
        unsigned short *prior = cursor.dst;
        const unsigned coverage = mask;
        const unsigned previous = *prior;
        const unsigned covered = coverage & incoming;
        const unsigned combined = covered | previous;
        *prior = static_cast<unsigned short>(combined);
        changed |= combined ^ previous;
        changedBits = changed;
    }
    return changedBits != 0;
}
}
}   // namespace ns_Umbra_RasterOps_rasterizePortal

// @f4 0x142924990
// src: Reasoned names from the packed grid bounds and row addressing.
struct PackedGrid
{
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint16_t* words;
};

struct GridRect
{
    int left;
    int top;
    int right;
    int bottom;
};

extern "C" const uint32_t Umbra_RasterOps_rasterizeQuad_data[4];
extern "C" const uint32_t Umbra_RasterOps_rasterizeQuad_data_2[4];
extern "C" const uint32_t Umbra_RasterOps_rasterizeQuad_data_3[4];
extern "C" const uint32_t Umbra_RasterOps_rasterizeQuad_data_4[4];

// src: Reasoned from the masked union of the two grids.
bool Umbra_RasterOps_rasterizeQuad(PackedGrid* destination, const GridRect& rect, const PackedGrid* source)
{
    const int left = rect.left >> 2;
    const int top = rect.top >> 2;
    const int right = (rect.right + 3) >> 2;
    const int bottom = (rect.bottom + 3) >> 2;
    const uint32_t leftMask = Umbra_RasterOps_rasterizeQuad_data[rect.left & 3];
    const uint32_t rightMask = Umbra_RasterOps_rasterizeQuad_data_2[rect.right & 3];
    const uint32_t bottomMask = Umbra_RasterOps_rasterizeQuad_data_4[rect.bottom & 3];
    const uint32_t topMask = Umbra_RasterOps_rasterizeQuad_data_3[rect.top & 3];

    uint32_t changed = 0;
    for (int row = top; row < bottom; ++row)
    {
        const uint16_t* sourceWord =
            source->words + (left + 2 * ((row - source->top) * (source->right - source->left) - source->left));
        uint16_t* destinationWord =
            destination->words +
            (left + 2 * ((row - destination->top) * (destination->right - destination->left) - destination->left));

        uint32_t rowMask = 0xffff;
        if (row == top)
            rowMask = static_cast<uint16_t>(topMask);
        if (row == bottom - 1)
            rowMask &= bottomMask;

        uint32_t columnMask = rowMask & leftMask;
        int remaining = right - left;
        while (remaining-- != 0)
        {
            const uint32_t oldBits = *destinationWord;
            const uint32_t sourceBits = *sourceWord++;
            const uint32_t endMask = rightMask | (-remaining >> 31);
            const uint32_t newBits = oldBits | (sourceBits & endMask & columnMask);
            changed |= newBits ^ oldBits;
            *destinationWord++ = static_cast<uint16_t>(newBits);
            columnMask = rowMask;
        }
    }
    return changed != 0;
}

// @f4 0x142924fb0
namespace ns_Umbra_RasterOps_testRectAny {
struct GridCellMap
{
    uint8_t minX;
    uint8_t minY;
    uint8_t maxX;
    uint8_t maxY;
    uint32_t reserved;
    uint32_t* cells;
};

struct CellRegion
{
    int32_t minX;
    int32_t minY;
    int32_t maxX;
    int32_t maxY;
};

extern const uint32_t lambda_1472f570_operator_call_helper[];

static inline int32_t GetWidth(const GridCellMap* grid) { return grid->maxX - grid->minX; }

bool Umbra_RasterOps_testRectAny(GridCellMap* grid, const CellRegion* region)
{
    const uint32_t* tables = lambda_1472f570_operator_call_helper;
    int32_t minX = region->minX;
    int32_t maxX = region->maxX;
    int32_t minY = region->minY;
    int32_t maxY = region->maxY;
    int32_t wordMin = minX >> 3;
    int32_t rowMin = minY >> 2;
    int32_t wordMax = (maxX + 7) >> 3;
    int32_t rowMax = (maxY + 3) >> 2;
    uint32_t leftMask = tables[0x30a1a90 / 4 + (minX & 7)];
    uint32_t rightMask = tables[0x30a1ab0 / 4 + (maxX & 7)];
    uint32_t bottomMask = tables[0x30a1ae0 / 4 + (maxY & 3)];

    int32_t width = GetWidth(grid);
    int32_t rowOffset = rowMin - grid->minY;
    uint32_t* ptr = grid->cells + (rowOffset * width + wordMin - grid->minX);
    wordMax -= wordMin;
    rowMax -= rowMin;
    uint32_t topMask = tables[0x30a1ad0 / 4 + (minY & 3)];
    int32_t stride = width - wordMax;

    uint32_t result = 0;
    --rowMax;
    if (rowMax != 0)
    {
        do
        {
            if (result != 0)
                break;
            int32_t count = wordMax - 1;
            uint32_t mask = topMask & leftMask;
            if (count != 0)
            {
                do
                {
                    uint32_t value = *ptr++;
                    result |= value & mask;
                    mask = topMask;
                } while (--count != 0);
            }
            uint32_t value = *ptr;
            result |= value & mask & rightMask;
            topMask = 0xffffffff;
            ptr += stride;
            ++ptr;
        } while (--rowMax != 0);
    }

    topMask &= bottomMask;
    int32_t count = wordMax - 1;
    uint32_t mask = topMask & leftMask;
    if (count != 0)
    {
        do
        {
            uint32_t value = *ptr++;
            result |= value & mask;
            mask = topMask;
        } while (--count != 0);
    }
    uint32_t value = *ptr;
    result |= value & mask & rightMask;
    return result != 0;
}
}   // namespace ns_Umbra_RasterOps_testRectAny

// @f4 0x142925110
namespace ns_Umbra_RasterOps_testRectAny_DepthBuffer {
struct CoverageBuffer {
    unsigned char firstX, firstY, endX, endY;
    const unsigned short* masks;
};

struct PixelRectangle {
    int left, top, right, bottom;
};

struct DepthTileCursor;

struct DepthBuffer {
    const void* owner;
    const unsigned char* samples;
    DepthTileCursor begin(const PixelRectangle& tiles) const;
};

extern const unsigned Umbra_RasterOps_testRectAny_data[4], Umbra_RasterOps_testRectAny_data_2[4];
extern const unsigned Umbra_RasterOps_testRectAny_data_3[4], Umbra_RasterOps_testRectAny_data_4[4];

struct DepthTileCursor {
    const unsigned char* row;
    const unsigned char* end;
    const unsigned char* block;
    int xOffset;
    int last;
    int blocksLeft;
    void advance() {
        if (blocksLeft == 0) {
            const unsigned char *next = row + 1024;
            if (next < end) {
                block = next + xOffset;
                blocksLeft = last;
            }
            row = next;
        } else {
            block += 64;
            --blocksLeft;
        }
    }
};

inline DepthTileCursor DepthBuffer::begin(const PixelRectangle& tiles) const {
    DepthTileCursor cursor;
    const unsigned char* firstRow = samples + tiles.top * 1024;
    cursor.row = firstRow;
    cursor.end = firstRow + (tiles.bottom - tiles.top) * 1024;
    cursor.last = (tiles.right - tiles.left) - 1;
    cursor.xOffset = tiles.left * 64;
    cursor.block = firstRow + cursor.xOffset;
    cursor.blocksLeft = cursor.last;
    return cursor;
}

bool Umbra_RasterOps_testRectAny_DepthBuffer(const CoverageBuffer& coverage, const PixelRectangle& rect,
                   const DepthBuffer& depth, float threshold) {
    const int left = rect.left;
    const int right = rect.right;
    const int top = rect.top;
    const int bottom = rect.bottom;
    const __m128 test = _mm_set1_ps(threshold);
    PixelRectangle tiles;
    tiles.left = left >> 2;
    tiles.top = top >> 2;
    tiles.bottom = (bottom + 3) >> 2;
    tiles.right = (right + 3) >> 2;
    const unsigned leftMask = Umbra_RasterOps_testRectAny_data[left & 3];
    const unsigned rightMask = Umbra_RasterOps_testRectAny_data_2[right & 3];
    const unsigned topMask = Umbra_RasterOps_testRectAny_data_3[top & 3];
    const unsigned bottomMask = Umbra_RasterOps_testRectAny_data_4[bottom & 3];
    DepthTileCursor cursor = depth.begin(tiles);
    for (int y = tiles.top; y < tiles.bottom; ++y) {
        unsigned visible = 0;
        const int maskStride = coverage.endX - coverage.firstX;
        const unsigned short* masks = coverage.masks + (tiles.left +
            2 * ((y - coverage.firstY) * maskStride - coverage.firstX));
        unsigned rowMask = 0xffff;
        if (y == tiles.top)
            rowMask &= topMask;
        if (y == tiles.bottom - 1)
            rowMask &= bottomMask;
        unsigned tileMask = rowMask & leftMask;
        int remaining = (tiles.right - tiles.left);
        while (remaining) {
            --remaining;
            const unsigned pixels = *masks++ & tileMask & (((-remaining) >> 31) | rightMask);
            const __m128* rows = reinterpret_cast<const __m128*>(cursor.block);
            int passing = _mm_movemask_ps(_mm_cmple_ps(test, rows[3]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[2]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[1]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[0]));
            visible |= passing & pixels;
            tileMask = rowMask;
            cursor.advance();
        }
        if (visible)
            return true;
    }
    return false;
}
}   // namespace ns_Umbra_RasterOps_testRectAny_DepthBuffer

// @f4 0x142925500
namespace ns_Umbra_RasterOps_updateDepthBuffer {
// The class names and method signature come from the 1.10.155 symbols.
// We named the fields, parameters, locals, helpers, DepthSpan, BlockColumns
// and WideTileCursor.
// Each 32-bit coverage word describes one 8x4 tile.
namespace Umbra {
class BlockRasterBuffer {
public:
    unsigned char firstX, firstY, endX, endY;
    const __m128i* masks;
};

class DepthBuffer {
public:
    const void* owner;
    char* samples;
    float maxDepth;
};

// The first row of the rectangle and the row past its end.
struct DepthSpan {
    static const int rowBytes = 1024;
    char* start;
    char* limit;

    DepthSpan(char* samples, int top, int bottom) {
        start = samples + top * rowBytes;
        limit = start + (bottom - top) * rowBytes;
    }
};

// Horizontal range in 4x4 blocks. The offset to the first block is in bytes.
struct BlockColumns {
    static const int blockBytes = 4 * 4 * sizeof(float);
    int offset;
    int width;

    // Q14: Compute the byte offset before the width.
    BlockColumns(int left, int right) {
        offset = left * blockBytes;
        width = right - left;
    }
};

// Each step covers 128 bytes. A row of eight tiles occupies 1024 bytes.
struct WideTileCursor {
    DepthBuffer* buffer;
    int index;
    char* row;
    char* end;
    int xOffset;
    int last;
    char* block;
    int blocksLeft;

    WideTileCursor(DepthBuffer& depth, const DepthSpan& span, int left, int right) {
        buffer = &depth;
        index = 0;
        row = span.start;
        begin(BlockColumns(left, right), span.limit);
    }

    // Q14: Store the byte offset, then the row limit. Set both counts after the block.
    void begin(const BlockColumns& columns, char* limit) {
        xOffset = columns.offset;
        end = limit;
        const int lastPair = columns.width / 2 - 1;
        block = row + columns.offset;
        blocksLeft = last = lastPair;
    }

    float* samples() const { return reinterpret_cast<float*>(block); }
    __m128* rows() const { return reinterpret_cast<__m128*>(block); }

    void advance() {
        if (blocksLeft == 0) {
            row += DepthSpan::rowBytes;
            if (row < end) {
                block = row + xOffset;
                blocksLeft = last;
            }
        } else {
            block += 2 * BlockColumns::blockBytes;
            --blocksLeft;
        }
    }
};

static inline int anyBitSet(__m128i value) {
    return _mm_movemask_epi8(_mm_cmpeq_epi32(_mm_setzero_si128(), value)) != 0xffff;
}

static inline __m128i invert(__m128i value) {
    return _mm_andnot_si128(value, _mm_set1_epi32(-1));
}

// Q14: Write the eight vectors explicitly and walk the rows for full-tile maxima.
static inline void fillTile(__m128* rows, __m128 depth) {
    rows[0] = depth;
    rows[1] = depth;
    rows[2] = depth;
    rows[3] = depth;
    rows[4] = depth;
    rows[5] = depth;
    rows[6] = depth;
    rows[7] = depth;
}

static inline void raiseTile(__m128* rows, __m128 depth) {
    __m128* row = rows;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
}

// Q14: Shift the literal lane bits by four per vector, including a shift of zero.
static inline __m128 coveredDepth(__m128i pixels, int row, __m128 depth) {
    const __m128i bits = _mm_slli_epi32(_mm_setr_epi32(1, 2, 4, 8), row * 4);
    return _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(bits, pixels), _mm_setzero_si128())), depth);
}

// Q14: Force the masked tile helper inline and specialize the eight rows. Use aligned loads before masking and aligned stores.
template <int I>
static inline void raiseRow(float* rows, __m128i pixels, __m128 depth) {
    float* dst = rows + I * 4;
    const __m128 current = _mm_load_ps(dst);
    _mm_store_ps(dst, _mm_max_ps(current, coveredDepth(pixels, I, depth)));
}

static __forceinline void raiseCovered(float* rows, __m128i pixels, __m128 depth) {
    raiseRow<0>(rows, pixels, depth);
    raiseRow<1>(rows, pixels, depth);
    raiseRow<2>(rows, pixels, depth);
    raiseRow<3>(rows, pixels, depth);
    raiseRow<4>(rows, pixels, depth);
    raiseRow<5>(rows, pixels, depth);
    raiseRow<6>(rows, pixels, depth);
    raiseRow<7>(rows, pixels, depth);
}

class RasterOps {
public:
    static void updateDepthBuffer(const BlockRasterBuffer& coverage, DepthBuffer& depth, float occluderDepth);
};

// src: PDB 1.10.155 0x142925500
void RasterOps::updateDepthBuffer(const BlockRasterBuffer& coverageBuffer, DepthBuffer& depthBuffer, float occluderDepth) {
    // Q14: Reach both buffers through reference wrappers.
    std::reference_wrapper<DepthBuffer> depthRef(depthBuffer);
    std::reference_wrapper<const BlockRasterBuffer> coverageRef(coverageBuffer);
    const BlockRasterBuffer& coverage = coverageRef;
    DepthBuffer& depth = depthRef;

    // Q14: Read top, right, left and bottom.
    const int top = coverage.firstY;
    int right = coverage.endX;
    int left = coverage.firstX;
    const int bottom = coverage.endY;
    const __m128 depthVector = _mm_set1_ps(occluderDepth);
    int count = (right - left) * (bottom - top);

    // Q14: Select the maximum by address from a local copy of the input. Keep the old depth on ties
    // and read the mask pointer before storing the maximum.
    const float input = occluderDepth;
    const float oldDepth = depth.maxDepth;
    const float* maximum = &std::cref(input).get();
    if (oldDepth >= input)
        maximum = &depth.maxDepth;
    const __m128i* masks = coverage.masks;
    depth.maxDepth = *maximum;
    const bool behindAll = occluderDepth >= oldDepth;

    // Q14: Form the row span, then convert the tile columns to 4x4 blocks in place.
    const DepthSpan span(depth.samples, top, bottom);
    left <<= 1;
    right <<= 1;
    WideTileCursor it(depth, span, left, right);

    // Q14: Use a reference wrapper to keep one addressable cursor across all paths.
    std::reference_wrapper<WideTileCursor> cursor(it);

    __m128i mask = *masks;
    int anySet = anyBitSet(mask);
    int anyClear = anyBitSet(invert(mask));

    // Q14: Advance before loading the next four masks and spell out each tile update.
    // The caller must provide a readable vector after the last complete group.
    while (count >= 4) {
        const int full = !anyClear;
        const int empty = !anySet;
        ++masks;
        const __m128i next = *masks;
        anySet = anyBitSet(next);
        anyClear = anyBitSet(invert(next));
        if (full) {
            if (behindAll) {
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
            } else {
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
            }
        } else if (empty) {
            for (int i = 0; i < 4; ++i)
                cursor.get().advance();
        } else {
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xaa), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xff), depthVector);
            cursor.get().advance();
        }
        mask = next;
        count -= 4;
    }

    // Q14: Skip the remainder switch for complete groups.
    if (count) {
        switch (count) {
        case 3:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xaa), depthVector);
            break;
        case 2:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            break;
        case 1:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            break;
        }
    }
}

}
}   // namespace ns_Umbra_RasterOps_updateDepthBuffer

// @f4 0x1429265c0
namespace ns_Umbra_RasterOps_updateDepthBufferReference {
namespace Umbra {

inline const float &greaterDepth(const float &a, const float &b) { return a >= b ? a : b; }

struct BlockRasterBuffer {
    unsigned char firstX, firstY, endX, endY;
    const unsigned short *masks;
};

struct PixelRectangle {
    int left, top, right, bottom;
};

struct DepthTileCursor;

struct DepthBuffer {
    const void *owner;
    unsigned char *samples;
    float maximum;
    void raiseMaximum(float value);
    DepthTileCursor begin(const PixelRectangle &tiles) const;
};

struct DepthTileCursor {
    unsigned char *row;
    unsigned char *end;
    unsigned char *block;
    int xOffset;
    int last;
    int blocksLeft;
    void advance() {
        if (!blocksLeft) {
            if ((row += 1024) < end) {
                block = row + xOffset;
                blocksLeft = last;
            }
            return;
        }
        block += 64;
        --blocksLeft;
    }
};

inline DepthTileCursor DepthBuffer::begin(const PixelRectangle &tiles) const {
    DepthTileCursor cursor;
    unsigned char *firstRow = samples + tiles.top * 1024;
    cursor.row = firstRow;
    cursor.end = firstRow + (tiles.bottom - tiles.top) * 1024;
    cursor.xOffset = tiles.left * 64;
    cursor.block = firstRow + cursor.xOffset;
    cursor.last = (tiles.right - tiles.left) - 1;
    cursor.blocksLeft = cursor.last;
    return cursor;
}

inline void DepthBuffer::raiseMaximum(float value) { maximum = greaterDepth(maximum, value); }

namespace RasterOps {
    // src: PDB 1.10.155
    void updateDepthBufferReference(const BlockRasterBuffer &coverage, DepthBuffer &depth, float value) {
        const BlockRasterBuffer &buf = coverage;
        if ((buf.endX - buf.firstX) * (buf.endY - buf.firstY) == 0)
            return;
        PixelRectangle tiles = {buf.firstX * 2, buf.firstY, buf.endX * 2, buf.endY};
        depth.raiseMaximum(value);
        DepthTileCursor cursor = depth.begin(tiles);
        const int top = tiles.top, bottom = tiles.bottom, left = tiles.left, right = tiles.right;
        for (int y = top; y < bottom; ++y) {
            for (int x = left; x < right; ++x) {
                const unsigned mask = buf.masks[x + 2 * ((y - buf.firstY) * (buf.endX - buf.firstX) - buf.firstX)];
                float *pixels = reinterpret_cast<float *>(cursor.block);
                for (int bit = 0; bit < 16; ++bit) {
                    if (mask & (1u << bit))
                        pixels[bit] = greaterDepth(pixels[bit], value);
                }
                cursor.advance();
            }
        }
    }
}

}
}   // namespace ns_Umbra_RasterOps_updateDepthBufferReference
