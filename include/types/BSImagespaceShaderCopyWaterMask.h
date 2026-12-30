// BSImagespaceShaderCopyWaterMask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderCopyWaterMask : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderCopyWaterMask();
    virtual void RestoreTechnique(unsigned int);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};   // 0x240
