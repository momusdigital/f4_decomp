// Functions of bsgraphics/win32/directxtex/DirectXTexConvert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>

// @f4 0x141d44d50  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:1704
// Scale applied to the squared component before the table lookup.
extern float real_437e0000;
// Lookup table of 256 values, linearly interpolated.
extern float g_fDecodeGamma22[];

// Maps each of the four components through the lookup table, indexed by the scaled square of
// the component and linearly interpolated between neighbouring entries.
__m128 DirectX_TableDecodeGamma22(const float* v)
{
    float f[4];
    _mm_storeu_ps(f, _mm_loadu_ps(v));
    for (int i = 0; i < 4; ++i) {
        float x = f[i] * f[i] * real_437e0000;
        uint32_t i2 = static_cast<uint32_t>(x);
        i2 = std::min(i2, 254u);
        float frac = x - static_cast<float>(i2);
        f[i] = (g_fDecodeGamma22[i2 + 1] - g_fDecodeGamma22[i2]) * frac + g_fDecodeGamma22[i2];
    }
    return _mm_loadu_ps(f);
}
