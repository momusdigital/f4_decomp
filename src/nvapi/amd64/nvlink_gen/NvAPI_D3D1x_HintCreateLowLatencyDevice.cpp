// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_423;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295ded0
extern "C" _NvAPI_Status NvAPI_D3D1x_HintCreateLowLatencyDevice(bool bCreateLowLatencyDevice)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_423 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_423 = g_nvapi_lpNvAPI_gpuQueryInterface(0x9EEAD6E5);
    if (nvapi_vtbl_423 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(bool) = (_NvAPI_Status (*)(bool))nvapi_vtbl_423;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x9EEAD6E5, &callStart);
    retCode = cast(bCreateLowLatencyDevice);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x9EEAD6E5, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
