// Functions of Umbra/ObjectDistanceParams in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <math.h>
#include <cmath>
#include "NiPoint3.h"

// @f4 0x1428a9140
// src: reasoned name — copies a six-word record, align4-ing both pointers.
int* Umbra_ObjectDistanceParams_operator_assign(int* dst, int* src) {
    int* d = nullptr;
    const int* s = !src ? nullptr : (const int*)(((uintptr_t)src + 3) & ~(uintptr_t)3);
    if (dst) d = (int*)(((uintptr_t)dst + 3) & ~(uintptr_t)3);
    for (int i = 0; i < 6; ++i) d[i] = s[i];
    return dst;
}

// @f4 0x1428b86a0
inline float* AlignParameters(void* storage)
{
    if (!storage)
        return 0;
    const uintptr_t alignment = sizeof(float);
    const uintptr_t address = reinterpret_cast<uintptr_t>(storage);
    return reinterpret_cast<float*>((address + alignment - 1) & ~(alignment - 1));
}

void Umbra_ObjectDistanceParams_setMinRelativeContribution(void* storage, float value)
{
    AlignParameters(storage)[5] = value;
}
