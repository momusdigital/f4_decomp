// BSImagespaceShaderVLSSliceInterp: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSRenderPass;
class BSShadowFrustumLight;

class BSImagespaceShaderVLSSliceInterp : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderVLSSliceInterp();
    virtual void *GetImagespaceFXMacros(void *);
    virtual void SetupGeometry(BSRenderPass *);

    BSShadowFrustumLight *pLight;   // 0x240
};   // 0x248
