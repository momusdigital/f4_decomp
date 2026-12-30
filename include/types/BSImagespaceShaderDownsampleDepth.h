// BSImagespaceShaderDownsampleDepth: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderDownsampleDepth : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderDownsampleDepth();
    virtual bool SetupTechnique(unsigned int);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};   // 0x240
