// BSImagespaceShaderRefraction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSImagespaceShaderRefraction : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderRefraction();
    virtual void *GetImagespaceFXMacros(void *);
};   // 0x240
