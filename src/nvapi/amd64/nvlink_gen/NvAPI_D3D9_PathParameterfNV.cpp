// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_PATH_PARAMTYPE { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_325;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142955160
extern "C" _NvAPI_Status NvAPI_D3D9_PathParameterfNV(unsigned long path, _NV_PATH_PARAMTYPE paramType, float param)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_325 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_325 = g_nvapi_lpNvAPI_gpuQueryInterface(0xF7FF00C1);
    if (nvapi_vtbl_325 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, _NV_PATH_PARAMTYPE, float) = (_NvAPI_Status (*)(unsigned long, _NV_PATH_PARAMTYPE, float))nvapi_vtbl_325;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xF7FF00C1, &callStart);
    retCode = cast(path, paramType, param);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xF7FF00C1, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
