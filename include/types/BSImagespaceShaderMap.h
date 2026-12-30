// BSImagespaceShaderMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSImagespaceShaderMap : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderMap();
    virtual void PreRender();
    virtual void PostRender();
};   // 0x240
