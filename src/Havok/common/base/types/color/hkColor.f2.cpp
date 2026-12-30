// Functions of Havok/common/base/types/color/hkColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "types/hkColor.h"

// @f4 0x1419cf280  Havok/common/base/types/color/hkColor.cpp:296

// src: PC_PDB_2019 0x1419cf280
unsigned int hkColor::getSpectrumColor(float value)
{
    const hkVector4f palette[] = {
        hkVector4f(0,0,0,1), hkVector4f(0,0,1,1), hkVector4f(0,1,1,1),
        hkVector4f(0,1,0,1), hkVector4f(1,1,0,1), hkVector4f(1,0,0,1)
    };
    hkVector4f color;
    if (value <= 0.0f)
        color = palette[0];
    else if (value >= 1.0f)
        color = palette[5];
    else
    {
        const float scaled = value * 5.0f;
        const int index = static_cast<int>(scaled);
        color.setInterpolate(palette[index], palette[index + 1], hkSimdFloat32::fromFloat(scaled - index));
    }
    return rgbFromFloats(color(0), color(1), color(2), 1.0f);
}

// @f4 0x1419cf3a0  Havok/common/base/types/color/hkColor.cpp:231
namespace ns_HSVtoRGB {
namespace hkMath {

// Rounds down to the nearest whole number; the two-to-the-23 trick rounds in hardware.
inline float floor(const float& afValue)
{
    __m128 value = _mm_load_ss(&afValue);
    __m128 twoTo23 = _mm_set1_ps(8388608.0f);
    __m128 rounded = _mm_sub_ps(value, twoTo23);
    __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(value), 1), 1));
    rounded = _mm_add_ps(rounded, twoTo23);
    rounded = _mm_add_ps(rounded, twoTo23);
    rounded = _mm_sub_ps(rounded, twoTo23);
    __m128 tooBig = _mm_cmplt_ps(twoTo23, magnitude);
    __m128 below = _mm_cmplt_ps(value, rounded);
    __m128 lowered = _mm_add_ps(_mm_cvtepi32_ps(_mm_castps_si128(below)), rounded);
    return _mm_cvtss_f32(_mm_or_ps(_mm_and_ps(tooBig, value), _mm_andnot_ps(tooBig, lowered)));
}

}

// src: PC_PDB_2019 0x1419cf3a0
void _HSVtoRGB(float& r, float& g, float& b, float h, float s, float v)
{
    if (!s) {
        r = g = b = v;
        return;
    }

    float h6;
    int sector;
    if (h == 1.0f) {
        h6 = 6.0f;
        sector = 5;
    } else {
        h6 = h * 6.0f;
        sector = (int)hkMath::floor(h6);
    }

    const float fraction = h6 - (float)sector;
    const float p = (1.0f - s) * v;
    const float q = (1.0f - fraction * s) * v;
    const float t = (1.0f - (1.0f - fraction) * s) * v;

    switch (sector) {
    case 0:  r = v; g = t; b = p; break;
    case 1:  r = q; g = v; b = p; break;
    case 2:  r = p; g = v; b = t; break;
    case 3:  r = p; g = q; b = v; break;
    case 4:  r = t; g = p; b = v; break;
    default: r = v; g = p; b = q; break;
    }
}
}   // namespace ns_HSVtoRGB
