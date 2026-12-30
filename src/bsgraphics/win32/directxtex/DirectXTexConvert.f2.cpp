// Functions of bsgraphics/win32/directxtex/DirectXTexConvert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>
#include <algorithm>

// @f4 0x141d44bb0  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:1640
extern "C" const float g_fEncodeGamma22[257];

// src: PC_PDB_2019 0x141d44bb0
namespace DirectX
{
__m128 _TableEncodeGamma22(const __m128& v)
{
    float f[4];
    _mm_storeu_ps(f, v);

    for (int i = 0; i < 4; ++i)
    {
        float x = sqrtf(f[i]) * 254.0f;
        unsigned int tmp = static_cast<unsigned int>(x);
        unsigned int i2 = std::min(tmp, 254u);
        f[i] = g_fEncodeGamma22[i2] + (g_fEncodeGamma22[i2 + 1] - g_fEncodeGamma22[i2]) * (x - static_cast<float>(i2));
    }

    return _mm_loadu_ps(f);
}
}
