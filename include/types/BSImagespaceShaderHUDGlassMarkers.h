// BSImagespaceShaderHUDGlassMarkers: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "types/BSImagespaceShader.h"

class BSRenderPass;

class BSImagespaceShaderHUDGlassMarkers : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderHUDGlassMarkers();
    virtual void SetupGeometry(BSRenderPass *);

    void *pTexture;   // BSGraphics::Texture *, 0x240
    float fXOffset;   // 0x248
    float fYOffset;   // 0x24c
    NiColorA kColor;   // 0x250
};   // 0x260
