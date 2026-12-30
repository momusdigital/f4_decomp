// src: PC_PDB_2019 0x142943c50 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NV_DISPLAY_PATH_INFO;
struct NvLogicalGpuHandle__;
enum _NV_TARGET_VIEW_MODE { _NV_TARGET_VIEW_MODE_zero = 0 };

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_130;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_SetTopologyFocusDisplayAndView(NvLogicalGpuHandle__* hLogicalGPU, unsigned long focusDisplayOutputId, NV_DISPLAY_PATH_INFO* pPathInfo, _NV_TARGET_VIEW_MODE displayView)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvLogicalGpuHandle__*, unsigned long, NV_DISPLAY_PATH_INFO*, _NV_TARGET_VIEW_MODE);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_130 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_130 = g_nvapi_lpNvAPI_gpuQueryInterface(0xa8064f9);
    if (nvapi_vtbl_130 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvLogicalGpuHandle__*, unsigned long, NV_DISPLAY_PATH_INFO*, _NV_TARGET_VIEW_MODE))nvapi_vtbl_130;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xa8064f9, &callStart);
    retCode = cast(hLogicalGPU, focusDisplayOutputId, pPathInfo, displayView);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xa8064f9, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
