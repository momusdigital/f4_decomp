// BSImagespaceShaderHUDGlass: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSImagespaceShaderHUDGlass : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderHUDGlass();
    virtual void *GetImagespaceFXMacros(void *);
};   // 0x240
