// BSImagespaceShaderCopy: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSImagespaceShaderCopy : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderCopy();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyRenderTarget(int, int);
};   // 0x240
