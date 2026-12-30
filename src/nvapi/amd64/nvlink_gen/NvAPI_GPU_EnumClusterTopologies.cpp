// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct _NV_PIVOT_V1;
struct _NV_CLUSTER_V1;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_250;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14294e6b0
extern "C" _NvAPI_Status NvAPI_GPU_EnumClusterTopologies(unsigned long rootDisplayId, _NV_PIVOT_V1* pPivot, unsigned long thisEnum, _NV_CLUSTER_V1* pClusterTopology)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_250 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_250 = g_nvapi_lpNvAPI_gpuQueryInterface(0x995CD4EB);
    if (nvapi_vtbl_250 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, _NV_PIVOT_V1*, unsigned long, _NV_CLUSTER_V1*) = (_NvAPI_Status (*)(unsigned long, _NV_PIVOT_V1*, unsigned long, _NV_CLUSTER_V1*))nvapi_vtbl_250;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x995CD4EB, &callStart);
    retCode = cast(rootDisplayId, pPivot, thisEnum, pClusterTopology);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x995CD4EB, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
