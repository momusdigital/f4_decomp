// BSImagespaceShaderSSLRPrepass: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSImagespaceShader.h"

class BSImagespaceShaderSSLRPrepass : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderSSLRPrepass();
    virtual void RestoreTechnique(unsigned int);
};   // 0x240
