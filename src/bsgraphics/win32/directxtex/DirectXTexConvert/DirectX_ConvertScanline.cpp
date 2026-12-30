#define NDEBUG
#include "f4_common.h"
#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <algorithm>
#include <dxgiformat.h>
#include <DirectXMath.h>

using namespace DirectX;

namespace DirectX
{
    // src: DirectXTex (March 2013), DirectXTexP.h
    enum CONVERT_FLAGS
    {
        CONVF_FLOAT     = 0x1,
        CONVF_UNORM     = 0x2,
        CONVF_UINT      = 0x4,
        CONVF_SNORM     = 0x8,
        CONVF_SINT      = 0x10,
        CONVF_DEPTH     = 0x20,
        CONVF_STENCIL   = 0x40,
        CONVF_SHAREDEXP = 0x80,
        CONVF_BGR       = 0x100,
        CONVF_X2        = 0x200,
        CONVF_PACKED    = 0x400,
        CONVF_BC        = 0x800,
        CONVF_R         = 0x10000,
        CONVF_G         = 0x20000,
        CONVF_B         = 0x40000,
        CONVF_A         = 0x80000,
        CONVF_RGB_MASK  = 0x70000,
        CONVF_RGBA_MASK = 0xF0000,
    };

    // src: DirectXTex (March 2013), DirectXTex.h
    enum TEX_FILTER_FLAGS
    {
        TEX_FILTER_SRGB_IN  = 0x1000000,
        TEX_FILTER_SRGB_OUT = 0x2000000,
    };

    bool IsSRGB(DXGI_FORMAT fmt);

    // src: DirectXTex (March 2013), DirectXTexConvert.cpp
    struct ConvertData
    {
        DXGI_FORMAT format;
        size_t datasize;
        DWORD flags;
    };
}

extern const DirectX::ConvertData g_ConvertTable[73];   // g_ConvertTable
extern const DirectX::XMVECTORI32 DirectX_g_XMSelect1110;       // DirectX::g_XMSelect1110 (the game's copy; unnamed in the symbols)
extern const DirectX::XMVECTORF32 DirectX_g_XMOneHalf;       // DirectX::g_XMOneHalf (the game's copy; unnamed in the symbols)
extern const DirectX::XMVECTORF32 DirectX_g_XMZero;       // DirectX::g_XMZero (the game's copy; unnamed in the symbols)
// Q14: the source's function-local `static XMVECTORF32 two = { 2.0f, 2.0f, 2.0f, 2.0f };`, referenced by address.
extern DirectX::XMVECTORF32 two_DirectXTexConvert;
extern const uint32_t g_fEncodeGamma22[256];              // g_fEncodeGamma22
extern const uint32_t g_fDecodeGamma22[256];              // g_fDecodeGamma22
int __cdecl DirectX_ConvertCompare(void* context, const void* ptr1, const void* ptr2);   // DirectX::_ConvertCompare (file-static)

namespace DirectX
{
    // Q14: XMVectorSaturate's SSE body (DirectXMathVector.inl), written out over the game's copy of g_XMZero, which the
    // symbols do not name.
    inline XMVECTOR SaturateVector(FXMVECTOR V)
    {
        // Set <0 to 0
        XMVECTOR vResult = _mm_max_ps(V, DirectX_g_XMZero);
        // Set>1 to 1
        return _mm_min_ps(vResult, g_XMOne);
    }

    // DirectX::_TableEncodeGamma22 (file-static): RGB -> sRGB through the table.
    static XMVECTOR DirectX_TableEncodeGamma22(FXMVECTOR v)
    {
        float f[4];
        XMStoreFloat4((XMFLOAT4*)f, v);

        for (size_t i = 0; i < 4; ++i)
        {
            float f2 = sqrtf(f[i]) * 254.0f;

            uint32_t i2 = static_cast<uint32_t>(f2);
            i2 = std::min<uint32_t>(i2, 256 - 2);

            float fS = f2 - (float)i2;
            float fA = (g_fEncodeGamma22)[i2];
            float fB = (g_fEncodeGamma22)[i2 + 1];

            f[i] = fA + fS * (fB - fA);
        }

        return XMLoadFloat4((XMFLOAT4*)f);
    }

    // DirectX::_TableDecodeGamma22 (file-static): sRGB -> RGB through the table.
    static XMVECTOR DirectX_TableDecodeGamma22(FXMVECTOR v)
    {
        float f[4];
        XMStoreFloat4((XMFLOAT4*)f, v);

        for (size_t i = 0; i < 4; ++i)
        {
            float f2 = f[i] * f[i] * 254.0f;
            uint32_t i2 = static_cast<uint32_t>(f2);
            i2 = std::min<uint32_t>(i2, 256 - 2);

            float fS = f2 - (float)i2;
            float fA = (g_fDecodeGamma22)[i2];
            float fB = (g_fDecodeGamma22)[i2 + 1];

            f[i] = fA + fS * (fB - fA);
        }

        return XMLoadFloat4((XMFLOAT4*)f);
    }

    // DirectX::_ConvertScanline (DirectXTex, March 2013 text): converts a scanline of vectors between two formats'
    // conventions (sRGB, SNORM/UNORM/FLOAT ranges, alpha-only and red-only layouts).
    // src: PC_PDB_2019 0x141d44810
    void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, DWORD flags)
    {
        if (!pBuffer)
            return;

        // Determine conversion details about source and dest formats
        ConvertData key = { inFormat, 0 };
        const ConvertData* in = (const ConvertData*)bsearch_s(&key, g_ConvertTable, 73, sizeof(ConvertData), DirectX_ConvertCompare, 0);
        key.format = outFormat;
        const ConvertData* out = (const ConvertData*)bsearch_s(&key, g_ConvertTable, 73, sizeof(ConvertData), DirectX_ConvertCompare, 0);
        if (!in || !out)
        {
            return;
        }

        // Handle SRGB filtering modes
        if (IsSRGB(inFormat))
            flags |= TEX_FILTER_SRGB_IN;

        if (IsSRGB(outFormat))
            flags |= TEX_FILTER_SRGB_OUT;

        if (in->flags & CONVF_SNORM)
            flags &= ~TEX_FILTER_SRGB_IN;

        if (out->flags & CONVF_SNORM)
            flags &= ~TEX_FILTER_SRGB_OUT;

        if ((flags & (TEX_FILTER_SRGB_IN | TEX_FILTER_SRGB_OUT)) == (TEX_FILTER_SRGB_IN | TEX_FILTER_SRGB_OUT))
        {
            flags &= ~(TEX_FILTER_SRGB_IN | TEX_FILTER_SRGB_OUT);
        }

        // sRGB input processing (sRGB -> RGB)
        if (flags & TEX_FILTER_SRGB_IN)
        {
            if ((in->flags & CONVF_FLOAT) || (in->flags & CONVF_UNORM))
            {
                XMVECTOR* ptr = pBuffer;
                for (size_t i = 0; i < count; ++i)
                {
                    // rgb = rgb^(2.2); a=a
                    XMVECTOR v = *ptr;
                    XMVECTOR v1 = DirectX_TableDecodeGamma22(v);
                    *ptr++ = XMVectorSelect(v, v1, DirectX_g_XMSelect1110);
                }
            }
        }

        // Handle conversion special cases
        DWORD diffFlags = in->flags ^ out->flags;
        if (diffFlags != 0)
        {
            if (out->flags & CONVF_UNORM)
            {
                if (in->flags & CONVF_SNORM)
                {
                    // SNORM -> UNORM
                    XMVECTOR* ptr = pBuffer;
                    for (size_t i = 0; i < count; ++i)
                    {
                        XMVECTOR v = *ptr;
                        *ptr++ = XMVectorMultiplyAdd(v, DirectX_g_XMOneHalf, DirectX_g_XMOneHalf);
                    }
                }
                else if (in->flags & CONVF_FLOAT)
                {
                    // FLOAT -> UNORM
                    XMVECTOR* ptr = pBuffer;
                    for (size_t i = 0; i < count; ++i)
                    {
                        XMVECTOR v = *ptr;
                        *ptr++ = SaturateVector(v);
                    }
                }
            }
            else if (out->flags & CONVF_SNORM)
            {
                if (in->flags & CONVF_UNORM)
                {
                    // UNORM -> SNORM
                    XMVECTOR* ptr = pBuffer;
                    for (size_t i = 0; i < count; ++i)
                    {
                        XMVECTOR v = *ptr;
                        *ptr++ = XMVectorMultiplyAdd(v, two_DirectXTexConvert, g_XMNegativeOne);
                    }
                }
                else if (in->flags & CONVF_FLOAT)
                {
                    // FLOAT -> SNORM
                    XMVECTOR* ptr = pBuffer;
                    for (size_t i = 0; i < count; ++i)
                    {
                        XMVECTOR v = *ptr;
                        *ptr++ = XMVectorClamp(v, g_XMNegativeOne, g_XMOne);
                    }
                }
            }

            // !CONVF_A -> CONVF_A is handled because LoadScanline ensures alpha defaults to 1.0 for no-alpha formats

            // CONVF_PACKED cases are handled because LoadScanline/StoreScanline handles packing/unpacking

            if (((out->flags & CONVF_RGBA_MASK) == CONVF_A) && !(in->flags & CONVF_A))
            {
                // !CONVF_A -> A format
                XMVECTOR* ptr = pBuffer;
                for (size_t i = 0; i < count; ++i)
                {
                    XMVECTOR v = *ptr;
                    *ptr++ = XMVectorSplatX(v);
                }
            }
            else if (((in->flags & CONVF_RGBA_MASK) == CONVF_A) && !(out->flags & CONVF_A))
            {
                // A format -> !CONVF_A
                XMVECTOR* ptr = pBuffer;
                for (size_t i = 0; i < count; ++i)
                {
                    XMVECTOR v = *ptr;
                    *ptr++ = XMVectorSplatW(v);
                }
            }
            else if (((in->flags & CONVF_RGB_MASK) == CONVF_R) && ((out->flags & CONVF_RGB_MASK) == (CONVF_R | CONVF_G | CONVF_B)))
            {
                // R format -> RGB format
                XMVECTOR* ptr = pBuffer;
                for (size_t i = 0; i < count; ++i)
                {
                    XMVECTOR v = *ptr;
                    XMVECTOR v1 = XMVectorSplatX(v);
                    *ptr++ = XMVectorSelect(v, v1, DirectX_g_XMSelect1110);
                }
            }
        }

        // sRGB output processing (RGB -> sRGB)
        if (flags & TEX_FILTER_SRGB_OUT)
        {
            if ((out->flags & CONVF_FLOAT) || (out->flags & CONVF_UNORM))
            {
                XMVECTOR* ptr = pBuffer;
                for (size_t i = 0; i < count; ++i)
                {
                    // rgb = rgb^(1/2.2); a=a
                    XMVECTOR v = *ptr;
                    XMVECTOR v1 = DirectX_TableEncodeGamma22(v);
                    *ptr++ = XMVectorSelect(v, v1, DirectX_g_XMSelect1110);
                }
            }
        }
    }
}
