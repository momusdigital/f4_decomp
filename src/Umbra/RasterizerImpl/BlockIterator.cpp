// Functions of Umbra/RasterizerImpl/BlockIterator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x14291fa60
typedef struct {
    void* p0;
    void* p8;
    __m128 v10;
    __m128 v20;
    __m128 v30;
    __m128 v40;
    int v50;
    int v54;
    int v58;
    int v5c;
    int v60;
} Result;

typedef struct {
    unsigned char c0;
    unsigned char c1;
    unsigned char c2;
    unsigned char pad[5];
    void* base;
} Coord;

// src: reasoned
Result* Umbra_RasterizerImpl_BlockIterator_ctor(Result* out, int base, int x, int y, int z,
                      __m128 const* p1, __m128 const* p2, __m128 const* p3,
                      Coord const* a, Coord const* b)
{
    out->v20 = *p1;
    out->v10 = *p1;
    int dy = y - base;
    out->v30 = *p2;
    out->v40 = *p3;
    out->v50 = dy;

    int c = (x - a->c1) * (a->c2 - a->c0) - a->c0;
    int idx = base + c * 2;
    out->p0 = (char*)a->base + (long long)idx * 2;

    c = (x - b->c1) * (b->c2 - b->c0) - b->c0;
    idx = base + c * 2;
    out->p8 = (char*)b->base + (long long)idx * 2;

    out->v58 = (a->c2 - a->c0) * 2 - dy + 1;
    out->v5c = (b->c2 - b->c0) * 2 - dy + 1;
    out->v60 = (z - x) * dy;
    out->v50 = dy - 1;
    out->v54 = dy - 1;
    int t = out->v50; out->v50 = out->v54; out->v54 = t;
    return out;
}
