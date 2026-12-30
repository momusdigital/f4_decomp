// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum NVAPI_CREATE_PIXEL_SHADER_FLAGS { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_400;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295bd80
extern "C" _NvAPI_Status NvAPI_D3D11_CreatePixelShaderEx(unsigned long* pDevice, const void* pShaderBytecode, unsigned __int64 BytecodeLength, unsigned long* pClassLinkage, NVAPI_CREATE_PIXEL_SHADER_FLAGS flags, unsigned long** ppPixelShader)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_400 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_400 = g_nvapi_lpNvAPI_gpuQueryInterface(0xD1747D38);
    if (nvapi_vtbl_400 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, const void*, unsigned __int64, unsigned long*, NVAPI_CREATE_PIXEL_SHADER_FLAGS, unsigned long**) = (_NvAPI_Status (*)(unsigned long*, const void*, unsigned __int64, unsigned long*, NVAPI_CREATE_PIXEL_SHADER_FLAGS, unsigned long**))nvapi_vtbl_400;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xD1747D38, &callStart);
    retCode = cast(pDevice, pShaderBytecode, BytecodeLength, pClassLinkage, flags, ppPixelShader);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xD1747D38, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
