// twin propagate: copied from matched 0x142942080 (imm-masked-identical body), references renamed positionally; constants substituted
// src: PC_PDB_2019 0x14294f0a0 (_NvAPI_Status NvAPI_DISP_SetHCloneTopology(NV_HCLONE_TOPOLOGY_V1* pHCloneTopology))
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NV_GPU_TOPOLOGIES;

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_257;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_DISP_SetHCloneTopology(NV_GPU_TOPOLOGIES* pHCloneTopology)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NV_GPU_TOPOLOGIES*);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_257 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_257 = g_nvapi_lpNvAPI_gpuQueryInterface(0x61041C24);
    if (nvapi_vtbl_257 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NV_GPU_TOPOLOGIES*))nvapi_vtbl_257;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x61041C24, &callStart);
    retCode = cast(pHCloneTopology);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x61041C24, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
