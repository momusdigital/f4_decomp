// BSImagespaceShaderCopyShadowMapToArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSImagespaceShaderCopyShadowMapToArray : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderCopyShadowMapToArray();
    virtual void RestoreTechnique(unsigned int);
};   // 0x240
