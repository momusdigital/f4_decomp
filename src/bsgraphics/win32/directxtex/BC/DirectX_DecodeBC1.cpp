#define NDEBUG
#include "f4_common.h"
#include <assert.h>
#include <DirectXMath.h>
#define XMLoadU565 XMLoadU565_sdk
#include <DirectXPackedVector.h>
#undef XMLoadU565
// XMLoadU565's U565And / U565Mul, g_XMSelect1110, g_XMIdentityR3
extern "C" const DirectX::XMVECTORI32 DirectX_PackedVector_XMLoadU565_U565And;
extern "C" const DirectX::XMVECTORF32 DirectX_PackedVector_XMLoadU565_U565Mul;
extern "C" const DirectX::XMVECTORU32 DirectX_g_XMSelect1110;
extern "C" const DirectX::XMVECTORF32 DirectX_g_XMIdentityR3;
namespace DirectX {
namespace PackedVector {
inline XMVECTOR XMLoadU565(const XMU565* pSource)
{
    // Get the 32 bit value and splat it
    XMVECTOR vResult = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->v));
    // Mask off x, y and z
    vResult = _mm_and_ps(vResult,DirectX_PackedVector_XMLoadU565_U565And);
    // Convert to float
    vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
    // Normalize x, y, and z
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMLoadU565_U565Mul);
    return vResult;
}
}
const size_t NUM_PIXELS_PER_BLOCK = 16;
struct D3DX_BC1
{
    uint16_t rgb[2];
    uint32_t bitmap;
};
}
// s_Scale (function-local static in DecodeBC1)
extern "C" DirectX::XMVECTORF32 s_Scale_BC;
namespace DirectX {
void DecodeBC1(XMVECTOR *pColor, const D3DX_BC1 *pBC);
// src: PC_PDB_2019 0x141d57f00
void DecodeBC1(XMVECTOR *pColor, const D3DX_BC1 *pBC)
{
    assert( pColor && pBC );

    XMVECTOR clr0 = PackedVector::XMLoadU565( reinterpret_cast<const PackedVector::XMU565*>(&pBC->rgb[0]) );
    XMVECTOR clr1 = PackedVector::XMLoadU565( reinterpret_cast<const PackedVector::XMU565*>(&pBC->rgb[1]) );

    clr0 = XMVectorMultiply( clr0, s_Scale_BC );
    clr1 = XMVectorMultiply( clr1, s_Scale_BC );

    clr0 = XMVectorSwizzle( clr0, 2, 1, 0, 3 );
    clr1 = XMVectorSwizzle( clr1, 2, 1, 0, 3 );

    clr0 = XMVectorSelect( DirectX_g_XMIdentityR3, clr0, DirectX_g_XMSelect1110 );
    clr1 = XMVectorSelect( DirectX_g_XMIdentityR3, clr1, DirectX_g_XMSelect1110 );

    XMVECTOR clr2, clr3;
    if(pBC->rgb[0] <= pBC->rgb[1])
    {
        clr2 = XMVectorLerp( clr0, clr1, 0.5f );
        clr3 = XMVectorZero();  // Alpha of 0
    }
    else
    {
        clr2 = XMVectorLerp( clr0, clr1, 1.f/3.f );
        clr3 = XMVectorLerp( clr0, clr1, 2.f/3.f );
    }

    uint32_t dw = pBC->bitmap;

    for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i, dw >>= 2)
    {
        switch(dw & 3)
        {
        case 0:  pColor[i] = clr0; break;
        case 1:  pColor[i] = clr1; break;
        case 2:  pColor[i] = clr2; break;

        case 3:
        default: pColor[i] = clr3; break;
        }
    }
}
}
