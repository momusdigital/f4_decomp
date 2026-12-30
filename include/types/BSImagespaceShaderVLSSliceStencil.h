// BSImagespaceShaderVLSSliceStencil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSRenderPass;
class BSShadowFrustumLight;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderVLSSliceStencil : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderVLSSliceStencil();
    virtual void SetupGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);

    BSShadowFrustumLight *pLight;   // 0x240
};   // 0x248
