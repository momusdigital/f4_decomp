// D3D11_SHADER_RESOURCE_VIEW_DESC: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/D3D11_BUFFEREX_SRV.h"
#include "types/D3D11_BUFFER_SRV.h"
#include "types/D3D11_TEX1D_ARRAY_SRV.h"
#include "types/D3D11_TEX1D_SRV.h"
#include "types/D3D11_TEX2DMS_ARRAY_SRV.h"
#include "types/D3D11_TEX2DMS_SRV.h"
#include "types/D3D11_TEX2D_ARRAY_SRV.h"
#include "types/D3D11_TEX2D_SRV.h"
#include "types/D3D11_TEX3D_SRV.h"
#include "types/D3D11_TEXCUBE_ARRAY_SRV.h"
#include "types/D3D11_TEXCUBE_SRV.h"

struct D3D11_SHADER_RESOURCE_VIEW_DESC
{
public:
    int Format;   // 0x0
    int ViewDimension;   // 0x4
    union
    {
        D3D11_BUFFER_SRV Buffer;   // 0x8
        D3D11_TEX1D_SRV Texture1D;   // 0x8
        D3D11_TEX1D_ARRAY_SRV Texture1DArray;   // 0x8
        D3D11_TEX2D_SRV Texture2D;   // 0x8
        D3D11_TEX2D_ARRAY_SRV Texture2DArray;   // 0x8
        D3D11_TEX2DMS_SRV Texture2DMS;   // 0x8
        D3D11_TEX2DMS_ARRAY_SRV Texture2DMSArray;   // 0x8
        D3D11_TEX3D_SRV Texture3D;   // 0x8
        D3D11_TEXCUBE_SRV TextureCube;   // 0x8
        D3D11_TEXCUBE_ARRAY_SRV TextureCubeArray;   // 0x8
        D3D11_BUFFEREX_SRV BufferEx;   // 0x8
    };
};   // 0x18
