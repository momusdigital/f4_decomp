// Functions of bsgraphics/win32/directxtex/BC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x141d55550  bsgraphics/win32/directxtex/BC.cpp:725
// Same code as 0x14019c020 (matched). Original name unknown.
void DirectX_DecodeBC1();

void DirectX_D3DXDecodeBC1(void)
{
    DirectX_DecodeBC1();
    return;
}

// @f4 0x141d559b0  bsgraphics/win32/directxtex/BC.cpp:731
namespace ns_DirectX_D3DXEncodeBC1 {
extern "C" void DirectX_EncodeBC1(unsigned char* pBC, const __m128* colors, unsigned char quantize, float alpha, unsigned long flags);
extern "C" float real_3ee00000;
extern "C" float real_3e400000;
extern "C" float real_3d800000;
extern "C" float real_3f000000;
extern "C" float real_3ea00000;
namespace DirectX {
// src: PC_PDB_2019 0x141d559b0
void D3DXEncodeBC1(unsigned char* pBC, const __m128* pColor, float alphaRef, unsigned long flags)
{
    __m128 Color[16];
    union { uint64_t q[8]; float fError[16]; } err;
    if (flags & (1UL << 17))
    {
        const float rnd = real_3f000000;
        const float wright = real_3ee00000;
        const float wdown = real_3e400000;
        const float wdown2 = real_3ea00000;
        const float wdiag = real_3d800000;
        memset(err.q, 0, sizeof(err.q));
        for (size_t i = 0; i < 16; ++i)
        {
            __m128 v = _mm_loadu_ps((const float*)&pColor[i]);
            Color[i].m128_f32[0] = v.m128_f32[0];
            Color[i].m128_f32[1] = v.m128_f32[1];
            Color[i].m128_f32[2] = v.m128_f32[2];
            float a = v.m128_f32[3] + err.fError[i];
            int qv = (int)(a + rnd);
            float qf = (float)qv;
            Color[i].m128_f32[3] = qf;
            float e = a - qf;
            size_t col = i & 3;
            if (col != 3) err.fError[i+1] += e * wright;
            if (i < 12)
            {
                if (col != 0) err.fError[i+3] += e * wdown;
                err.fError[i+4] += e * wdown2;
                if (col != 3) err.fError[i+5] += e * wdiag;
            }
        }
    }
    else
    {
        for (size_t i=0;i<16;++i) { __m128 t=_mm_load_ps((const float*)(pColor+i)); _mm_storeu_ps((float*)(Color+i),t); }
    }
    DirectX_EncodeBC1(pBC, Color, 1, alphaRef, flags);
}
}
}   // namespace ns_DirectX_D3DXEncodeBC1

// @f4 0x141d55b70  bsgraphics/win32/directxtex/BC.cpp:817
namespace ns_DirectX_D3DXEncodeBC2 {
// src: PC_PDB_2019 0x141d55b70
// src: DirectXTex (MIT, Microsoft) BC.cpp, 2012 release: D3DXEncodeBC2

namespace DirectX {

struct HDRColorA {
  float r, g, b, a;
};

struct D3DX_BC1 {
  uint16_t rgb[2];
  uint32_t bitmap;
};

struct D3DX_BC2 {
  uint32_t bitmap[2];
  D3DX_BC1 bc1;
};

enum BC_FLAGS { BC_FLAGS_DITHER_A = 0x20000 };

void DirectX_EncodeBC1(D3DX_BC1* pBC, const HDRColorA* pColor, bool bColorKey, float alphaRef, DWORD flags);
void D3DXEncodeBC2(uint8_t *pBC, const __m128 *pColor, DWORD flags)
{

    HDRColorA Color[16];
    for(size_t i = 0; 16 > i; ++i)
    {
        _mm_storeu_ps( reinterpret_cast<float*>( &Color[i] ), pColor[i] );
    }

    D3DX_BC2 *pBC2 = reinterpret_cast<D3DX_BC2 *>(pBC);

    // 4-bit alpha part.  Dithered using Floyd Stienberg error diffusion.
    pBC2->bitmap[0] = 0;
    pBC2->bitmap[1] = 0;

    float fError[16];
    if (flags & BC_FLAGS_DITHER_A)
        for (size_t i = 0; 16 > i; ++i) fError[i] = 0;

    for(size_t i = 0; i < 16; ++i)
    {
        float fAlph = Color[i].a;
        if (flags & BC_FLAGS_DITHER_A)
            fAlph += fError[i];

        uint32_t u = (uint32_t) static_cast<int32_t>(fAlph * 15.0f + 0.5f);

        pBC2->bitmap[i >> 3] >>= 4;
        pBC2->bitmap[i >> 3] = (u << 28) | pBC2->bitmap[i >> 3];

        if (flags & BC_FLAGS_DITHER_A)
        {
            float fDiff = fAlph - (float) u * (1.0f / 15.0f);

            if(3 != (i & 3))
            {
                fError[i + 1] += fDiff * (7.0f / 16.0f);
            }

            if(i < 12)
            {
                if(i & 3)
                    fError[i + 3] += fDiff * (3.0f / 16.0f);

                fError[i + 4] += fDiff * (5.0f / 16.0f);

                if(3 != (i & 3))
                {
                    fError[i + 5] += fDiff * (1.0f / 16.0f);
                }
            }
        }
    }

    // RGB part

    DirectX_EncodeBC1(&pBC2->bc1, Color, false, 0.f, flags);
}

}
}   // namespace ns_DirectX_D3DXEncodeBC2
