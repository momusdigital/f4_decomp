// src: PC_PDB_2019 0x14294aa40 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NvDisplayHandle__;

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_208;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_GetDisplayPosition(NvDisplayHandle__* hNvDisplay, unsigned long outputId, unsigned long* pXOffset, unsigned long* pYOffset)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvDisplayHandle__*, unsigned long, unsigned long*, unsigned long*);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_208 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_208 = g_nvapi_lpNvAPI_gpuQueryInterface(0x6bb1ee5d);
    if (nvapi_vtbl_208 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvDisplayHandle__*, unsigned long, unsigned long*, unsigned long*))nvapi_vtbl_208;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x6bb1ee5d, &callStart);
    retCode = cast(hNvDisplay, outputId, pXOffset, pYOffset);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x6bb1ee5d, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
