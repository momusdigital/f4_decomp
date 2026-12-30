#define NDEBUG
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>

namespace DirectX
{
    // src: DirectXTex (November 2012), BC.h
    const size_t NUM_PIXELS_PER_BLOCK = 16;

    // BC1/DXT1 compression (4 bits per texel)
    struct D3DX_BC1
    {
        uint16_t rgb[2];    // 565 colors
        uint32_t bitmap;    // 2bpp rgb bitmap
    };

    // BC3/DXT4/5 compression (8 bits per texel)
    struct D3DX_BC3
    {
        uint8_t alpha[2];   // alpha values
        uint8_t bitmap[6];  // 3bpp alpha bitmap
        D3DX_BC1 bc1;       // BC1 rgb data
    };

    // DirectX::DecodeBC1 (file-static): decodes the BC1 colour block into 16 pixels.
    static void DirectX_DecodeBC1(XMVECTOR* pColor, const D3DX_BC1* pBC)
    {
        static XMVECTORF32 s_Scale = { 1.f / 31.f, 1.f / 63.f, 1.f / 31.f, 1.f };

        XMVECTOR clr0 = PackedVector::XMLoadU565(reinterpret_cast<const PackedVector::XMU565*>(&pBC->rgb[0]));
        XMVECTOR clr1 = PackedVector::XMLoadU565(reinterpret_cast<const PackedVector::XMU565*>(&pBC->rgb[1]));

        clr0 = XMVectorMultiply(clr0, s_Scale);
        clr1 = XMVectorMultiply(clr1, s_Scale);

        clr0 = XMVectorSwizzle(clr0, 2, 1, 0, 3);
        clr1 = XMVectorSwizzle(clr1, 2, 1, 0, 3);

        clr0 = XMVectorSelect(g_XMIdentityR3, clr0, g_XMSelect1110);
        clr1 = XMVectorSelect(g_XMIdentityR3, clr1, g_XMSelect1110);

        XMVECTOR clr2, clr3;
        if (pBC->rgb[0] <= pBC->rgb[1])
        {
            clr2 = XMVectorLerp(clr0, clr1, 0.5f);
            clr3 = XMVectorZero();  // Alpha of 0
        }
        else
        {
            clr2 = XMVectorLerp(clr0, clr1, 1.f / 3.f);
            clr3 = XMVectorLerp(clr0, clr1, 2.f / 3.f);
        }

        uint32_t dw = pBC->bitmap;

        for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i, dw >>= 2)
        {
            switch (dw & 3)
            {
            case 0: pColor[i] = clr0; break;
            case 1: pColor[i] = clr1; break;
            case 2: pColor[i] = clr2; break;
            case 3:
            default: pColor[i] = clr3; break;
            }
        }
    }

    // DirectX::D3DXDecodeBC3: decodes one BC3 block (BC1 colour plus interpolated 3-bit alpha) into 16 pixels.
    // src: PC_PDB_2019 0x141d55620
    void D3DXDecodeBC3(XMVECTOR* pColor, const uint8_t* pBC)
    {
        const D3DX_BC3* pBC3 = reinterpret_cast<const D3DX_BC3*>(pBC);

        // RGB part
        DirectX_DecodeBC1(pColor, &pBC3->bc1);

        // Adaptive 3-bit alpha part
        float fAlpha[8];

        fAlpha[0] = ((float)pBC3->alpha[0]) * (1.0f / 255.0f);
        fAlpha[1] = ((float)pBC3->alpha[1]) * (1.0f / 255.0f);

        if (pBC3->alpha[0] > pBC3->alpha[1])
        {
            for (size_t i = 1; i < 7; ++i)
                fAlpha[i + 1] = (fAlpha[0] * (7 - i) + fAlpha[1] * i) * (1.0f / 7.0f);
        }
        else
        {
            for (size_t i = 1; i < 5; ++i)
                fAlpha[i + 1] = (fAlpha[0] * (5 - i) + fAlpha[1] * i) * (1.0f / 5.0f);

            fAlpha[6] = 0.0f;
            fAlpha[7] = 1.0f;
        }

        DWORD dw = pBC3->bitmap[0] | (pBC3->bitmap[1] << 8) | (pBC3->bitmap[2] << 16);

        for (size_t i = 0; i < 8; ++i, dw >>= 3)
            pColor[i] = XMVectorSetW(pColor[i], fAlpha[dw & 0x7]);

        dw = pBC3->bitmap[3] | (pBC3->bitmap[4] << 8) | (pBC3->bitmap[5] << 16);

        for (size_t i = 8; i < NUM_PIXELS_PER_BLOCK; ++i, dw >>= 3)
            pColor[i] = XMVectorSetW(pColor[i], fAlpha[dw & 0x7]);
    }
}
