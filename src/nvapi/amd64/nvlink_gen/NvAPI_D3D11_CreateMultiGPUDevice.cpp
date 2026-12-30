// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct ID3D11MultiGPUDevice_V1;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_426;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295e2f0
extern "C" _NvAPI_Status NvAPI_D3D11_CreateMultiGPUDevice(unsigned long* pDevice, unsigned long version, unsigned long* currentVersion, ID3D11MultiGPUDevice_V1** ppD3D11MultiGPUDevice, unsigned int maxGpus)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_426 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_426 = g_nvapi_lpNvAPI_gpuQueryInterface(0xBDB20007);
    if (nvapi_vtbl_426 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long, unsigned long*, ID3D11MultiGPUDevice_V1**, unsigned int) = (_NvAPI_Status (*)(unsigned long*, unsigned long, unsigned long*, ID3D11MultiGPUDevice_V1**, unsigned int))nvapi_vtbl_426;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xBDB20007, &callStart);
    retCode = cast(pDevice, version, currentVersion, ppD3D11MultiGPUDevice, maxGpus);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xBDB20007, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
