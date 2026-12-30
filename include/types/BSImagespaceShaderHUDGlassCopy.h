// BSImagespaceShaderHUDGlassCopy: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "types/BSImagespaceShader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderHUDGlassCopy : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderHUDGlassCopy();
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);

    NiColorA kColor;   // 0x240
};   // 0x250
