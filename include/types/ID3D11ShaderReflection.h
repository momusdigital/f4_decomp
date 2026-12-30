// ID3D11ShaderReflection: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct ID3D11ShaderReflectionConstantBuffer;
struct ID3D11ShaderReflectionVariable;
struct _D3D11_SHADER_DESC;
struct _D3D11_SHADER_INPUT_BIND_DESC;
struct _D3D11_SIGNATURE_PARAMETER_DESC;
struct _GUID;

struct ID3D11ShaderReflection : public IUnknown
{
public:
    virtual long GetDesc(_D3D11_SHADER_DESC *);
    virtual ID3D11ShaderReflectionConstantBuffer *GetConstantBufferByIndex(unsigned int);
    virtual ID3D11ShaderReflectionConstantBuffer *GetConstantBufferByName(const char *);
    virtual long GetResourceBindingDesc(unsigned int, _D3D11_SHADER_INPUT_BIND_DESC *);
    virtual long GetInputParameterDesc(unsigned int, _D3D11_SIGNATURE_PARAMETER_DESC *);
    virtual long GetOutputParameterDesc(unsigned int, _D3D11_SIGNATURE_PARAMETER_DESC *);
    virtual long GetPatchConstantParameterDesc(unsigned int, _D3D11_SIGNATURE_PARAMETER_DESC *);
    virtual ID3D11ShaderReflectionVariable *GetVariableByName(const char *);
    virtual long GetResourceBindingDescByName(const char *, _D3D11_SHADER_INPUT_BIND_DESC *);
    virtual unsigned int GetMovInstructionCount();
    virtual unsigned int GetMovcInstructionCount();
    virtual unsigned int GetConversionInstructionCount();
    virtual unsigned int GetBitwiseInstructionCount();
    virtual int GetGSInputPrimitive();
    virtual int IsSampleFrequencyShader();
    virtual unsigned int GetNumInterfaceSlots();
    virtual long GetMinFeatureLevel(int *);
    virtual unsigned int GetThreadGroupSize(unsigned int *, unsigned int *, unsigned int *);
    virtual unsigned __int64 GetRequiresFlags();
    virtual long QueryInterface(const _GUID &, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};   // 0x8
