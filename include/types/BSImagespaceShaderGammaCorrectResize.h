// BSImagespaceShaderGammaCorrectResize: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSRenderPass;

class BSImagespaceShaderGammaCorrectResize : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderGammaCorrectResize();
    virtual void SetupGeometry(BSRenderPass *);
};   // 0x240
