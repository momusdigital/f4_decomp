// twin propagate: copied from matched 0x142939fe0 (imm-masked-identical body), references renamed positionally; constants substituted
// src: PC_PDB_2019 0x1429560b0 (_NvAPI_Status NvAPI_D3D9_GpuSyncGetHandleSize(unsigned long* pDev, unsigned int* pInitHandleSize, unsigned int* pMapHandleSize))
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };


extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_336;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_D3D9_GpuSyncGetHandleSize(unsigned long* pDev, unsigned long* pInitHandleSize, unsigned long* pMapHandleSize)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(unsigned long*, unsigned long*, unsigned long*);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_336 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_336 = g_nvapi_lpNvAPI_gpuQueryInterface(0x80C9FD3B);
    if (nvapi_vtbl_336 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(unsigned long*, unsigned long*, unsigned long*))nvapi_vtbl_336;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x80C9FD3B, &callStart);
    retCode = cast(pDev, pInitHandleSize, pMapHandleSize);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x80C9FD3B, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
