// ID3D11ShaderReflectionVariable: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ID3D11ShaderReflectionConstantBuffer;
struct ID3D11ShaderReflectionType;
struct _D3D11_SHADER_VARIABLE_DESC;

struct ID3D11ShaderReflectionVariable
{
public:
    virtual long GetDesc(_D3D11_SHADER_VARIABLE_DESC *);
    virtual ID3D11ShaderReflectionType *GetType();
    virtual ID3D11ShaderReflectionConstantBuffer *GetBuffer();
    virtual unsigned int GetInterfaceSlot(unsigned int);
};   // 0x8
