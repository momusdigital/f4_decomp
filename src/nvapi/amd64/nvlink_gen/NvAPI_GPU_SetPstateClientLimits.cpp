// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_PERF_PSTATE_CLIENT_LIMIT_ID { };
enum _NV_GPU_PERF_PSTATE_ID { };

struct NvPhysicalGpuHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_90;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429404a0
extern "C" _NvAPI_Status NvAPI_GPU_SetPstateClientLimits(NvPhysicalGpuHandle__* hPhysicalGpu, _NV_PERF_PSTATE_CLIENT_LIMIT_ID limitId, _NV_GPU_PERF_PSTATE_ID PstateLimit)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_90 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_90 = g_nvapi_lpNvAPI_gpuQueryInterface(0xFDFC7D49);
    if (nvapi_vtbl_90 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, _NV_PERF_PSTATE_CLIENT_LIMIT_ID, _NV_GPU_PERF_PSTATE_ID) = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, _NV_PERF_PSTATE_CLIENT_LIMIT_ID, _NV_GPU_PERF_PSTATE_ID))nvapi_vtbl_90;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xFDFC7D49, &callStart);
    retCode = cast(hPhysicalGpu, limitId, PstateLimit);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xFDFC7D49, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
