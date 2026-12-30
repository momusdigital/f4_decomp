// ID3D11ShaderReflectionConstantBuffer: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ID3D11ShaderReflectionVariable;
struct _D3D11_SHADER_BUFFER_DESC;

struct ID3D11ShaderReflectionConstantBuffer
{
public:
    virtual long GetDesc(_D3D11_SHADER_BUFFER_DESC *);
    virtual ID3D11ShaderReflectionVariable *GetVariableByIndex(unsigned int);
    virtual ID3D11ShaderReflectionVariable *GetVariableByName(const char *);
};   // 0x8
