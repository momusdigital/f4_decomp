// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1401893d0  shared/misc/BGSDecalManager.cpp:148
// src: RTTI (`anonymous namespace'::BSTempEffectScreenSpaceDecal)
struct BSTempEffectScreenSpaceDecal {
    char gap_00[0x10];
    float startTime;
    char gap_14[0x0c];
    float endTime;
    char gap_24[0x14];
    void* decal;
    bool Update();
};

struct ScreenSpaceDecalState {
    char gap_00[0xc0];
    float lifetimeFraction;
};

extern float real_3f800000;

bool BSTempEffect_Update(BSTempEffectScreenSpaceDecal* self);

bool BSTempEffectScreenSpaceDecal::Update()
{
    if (decal == nullptr)
        return false;

    bool result = BSTempEffect_Update(this);
    if (!result) {
        float elapsed = endTime - startTime;
        if (elapsed >= 0.0f && elapsed <= real_3f800000) {
            static_cast<ScreenSpaceDecalState*>(decal)->lifetimeFraction = real_3f800000 - elapsed;
            result = true;
        }
    }
    return result;
}

// @f4 0x14018a1b0  WindowsKits/8.0/include/um/directxmathmisc.inl:2307
namespace DirectX
{
// src: PC_PDB_2019 0x14018a1b0
void XMScalarSinCos(float* pSin, float* pCos, float Value)
{
    // Map Value to y in [-pi, pi]: y = Value - 2*pi*quotient.
    float quotient = 0.15915494f * Value;
    if (Value >= 0.0f)
        quotient = (float)(int)(quotient + 0.5f);
    else
        quotient = (float)(int)(quotient - 0.5f);
    float y = Value - 6.2831855f * quotient;

    // Map y to [-pi/2, pi/2], remembering the cosine's sign.
    float sign;
    if (y > 1.5707964f)
    {
        y = 3.1415927f - y;
        sign = -1.0f;
    }
    else if (y < -1.5707964f)
    {
        y = -3.1415927f - y;
        sign = -1.0f;
    }
    else
    {
        sign = 1.0f;
    }

    float y2 = y * y;

    // 11-degree minimax approximation of sine.
    *pSin = ((((((0.0000027525562f - y2 * 0.000000023889859f) * y2 - 0.00019840874f) * y2
        + 0.008333331f) * y2 - 0.16666667f) * y2 + 1.0f) * y);

    // 10-degree minimax approximation of cosine.
    *pCos = ((((((0.000024760495f - y2 * 0.00000026051615f) * y2 - 0.0013888378f) * y2
        + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f) * sign);
}
} // namespace DirectX
