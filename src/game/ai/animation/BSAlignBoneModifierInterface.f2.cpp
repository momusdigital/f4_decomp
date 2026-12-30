// Functions of game/ai/animation/BSAlignBoneModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>

// @f4 0x140834280  bshavok/bhkconvert.h:391
struct Quaternion
{
    float w, x, y, z;
};
struct hkQsTransformf
{
    __m128 translation;
    float x, y, z, w;
    __m128 scale;
};
struct NiTransform
{
    __m128 basis[3];
    __m128 translationAndScale;
};


extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;
void NiQuaternion_ToRotation(const Quaternion* rotation, NiTransform* output);

NiTransform* HK2NINS_NiTransform(NiTransform& arNiTran, const hkQsTransformf& arhkTran)
{
    Quaternion niq;
    niq.x = arhkTran.x;
    niq.w = arhkTran.w;
    niq.y = arhkTran.y;
    niq.z = arhkTran.z;
    float inverseLength = 1.0f / sqrtf(niq.w * niq.w + niq.x * niq.x + niq.y * niq.y + niq.z * niq.z);
    niq.w *= inverseLength;
    niq.x *= inverseLength;
    niq.y *= inverseLength;
    niq.z *= inverseLength;
    NiQuaternion_ToRotation(&niq, &arNiTran);
    __m128 scale = _mm_and_ps(_mm_shuffle_ps(arhkTran.scale, arhkTran.scale, 0), DirectX_g_XMMaskW);
    __m128 translation = _mm_and_ps(arhkTran.translation, DirectX_g_XMMask3);
    arNiTran.translationAndScale = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(translation)));
    return &arNiTran;
}
