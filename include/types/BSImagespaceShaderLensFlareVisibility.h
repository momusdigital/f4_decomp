// BSImagespaceShaderLensFlareVisibility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderLensFlareVisibility : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderLensFlareVisibility();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual void RestoreGeometry(BSRenderPass *);
};   // 0x240
