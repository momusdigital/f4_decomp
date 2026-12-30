// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_PWR_SOURCE_INFO { };
enum _NV_SELECT_INFO { };
enum _NV_LEVEL_INFO { };

struct NvPhysicalGpuHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_165;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142946d60
extern "C" _NvAPI_Status NvAPI_GPU_SetPowerMizerInfo(NvPhysicalGpuHandle__* hPhysicalGpu, _NV_PWR_SOURCE_INFO powerSourceInfo, _NV_SELECT_INFO select, _NV_LEVEL_INFO levelInfo)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_165 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_165 = g_nvapi_lpNvAPI_gpuQueryInterface(0x50016C78);
    if (nvapi_vtbl_165 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, _NV_PWR_SOURCE_INFO, _NV_SELECT_INFO, _NV_LEVEL_INFO) = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, _NV_PWR_SOURCE_INFO, _NV_SELECT_INFO, _NV_LEVEL_INFO))nvapi_vtbl_165;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x50016C78, &callStart);
    retCode = cast(hPhysicalGpu, powerSourceInfo, select, levelInfo);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x50016C78, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
