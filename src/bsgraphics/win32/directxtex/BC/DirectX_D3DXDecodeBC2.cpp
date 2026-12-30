#define NDEBUG
#include "f4_common.h"
#include <assert.h>
#include <DirectXMath.h>
namespace DirectX {
const size_t NUM_PIXELS_PER_BLOCK = 16;
struct D3DX_BC1
{
    uint16_t rgb[2];
    uint32_t bitmap;
};
struct D3DX_BC2
{
    uint32_t bitmap[2];
    D3DX_BC1 bc1;
};
}
// DecodeBC1 (static in BC.cpp)
void DirectX_DecodeBC1(DirectX::XMVECTOR *pColor, const DirectX::D3DX_BC1 *pBC);
namespace DirectX {
void D3DXDecodeBC2(XMVECTOR *pColor, const uint8_t *pBC);
// src: PC_PDB_2019 0x141d55560
void D3DXDecodeBC2(XMVECTOR *pColor, const uint8_t *pBC)
{
    assert( pColor && pBC );

    const D3DX_BC2 *pBC2 = reinterpret_cast<const D3DX_BC2*>(pBC);

    // RGB part
    DirectX_DecodeBC1(pColor, &pBC2->bc1);

    // 4-bit alpha part
    uint32_t dw = pBC2->bitmap[0];

    for(size_t i = 0; i < 8; ++i, dw >>= 4)
    {
        pColor[i] = XMVectorSetW( pColor[i], (float) (dw & 0xf) * (1.0f / 15.0f) );
    }

    dw = pBC2->bitmap[1];

    for(size_t i = 8; i < NUM_PIXELS_PER_BLOCK; ++i, dw >>= 4)
        pColor[i] = XMVectorSetW( pColor[i], (float) (dw & 0xf) * (1.0f / 15.0f) );
}
}
