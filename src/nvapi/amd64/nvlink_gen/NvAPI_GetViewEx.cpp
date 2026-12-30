// src: PC_PDB_2019 0x14294ceb0 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NV_DISPLAY_PATH_INFO;
struct NvDisplayHandle__;
struct _NV_TARGET_VIEW_MODE;

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_233;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_GetViewEx(NvDisplayHandle__* hNvDisplay, NV_DISPLAY_PATH_INFO* pPathInfo, unsigned long* pPathCount, _NV_TARGET_VIEW_MODE* pTargetViewMode)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvDisplayHandle__*, NV_DISPLAY_PATH_INFO*, unsigned long*, _NV_TARGET_VIEW_MODE*);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_233 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_233 = g_nvapi_lpNvAPI_gpuQueryInterface(0xdbbc0af4);
    if (nvapi_vtbl_233 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvDisplayHandle__*, NV_DISPLAY_PATH_INFO*, unsigned long*, _NV_TARGET_VIEW_MODE*))nvapi_vtbl_233;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xdbbc0af4, &callStart);
    retCode = cast(hNvDisplay, pPathInfo, pPathCount, pTargetViewMode);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xdbbc0af4, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
