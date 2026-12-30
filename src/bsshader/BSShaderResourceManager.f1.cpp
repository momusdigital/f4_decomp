// Functions of bsshader/BSShaderResourceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x1428ec390
// src: reasoned from the indexed 9-dword table and six sentinel tests in the target.
typedef struct {
    char pad00[0x38];
    unsigned int entryOffset;
} Owner;
typedef struct { unsigned int a[9]; } E;
extern "C" unsigned int Umbra_RuntimeTomeGenerator_outputExternalPortals_helper(Owner* self, int index) {
    unsigned int* base = (unsigned int*)((char*)self + self->entryOffset);
    E ev;
    memcpy(&ev, base + (size_t)index*9, sizeof(ev));
    unsigned int* e = ev.a;
    unsigned int r = 0;
    r |= ((int)((e[6] >> 16) - 1) >> 31) & 1;
    r |= ((int)((e[7] >> 16) - 1) >> 31) & 0x10;
    r |= ((int)(0xfffeu - (e[8] >> 16)) >> 31) & 8;
    r |= ((int)(0xfffeu - (unsigned short)e[7]) >> 31) & 2;
    r |= ((int)(0xfffeu - (unsigned short)e[8]) >> 31) & 0x20;
    r |= ((int)((unsigned short)e[6] - 1) >> 31) & 4;
    return r;
}
