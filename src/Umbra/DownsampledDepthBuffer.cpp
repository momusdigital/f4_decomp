// Functions of Umbra/DownsampledDepthBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>

// @f4 0x1428a7370
struct DepthSurface {
    char surfaceState[0x590];
    float* depth;
    float sample(int x, int y) const {
        // Each tile stores four rows of four contiguous depths.
        return depth[((((__int64)y >> 2) * 16 + ((__int64)x >> 2)) * 4
                      + ((__int64)y & 3)) * 4 + ((__int64)x & 3)];
    }
};

struct TileDepths {
    float maximum[16][16];
};

TileDepths Umbra_DownsampledDepthBuffer_ctor(void*, void*, void*, const DepthSurface* surface)
{
    TileDepths result;

    for (int tileRow = 0; tileRow < 16; ++tileRow) {

        const int startY = tileRow * 4;
        for (int tileColumn = 0; tileColumn < 16; ++tileColumn) {
            float maximum = 0.0f;
            for (int y = startY; y < tileRow * 4 + 4; ++y) {
                for (int x = tileColumn * 4; x < tileColumn * 4 + 4; ++x) {
                    float value = surface->sample(x, y);
                    if (value != 1.0f && value > maximum)
                        maximum = value;
                }
            }
            result.maximum[tileRow][tileColumn] = maximum;
        }
    }
    return result;
}
