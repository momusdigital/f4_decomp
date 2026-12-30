// src: PC_PDB_2019 0x14295e740 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct _NV_DIRECT_MODE_DISPLAY_HANDLE;
struct _NV_DIRECT_MODE_INFO_V1;

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_429;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_D3D_DirectModeCreateSurface(_NV_DIRECT_MODE_DISPLAY_HANDLE* phDisplay, _NV_DIRECT_MODE_INFO_V1* pModeInfo, unsigned long* phSurface, void** phSharedHandle)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(_NV_DIRECT_MODE_DISPLAY_HANDLE*, _NV_DIRECT_MODE_INFO_V1*, unsigned long*, void**);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_429 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_429 = g_nvapi_lpNvAPI_gpuQueryInterface(0x86bdb518);
    if (nvapi_vtbl_429 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(_NV_DIRECT_MODE_DISPLAY_HANDLE*, _NV_DIRECT_MODE_INFO_V1*, unsigned long*, void**))nvapi_vtbl_429;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x86bdb518, &callStart);
    retCode = cast(phDisplay, pModeInfo, phSurface, phSharedHandle);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x86bdb518, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
