// BSImagespaceShaderFXAA: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"
#include "types/ImageSpaceShaderParam.h"

class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderFXAA : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderFXAA();
    virtual void *GetImagespaceFXMacros(void *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);

    ImageSpaceShaderParam Param;   // 0x240
};   // 0x2d0
