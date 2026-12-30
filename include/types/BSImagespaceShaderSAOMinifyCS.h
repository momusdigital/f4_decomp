// BSImagespaceShaderSAOMinifyCS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceComputeShader.h"

class BSImagespaceShaderSAOMinifyCS : public BSImagespaceComputeShader
{
public:
    virtual ~BSImagespaceShaderSAOMinifyCS();
    virtual void *GetImagespaceFXMacros(void *);
};   // 0x240
