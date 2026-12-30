// BSImagespaceShaderSSLRRaytracing: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderSSLRRaytracing : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderSSLRRaytracing();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};   // 0x240
