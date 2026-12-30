// BSImagespaceShaderHDRDownSample64RGB2LumCS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceComputeShader.h"

class BSImagespaceShaderHDRDownSample64RGB2LumCS : public BSImagespaceComputeShader
{
public:
    virtual ~BSImagespaceShaderHDRDownSample64RGB2LumCS();
    virtual void *GetImagespaceFXMacros(void *);
};   // 0x240
